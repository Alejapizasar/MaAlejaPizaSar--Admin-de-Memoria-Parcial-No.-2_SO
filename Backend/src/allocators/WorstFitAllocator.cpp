#include "allocators/WorstFitAllocator.hpp"

namespace memsim {

bool WorstFitAllocator::allocate(std::vector<MemoryBlock>& blocks, const Process& process) {
    int peorIndice = -1;
    std::size_t mayorTamano = 0;

    for (std::size_t i = 0; i < blocks.size(); ++i) {
        bool esLibre = blocks[i].getState() == BlockState::LIBRE;
        bool alcanzaElEspacio = blocks[i].getSize() >= process.getRequestedSize();

        if (esLibre && alcanzaElEspacio && blocks[i].getSize() > mayorTamano) {
            peorIndice = static_cast<int>(i);
            mayorTamano = blocks[i].getSize();
        }
    }

    if (peorIndice == -1) {
        return false;
    }

    std::size_t i = static_cast<std::size_t>(peorIndice);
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

std::string WorstFitAllocator::getName() const {
    return "Worst Fit";
}

}