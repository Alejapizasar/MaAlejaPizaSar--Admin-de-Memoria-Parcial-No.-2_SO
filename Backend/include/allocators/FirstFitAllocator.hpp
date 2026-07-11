#pragma once

#include "allocators/IAllocationStrategy.hpp"

namespace memsim {

class FirstFitAllocator : public IAllocationStrategy {
public:
    bool allocate(std::vector<MemoryBlock>& blocks, const Process& process) override;
    std::string getName() const override;
};

}