#pragma once
#ifndef ATN_SMALLALLOCATOR_H
#define ATN_SMALLALLOCATOR_H

#include "atn/IAllocator.h"

namespace atn {

// Allocator for N block sizes with one bitmap per size, part of MemoryManager (constructors inlined in 0x80082970).
// Instances: SmallAllocator<8> (primary vtable 0x80778598, sizeof 0x90) and SmallAllocator<6> (0x80778560, 0x70).
template <int N>
class SmallAllocator : public IAllocator {
public:
    // Entry of the tables 0x80732048 and 0x80732088.
    struct BlockSize {
        unsigned int mSize;  // +0x00: bytes per block
        int mWordNum;        // +0x04: words in the bitmap; one word stands for 32 blocks
    };

    // The blocks of one size.
    struct Pool {
        unsigned int* mUsedBits;  // +0x00
        unsigned char* mBlocks;   // +0x04
        int mUsedNum;             // +0x08
        int mUsedNumMax;          // +0x0C
    };

    virtual IAllocator* Destroy(int flag);                               // slot 0
    virtual unsigned char* Alloc(unsigned long size, unsigned long align);  // slot 1, uses only the size
    virtual void Reset();                   // slot 2: takes the block to free in the game, unlike LinearAllocator
    virtual unsigned char* GetEnd() const {  // slot 3
        return mPools[mNum - 1].mBlocks + mSizes[mNum - 1].mWordNum * (mSizes[mNum - 1].mSize * 32);
    }
    virtual unsigned char* GetBase() const { return mPools[0].mBlocks; }  // slot 4
    virtual void Release() {}                                             // slot 5

private:
    int mUnk04;                // +0x04: 0
    const BlockSize* mSizes;   // +0x08: sorted by size
    int mNum;                  // +0x0C: N
    Pool mPools[N];            // +0x10
};

}  // namespace atn

#endif  // ATN_SMALLALLOCATOR_H
