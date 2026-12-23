#pragma once
#ifndef STD_VECTOR_H
#define STD_VECTOR_H

#include <algorithm>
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

template <typename T, bool IsPod>
struct __vec_storage_of {
    typedef T type;
};
template <typename T>
struct __vec_storage_of<T, true> {
    typedef typename __vec_storage<sizeof(T)>::type type;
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

// Descriptive name. Static, because its string is in the string pool of the file that uses it (0x80745A79), while the
// strings of the templates are in .data.
static inline void __vector_error(const char* message) {
    fprintf(stderr, message);
    abort();
}
static inline void __vector_length_error() { __vector_error("vector length error"); }

// Storage that a full vector grows into, sizeof 0x14 (inlined in 0x8029795C and 0x8029B704). The names follow the
// standard library.
template <typename T, typename Allocator>
class __split_buffer {
public:
    __split_buffer(unsigned int& capacity) : mData(0), mSize(0), mCapacity(0), mAllocator(&capacity), mBegin(0) {}
    ~__split_buffer() {
        if (mData != 0) {
            mSize = 0;
            ::operator delete(mData);
        }
    }

    static unsigned int max_size() { return (unsigned int)-1 / sizeof(T); }

    void reserve(unsigned int capacity);

    T* mData;
    unsigned int mSize;
    unsigned int mCapacity;
    unsigned int* mAllocator;  // +0x0C
    unsigned int mBegin;       // +0x10
};

template <typename T, typename Allocator>
inline void __split_buffer<T, Allocator>::reserve(unsigned int capacity) {
    if (capacity > max_size()) {
        __vector_length_error();
    }
    mData = Allocator().allocate(capacity);
    mCapacity = capacity;
}

template <typename T, typename Allocator = allocator<T> >
class vector : private __vec_constructor<T, Allocator, __vec_is_scalar<T>::value> {
public:
    vector() {}
    ~vector() {}

    unsigned int size() const { return this->mSize; }
    T& operator[](unsigned int index) { return ((T*)this->mData)[index]; }
    unsigned int capacity() const { return this->mCapacity; }
    bool empty() const { return this->mSize == 0; }
    void push_back(const T& value);  // 0x8000DE44, 0x8000E18C, 0x800DB3EC (float), 0x80244CCC (pointer)
    void clear() { __vec_constructor<T, Allocator, __vec_is_scalar<T>::value>::clear(); }

private:
    static unsigned int max_size() { return (unsigned int)-1 / sizeof(T); }

    // New capacity for count more elements.
    unsigned int grow_by(const unsigned int count) const;
};

template <typename T, typename Allocator>
inline unsigned int vector<T, Allocator>::grow_by(const unsigned int count) const {
    unsigned int capacity = this->capacity();
    if (count > max_size() - capacity) {
        __vector_length_error();
    }
    if (capacity < max_size() / 3) {
        return capacity + max((capacity + 1) * 3 / 5, count);
    }
    if (capacity < max_size() / 3 * 2) {
        return capacity + max((capacity + 1) / 2, count);
    }
    return max_size();
}

template <typename T, typename Allocator>
inline void vector<T, Allocator>::push_back(const T& value) {
    if (this->mSize < capacity()) {
        new ((T*)this->mData + this->mSize) T(value);
        ++this->mSize;
    } else {
        grow_by(1);
        __split_buffer<T, Allocator> buffer(this->mCapacity);
        buffer.reserve(grow_by(this->mSize + 1 - capacity()));
        buffer.mBegin = this->mSize;
        new (buffer.mData + buffer.mBegin + buffer.mSize) T(value);
        ++buffer.mSize;
        T* first = (T*)this->mData;
        T* last = first + this->mSize;
        T* to = buffer.mData + buffer.mBegin;
        while (first < last) {
            --to;
            --last;
            new (to) T(*last);
            --buffer.mBegin;
            ++buffer.mSize;
        }
        unsigned int capacity = this->mCapacity;
        T* data = (T*)this->mData;
        this->mCapacity = buffer.mCapacity;
        buffer.mCapacity = capacity;
        this->mData = (typename __vec_storage_of<T, __vec_is_scalar<T>::value>::type*)buffer.mData;
        buffer.mData = data;
        this->mSize = buffer.mSize;
        buffer.mSize = 0;
    }
}

}  // namespace std

#endif  // STD_VECTOR_H
