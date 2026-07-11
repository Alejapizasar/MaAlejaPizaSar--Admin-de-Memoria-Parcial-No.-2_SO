#pragma once

#include <vector>
#include <string>
#include "models/MemoryBlock.hpp"
#include "models/Process.hpp"

namespace memsim {

class IAllocationStrategy {
public:
    virtual ~IAllocationStrategy() = default;

    virtual bool allocate(std::vector<MemoryBlock>& blocks, const Process& process) = 0;

    virtual std::string getName() const = 0;
};

}