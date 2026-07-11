#include "models/Frame.hpp"

namespace memsim {

Frame::Frame(int frameNumber)
    : frameNumber_(frameNumber),
        occupied_(false),
        virtualPageNumber_(-1) {
}

int Frame::getFrameNumber() const {
    return frameNumber_;
}

bool Frame::isOccupied() const {
    return occupied_;
}

int Frame::getVirtualPageNumber() const {
    return virtualPageNumber_;
}

void Frame::occupy(int virtualPageNumber) {
    occupied_ = true;
    virtualPageNumber_ = virtualPageNumber;
}

void Frame::free() {
    occupied_ = false;
    virtualPageNumber_ = -1;
}

}