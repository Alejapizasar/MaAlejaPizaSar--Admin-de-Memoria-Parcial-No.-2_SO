#include "models/MemoryBlock.hpp"

namespace memsim {

MemoryBlock::MemoryBlock(std::size_t startAddress, std::size_t size)
    : startAddress_(startAddress),
      size_(size),
      state_(BlockState::LIBRE),
      processId_(-1) {
}

std::size_t MemoryBlock::getStartAddress() const {
    return startAddress_;
}

std::size_t MemoryBlock::getSize() const {
    return size_;
}

BlockState MemoryBlock::getState() const {
    return state_;
}

int MemoryBlock::getProcessId() const {
    return processId_;
}

void MemoryBlock::occupy(int processId) {
    state_ = BlockState::OCUPADO;
    processId_ = processId;
}

void MemoryBlock::free() {
    state_ = BlockState::LIBRE;
    processId_ = -1;
}

void MemoryBlock::setSize(std::size_t newSize) {
    size_ = newSize;
}

void MemoryBlock::setStartAddress(std::size_t newStart) {
    startAddress_ = newStart;
}

}