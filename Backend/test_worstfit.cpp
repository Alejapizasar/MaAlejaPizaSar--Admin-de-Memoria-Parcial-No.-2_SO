#include <iostream>
#include <vector>
#include "models/MemoryBlock.hpp"
#include "models/Process.hpp"
#include "allocators/WorstFitAllocator.hpp"

using namespace memsim;

int main() {
    std::vector<MemoryBlock> blocks;
    blocks.push_back(MemoryBlock(0, 300));    // bloque grande (deberia ganar)
    blocks.push_back(MemoryBlock(300, 50));   // bloque pequeno
    blocks.push_back(MemoryBlock(350, 150));  // bloque mediano

    WorstFitAllocator allocator;
    Process p1(1, 40);
    bool ok = allocator.allocate(blocks, p1);

    std::cout << "Asignacion P1 (pide 40): " << (ok ? "OK" : "FALLO") << "\n";
    for (const auto& b : blocks) {
        std::cout << "  Bloque -> inicio=" << b.getStartAddress()
                  << " tam=" << b.getSize()
                  << " estado=" << (b.getState() == BlockState::LIBRE ? "LIBRE" : "OCUPADO")
                  << " pid=" << b.getProcessId() << "\n";
    }
    return 0;
}