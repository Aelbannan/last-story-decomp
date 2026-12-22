#pragma once
#ifndef STD_VECTOR_H
#define STD_VECTOR_H

#include <memory>

namespace std {

// The game's MSL C++ vector: data, size, capacity; sizeof 0xC (0x8000D760, 0x8000DE44).
// The class names of the two bases are in the RSO. Only the parts that existing code needs are written out.
template <typename T, typename Allocator>
class __vec_deleter {
public:
    __vec_deleter() : mData(0), mSize(0), mCapacity(0) {}
    ~__vec_deleter() {
        if (mData != 0) {
            clear();
            ::operator delete(mData);
        }
    }

    void clear() { erase_at_end(mSize); }

protected:
    void erase_at_end(int count) { mSize -= count; }

    T* mData;                // +0x00
    unsigned int mSize;      // +0x04
    unsigned int mCapacity;  // +0x08
};

template <typename T, typename Allocator, bool IsPod>
class __vec_constructor : public __vec_deleter<T, Allocator> {
public:
    __vec_constructor() {}
    ~__vec_constructor() {}
};

template <typename T, typename Allocator = allocator<T> >
class vector : private __vec_constructor<T, Allocator, true> {
public:
    vector() {}
    ~vector() {}

    unsigned int size() const { return this->mSize; }
    T& operator[](unsigned int index) { return this->mData[index]; }
};

}  // namespace std

#endif  // STD_VECTOR_H
