// Auto-generated scaffold for Event::ActionMultiAudio
// primary vtable: 0x80795390  (2 virtuals)
// base:    atn::SingletonNoStatic<Event::ActionMultiAudio>
#pragma once
#ifndef SCAFFOLD_EVENT_ACTIONMULTIAUDIO
#define SCAFFOLD_EVENT_ACTIONMULTIAUDIO

#include "atn/SingletonNoStatic_Event/ActionMultiAudio_.h"

namespace Event {
struct MultiAudioChain {
    unsigned char mReserved[8];
    MultiAudioChain* mNext;
};
struct MultiAudioEntry {
    int mType;
    union {
        int mValue;
        float mFloatValue;
    };
};
struct MultiAudioParam {
    unsigned char mReserved0[8];
    MultiAudioChain* mNext;
    unsigned char mReservedC[0xC];
    int mField18;
    int mField1C;
    unsigned char mReserved20[0xC];
    MultiAudioEntry* mEntries;
    int mCount;
};
union MultiAudioName {
    unsigned int mFlags;
    struct {
        unsigned char mFlag;
        char mInline[7];
    } mInline;
};
struct MultiAudioString {
    MultiAudioName mName;
    char* mPtr;
};
struct MultiAudioItem {
    unsigned char mReserved[8];
    MultiAudioString mName;
    int mId;
};
struct MultiAudioRoot {
    unsigned char mReserved[0x114];
    MultiAudioItem* mItems;
    int mItemCount;
};
struct MultiAudioGlobalSub {
    unsigned char mReserved[0x14];
    int mState;
};
struct MultiAudioGlobal540 {
    unsigned char mReserved0[0xC4];
    int mFieldC4;
    unsigned char mReservedC8[0x1E58];
    MultiAudioGlobalSub mSub;
};
class ActionMultiAudio : public atn::SingletonNoStatic_Event::ActionMultiAudio_ {
public:
    virtual int vfunc0(MultiAudioParam* param, int mode);
    virtual int vfunc1(MultiAudioParam* param, int mode);
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTIONMULTIAUDIO
