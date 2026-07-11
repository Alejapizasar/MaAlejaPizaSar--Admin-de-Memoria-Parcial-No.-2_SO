#pragma once

#include "third_party/crow_all.h"
#include "services/MemoryManagerService.hpp"
#include <memory>

namespace memsim {

class MemoryController {
public:
    explicit MemoryController(crow::App<crow::CORSHandler>& app);

    void registerRoutes();

private:
    crow::App<crow::CORSHandler>& app_;
    std::unique_ptr<MemoryManagerService> service_;

    crow::response handleInit(const crow::request& req);
    crow::response handleCreateProcess(const crow::request& req);
    crow::response handleFreeProcess(int processId);
    crow::response handleGetState();
    crow::response handleReset();

    crow::json::wvalue buildStateJson() const;

    static bool tryParseAlgorithm(const std::string& text, AlgorithmType& outAlgorithm);
};

}