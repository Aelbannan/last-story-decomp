#pragma once
#ifndef STD_VECTOR_H
#define STD_VECTOR_H

#include <memory>

namespace std {

// The game's MSL C++ vector: data, size, capacity; sizeof 0xC (0x8000D760, 0x8000DE44).
// The names of the two bases and their template arguments are in LastWorld_tools.rso. Only the parts that existing
// code needs are written out.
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

// Whether the elements are plain numbers or pointers, and the type that stands for them. The RSO has
// __vec_constructor<..., 1> for int, unsigned int, unsigned char, float and all pointers, but the matching
// <..., 0> and __vec_deleter only for unsigned long and char. The names of these two helpers are descriptive.
template <typename T>
struct __vec_is_scalar {
    enum { value = 0 };
};
template <typename T>
struct __vec_is_scalar<T*> {
    enum { value = 1 };
};
template <>
struct __vec_is_scalar<int> {
    enum { value = 1 };
};
template <>
struct __vec_is_scalar<unsigned int> {
    enum { value = 1 };
};
template <>
struct __vec_is_scalar<unsigned long> {
    enum { value = 1 };
};
template <>
struct __vec_is_scalar<float> {
    enum { value = 1 };
};
template <>
struct __vec_is_scalar<unsigned char> {
    enum { value = 1 };
};

template <int Size>
struct __vec_storage;
template <>
struct __vec_storage<1> {
    typedef char type;
};
template <>
struct __vec_storage<4> {
    typedef unsigned long type;
};

template <typename T, typename Allocator, bool IsPod>
class __vec_constructor : public __vec_deleter<T, Allocator> {
public:
    __vec_constructor() {}
    ~__vec_constructor() {}
};

// All numbers and pointers of one size share the code of one type, which adds a base level: the destructors of
// vector<int> and vector<T*> test the address four times (0x8017D04C, 0x80491324), those of structs three times
// (0x8053A410).
template <typename T, typename Allocator>
class __vec_constructor<T, Allocator, true>
    : public __vec_constructor<typename __vec_storage<sizeof(T)>::type, allocator<typename __vec_storage<sizeof(T)>::type>,
                               false> {
public:
    __vec_constructor() {}
    ~__vec_constructor() {}
};

template <typename T, typename Allocator = allocator<T> >
class vector : private __vec_constructor<T, Allocator, __vec_is_scalar<T>::value> {
public:
    vector() {}
    ~vector() {}

    unsigned int size() const { return this->mSize; }
    T& operator[](unsigned int index) { return ((T*)this->mData)[index]; }
    void push_back(const T& value);  // not written: grows by a split buffer, for example 0x8000DE44 and 0x8000E18C
    void clear() { __vec_constructor<T, Allocator, __vec_is_scalar<T>::value>::clear(); }
};

}  // namespace std

#endif  // STD_VECTOR_H
