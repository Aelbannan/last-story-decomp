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
    const T* begin() const { return &mItems[0]; }
    const T* end() const { return &mItems[mSize]; }
    T& operator[](int index) { return mItems[index]; }
    const T& operator[](int index) const { return mItems[index]; }

    // Does not check the capacity (0x8018374C); the version in LastWorld_tools.rso reports an overflow.
    void push_back(const T& value) {
        new (&mItems[mSize]) T(value);
        mSize++;
    }
    // Closes the gap (inlined in CharaStatus::fn_80133E24 and fn_8013407C).
    void erase(T* position) {
        for (int i = position - begin(); i < mSize - 1; i++) {
            mItems[i] = mItems[i + 1];
        }
        mSize--;
    }
    void clear() { mSize = 0; }

private:
    unsigned int mSize;  // +0x00
    T mItems[N];         // +0x04
};

}  // namespace atn

#endif  // ATN_STATIC_VECTOR_H
