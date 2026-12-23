#pragma once
#ifndef EVENT_COMMONDATA_H
#define EVENT_COMMONDATA_H

#include "atn/Task.h"

template <typename T>
inline T* operator new(unsigned long, T* p) {
    return p;
}

#include <iterator>
#include <string.h>

namespace std {
namespace detail {
struct _NPString {
    union {
        struct {
            unsigned int flags;
            int length;
            char* data;
        } mHeap;
        struct {
            unsigned char lengthByte;
            char buffer[11];
        } mInline;
    };

    _NPString() {}

    _NPString(const _NPString& other) {
        if (((unsigned int)other.mHeap.flags >> 31) == 0) {
            mHeap.length = other.mHeap.length;
            mHeap.flags = other.mHeap.flags;
            mHeap.data = other.mHeap.data;
        } else {
            mHeap.flags = 0;
            mHeap.length = 0;
            mHeap.data = 0;
            _M_reserve(other.mHeap.length);
            std::random_access_iterator_tag tag;
            _M_construct(0, 0, other.mHeap.data, other.mHeap.data + other.mHeap.length, tag);
        }
    }

    _NPString& operator=(const _NPString& other) {
        if (((unsigned int)other.mHeap.flags >> 31) == 0) {
            mHeap.length = other.mHeap.length;
            mHeap.flags = other.mHeap.flags;
            mHeap.data = other.mHeap.data;
        } else {
            mHeap.flags = 0;
            mHeap.length = 0;
            mHeap.data = 0;
            _M_reserve(other.mHeap.length);
            std::random_access_iterator_tag tag;
            _M_construct(0, 0, other.mHeap.data, other.mHeap.data + other.mHeap.length, tag);
        }
        return *this;
    }

    _NPString(const char* str) {
        mHeap.flags = 0;
        mHeap.length = 0;
        mHeap.data = 0;
        int len = strlen(str);
        _M_reserve(len);
        std::random_access_iterator_tag tag;
        _M_construct(0, 0, str, str + len, tag);
    }

    // Inlined at 0x80293A80.
    _NPString& operator=(const char* str) {
        int oldLength = length();
        std::random_access_iterator_tag tag;
        _M_construct(0, oldLength, str, str + strlen(str), tag);
        return *this;
    }

    const char* c_str() const {
        return (mHeap.flags >> 31) == 0 ? mInline.buffer : mHeap.data;
    }
    char* c_str() {
        return (mHeap.flags >> 31) == 0 ? mInline.buffer : mHeap.data;
    }
    unsigned int length() const {
        return (mHeap.flags >> 31) == 0 ? mInline.lengthByte & 0x7F : mHeap.length;
    }

    char& operator[](int index) { return c_str()[index]; }
    bool operator==(const char* other) const;

    void _M_reserve(int count);
    // 0x80013F78, do_replace of std::basic_string in LastWorld_tools.rso; the tag is an empty class passed by value.
    void _M_construct(int first, int second, const char* begin, const char* end,
                      std::random_access_iterator_tag tag);

    ~_NPString() {
        if (((unsigned int)mHeap.flags >> 31) != 0) {
            delete mHeap.data;
        }
    }
};
}  // namespace detail
}  // namespace std

namespace Event {

typedef std::detail::_NPString String;

struct CommonOwner : atn::Task {
    char mPadding[0x50];
    unsigned int mFlags;
};

class CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

    const String& GetName() const { return mName; }
    int GetUnk14() const { return mUnk14; }

protected:
    CommonOwner* mOwner;
    String mName;
    int mUnk14;  // +0x14: number that event actions look this up by (0x8055A404 for Actor)
};

}  // namespace Event

#endif  // EVENT_COMMONDATA_H
