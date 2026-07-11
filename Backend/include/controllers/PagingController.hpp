#pragma once

#include "third_party/crow_all.h"
#include "services/PagingService.hpp"
#include <memory>

namespace memsim {

class PagingController {
public:
    explicit PagingController(crow::App<crow::CORSHandler>& app);

    void registerRoutes();

private:
    crow::App<crow::CORSHandler>& app_;
    std::unique_ptr<PagingService> service_;

    crow::response handleInit(const crow::request& req);
    crow::response handleLoadPage(const crow::request& req);
    crow::response handleUnloadPage(const crow::request& req);
    crow::response handleTranslate(const crow::request& req);
    crow::response handleGetState();
    crow::response handleReset();

    crow::json::wvalue buildStateJson() const;
};

}