#pragma once
#ifndef ATN_STATIC_VECTOR_H
#define ATN_STATIC_VECTOR_H

namespace atn {

// Fixed-capacity vector: the count comes first, then N elements in place.
// Names from LastWorld_tools.rso: atn::static_vector<T, N>.
template <typename T, int N>
class static_vector {
public:
    static_vector() : mSize(0) {}

    unsigned int size() const { return mSize; }
    T& operator[](unsigned int index) { return mItems[index]; }

private:
    unsigned int mSize;  // +0x00
    T mItems[N];         // +0x04
};

}  // namespace atn

#endif  // ATN_STATIC_VECTOR_H
