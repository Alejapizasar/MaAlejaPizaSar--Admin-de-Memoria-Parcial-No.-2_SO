#include "allocators/FirstFitAllocator.hpp"

namespace memsim {

bool FirstFitAllocator::allocate(std::vector<MemoryBlock>& blocks, const Process& process) {
    for (std::size_t i = 0; i < blocks.size(); ++i) {
        bool esLibre = blocks[i].getState() == BlockState::LIBRE;
        bool alcanzaElEspacio = blocks[i].getSize() >= process.getRequestedSize();

        if (esLibre && alcanzaElEspacio) {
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
    }

    return false;
}

std::string FirstFitAllocator::getName() const {
    return "First Fit";
}

}