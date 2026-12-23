#pragma once
#ifndef EVENT_COMMONDATA_H
#define EVENT_COMMONDATA_H

#include "atn/Task.h"

template <typename T>
inline T* operator new(unsigned long, T* p) {
    return p;
}

#include "std/basic_string.h"

namespace Event {

typedef std::string String;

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
