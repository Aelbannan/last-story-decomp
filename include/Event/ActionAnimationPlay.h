#pragma once
#ifndef EVENT_ACTIONANIMATIONPLAY_H
#define EVENT_ACTIONANIMATIONPLAY_H

#include "atn/SingletonNoStatic_Event/ActionAnimationPlay_.h"

namespace Event {

struct AnimationPlayChain {
    unsigned char mReserved[8];
    AnimationPlayChain* mNext;
};

struct AnimationPlayEntry {
    int mType;
    union {
        int mValue;
        float mFloatValue;
    };
};

struct AnimationPlayParam {
    unsigned char mReserved0[8];
    AnimationPlayChain* mNext;
    unsigned char mReservedC[0xC];
    int mField18;
    int mField1C;
    unsigned char mReserved20[0xC];
    AnimationPlayEntry* mEntries;
    int mCount;
};

struct AnimationPlaySubFlags {
    unsigned int mPad: 3;
    unsigned int mField28: 1;
    unsigned int mRest: 28;
};

union AnimationPlaySubFC {
    int fieldFC;
    AnimationPlaySubFlags flags;
};

struct AnimationPlaySub {
    unsigned char pad0[0x48];
    float fieldA0;
    unsigned char pad4C[0x58];
    AnimationPlaySubFC fieldFC;
    float field100;
    float field104;
};

struct AnimationPlayObject {
    unsigned char pad0[0x38];
    volatile unsigned int mFlags;
    unsigned char pad3C[0x1C];
    AnimationPlaySub mSub;
};

struct AnimationPlayItem {
    unsigned char pad0[0x14];
    int mId;
    AnimationPlayObject* mObject;
    int mState;
};

struct AnimationPlayRoot {
    unsigned char pad0[0xD4];
    AnimationPlayItem* mItems;
    int mItemCount;
};

class ActionAnimationPlay : public atn::SingletonNoStatic_Event::ActionAnimationPlay_ {
public:
    virtual int vfunc0(AnimationPlayParam* param);
    virtual int vfunc1(AnimationPlayParam* param, int mode);
};

extern "C" float lbl_80887EB8;
extern "C" float lbl_80887EB4;

}  // namespace Event

#endif
