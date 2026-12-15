#include "atn/LinearAllocator.h"

namespace atn {

unsigned char* LinearAllocator::Alloc(unsigned long size, unsigned long align) {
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

void LinearAllocator::Reset() {}

unsigned char* LinearAllocator::GetEnd() const {
    return mBase + mCapacity;
}

unsigned char* LinearAllocator::GetBase() const {
    return mBase;
}

void LinearAllocator::Release() {}

}  // namespace atn
