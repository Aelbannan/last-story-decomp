#pragma once
#ifndef ATN_FRAMEALLOCATOR_H
#define ATN_FRAMEALLOCATOR_H

#include "atn/MemoryManager.h"

namespace atn {

// One block of memory that is filled from the front during a frame and emptied at once. RenderManager has one at
// +0x0F0 and DrawHelper one at +0x004; all of it is inlined there, so that the names are descriptive.
class FrameAllocator {
public:
    FrameAllocator() : mBuffer(0), mSize(0), mUsed(0) {}

    void Create(int size) {  // 0x800BD9C0, 0x8005DED8
        MemoryScope scope(0, 0x20);
        mSize = size;
        mBuffer = new (MEMORY_TAG_6, "", "", 0) char[size];
    }
    char* Alloc(int size) {  // 0x800BDB58
        int used = mUsed + size;
        if (used > mSize) {
            return 0;
        }
        char* result = mBuffer + mUsed;
        mUsed = used;
        return result;
    }
    void Clear() { mUsed = 0; }  // 0x800BEAC0

private:
    char* mBuffer;  // +0x00
    int mSize;      // +0x04
    int mUsed;      // +0x08
};

}  // namespace atn

#endif  // ATN_FRAMEALLOCATOR_H
