#pragma once

namespace memsim {

class PageTableEntry {
public:
    PageTableEntry();

    bool isPresent() const;
    int getFrameNumber() const;

    void map(int frameNumber);
    void unmap();

private:
    bool present_;
    int frameNumber_;
};

}