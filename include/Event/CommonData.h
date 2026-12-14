#pragma once
#ifndef EVENT_COMMONDATA_H
#define EVENT_COMMONDATA_H

namespace Event {

class String {
public:
    const char* c_str() const {
        return (mHeap.control >> 31) == 0 ? mSso.buffer : mHeap.ptr;
    }
    unsigned int length() const {
        return (mHeap.control & 0x80000000u) != 0 ? mHeap.capacity
                                                  : (unsigned char)mSso.length;
    }

private:
    union {
        struct {
            unsigned char length;
            char buffer[11];
        } mSso;
        struct {
            unsigned int control;
            unsigned int capacity;
            char* ptr;
        } mHeap;
    };
};

struct CommonOwner {
    char mPadding[0x98];
    unsigned int mFlags;
};

struct CommonSubObject {
    char mData[4];
};

struct CommonObject {
    char mPadding0[4];
    CommonSubObject mSub;
    char mPadding8[0x30];
    unsigned int mFlags;
};

class CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check();

protected:
    CommonOwner* mOwner;
    String mName;
    char mPadding14[4];
    CommonObject* mObject;
    int mType;
};

}  // namespace Event

#endif  // EVENT_COMMONDATA_H
