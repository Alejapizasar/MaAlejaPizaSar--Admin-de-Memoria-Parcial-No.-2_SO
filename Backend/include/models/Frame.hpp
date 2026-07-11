#pragma once

namespace memsim {

class Frame {
public:
    explicit Frame(int frameNumber);

    int getFrameNumber() const;
    bool isOccupied() const;
    int getVirtualPageNumber() const;

    void occupy(int virtualPageNumber);
    void free();

private:
    int frameNumber_;
    bool occupied_;
    int virtualPageNumber_;
};

}
