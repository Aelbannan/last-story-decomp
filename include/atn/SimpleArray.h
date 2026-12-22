#pragma once
#ifndef ATN_SIMPLEARRAY_H
#define ATN_SIMPLEARRAY_H

#include "MemoryTag.h"

namespace atn {

// Names from LastWorld_tools.rso: size__Q23atn15SimpleArrayBaseCFv, atn::SimpleArray<T>.
class SimpleArrayBase {
public:
    SimpleArrayBase() : mSize(0) {}
    unsigned int size() const { return mSize; }

protected:
    unsigned int mSize;  // +0x00
};

// Owning array, sizeof 8. The destructor frees with delete[], then clears both words (0x80183B2C).
template <typename T>
class SimpleArray : public SimpleArrayBase {
public:
    SimpleArray() : mData(0) {}
    ~SimpleArray() { Destroy(); }

    void Destroy() {
        if (mData != 0) {
            delete[] mData;
        }
        mData = 0;
        mSize = 0;
    }

    // Inlined twice in 0x80183D00; the old elements are not kept. The name is descriptive.
    void Create(unsigned int size) {
        if (mData != 0) {
            delete[] mData;
        }
        mSize = size;
        if (mSize != 0) {
            mData = new (MEMORY_TAG_0, "", "", 0) T[mSize];
        } else {
            mData = 0;
        }
    }

    T& operator[](unsigned int index) { return mData[index]; }
    const T& operator[](unsigned int index) const { return mData[index]; }

private:
    T* mData;  // +0x04
};

}  // namespace atn

#endif  // ATN_SIMPLEARRAY_H
