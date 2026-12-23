#pragma once
#ifndef ATN_LINEARALLOCATOR_H
#define ATN_LINEARALLOCATOR_H
#include "atn/IAllocator.h"

namespace atn {
class LinearAllocator : public IAllocator {
public:
    virtual ~LinearAllocator();
    virtual unsigned char* Alloc(unsigned long size, unsigned long align, MemoryTag tag, const char* name);
    virtual void Free(unsigned char* block);
    virtual unsigned char* GetEnd() const;
    virtual unsigned char* GetBegin() const;
    virtual void GetInfo();
private:
    unsigned char* mBase;      // +0x04
    unsigned long mCapacity;   // +0x08
    unsigned long mOffset;     // +0x0C
};
}  // namespace atn
#endif  // ATN_LINEARALLOCATOR_H
