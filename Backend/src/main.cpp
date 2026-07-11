#include "third_party/crow_all.h"
#include "controllers/MemoryController.hpp"
#include "controllers/PagingController.hpp"

int main() {

    crow::App<crow::CORSHandler> app;

    auto& cors = app.get_middleware<crow::CORSHandler>();

    cors
        .global()
        .origin("*")
        .methods("GET"_method, "POST"_method, "DELETE"_method, "OPTIONS"_method)
        .headers("Content-Type");

    memsim::MemoryController memoryController(app);
    memoryController.registerRoutes();

    memsim::PagingController pagingController(app);
    pagingController.registerRoutes();

    app.port(18080).run();

    return 0;
}