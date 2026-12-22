#pragma once
#ifndef ATN_STATIC_VECTOR_H
#define ATN_STATIC_VECTOR_H

#include <new>

namespace atn {

// Fixed-capacity vector: the count comes first, then N elements in place.
// Names from LastWorld_tools.rso: atn::static_vector<T, N>.
template <typename T, int N>
class static_vector {
public:
    static_vector() : mSize(0) {}

    unsigned int size() const { return mSize; }
    bool full() const { return mSize >= N; }
    T* begin() { return &mItems[0]; }
    T* end() { return &mItems[mSize]; }
    T& operator[](int index) { return mItems[index]; }

    void push_back(const T& value) {
        T item = value;
        if (!full()) {
            new (&mItems[mSize]) T(item);
            mSize++;
        }
    }
    void clear() { mSize = 0; }

private:
    unsigned int mSize;  // +0x00
    T mItems[N];         // +0x04
};

}  // namespace atn

#endif  // ATN_STATIC_VECTOR_H
