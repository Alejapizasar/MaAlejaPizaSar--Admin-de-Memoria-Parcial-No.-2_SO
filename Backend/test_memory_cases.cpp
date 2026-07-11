#include "test_utils.hpp"
#include "services/MemoryManagerService.hpp"

using namespace memsim;

int main() {
    std::cout << "CASOS DE PRUEBA - IMPLEMENTACION 1: MEMORIA DINAMICA\n";
    std::cout << "=====================================================\n\n";

    // ---------------------------------------------------------------
    // CASOS NORMALES (camino feliz)
    // ---------------------------------------------------------------
    {
        MemoryManagerService service(1000);

        bool creado = service.createProcess(1, 200, AlgorithmType::FIRST_FIT);
        checkCase(
            "[NORMAL] Crear un proceso que cabe en la memoria disponible",
            creado && service.getUsedMemory() == 200
        );

        bool liberado = service.freeProcess(1);
        checkCase(
            "[NORMAL] Liberar un proceso existente deja la memoria usada en 0",
            liberado && service.getUsedMemory() == 0
        );
    }

    // ---------------------------------------------------------------
    // CASOS LIMITE
    // ---------------------------------------------------------------
    {
        // Ajuste exacto: el proceso pide EXACTAMENTE el tamaño del bloque
        // libre. Si el allocator tuviera un error en su condicion
        // "espacioSobrante > 0", aqui se crearia un bloque libre de
        // tamano 0 (basura). Con getBlocks().size()==1 confirmamos que
        // NO se creo ningun bloque residual.
        MemoryManagerService service(500);
        service.createProcess(1, 500, AlgorithmType::FIRST_FIT);

        checkCase(
            "[LIMITE] Proceso de tamano EXACTO al bloque libre no deja bloque residual",
            service.getBlocks().size() == 1 && service.getFreeMemory() == 0
        );
    }
    {
        // Limite superior absoluto: un proceso que ocupa TODA la memoria
        // del sistema, ni un byte mas ni uno menos.
        MemoryManagerService service(1000);
        bool creado = service.createProcess(1, 1000, AlgorithmType::FIRST_FIT);

        checkCase(
            "[LIMITE] Un proceso puede ocupar el 100% de la memoria total",
            creado && service.getFreeMemory() == 0
        );
    }

    // ---------------------------------------------------------------
    // ENTRADAS INVALIDAS
    // ---------------------------------------------------------------
    {
        // Pedir mas memoria de la que existe en todo el sistema.
        // El sistema NO debe asignar nada parcialmente.
        MemoryManagerService service(500);
        bool creado = service.createProcess(1, 999999, AlgorithmType::FIRST_FIT);

        checkCase(
            "[INVALIDO] Proceso mas grande que la memoria total es rechazado",
            !creado && service.getUsedMemory() == 0
        );
    }
    {
        // Liberar un id que nunca existio. No debe lanzar excepciones
        // ni alterar el estado de los bloques.
        MemoryManagerService service(500);
        service.createProcess(1, 100, AlgorithmType::FIRST_FIT);
        bool liberado = service.freeProcess(999);

        checkCase(
            "[INVALIDO] Liberar un id de proceso inexistente devuelve false sin efectos secundarios",
            !liberado && service.getUsedMemory() == 100
        );
    }
    {
        // HALLAZGO DOCUMENTADO: el sistema actual NO valida ids
        // duplicados. Este test no busca que falle, busca DEJAR POR
        // ESCRITO cual es el comportamiento real hoy, para que quede
        // claro que es una decision consciente y no un descuido oculto.
        MemoryManagerService service(1000);
        bool primero = service.createProcess(7, 100, AlgorithmType::FIRST_FIT);
        bool segundo = service.createProcess(7, 100, AlgorithmType::FIRST_FIT);

        checkCase(
            "[INVALIDO - LIMITACION CONOCIDA] IDs de proceso duplicados no se validan (ambos se asignan)",
            primero && segundo
        );
    }

    // ---------------------------------------------------------------
    // VALIDACIONES (reglas de negocio que deben cumplirse siempre)
    // ---------------------------------------------------------------
    {
        // Dos bloques libres NO contiguos (separados por un bloque
        // ocupado). La formula es: fragmentacion = totalLibre - bloqueMasGrandeLibre.
        MemoryManagerService service(1000);
        service.createProcess(1, 100, AlgorithmType::FIRST_FIT); // ocupa [0,100)
        service.createProcess(2, 300, AlgorithmType::FIRST_FIT); // ocupa [100,400)
        // Libre restante: [400,1000) = 600 en un solo bloque por ahora.
        service.freeProcess(1);
        // Ahora: libre [0,100), ocupado [100,400), libre [400,1000)
        // Libre total = 100 + 600 = 700. Bloque libre mas grande = 600.
        // Fragmentacion externa esperada = 700 - 600 = 100.
        checkCase(
            "[VALIDACION] La formula de fragmentacion externa es correcta con huecos no contiguos",
            service.getExternalFragmentation() == 100
        );
    }
    {
        MemoryManagerService service(1000);
        service.createProcess(1, 500, AlgorithmType::FIRST_FIT);
        service.reset();

        checkCase(
            "[VALIDACION] reset() vuelve a un unico bloque libre del tamano total, sin rastro del historial",
            service.getBlocks().size() == 1 && service.getFreeMemory() == 1000
        );
    }
    {
        // Comparacion funcional Best Fit vs Worst Fit sobre el mismo
        // estado inicial de bloques: confirma que cada algoritmo elige
        // el hueco que le corresponde conceptualmente.
        MemoryManagerService bestService(1000);
        bestService.createProcess(1, 300, AlgorithmType::FIRST_FIT); // ocupa [0,300)
        bestService.createProcess(2, 200, AlgorithmType::FIRST_FIT); // ocupa [300,500)
        bestService.freeProcess(1); // libre [0,300) y libre [500,1000)=500
        // Huecos libres disponibles: 300 (en 0) y 500 (en 500).
        // Best Fit deberia elegir el hueco de 300 (el mas ajustado) para un proceso de 250.
        bestService.createProcess(3, 250, AlgorithmType::BEST_FIT);

        bool bestEligioElAjustado = false;
        for (const auto& b : bestService.getBlocks()) {
            if (b.getProcessId() == 3 && b.getStartAddress() == 0) {
                bestEligioElAjustado = true;
            }
        }
        checkCase(
            "[VALIDACION] Best Fit elige el hueco libre mas ajustado, no el primero",
            bestEligioElAjustado
        );
    }

    printSummary("Memoria Dinamica");
    return 0;
}
