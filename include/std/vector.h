#pragma once
#ifndef STD_VECTOR_H
#define STD_VECTOR_H

#include <algorithm>
#include <memory>
#include <msl_utility>
#include <string.h>

#include "std/basic_string.h"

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
            erase_at_end(mSize);
            alloc().deallocate(mData, cap());
        }
    }

    size_type size() const { return mSize; }
    T& back() { return mData[mSize - 1]; }
    size_type capacity() const { return mCapacity.first(); }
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

    // New capacity for n more elements (0x80544654, 0x8054474C, 0x804FC8D0). Not const: push_back shares one load of the
    // capacity with it, resize (0x8032BE88) does not.
    size_type grow_by(const size_type n) {
        size_type c = cap();
        if (n > max_size() - c) {
            __vector_length_error();
        }
        size_type grown;
        if (c < max_size() / 3) {
            grown = c + max((c + 1) * 3 / 5, n);
        } else if (c < max_size() / 3 * 2) {
            grown = c + max((c + 1) / 2, n);
        } else {
            grown = max_size();
        }
        return grown;
    }

    // Asks for more memory behind the elements, which the allocator never has.
    bool extend(size_type n) {
        grow_by(n);
        return false;
    }

    void clear() { erase_at_end(mSize); }

    // Frees the memory (0x8052E984).
    void deallocate() {
        clear();
        if (mData != 0) {
            alloc().deallocate(mData, cap());
            mData = 0;
            cap() = 0;
        }
    }

    // Destroys the last elements, from the end (0x802B21FC).
    void erase_at_end(int count) {
        if (__vec_trivial<T>::destructor) {
            mSize -= count;
        } else {
            T* last = mData + mSize;
            mSize -= count;
            for (; count != 0; count--) {
                this->alloc().destroy(--last);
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
                this->alloc().destroy(--last);
            }
        }
        this->mSize = 0;
    }

    // Adds n copies behind the last element.
    void append(size_type n, const T& value) { append(n, value, __vec_bool<__vec_trivial<T>::assignment>()); }

    // Adds default elements behind the last one.
    void append_default(size_type n) { append_default(n, __vec_bool<__vec_is_scalar<T>::value>()); }

    // Moves the elements from first to last in front of those of the buffer.
    void push_front(T* first, T* last) { push_front(first, last, __vec_bool<__vec_is_scalar<T>::value>()); }

    void append(size_type n, const T& value, __vec_bool<true>) {
        T* to = this->mData + mBegin + this->mSize;
        for (; n != 0; --n) {
            *to = value;
            ++to;
            ++this->mSize;
        }
    }
    void append(size_type n, const T& value, __vec_bool<false>) {
        T* to = this->mData + mBegin + this->mSize;
        for (; n != 0; --n) {
            this->alloc().construct(to, value);
            ++to;
            ++this->mSize;
        }
    }
    void append_default(size_type n, __vec_bool<true>) {
        memset(this->mData + mBegin + this->mSize, 0, n * sizeof(T));
        this->mSize += n;
    }
    void append_default(size_type n, __vec_bool<false>) {
        T value = T();
        T* to = this->mData + mBegin + this->mSize;
        for (; n != 0; --n, ++to) {
            this->alloc().construct(to, value);
            ++this->mSize;
        }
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

    typedef T value_type;

    __vec_constructor() {}
    // 0x8032B6F8, inlined in 0x80552464.
    explicit __vec_constructor(size_type n) {
        if (n != 0) {
            this->allocate(n);
            append_default(n, __vec_bool<__vec_is_scalar<T>::value>());
        }
    }
    __vec_constructor(const __vec_constructor& other) {
        copy(other.mData, other.mData + other.mSize);
    }
    ~__vec_constructor() {}

    void push_back(const T& value) {
        if (this->mSize < this->cap()) {
            if (__vec_trivial<T>::assignment) {
                ++this->mSize;
                this->back() = value;
            } else {
                this->alloc().construct(this->mData + this->mSize, value);
                ++this->mSize;
            }
        } else {
            push_back_slow(value, __vec_bool<__vec_trivial<T>::destructor>());
        }
    }

    // For a full vector. The order in which push_back loads size and capacity shows the dispatch by a tag (0x8000E18C,
    // 0x802D8560).
    void push_back_slow(const T& value, __vec_bool<true>) {
        if (extend(1)) {
            if (__vec_trivial<T>::assignment) {
                ++this->mSize;
                this->back() = value;
            } else {
                this->alloc().construct(this->mData + this->mSize, value);
                ++this->mSize;
            }
        } else {
            append_realloc(1, value);
        }
    }
    void push_back_slow(const T& value, __vec_bool<false>) { push_back_realloc(value); }

    // Appends the value in a new buffer (0x8057DB18).
    void push_back_realloc(const T& value) {
        this->grow_by(1);
        __vec_deleter_helper<T, Allocator&> buffer(this->alloc());
        buffer.allocate(this->grow_by(this->mSize + 1 - this->cap()));
        buffer.mBegin = this->size();
        buffer.append(1, value);
        buffer.push_front(this->mData, this->mData + this->mSize);
        swap(this->cap(), buffer.cap());
        swap(this->mData, buffer.mData);
        swap(this->mSize, buffer.mSize);
    }

    // 0x8049003C. The stack order in 0x803C95EC and 0x80485964 shows the two levels.
    bool extend(size_type n) { return base::extend(n); }

    // Appends n copies in a new buffer (0x80490098).
    void append_realloc(size_type n, const T& value) {
        __vec_deleter_helper<T, Allocator&> buffer(this->alloc());
        buffer.allocate(this->grow_by(this->mSize + n - this->cap()));
        buffer.mBegin = this->size();
        buffer.append(n, value);
        buffer.push_front(this->mData, this->mData + this->mSize);
        if (__vec_trivial<T>::destructor) {
            this->mSize = 0;
        }
        swap(this->cap(), buffer.cap());
        swap(this->mData, buffer.mData);
        swap(this->mSize, buffer.mSize);
    }

    // 0x8032B314, 0x8032BE88.
    void resize(size_type n) {
        if (n > this->mSize) {
            append_default(n - this->mSize);
        } else if (n < this->mSize) {
            this->erase_at_end(this->mSize - n);
        }
    }

    // Inlined in 0x8052E984 and 0x8052EEC0.
    void assign(const T* first, const T* last) {
        size_type n = last - first;
        size_type c = this->capacity();
        if (n > c) {
            c = this->grow_by(n - c);
        } else {
            const T* middle = first + min(n, this->mSize);
            copy_elements(first, middle, this->mData);
            if (n < this->mSize) {
                this->erase_at_end(this->mSize - n);
            } else if (this->mSize < n) {
                append_copy(middle, last, __vec_bool<__vec_is_scalar<T>::value>());
            }
            return;
        }
        this->deallocate();
        this->allocate(c);
        append_copy(first, last, __vec_bool<__vec_is_scalar<T>::value>());
    }

    static void copy_elements(const T* first, const T* last, T* to) {
        for (; first < last; ++first, ++to) {
            *to = *first;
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
    // Copies the elements from first to last into this empty vector (0x8057DC3C).
    void copy(const T* first, const T* last) {
        size_type count = last - first;
        if (count != 0) {
            this->allocate(count);
            append_copy(first, last, __vec_bool<__vec_is_scalar<T>::value>());
        }
    }
    void append_copy(const T* first, const T* last, __vec_bool<true>) {
        memmove(this->mData + this->mSize, first, (last - first) * sizeof(T));
        this->mSize += last - first;
    }
    void append_copy(const T* first, const T* last, __vec_bool<false>) {
        for (T* to = this->mData + this->mSize; first != last; ++first, ++to) {
            this->alloc().construct(to, *first);
            ++this->mSize;
        }
    }
    // Adds default elements behind the last one.
    void append_default(size_type n) {
        if ((n <= this->capacity() && this->mSize <= this->capacity() - n) ||
            extend(this->size() + n - this->capacity())) {
            append_default(n, __vec_bool<__vec_is_scalar<T>::value>());
        } else {
            __vec_deleter_helper<T, Allocator&> buffer(this->alloc());
            buffer.allocate(this->grow_by(this->mSize + n - this->cap()));
            buffer.mBegin = this->size();
            buffer.append_default(n);
            buffer.push_front(this->mData, this->mData + this->mSize);
            if (__vec_trivial<T>::destructor) {
                this->mSize = 0;
            }
            swap(this->cap(), buffer.cap());
            swap(this->mData, buffer.mData);
            swap(this->mSize, buffer.mSize);
        }
    }
    void append_default(size_type n, __vec_bool<true>) {
        memset(this->mData + this->mSize, 0, n * sizeof(T));
        this->mSize += n;
    }
    void append_default(size_type n, __vec_bool<false>) {
        T value = T();
        T* to = this->mData + this->mSize;
        for (; n != 0; --n, ++to) {
            this->alloc().construct(to, value);
            ++this->mSize;
        }
    }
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
    explicit __vec_constructor(typename base::size_type n) : base(n) {}
    __vec_constructor(const __vec_constructor& other) : base(other) {}
    ~__vec_constructor() {}

    void push_back(const T& value) { base::push_back((const storage&)value); }
    void reserve(typename base::size_type n) { base::reserve(n); }
    void resize(typename base::size_type n) { base::resize(n); }
};

template <typename T, typename Allocator = allocator<T> >
class vector : private __vec_constructor<T, Allocator, __vec_is_scalar<T>::value> {
    typedef __vec_constructor<T, Allocator, __vec_is_scalar<T>::value> base;

public:
    typedef __wrap_iterator<vector, T*> iterator;
    typedef __wrap_iterator<vector, const T*> const_iterator;
    typedef typename base::size_type size_type;

    vector() {}
    explicit vector(size_type n) : base(n) {}
    vector& operator=(const vector& other) {
        if (this != &other) {
            base::assign((const typename base::value_type*)other.mData, (const typename base::value_type*)other.mData + other.mSize);
        }
        return *this;
    }
    vector(const vector& other) : base(other) {}
    ~vector() {}

    iterator begin() { return iterator((T*)this->mData); }
    const_iterator begin() const { return const_iterator((const T*)this->mData); }
    iterator end() { return iterator((T*)this->mData + this->mSize); }
    const_iterator end() const { return const_iterator((const T*)this->mData + this->mSize); }
    size_type size() const { return base::size(); }
    size_type capacity() const { return base::capacity(); }
    bool empty() const { return this->mSize == 0; }
    T& operator[](size_type index) { return ((T*)this->mData)[index]; }
    const T& operator[](size_type index) const { return ((const T*)this->mData)[index]; }
    T& back() { return ((T*)this->mData)[this->mSize - 1]; }  // weak at 0x8031E060
    void push_back(const T& value) { base::push_back(value); }  // 0x8000DE44, 0x8000E18C, 0x800DB3EC, 0x80244CCC
    void reserve(size_type n) { base::reserve(n); }
    void resize(size_type n) { base::resize(n); }
    // Inlined in 0x802478C4, for elements that can be copied as one block.
    iterator erase(iterator position) {
        T* p = position.base();
        memmove(p, p + 1, ((T*)this->mData + this->mSize - p - 1) * sizeof(T));
        --this->mSize;
        return position;
    }
    void clear() { base::clear(); }
};

}  // namespace std

#endif  // STD_VECTOR_H
