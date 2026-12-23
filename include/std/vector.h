#pragma once
#ifndef STD_VECTOR_H
#define STD_VECTOR_H

#include <algorithm>
#include <memory>
#include <msl_utility>
#include <string.h>

namespace std {

// What the compiler knows about a type. The bits of __builtin_trivial_members are 1 for the destructor, 2 for the
// assignment operator and 4 for the copy constructor; all are set for numbers and pointers. The names are descriptive.
template <typename T>
struct __vec_trivial {
    enum {
        destructor = (__builtin_trivial_members(T) & 1) != 0,
        assignment = (__builtin_trivial_members(T) & 2) != 0,
        copy = (__builtin_trivial_members(T) & 4) != 0
    };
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

// Selects one of two overloads at compile time.
template <bool Value>
struct __vec_bool {};

// Descriptive name. Static, because its string is in the string pool of the file that uses it (0x80745A79), while the
// strings of the templates are in .data.
static inline void __vector_error(const char* message) {
    fprintf(stderr, message);
    abort();
}
static inline void __vector_length_error() { __vector_error("vector length error"); }

// The game's MSL C++ vector: data, size, capacity; sizeof 0xC (0x8000D760, 0x8000DE44).
// The names of the bases, their template arguments and size() are in LastWorld_tools.rso. Only the parts that existing
// code needs are written out.
template <typename T, typename Allocator>
class __vec_deleter {
public:
    typedef unsigned long size_type;

    __vec_deleter() : mData(0), mSize(0) {}
    explicit __vec_deleter(Allocator& allocator) : mData(0), mSize(0), mCapacity(allocator) {}
    ~__vec_deleter() {
        if (mData != 0) {
            clear();
            alloc().deallocate(mData, capacity());
        }
    }

    size_type size() const { return mSize; }
    T& back() { return mData[mSize - 1]; }
    const size_type& capacity() const { return mCapacity.first(); }
    static size_type max_size() { return (size_type)-1 / sizeof(T); }
    size_type& cap() { return mCapacity.first(); }
    Allocator& alloc() { return mCapacity.second(); }

    void allocate(size_type n) {
        if (n > max_size()) {
            __vector_length_error();
        }
        mData = alloc().allocate(n);
        cap() = n;
    }

    // New capacity for n more elements.
    size_type grow_by(const size_type n) const {
        size_type c = capacity();
        if (n > max_size() - c) {
            __vector_length_error();
        }
        if (c < max_size() / 3) {
            return c + max((c + 1) * 3 / 5, n);
        }
        if (c < max_size() / 3 * 2) {
            return c + max((c + 1) / 2, n);
        }
        return max_size();
    }

    void clear() { erase_at_end(mSize); }

    // Destroys the last elements, from the end (0x802B21FC).
    void erase_at_end(int count) {
        if (__vec_trivial<T>::destructor) {
            mSize -= count;
        } else {
            T* last = mData + mSize;
            mSize -= count;
            for (; count != 0; count--) {
                (--last)->~T();
            }
        }
    }

    T* mData;                                                 // +0x00
    size_type mSize;                                          // +0x04
    Metrowerks::compressed_pair<size_type, Allocator> mCapacity;  // +0x08
};

// Buffer that a full vector grows into, sizeof 0x14 (0x8000DE44). Allocator is a reference to that of the vector.
template <typename T, typename Allocator>
class __vec_deleter_helper : public __vec_deleter<T, Allocator> {
    typedef __vec_deleter<T, Allocator> base;

public:
    typedef typename base::size_type size_type;

    explicit __vec_deleter_helper(Allocator allocator) : base(allocator), mBegin(0) {}
    ~__vec_deleter_helper() { clear(); }

    // Destroys all elements, from the end (0x802AD3D4).
    void clear() {
        if (!__vec_trivial<T>::destructor) {
            T* first = this->mData + mBegin;
            T* last = first + this->mSize;
            while (last > first) {
                (--last)->~T();
            }
        }
        this->mSize = 0;
    }

    void push_back(const T& value) { push_back(value, __vec_bool<__vec_trivial<T>::assignment>()); }

    // Moves the elements from first to last in front of those of the buffer.
    void push_front(T* first, T* last) { push_front(first, last, __vec_bool<__vec_is_scalar<T>::value>()); }

    void push_back(const T& value, __vec_bool<true>) {
        *(this->mData + mBegin + this->mSize) = value;
        ++this->mSize;
    }
    void push_back(const T& value, __vec_bool<false>) {
        this->alloc().construct(this->mData + mBegin + this->mSize, value);
        ++this->mSize;
    }
    void push_front(T* first, T* last, __vec_bool<true>) {
        size_type count = last - first;
        mBegin -= count;
        memcpy(this->mData + mBegin, first, count * sizeof(T));
        memset(first, 0, count * sizeof(T));
        this->mSize += count;
    }
    void push_front(T* first, T* last, __vec_bool<false>) {
        T* to = this->mData + mBegin;
        while (first < last) {
            --to;
            --last;
            this->alloc().construct(to, *last);
            --mBegin;
            ++this->mSize;
        }
    }

    size_type mBegin;  // +0x10
};

template <typename T, typename Allocator, bool IsPod>
class __vec_constructor : public __vec_deleter<T, Allocator> {
    typedef __vec_deleter<T, Allocator> base;

public:
    typedef typename base::size_type size_type;

    __vec_constructor() {}
    ~__vec_constructor() {}

    void push_back(const T& value) {
        if (this->mSize < this->capacity()) {
            append(value, __vec_bool<__vec_trivial<T>::assignment>());
        } else {
            this->grow_by(1);
            __vec_deleter_helper<T, Allocator&> buffer(this->alloc());
            buffer.allocate(this->grow_by(this->size() + 1 - this->capacity()));
            buffer.mBegin = this->size();
            buffer.push_back(value);
            buffer.push_front(this->mData, this->mData + this->mSize);
            if (__vec_trivial<T>::copy) {
                this->mSize = 0;
            }
            swap(this->cap(), buffer.cap());
            swap(this->mData, buffer.mData);
            swap(this->mSize, buffer.mSize);
        }
    }

    // Inlined in 0x800C3834.
    void reserve(size_type n) {
        if (this->capacity() < n) {
            __vec_constructor buffer;
            buffer.allocate(n);
            buffer.append(this->mData, this->mData + this->mSize, __vec_bool<__vec_is_scalar<T>::value>());
            swap(this->cap(), buffer.cap());
            swap(this->mData, buffer.mData);
            this->mSize = buffer.mSize;
            buffer.mSize = 0;
        }
    }

private:
    // Moves the elements from first to last behind the last one.
    void append(T* first, T* last, __vec_bool<true>) {
        size_type count = last - first;
        memcpy(this->mData + this->mSize, first, count * sizeof(T));
        memset(first, 0, count * sizeof(T));
        this->mSize += count;
    }
    void append(T* first, T* last, __vec_bool<false>) {
        for (; first < last; ++first) {
            this->alloc().construct(this->mData + this->mSize, *first);
            ++this->mSize;
        }
    }
    void append(const T& value, __vec_bool<true>) {
        ++this->mSize;
        this->back() = value;
    }
    void append(const T& value, __vec_bool<false>) {
        new (this->mData + this->mSize) T(value);
        ++this->mSize;
    }
};

// All numbers and pointers of one size share the code of one type (0x8000E18C, 0x800DB3EC and 0x80244CCC are the same
// for int, float and pointers), which adds a base level: the destructors of vector<int> and vector<T*> test the address
// four times (0x8017D04C, 0x80491324), those of structs three times (0x8053A410).
template <typename T, typename Allocator>
class __vec_constructor<T, Allocator, true>
    : public __vec_constructor<typename __vec_storage<sizeof(T)>::type, allocator<typename __vec_storage<sizeof(T)>::type>,
                               false> {
    typedef typename __vec_storage<sizeof(T)>::type storage;
    typedef __vec_constructor<storage, allocator<storage>, false> base;

public:
    __vec_constructor() {}
    ~__vec_constructor() {}

    void push_back(const T& value) { base::push_back((const storage&)value); }
    void reserve(typename base::size_type n) { base::reserve(n); }
};

template <typename T, typename Allocator = allocator<T> >
class vector : private __vec_constructor<T, Allocator, __vec_is_scalar<T>::value> {
    typedef __vec_constructor<T, Allocator, __vec_is_scalar<T>::value> base;

public:
    typedef T* iterator;
    typedef const T* const_iterator;
    typedef typename base::size_type size_type;

    vector() {}
    ~vector() {}

    iterator begin() { return (T*)this->mData; }
    const_iterator begin() const { return (const T*)this->mData; }
    iterator end() { return (T*)this->mData + this->mSize; }
    const_iterator end() const { return (const T*)this->mData + this->mSize; }
    size_type size() const { return base::size(); }
    size_type capacity() const { return base::capacity(); }
    bool empty() const { return this->mSize == 0; }
    T& operator[](size_type index) { return ((T*)this->mData)[index]; }
    const T& operator[](size_type index) const { return ((const T*)this->mData)[index]; }
    T& back() { return ((T*)this->mData)[this->mSize - 1]; }  // weak at 0x8031E060
    void push_back(const T& value) { base::push_back(value); }  // 0x8000DE44, 0x8000E18C, 0x800DB3EC, 0x80244CCC
    void reserve(size_type n) { base::reserve(n); }
    // Inlined in 0x802478C4, for elements that can be copied as one block.
    iterator erase(iterator position) {
        memmove(position, position + 1, (end() - position - 1) * sizeof(T));
        --this->mSize;
        return position;
    }
    void clear() { base::clear(); }
};

}  // namespace std

#endif  // STD_VECTOR_H
