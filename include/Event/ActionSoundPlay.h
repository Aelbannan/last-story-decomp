// Auto-generated scaffold for Event::ActionSoundPlay
// primary vtable: 0x807954A8  (2 virtuals)
// base:    atn::SingletonNoStatic<Event::ActionSoundPlay>
#pragma once
#ifndef SCAFFOLD_EVENT_ACTIONSOUNDPLAY
#define SCAFFOLD_EVENT_ACTIONSOUNDPLAY

#include "atn/SingletonNoStatic_Event/ActionSoundPlay_.h"

namespace Event {
struct SoundPlayChain {
    unsigned char mReserved[8];
    SoundPlayChain* mNext;
};
struct SoundPlayEntry {
    int mType;
    union {
        int mValue;
        float mFloatValue;
    };
};
struct SoundPlayCounter {
    unsigned char mReserved[0xA4];
    int mCount;
};
struct SoundPlayParam {
    unsigned char mReserved0[8];
    SoundPlayChain* mNext;
    unsigned char mReservedC[0xC];
    int mField18;
    int mField1C;
    unsigned char mReserved20[0xC];
    SoundPlayEntry* mEntries;
    int mCount;
    int mReserved34;
    SoundPlayCounter* mField38;
};
struct SoundPlayLocal {
    SoundPlayCounter* mCounter;
    int mField4;
};
struct SoundPlayString {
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
    const char* c_str() const {
        return (mHeap.control >> 31) == 0 ? mSso.buffer : mHeap.ptr;
    }
    int length() const {
        return (mHeap.control >> 31) == 0 ? mSso.length & 0x7F : (int)mHeap.capacity;
    }
};
struct SoundPlayItem {
    unsigned char mReserved0[8];
    SoundPlayString mName;
    int mId;
};
struct SoundPlayItem6 {
    unsigned char mReserved0[0x14];
    int mId;
    unsigned char mReserved18[8];
    int mField20;
};
struct SoundPlayRoot {
    unsigned char mReserved0[0x114];
    SoundPlayItem* mItems;
    int mItemCount;
    unsigned char mReserved11C[0x48];
    SoundPlayItem6* mItems164;
    int mItemCount168;
    unsigned char mReserved16C[0x2C];
    float mFloat198;
};
struct SoundPlayGlobal540 {
    unsigned char mReserved[0xC4];
    int mFieldC4;
};
struct SoundPlayGlobalF9F0 {
    unsigned char mReserved[0xF4];
    int mFieldF4;
};
struct SoundPlayGlobalEE90 {
    unsigned char mReserved[8];
};
struct SoundPlayGlobalEFE8 {
    unsigned char mReserved[0x34D0];
    int mField34D0;
};
class ActionSoundPlay : public atn::SingletonNoStatic_Event::ActionSoundPlay_ {
public:
    virtual int vfunc0(SoundPlayParam* param, int mode);
    virtual int vfunc1(SoundPlayParam* param, int mode);
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTIONSOUNDPLAY
