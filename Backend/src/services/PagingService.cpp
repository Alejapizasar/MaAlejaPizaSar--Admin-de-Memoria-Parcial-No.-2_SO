#include "services/PagingService.hpp"

namespace memsim {

PagingService::PagingService(std::size_t physicalMemory, std::size_t virtualMemory, std::size_t pageSize)
    : physicalMemory_(physicalMemory),
        virtualMemory_(virtualMemory),
        pageSize_(pageSize) {

    totalFrames_ = static_cast<int>(physicalMemory_ / pageSize_);
    totalPages_ = static_cast<int>(virtualMemory_ / pageSize_);

    for (int i = 0; i < totalFrames_; ++i) {
        frames_.emplace_back(i);
    }

    pageTable_.resize(totalPages_);
}

bool PagingService::isValidPageNumber(int pageNumber) const {
    return pageNumber >= 0 && pageNumber < totalPages_;
}

int PagingService::findFreeFrame() const {
    for (const auto& frame : frames_) {
        if (!frame.isOccupied()) {
            return frame.getFrameNumber();
        }
    }
    return -1;
}

bool PagingService::loadPage(int pageNumber) {
    if (!isValidPageNumber(pageNumber)) {
        return false;
    }

    if (pageTable_[pageNumber].isPresent()) {
        return false;
    }

    int freeFrame = findFreeFrame();
    if (freeFrame == -1) {
        return false;
    }

    frames_[freeFrame].occupy(pageNumber);
    pageTable_[pageNumber].map(freeFrame);

    return true;
}

bool PagingService::unloadPage(int pageNumber) {
    if (!isValidPageNumber(pageNumber)) {
        return false;
    }

    if (!pageTable_[pageNumber].isPresent()) {
        return false;
    }

    int frameNumber = pageTable_[pageNumber].getFrameNumber();
    frames_[frameNumber].free();
    pageTable_[pageNumber].unmap();

    return true;
}

TranslationResult PagingService::translate(std::size_t virtualAddress) const {
    TranslationResult result;

    int pageNumber = static_cast<int>(virtualAddress / pageSize_);
    std::size_t offset = virtualAddress % pageSize_;

    if (!isValidPageNumber(pageNumber) || !pageTable_[pageNumber].isPresent()) {
        result.success = false;
        result.pageNumber = pageNumber;
        result.offset = offset;
        result.frameNumber = -1;
        result.physicalAddress = 0;
        return result;
    }

    int frameNumber = pageTable_[pageNumber].getFrameNumber();
    std::size_t physicalAddress = static_cast<std::size_t>(frameNumber) * pageSize_ + offset;

    result.success = true;
    result.pageNumber = pageNumber;
    result.offset = offset;
    result.frameNumber = frameNumber;
    result.physicalAddress = physicalAddress;

    return result;
}

void PagingService::reset() {
    frames_.clear();
    pageTable_.clear();

    for (int i = 0; i < totalFrames_; ++i) {
        frames_.emplace_back(i);
    }
    pageTable_.resize(totalPages_);
}

std::size_t PagingService::getPhysicalMemory() const { return physicalMemory_; }
std::size_t PagingService::getVirtualMemory() const { return virtualMemory_; }
std::size_t PagingService::getPageSize() const { return pageSize_; }
int PagingService::getTotalFrames() const { return totalFrames_; }
int PagingService::getTotalPages() const { return totalPages_; }

const std::vector<Frame>& PagingService::getFrames() const { return frames_; }
const std::vector<PageTableEntry>& PagingService::getPageTable() const { return pageTable_; }

}