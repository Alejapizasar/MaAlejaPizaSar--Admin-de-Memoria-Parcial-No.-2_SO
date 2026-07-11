#include "test_utils.hpp"
#include "services/PagingService.hpp"

using namespace memsim;

int main() {
    std::cout << "CASOS DE PRUEBA - IMPLEMENTACION 2: PAGINACION\n";
    std::cout << "=====================================================\n\n";

    // Configuracion usada en la mayoria de los casos:
    // physicalMemory=1024, virtualMemory=2048, pageSize=256
    // => totalFrames = 4, totalPages = 8

    // ---------------------------------------------------------------
    // CASOS NORMALES (camino feliz)
    // ---------------------------------------------------------------
    {
        PagingService paging(1024, 2048, 256);
        bool cargada = paging.loadPage(0);

        checkCase(
            "[NORMAL] Cargar una pagina valida ocupa el primer marco libre",
            cargada && paging.getFrames()[0].isOccupied()
        );
    }
    {
        PagingService paging(1024, 2048, 256);
        paging.loadPage(0);
        TranslationResult r = paging.translate(10);

        checkCase(
            "[NORMAL] Traducir una direccion de una pagina cargada calcula pagina/offset/direccion fisica correctos",
            r.success && r.pageNumber == 0 && r.offset == 10 && r.physicalAddress == 10
        );
    }

    // ---------------------------------------------------------------
    // CASOS LIMITE
    // ---------------------------------------------------------------
    {
        // Llenar TODOS los marcos fisicos (solo hay 4). La quinta carga
        // debe fallar porque memoria fisica esta llena.
        PagingService paging(1024, 2048, 256);
        bool p0 = paging.loadPage(0);
        bool p1 = paging.loadPage(1);
        bool p2 = paging.loadPage(2);
        bool p3 = paging.loadPage(3);
        bool p4 = paging.loadPage(4); // ya no hay marcos libres

        checkCase(
            "[LIMITE] Cargar mas paginas que marcos fisicos disponibles falla en la que excede",
            p0 && p1 && p2 && p3 && !p4
        );
    }
    {
        // Ultimo byte exacto de una pagina: offset debe ser pageSize-1,
        // nunca "desbordar" a la pagina siguiente.
        PagingService paging(1024, 2048, 256);
        paging.loadPage(0);
        TranslationResult r = paging.translate(255); // ultimo byte de la pagina 0

        checkCase(
            "[LIMITE] La direccion en el ultimo byte de una pagina calcula offset = pageSize - 1",
            r.success && r.pageNumber == 0 && r.offset == 255
        );
    }
    {
        // La direccion virtual mas pequena posible.
        PagingService paging(1024, 2048, 256);
        paging.loadPage(0);
        TranslationResult r = paging.translate(0);

        checkCase(
            "[LIMITE] La direccion virtual 0 traduce a pagina 0, offset 0",
            r.success && r.pageNumber == 0 && r.offset == 0 && r.physicalAddress == 0
        );
    }

    // ---------------------------------------------------------------
    // ENTRADAS INVALIDAS
    // ---------------------------------------------------------------
    {
        // Traducir una pagina que existe pero nunca fue cargada.
        PagingService paging(1024, 2048, 256);
        TranslationResult r = paging.translate(600); // pagina 2, no cargada

        checkCase(
            "[INVALIDO] Traducir una pagina no cargada devuelve success=false (pero calcula pagina/offset igual)",
            !r.success && r.pageNumber == 2
        );
    }
    {
        // Direccion fuera del rango de memoria virtual total (2048).
        PagingService paging(1024, 2048, 256);
        TranslationResult r = paging.translate(5000);

        checkCase(
            "[INVALIDO] Direccion virtual fuera de rango es rechazada (success=false)",
            !r.success
        );
    }
    {
        // Cargar la misma pagina dos veces sin descargarla primero.
        PagingService paging(1024, 2048, 256);
        bool primera = paging.loadPage(0);
        bool segunda = paging.loadPage(0);

        checkCase(
            "[INVALIDO] Cargar una pagina ya presente por segunda vez es rechazado (no roba un marco extra)",
            primera && !segunda
        );
    }
    {
        // Descargar una pagina que nunca fue cargada.
        PagingService paging(1024, 2048, 256);
        bool descargada = paging.unloadPage(3);

        checkCase(
            "[INVALIDO] Descargar una pagina que nunca se cargo devuelve false",
            !descargada
        );
    }

    // ---------------------------------------------------------------
    // VALIDACIONES (reglas de negocio que deben cumplirse siempre)
    // ---------------------------------------------------------------
    {
        // Al descargar una pagina, su marco debe quedar disponible
        // para que OTRA pagina pueda usarlo despues.
        PagingService paging(1024, 2048, 256);
        paging.loadPage(0); // ocupa marco 0
        paging.unloadPage(0); // libera marco 0
        bool nuevaCarga = paging.loadPage(5); // deberia poder reusar el marco 0

        bool marco0ReusadoPorPagina5 =
            paging.getPageTable()[5].isPresent() &&
            paging.getPageTable()[5].getFrameNumber() == 0;

        checkCase(
            "[VALIDACION] Un marco liberado puede ser reutilizado por otra pagina",
            nuevaCarga && marco0ReusadoPorPagina5
        );
    }
    {
        // reset() debe volver TODO a su estado inicial: ningun marco
        // ocupado, ninguna pagina presente, sin importar el historial.
        PagingService paging(1024, 2048, 256);
        paging.loadPage(0);
        paging.loadPage(1);
        paging.reset();

        bool todosLosMarcosLibres = true;
        for (const auto& frame : paging.getFrames()) {
            if (frame.isOccupied()) todosLosMarcosLibres = false;
        }
        bool ningunaPaginaPresente = true;
        for (const auto& entry : paging.getPageTable()) {
            if (entry.isPresent()) ningunaPaginaPresente = false;
        }

        checkCase(
            "[VALIDACION] reset() libera todos los marcos y limpia toda la tabla de paginas",
            todosLosMarcosLibres && ningunaPaginaPresente
        );
    }

    printSummary("Paginacion");
    return 0;
}
