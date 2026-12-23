#pragma once
#ifndef ATN_SMALLALLOCATOR_H
#define ATN_SMALLALLOCATOR_H

#include "atn/IAllocator.h"

#include <string.h>

namespace atn {

// Allocator for N block sizes with one bitmap per size, part of MemoryManager (constructors inlined in 0x80082970).
// Instances: SmallAllocator<8> (primary vtable 0x80778598, sizeof 0x90) and SmallAllocator<6> (0x80778560, 0x70).
template <int N>
class SmallAllocator : public IAllocator {
public:
    // Entry of the tables 0x80732048 and 0x80732088.
    struct BlockSize {
        unsigned int mSize;     // +0x00: bytes per block
        unsigned int mWordNum;  // +0x04: words in the bitmap; one word stands for 32 blocks
        unsigned int GetBlockBytes() const { return mWordNum * (mSize * 32); }
    };

    // The blocks of one size.
    struct Pool {
        Pool() {
            mUsedNum = 0;
            mUsedNumMax = 0;
            mUsedBits = 0;
            mBlocks = 0;
        }

        unsigned int* mUsedBits;  // +0x00
        unsigned char* mBlocks;   // +0x04
        int mUsedNum;             // +0x08
        int mUsedNumMax;          // +0x0C
    };

    explicit SmallAllocator(const BlockSize* sizes) : mMemory(0), mSizes(sizes), mNum(N) {}

    // Bytes for the bitmaps and the blocks. Inlined at 0x80082D84 like Init; the names are descriptive.
    unsigned int GetMemorySize() {
        unsigned int size = 0;
        for (int i = 0; i < mNum; i++) {
            size += mSizes[i].GetBlockBytes();
            size += mSizes[i].mWordNum * sizeof(unsigned int);
        }
        return size;
    }

    // Divides a block of that size.
    void Init(unsigned char* memory) {
        mMemory = memory;
        unsigned char* pos = memory;
        for (int i = 0; i < mNum; i++) {
            mPools[i].mUsedBits = (unsigned int*)pos;
            memset(pos, 0, mSizes[i].mWordNum * sizeof(unsigned int));
            pos += mSizes[i].mWordNum * sizeof(unsigned int);
        }
        for (int i = 0; i < mNum; i++) {
            mPools[i].mBlocks = pos;
            pos += mSizes[i].GetBlockBytes();
        }
    }

    bool IsValid() const { return mMemory != 0; }

    virtual unsigned char* Alloc(unsigned long size, unsigned long align, MemoryTag tag, const char* name);  // slot 1
    virtual void Free(unsigned char* block);                                                                // slot 2
    virtual unsigned char* GetEnd() const {                                                                 // slot 3
        return mPools[mNum - 1].mBlocks + mSizes[mNum - 1].GetBlockBytes();
    }
    virtual unsigned char* GetBegin() const { return mPools[0].mBlocks; }  // slot 4
    virtual void GetInfo() {}                                              // slot 5

private:
    // Finds the pool that owns a word of the bitmaps and makes the number relative to it. Inlined in Alloc.
    int FindPool(unsigned int& word) {
        int index = 0;
        while (word >= mSizes[index].mWordNum) {
            word -= mSizes[index].mWordNum;
            index++;
        }
        return index;
    }

    unsigned char* mMemory;    // +0x04
    const BlockSize* mSizes;   // +0x08: sorted by size
    int mNum;                  // +0x0C: N
    Pool mPools[N];            // +0x10
};

template <int N>
unsigned char* SmallAllocator<N>::Alloc(unsigned long size, unsigned long align, MemoryTag tag, const char* name) {
    const BlockSize* blockSize = mSizes;
    while (blockSize->mSize < size) {
        blockSize++;
    }
    unsigned int* bits = mPools[blockSize - mSizes].mUsedBits;
    const BlockSize& lastSize = mSizes[mNum - 1];
    const Pool& lastPool = mPools[mNum - 1];
    unsigned int* last = lastPool.mUsedBits + lastSize.mWordNum;
    for (; bits != last; bits++) {
        unsigned int used = *bits;
        if (used == 0xFFFFFFFF) {
            continue;
        }
        for (int bit = 0; bit < 32; bit++) {
            unsigned int mask = 1 << bit;
            if ((mask & used) != mask) {
                *bits |= mask;
                unsigned int word = bits - mPools[0].mUsedBits;
                int index = FindPool(word);
                Pool& pool = mPools[index];
                const BlockSize& size = mSizes[index];
                unsigned char* result = pool.mBlocks + bit * size.mSize + word * (size.mSize * 32);
                pool.mUsedNum++;
                pool.mUsedNumMax = pool.mUsedNumMax > pool.mUsedNum ? pool.mUsedNumMax : pool.mUsedNum;
                return result;
            }
        }
    }
    return 0;
}

template <int N>
void SmallAllocator<N>::Free(unsigned char* block) {
    for (int i = mNum - 1; i >= 0; i--) {
        if (mPools[i].mBlocks <= block) {
            int index = (block - mPools[i].mBlocks) / mSizes[i].mSize;
            mPools[i].mUsedBits[index / 32] &= ~(1 << (index % 32));
            mPools[i].mUsedNum--;
            return;
        }
    }
}

}  // namespace atn

#endif  // ATN_SMALLALLOCATOR_H
