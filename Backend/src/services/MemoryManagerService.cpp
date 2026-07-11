#include "services/MemoryManagerService.hpp"
#include "allocators/FirstFitAllocator.hpp"
#include "allocators/BestFitAllocator.hpp"
#include "allocators/WorstFitAllocator.hpp"
#include <algorithm>

namespace memsim {

MemoryManagerService::MemoryManagerService(std::size_t totalMemory)
    : totalMemory_(totalMemory),
        firstFit_(std::make_unique<FirstFitAllocator>()),
        bestFit_(std::make_unique<BestFitAllocator>()),
        worstFit_(std::make_unique<WorstFitAllocator>()) {
    blocks_.push_back(MemoryBlock(0, totalMemory_));
}

IAllocationStrategy* MemoryManagerService::resolveStrategy(AlgorithmType algorithm) const {
    switch (algorithm) {
        case AlgorithmType::FIRST_FIT:
            return firstFit_.get();
        case AlgorithmType::BEST_FIT:
            return bestFit_.get();
        case AlgorithmType::WORST_FIT:
            return worstFit_.get();
    }
    return nullptr;
}

bool MemoryManagerService::createProcess(int processId, std::size_t size, AlgorithmType algorithm) {
    IAllocationStrategy* strategy = resolveStrategy(algorithm);
    Process process(processId, size);
    return strategy->allocate(blocks_, process);
}

bool MemoryManagerService::freeProcess(int processId) {
    for (auto& block : blocks_) {
        if (block.getState() == BlockState::OCUPADO && block.getProcessId() == processId) {
            block.free();
            mergeAdjacentFreeBlocks();
            return true;
        }
    }
    return false;
}

void MemoryManagerService::mergeAdjacentFreeBlocks() {
    for (std::size_t i = 0; i + 1 < blocks_.size(); ) {
        bool ambosLibres = blocks_[i].getState() == BlockState::LIBRE &&
                            blocks_[i + 1].getState() == BlockState::LIBRE;

        if (ambosLibres) {
            std::size_t nuevoTamano = blocks_[i].getSize() + blocks_[i + 1].getSize();
            blocks_[i].setSize(nuevoTamano);
            blocks_.erase(blocks_.begin() + i + 1);
        } else {
            ++i;
        }
    }
}

void MemoryManagerService::reset() {
    blocks_.clear();
    blocks_.push_back(MemoryBlock(0, totalMemory_));
}

const std::vector<MemoryBlock>& MemoryManagerService::getBlocks() const {
    return blocks_;
}

std::size_t MemoryManagerService::getTotalMemory() const {
    return totalMemory_;
}

std::size_t MemoryManagerService::getUsedMemory() const {
    std::size_t used = 0;
    for (const auto& block : blocks_) {
        if (block.getState() == BlockState::OCUPADO) {
            used += block.getSize();
        }
    }
    return used;
}

std::size_t MemoryManagerService::getFreeMemory() const {
    return totalMemory_ - getUsedMemory();
}

std::size_t MemoryManagerService::getExternalFragmentation() const {
    std::size_t bloqueMasGrandeLibre = 0;
    std::size_t totalLibre = 0;

    for (const auto& block : blocks_) {
        if (block.getState() == BlockState::LIBRE) {
            totalLibre += block.getSize();
            bloqueMasGrandeLibre = std::max(bloqueMasGrandeLibre, block.getSize());
        }
    }

    return totalLibre - bloqueMasGrandeLibre;
}

}