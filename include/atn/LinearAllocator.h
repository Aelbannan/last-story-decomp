#pragma once
#ifndef ATN_LINEARALLOCATOR_H
#define ATN_LINEARALLOCATOR_H
#include "atn/IAllocator.h"

namespace atn {
class LinearAllocator : public IAllocator {
public:
    virtual IAllocator* Destroy(int flag);
    virtual unsigned char* Alloc(unsigned long size, unsigned long align);
    virtual void Reset();
    virtual unsigned char* GetEnd() const;
    virtual unsigned char* GetBase() const;
    virtual void Release();
private:
    unsigned char* mBase;      // +0x04
    unsigned long mCapacity;   // +0x08
    unsigned long mOffset;     // +0x0C
};
}  // namespace atn
#endif  // ATN_LINEARALLOCATOR_H
