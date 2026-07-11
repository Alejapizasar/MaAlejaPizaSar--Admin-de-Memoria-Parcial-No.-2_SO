#include "controllers/MemoryController.hpp"
#include <iostream>

namespace memsim {

MemoryController::MemoryController(crow::App<crow::CORSHandler>& app)
    : app_(app) {
}

bool MemoryController::tryParseAlgorithm(const std::string& text, AlgorithmType& outAlgorithm) {
    if (text == "FIRST_FIT") {
        outAlgorithm = AlgorithmType::FIRST_FIT;
        return true;
    }
    if (text == "BEST_FIT") {
        outAlgorithm = AlgorithmType::BEST_FIT;
        return true;
    }
    if (text == "WORST_FIT") {
        outAlgorithm = AlgorithmType::WORST_FIT;
        return true;
    }
    return false;
}

void MemoryController::registerRoutes() {
    CROW_ROUTE(app_, "/api/memory/init").methods("POST"_method)
    ([this](const crow::request& req) {
        return handleInit(req);
    });

    CROW_ROUTE(app_, "/api/memory/process").methods("POST"_method)
    ([this](const crow::request& req) {
        return handleCreateProcess(req);
    });

    CROW_ROUTE(app_, "/api/memory/process/<int>").methods("DELETE"_method)
    ([this](int processId) {
        return handleFreeProcess(processId);
    });

    CROW_ROUTE(app_, "/api/memory/state").methods("GET"_method)
    ([this]() {
        return handleGetState();
    });

    CROW_ROUTE(app_, "/api/memory/reset").methods("POST"_method)
    ([this]() {
        return handleReset();
    });
}

crow::response MemoryController::handleInit(const crow::request& req) {

    auto body = crow::json::load(req.body);

    std::cout << "BODY: " << req.body << std::endl;

    if (!body || !body.has("totalMemory")) {
        return crow::response(400, "Falta totalMemory");
    }

    std::size_t totalMemory =
        static_cast<std::size_t>(body["totalMemory"].i());

    std::cout << "TOTAL MEMORY = " << totalMemory << std::endl;

    service_ = std::make_unique<MemoryManagerService>(totalMemory);

    return crow::response(200, buildStateJson());
}

crow::response MemoryController::handleCreateProcess(const crow::request& req) {
    if (!service_) {
        return crow::response(400, "La memoria no ha sido inicializada. Llama primero a /api/memory/init.");
    }

    auto body = crow::json::load(req.body);
    bool bodyValido = body && body.has("id") && body.has("size") && body.has("algorithm");

    if (!bodyValido) {
        return crow::response(400, "Body invalido. Se esperan los campos id, size y algorithm.");
    }

    int id = body["id"].i();
    std::size_t size = static_cast<std::size_t>(body["size"].i());
    std::string algorithmText = body["algorithm"].s();

    AlgorithmType algorithm;
    if (!tryParseAlgorithm(algorithmText, algorithm)) {
        return crow::response(400, "Algoritmo desconocido: " + algorithmText);
    }

    bool asignado = service_->createProcess(id, size, algorithm);
    if (!asignado) {
        return crow::response(409, "No hay memoria suficiente para asignar este proceso.");
    }

    return crow::response(200, buildStateJson());
}

crow::response MemoryController::handleFreeProcess(int processId) {
    if (!service_) {
        return crow::response(400, "La memoria no ha sido inicializada.");
    }

    bool liberado = service_->freeProcess(processId);
    if (!liberado) {
        return crow::response(404, "No existe un proceso ocupando memoria con ese id.");
    }

    return crow::response(200, buildStateJson());
}

crow::response MemoryController::handleGetState() {
    if (!service_) {
        return crow::response(400, "La memoria no ha sido inicializada.");
    }

    return crow::response(200, buildStateJson());
}

crow::response MemoryController::handleReset() {
    if (!service_) {
        return crow::response(400, "La memoria no ha sido inicializada.");
    }

    service_->reset();
    return crow::response(200, buildStateJson());
}

crow::json::wvalue MemoryController::buildStateJson() const {
    crow::json::wvalue result;

    result["totalMemory"] = service_->getTotalMemory();
    result["usedMemory"] = service_->getUsedMemory();
    result["freeMemory"] = service_->getFreeMemory();
    result["externalFragmentation"] = service_->getExternalFragmentation();

    std::vector<crow::json::wvalue> blocksJson;
    for (const auto& block : service_->getBlocks()) {
        crow::json::wvalue blockJson;
        blockJson["start"] = block.getStartAddress();
        blockJson["size"] = block.getSize();
        blockJson["state"] = block.getState() == BlockState::LIBRE ? "LIBRE" : "OCUPADO";
        blockJson["processId"] = block.getProcessId();
        blocksJson.push_back(std::move(blockJson));
    }
    result["blocks"] = std::move(blocksJson);

    return result;
}

}