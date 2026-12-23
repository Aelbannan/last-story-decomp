#include "atn/LinearAllocator.h"

namespace atn {

unsigned char* LinearAllocator::Alloc(unsigned long size, unsigned long align, MemoryTag tag, const char* name) {
    unsigned long remainder = mOffset % align;
    if (remainder != 0) {
        remainder = align - remainder;
    }
    if (size > mCapacity - (mOffset + remainder)) {
        return 0;
    }
    mOffset += remainder;
    unsigned char* result = mBase + mOffset;
    mOffset += size;
    return result;
}

void LinearAllocator::Free(unsigned char* block) {}

unsigned char* LinearAllocator::GetEnd() const {
    return mBase + mCapacity;
}

unsigned char* LinearAllocator::GetBegin() const {
    return mBase;
}

void LinearAllocator::GetInfo() {}

}  // namespace atn
