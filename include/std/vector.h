#pragma once
#ifndef STD_VECTOR_H
#define STD_VECTOR_H

namespace std {

// Layout of the game's MSL C++ vector: data, size, capacity; sizeof 0xC (0x8000D760, 0x8000DE44).
// Only the parts that existing code needs are written out.
template <typename T>
class vector {
public:
    vector() : mData(0), mSize(0), mCapacity(0) {}
    ~vector() {
        if (mData != 0) {
            mSize = 0;
            ::operator delete(mData);
        }
    }

    unsigned int size() const { return mSize; }
    T& operator[](unsigned int index) { return mData[index]; }

private:
    T* mData;                // +0x00
    unsigned int mSize;      // +0x04
    unsigned int mCapacity;  // +0x08
};

}  // namespace std

#endif  // STD_VECTOR_H
