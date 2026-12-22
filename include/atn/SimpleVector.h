#pragma once
#ifndef ATN_SIMPLEVECTOR_H
#define ATN_SIMPLEVECTOR_H

#include "MemoryTag.h"

namespace atn {

// Names from LastWorld_tools.rso: size__Q23atn16SimpleVectorBaseCFv,
// empty__Q23atn16SimpleVectorBaseCFv, atn::SimpleVector<T>.
class SimpleVectorBase {
public:
    SimpleVectorBase() : mSize(0), mCapacity(0) {}
    unsigned int size() const { return mSize; }
    bool empty() const { return mSize == 0; }

protected:
    unsigned int mSize;      // +0x00
    unsigned int mCapacity;  // +0x04
};

// Owning growable array, sizeof 0xC. The destructor only frees the storage (0x803EE124).
template <typename T>
class SimpleVector : public SimpleVectorBase {
public:
    SimpleVector() : mData(0) {}
    ~SimpleVector() {
        if (mData != 0) {
            delete[] mData;
        }
    }

    // Both are inlined in atn::D2A_Texture and atn::D2A_Message (0x801F9F00); the names follow the standard library.
    void reserve(unsigned int capacity) {
        if (mCapacity <= capacity) {
            T* data = new (MEMORY_TAG_0, "", "", 0) T[capacity];
            if (mData != 0) {
                unsigned int count = capacity > mSize ? mSize : capacity;
                for (unsigned int i = 0; i < count; ++i) {
                    data[i] = mData[i];
                }
                delete[] mData;
            }
            mData = data;
            mCapacity = capacity;
        }
    }
    void push_back(T value) {
        if (mData == 0 || mCapacity == 0) {
            reserve(8);
        } else if (mSize >= mCapacity) {
            reserve(mSize * 2);
        }
        mData[mSize] = value;
        mSize++;
    }

    T& operator[](int index) { return mData[index]; }

private:
    T* mData;  // +0x08
};

}  // namespace atn

#endif  // ATN_SIMPLEVECTOR_H
