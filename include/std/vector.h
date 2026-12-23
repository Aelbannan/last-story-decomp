#pragma once
#ifndef STD_VECTOR_H
#define STD_VECTOR_H

#include <string.h>

#include <algorithm>
#include <memory>

namespace std {

// Whether destroying a T does nothing. The compiler knows it for classes (bit 0) and returns 0 for other types. The
// names of these helpers are descriptive.
template <typename T>
struct __vec_is_class {
    template <typename U>
    static char test(int U::*);
    template <typename U>
    static int test(...);
    enum { value = sizeof(test<T>(0)) == sizeof(char) };
};
template <typename T>
struct __vec_has_trivial_dtor {
    enum { value = !__vec_is_class<T>::value || (__builtin_trivial_members(T) & 1) != 0 };
};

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

    T* mData;                // +0x00
    unsigned int mSize;      // +0x04
    unsigned int mCapacity;  // +0x08

protected:
    // Destroys the last elements, from the end (0x802B21FC).
    void erase_at_end(int count) {
        if (__vec_has_trivial_dtor<T>::value) {
            mSize -= count;
        } else {
            T* last = mData + mSize;
            mSize -= count;
            for (; count != 0; count--) {
                (--last)->~T();
            }
        }
    }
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

// Descriptive name. Static, because its string is in the string pool of the file that uses it (0x80745A79), while the
// strings of the templates are in .data.
static inline void __vector_error(const char* message) {
    fprintf(stderr, message);
    abort();
}
static inline void __vector_length_error() { __vector_error("vector length error"); }

// How push_back handles elements. Numbers and pointers are assigned without a test for a null address, and the old
// ones are moved to a new buffer as one block that is cleared afterwards (0x80244CCC). The names are descriptive.
template <typename T, bool IsPod>
struct __vec_element {
    static void construct(T* place, const T& value) { new (place) T(value); }
};
template <typename T>
struct __vec_element<T, true> {
    static void construct(T* place, const T& value) { *place = value; }
};

// Storage that a full vector grows into, sizeof 0x14 (inlined in 0x8029795C and 0x8029B704). The names follow the
// standard library. The destructor tests the address of the base (0x80248D88).
template <typename T, typename Allocator>
class __split_buffer_deleter {
public:
    __split_buffer_deleter(unsigned int& capacity) : mData(0), mSize(0), mCapacity(0), mAllocator(&capacity) {}
    ~__split_buffer_deleter() {
        if (mData != 0) {
            mSize = 0;
            ::operator delete(mData);
        }
    }

    T* mData;
    unsigned int mSize;
    unsigned int mCapacity;
    unsigned int* mAllocator;  // +0x0C
};

template <typename T, typename Allocator, bool IsPod>
class __split_buffer : public __split_buffer_deleter<T, Allocator> {
public:
    __split_buffer(unsigned int& capacity) : __split_buffer_deleter<T, Allocator>(capacity), mBegin(0) {}
    ~__split_buffer() {}

    static unsigned int max_size() { return (unsigned int)-1 / sizeof(T); }

    void reserve(unsigned int capacity);
    void push_back(const T& value);
    void push_front(T* first, T* last);  // moves the old elements in front of the new one

    // Destroys all elements, from the end (0x802AD3D4).
    void clear() {
        if (!__vec_has_trivial_dtor<T>::value) {
            T* first = this->mData + mBegin;
            T* last = first + this->mSize;
            while (last > first) {
                (--last)->~T();
            }
        }
        this->mSize = 0;
    }

    unsigned int mBegin;  // +0x10
};

template <typename T, typename Allocator, bool IsPod>
inline void __split_buffer<T, Allocator, IsPod>::reserve(unsigned int capacity) {
    if (capacity > max_size()) {
        __vector_length_error();
    }
    this->mData = Allocator().allocate(capacity);
    this->mCapacity = capacity;
}

template <typename T, typename Allocator, bool IsPod>
inline void __split_buffer<T, Allocator, IsPod>::push_back(const T& value) {
    __vec_element<T, IsPod>::construct(this->mData + mBegin + this->mSize, value);
    ++this->mSize;
}

template <typename T, typename Allocator, bool IsPod>
inline void __split_buffer<T, Allocator, IsPod>::push_front(T* first, T* last) {
    if (IsPod) {
        int count = last - first;
        mBegin -= count;
        memcpy(this->mData + mBegin, first, count * sizeof(T));
        memset(first, 0, count * sizeof(T));
        this->mSize += count;
    } else {
        T* to = this->mData + mBegin;
        while (first < last) {
            --to;
            --last;
            new (to) T(*last);
            --mBegin;
            ++this->mSize;
        }
    }
}

template <typename T, typename Allocator, bool IsPod>
class __vec_constructor : public __vec_deleter<T, Allocator> {
public:
    __vec_constructor() {}
    ~__vec_constructor() {}

    T* begin() { return this->mData; }
    T* end() {
        T* result = this->mData;
        result += this->mSize;
        return result;
    }
    unsigned int size() const { return this->mSize; }
    unsigned int capacity() const { return this->mCapacity; }
    void push_back(const T& value);
    T* erase(T* position);  // inlined in 0x802478C4, for elements that can be copied as a block

private:
    typedef __vec_element<T, __vec_is_scalar<T>::value> element;

    static unsigned int max_size() { return (unsigned int)-1 / sizeof(T); }

    // New capacity for count more elements.
    unsigned int grow_by(const unsigned int count) const;
};

// All numbers and pointers of one size share the code of one type, which adds a base level: the destructors of
// vector<int> and vector<T*> test the address four times (0x8017D04C, 0x80491324), those of structs three times
// (0x8053A410).
template <typename T, typename Allocator>
class __vec_constructor<T, Allocator, true>
    : public __vec_constructor<typename __vec_storage<sizeof(T)>::type, allocator<typename __vec_storage<sizeof(T)>::type>,
                               false> {
    typedef typename __vec_storage<sizeof(T)>::type storage;
    typedef __vec_constructor<storage, allocator<storage>, false> base;

public:
    __vec_constructor() {}
    ~__vec_constructor() {}

    T* begin() { return (T*)base::begin(); }
    T* end() { return (T*)base::end(); }
    void push_back(const T& value) { base::push_back((const storage&)value); }
    T* erase(T* position) { return (T*)base::erase((storage*)position); }
};

template <typename T, typename Allocator, bool IsPod>
inline unsigned int __vec_constructor<T, Allocator, IsPod>::grow_by(const unsigned int count) const {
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

template <typename T, typename Allocator, bool IsPod>
inline T* __vec_constructor<T, Allocator, IsPod>::erase(T* position) {
    memmove(position, position + 1, (end() - position - 1) * sizeof(T));
    --this->mSize;
    return position;
}

template <typename T, typename Allocator, bool IsPod>
inline void __vec_constructor<T, Allocator, IsPod>::push_back(const T& value) {
    if (this->mSize < capacity()) {
        if (__vec_is_scalar<T>::value) {
            ++this->mSize;
            element::construct(this->mData + (this->mSize - 1), value);
        } else {
            element::construct(this->mData + this->mSize, value);
            ++this->mSize;
        }
    } else {
        grow_by(1);
        __split_buffer<T, Allocator, __vec_is_scalar<T>::value> buffer(this->mCapacity);
        buffer.reserve(grow_by(size() + 1 - capacity()));
        buffer.mBegin = this->mSize;
        buffer.push_back(value);
        buffer.push_front(begin(), end());
        if (__vec_has_trivial_dtor<T>::value) {
            this->mSize = 0;
        }
        swap(this->mCapacity, buffer.mCapacity);
        swap(this->mData, buffer.mData);
        swap(this->mSize, buffer.mSize);
        buffer.clear();
    }
}

template <typename T, typename Allocator = allocator<T> >
class vector : private __vec_constructor<T, Allocator, __vec_is_scalar<T>::value> {
    typedef __vec_constructor<T, Allocator, __vec_is_scalar<T>::value> base;

public:
    typedef T* iterator;

    vector() {}
    ~vector() {}

    iterator begin() { return base::begin(); }
    iterator end() { return base::end(); }
    iterator erase(iterator position) { return base::erase(position); }
    unsigned int size() const { return this->mSize; }
    T& operator[](unsigned int index) { return ((T*)this->mData)[index]; }
    const T& operator[](unsigned int index) const { return ((const T*)this->mData)[index]; }
    unsigned int capacity() const { return this->mCapacity; }
    bool empty() const { return this->mSize == 0; }
    void push_back(const T& value) { base::push_back(value); }  // 0x8000DE44, 0x8000E18C, 0x800DB3EC (float), 0x80244CCC (pointer)
    void clear() { base::clear(); }
};

}  // namespace std

#endif  // STD_VECTOR_H
