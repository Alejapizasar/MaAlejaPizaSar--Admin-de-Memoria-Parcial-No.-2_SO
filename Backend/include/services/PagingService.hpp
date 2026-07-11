#pragma once

#include <vector>
#include <cstddef>
#include "models/Frame.hpp"
#include "models/PageTableEntry.hpp"

namespace memsim {

struct TranslationResult {
    bool success;
    int pageNumber;
    std::size_t offset;
    int frameNumber;
    std::size_t physicalAddress;
};

class PagingService {
public:
    PagingService(std::size_t physicalMemory, std::size_t virtualMemory, std::size_t pageSize);

    bool loadPage(int pageNumber);
    bool unloadPage(int pageNumber);
    TranslationResult translate(std::size_t virtualAddress) const;
    void reset();

    std::size_t getPhysicalMemory() const;
    std::size_t getVirtualMemory() const;
    std::size_t getPageSize() const;
    int getTotalFrames() const;
    int getTotalPages() const;

    const std::vector<Frame>& getFrames() const;
    const std::vector<PageTableEntry>& getPageTable() const;

private:
    std::size_t physicalMemory_;
    std::size_t virtualMemory_;
    std::size_t pageSize_;

    int totalFrames_;
    int totalPages_;

    std::vector<Frame> frames_;
    std::vector<PageTableEntry> pageTable_;

    int findFreeFrame() const;
    bool isValidPageNumber(int pageNumber) const;
};

}