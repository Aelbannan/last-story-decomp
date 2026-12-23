#pragma once
#ifndef ATN_FRAMEALLOCATOR_H
#define ATN_FRAMEALLOCATOR_H

#include "atn/MemoryManager.h"

#include <new>

namespace atn {

// One block of memory that is filled from the front during a frame and emptied at once. RenderManager has one at
// +0x0F0 and DrawHelper one at +0x004; all of it is inlined there, so that the names are descriptive.
class FrameAllocator {
public:
    FrameAllocator() : mBuffer(0), mSize(0), mUsed(0) {}
    ~FrameAllocator() { Destroy(); }

    void Destroy() {  // 0x8005DE30
        if (mBuffer != 0) {
            delete[] mBuffer;
            mBuffer = 0;
            mSize = 0;
        }
    }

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
    // The next two are inlined in all functions of DrawHelper: 0x18 for a class of 0x14 bytes, 0x74 for four of 0x18.
    template <class T>
    T* New() {
        int size = sizeof(T);
        size += 4 - size % 4;
        if (mUsed + size > mSize) {
            return 0;
        }
        T* result = new (mBuffer + mUsed) T;
        mUsed += size;
        return result;
    }
    template <class T>
    T* NewArray(int num) {  // 0x80064F00
        int size = sizeof(T) * num;
        size += 0x10;
        size += 4 - size % 4;
        if (mUsed + size > mSize) {
            return 0;
        }
        T* result = new (mBuffer + mUsed) T[num];
        mUsed += size;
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
