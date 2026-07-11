
#include "third_party/crow_all.h"

int main() {
    crow::SimpleApp app;

    CROW_ROUTE(app, "/")([](){
        return "Hola desde Crow, Maria Alejandra!";
    });

    app.port(18080).run();
    return 0;
}