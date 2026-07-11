#pragma once

#include <cstddef>

namespace memsim {

class Process {
public:
    Process(int id, std::size_t requestedSize);

    int getId() const;
    std::size_t getRequestedSize() const;

private:
    int id_;
    std::size_t requestedSize_;
};

}