#include <iostream>
#include "services/MemoryManagerService.hpp"

using namespace memsim;

void imprimirEstado(const MemoryManagerService& service) {
    std::cout << "  Memoria usada: " << service.getUsedMemory()
              << " | libre: " << service.getFreeMemory()
              << " | fragmentacion externa: " << service.getExternalFragmentation() << "\n";
    for (const auto& b : service.getBlocks()) {
        std::cout << "    Bloque -> inicio=" << b.getStartAddress()
                  << " tam=" << b.getSize()
                  << " estado=" << (b.getState() == BlockState::LIBRE ? "LIBRE" : "OCUPADO")
                  << " pid=" << b.getProcessId() << "\n";
    }
}

int main() {
    MemoryManagerService service(1000);

    std::cout << "Estado inicial:\n";
    imprimirEstado(service);

    std::cout << "\nCreando P1 (200, First Fit):\n";
    service.createProcess(1, 200, AlgorithmType::FIRST_FIT);
    imprimirEstado(service);

    std::cout << "\nCreando P2 (300, Best Fit):\n";
    service.createProcess(2, 300, AlgorithmType::BEST_FIT);
    imprimirEstado(service);

    std::cout << "\nLiberando P1 (deberia fusionarse con el resto libre inicial si son vecinos):\n";
    service.freeProcess(1);
    imprimirEstado(service);

    std::cout << "\nReiniciando memoria:\n";
    service.reset();
    imprimirEstado(service);

    return 0;
}