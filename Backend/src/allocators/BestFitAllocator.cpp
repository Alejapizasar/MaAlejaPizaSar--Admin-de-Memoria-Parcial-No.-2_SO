#include "allocators/BestFitAllocator.hpp"
#include <limits>

namespace memsim {

bool BestFitAllocator::allocate(std::vector<MemoryBlock>& blocks, const Process& process) {
    int mejorIndice = -1;
    std::size_t mejorTamano = std::numeric_limits<std::size_t>::max();

    for (std::size_t i = 0; i < blocks.size(); ++i) {
        bool esLibre = blocks[i].getState() == BlockState::LIBRE;
        bool alcanzaElEspacio = blocks[i].getSize() >= process.getRequestedSize();

        if (esLibre && alcanzaElEspacio && blocks[i].getSize() < mejorTamano) {
            mejorIndice = static_cast<int>(i);
            mejorTamano = blocks[i].getSize();
        }
    }

    if (mejorIndice == -1) {
        return false;
    }

    std::size_t i = static_cast<std::size_t>(mejorIndice);
    std::size_t espacioSobrante = blocks[i].getSize() - process.getRequestedSize();

    blocks[i].setSize(process.getRequestedSize());
    blocks[i].occupy(process.getId());

    if (espacioSobrante > 0) {
        std::size_t inicioNuevoBloque = blocks[i].getStartAddress() + process.getRequestedSize();
        MemoryBlock bloqueLibreRestante(inicioNuevoBloque, espacioSobrante);
        blocks.insert(blocks.begin() + i + 1, bloqueLibreRestante);
    }

    return true;
}

std::string BestFitAllocator::getName() const {
    return "Best Fit";
}

}