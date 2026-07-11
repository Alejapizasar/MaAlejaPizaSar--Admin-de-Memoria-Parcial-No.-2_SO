#include "models/Process.hpp"

namespace memsim {

Process::Process(int id, std::size_t requestedSize)
    : id_(id),
        requestedSize_(requestedSize) {
}

int Process::getId() const {
    return id_;
}

std::size_t Process::getRequestedSize() const {
    return requestedSize_;
}

}