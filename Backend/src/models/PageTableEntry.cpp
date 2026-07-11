#include "models/PageTableEntry.hpp"

namespace memsim {

PageTableEntry::PageTableEntry()
    : present_(false),
        frameNumber_(-1) {
}

bool PageTableEntry::isPresent() const {
    return present_;
}

int PageTableEntry::getFrameNumber() const {
    return frameNumber_;
}

void PageTableEntry::map(int frameNumber) {
    present_ = true;
    frameNumber_ = frameNumber;
}

void PageTableEntry::unmap() {
    present_ = false;
    frameNumber_ = -1;
}

}