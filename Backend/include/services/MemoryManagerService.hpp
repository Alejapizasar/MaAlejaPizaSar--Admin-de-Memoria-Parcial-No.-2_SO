#pragma once

#include <vector>
#include <memory>
#include "models/MemoryBlock.hpp"
#include "models/Process.hpp"
#include "allocators/IAllocationStrategy.hpp"

namespace memsim {

enum class AlgorithmType {
    FIRST_FIT,
    BEST_FIT,
    WORST_FIT
};

class MemoryManagerService {
public:
    explicit MemoryManagerService(std::size_t totalMemory);

    bool createProcess(int processId, std::size_t size, AlgorithmType algorithm);
    bool freeProcess(int processId);
    void reset();

    const std::vector<MemoryBlock>& getBlocks() const;
    std::size_t getTotalMemory() const;
    std::size_t getUsedMemory() const;
    std::size_t getFreeMemory() const;
    std::size_t getExternalFragmentation() const;

private:
    std::size_t totalMemory_;
    std::vector<MemoryBlock> blocks_;

    std::unique_ptr<IAllocationStrategy> firstFit_;
    std::unique_ptr<IAllocationStrategy> bestFit_;
    std::unique_ptr<IAllocationStrategy> worstFit_;

    IAllocationStrategy* resolveStrategy(AlgorithmType algorithm) const;
    void mergeAdjacentFreeBlocks();
};

}