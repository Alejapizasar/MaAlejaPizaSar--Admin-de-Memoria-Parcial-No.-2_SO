#include "controllers/PagingController.hpp"

namespace memsim {

PagingController::PagingController(crow::App<crow::CORSHandler>& app)
    : app_(app) {
}

void PagingController::registerRoutes() {
    CROW_ROUTE(app_, "/api/paging/init").methods("POST"_method)
    ([this](const crow::request& req) {
        return handleInit(req);
    });

    CROW_ROUTE(app_, "/api/paging/load").methods("POST"_method)
    ([this](const crow::request& req) {
        return handleLoadPage(req);
    });

    CROW_ROUTE(app_, "/api/paging/unload").methods("POST"_method)
    ([this](const crow::request& req) {
        return handleUnloadPage(req);
    });

    CROW_ROUTE(app_, "/api/paging/translate").methods("POST"_method)
    ([this](const crow::request& req) {
        return handleTranslate(req);
    });

    CROW_ROUTE(app_, "/api/paging/state").methods("GET"_method)
    ([this]() {
        return handleGetState();
    });

    CROW_ROUTE(app_, "/api/paging/reset").methods("POST"_method)
    ([this]() {
        return handleReset();
    });
}

crow::response PagingController::handleInit(const crow::request& req) {
    auto body = crow::json::load(req.body);

    bool bodyValido = body && body.has("physicalMemory") && body.has("virtualMemory") && body.has("pageSize");
    if (!bodyValido) {
        return crow::response(400, "Se esperan los campos physicalMemory, virtualMemory y pageSize.");
    }

    std::size_t physicalMemory = static_cast<std::size_t>(body["physicalMemory"].i());
    std::size_t virtualMemory = static_cast<std::size_t>(body["virtualMemory"].i());
    std::size_t pageSize = static_cast<std::size_t>(body["pageSize"].i());

    if (pageSize == 0) {
        return crow::response(400, "El tamano de pagina no puede ser cero.");
    }

    service_ = std::make_unique<PagingService>(physicalMemory, virtualMemory, pageSize);

    return crow::response(200, buildStateJson());
}

crow::response PagingController::handleLoadPage(const crow::request& req) {
    if (!service_) {
        return crow::response(400, "La paginacion no ha sido inicializada. Llama primero a /api/paging/init.");
    }

    auto body = crow::json::load(req.body);
    if (!body || !body.has("pageNumber")) {
        return crow::response(400, "Se espera el campo pageNumber.");
    }

    int pageNumber = body["pageNumber"].i();
    bool cargada = service_->loadPage(pageNumber);

    if (!cargada) {
        return crow::response(409, "No se pudo cargar la pagina: no existe, ya esta cargada, o no hay marcos libres.");
    }

    return crow::response(200, buildStateJson());
}

crow::response PagingController::handleUnloadPage(const crow::request& req) {
    if (!service_) {
        return crow::response(400, "La paginacion no ha sido inicializada.");
    }

    auto body = crow::json::load(req.body);
    if (!body || !body.has("pageNumber")) {
        return crow::response(400, "Se espera el campo pageNumber.");
    }

    int pageNumber = body["pageNumber"].i();
    bool descargada = service_->unloadPage(pageNumber);

    if (!descargada) {
        return crow::response(409, "No se pudo descargar la pagina: no existe o no estaba cargada.");
    }

    return crow::response(200, buildStateJson());
}

crow::response PagingController::handleTranslate(const crow::request& req) {
    if (!service_) {
        return crow::response(400, "La paginacion no ha sido inicializada.");
    }

    auto body = crow::json::load(req.body);
    if (!body || !body.has("virtualAddress")) {
        return crow::response(400, "Se espera el campo virtualAddress.");
    }

    std::size_t virtualAddress = static_cast<std::size_t>(body["virtualAddress"].i());
    TranslationResult resultado = service_->translate(virtualAddress);

    crow::json::wvalue json;
    json["success"] = resultado.success;
    json["pageNumber"] = resultado.pageNumber;
    json["offset"] = resultado.offset;
    json["frameNumber"] = resultado.frameNumber;
    json["physicalAddress"] = resultado.physicalAddress;

    return crow::response(200, json);
}

crow::response PagingController::handleGetState() {
    if (!service_) {
        return crow::response(400, "La paginacion no ha sido inicializada.");
    }

    return crow::response(200, buildStateJson());
}

crow::response PagingController::handleReset() {
    if (!service_) {
        return crow::response(400, "La paginacion no ha sido inicializada.");
    }

    service_->reset();
    return crow::response(200, buildStateJson());
}

crow::json::wvalue PagingController::buildStateJson() const {
    crow::json::wvalue result;

    result["physicalMemory"] = service_->getPhysicalMemory();
    result["virtualMemory"] = service_->getVirtualMemory();
    result["pageSize"] = service_->getPageSize();
    result["totalFrames"] = service_->getTotalFrames();
    result["totalPages"] = service_->getTotalPages();

    std::vector<crow::json::wvalue> framesJson;
    for (const auto& frame : service_->getFrames()) {
        crow::json::wvalue frameJson;
        frameJson["frameNumber"] = frame.getFrameNumber();
        frameJson["occupied"] = frame.isOccupied();
        frameJson["virtualPageNumber"] = frame.getVirtualPageNumber();
        framesJson.push_back(std::move(frameJson));
    }
    result["frames"] = std::move(framesJson);

    std::vector<crow::json::wvalue> pageTableJson;
    const auto& pageTable = service_->getPageTable();
    for (std::size_t i = 0; i < pageTable.size(); ++i) {
        crow::json::wvalue entryJson;
        entryJson["pageNumber"] = static_cast<int>(i);
        entryJson["present"] = pageTable[i].isPresent();
        entryJson["frameNumber"] = pageTable[i].getFrameNumber();
        pageTableJson.push_back(std::move(entryJson));
    }
    result["pageTable"] = std::move(pageTableJson);

    return result;
}

}