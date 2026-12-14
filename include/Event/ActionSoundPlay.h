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
struct SoundPlayParam {
    unsigned char mReserved0[8];
    SoundPlayChain* mNext;
    unsigned char mReservedC[0x20];
    SoundPlayEntry* mEntries;
    int mCount;
    int mReserved34;
    int mField38;
};
struct SoundPlayCounter {
    unsigned char mReserved[0xA4];
    int mCount;
};
struct SoundPlayLocal {
    SoundPlayCounter* mCounter;
    int mField4;
};
struct SoundPlayRoot {
    unsigned char mReserved[0x198];
    float mFloat198;
};
class ActionSoundPlay : public atn::SingletonNoStatic_Event::ActionSoundPlay_ {
public:
    virtual int vfunc0(SoundPlayParam* param, int mode);
    virtual int vfunc1(SoundPlayParam* param, int mode);
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTIONSOUNDPLAY
