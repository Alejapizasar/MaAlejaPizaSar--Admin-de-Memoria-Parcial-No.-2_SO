#pragma once

#include <cstddef>

namespace memsim {

enum class BlockState {
    LIBRE,
    OCUPADO
};

class MemoryBlock {
public:
    MemoryBlock(std::size_t startAddress, std::size_t size);

    std::size_t getStartAddress() const;
    std::size_t getSize() const;
    BlockState getState() const;
    int getProcessId() const;

    void occupy(int processId);
    void free();

    void setSize(std::size_t newSize);
    void setStartAddress(std::size_t newStart);

private:
    std::size_t startAddress_;
    std::size_t size_;
    BlockState state_;
    int processId_;
};

}