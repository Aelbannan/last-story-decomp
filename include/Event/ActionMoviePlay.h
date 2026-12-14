// Auto-generated scaffold for Event::ActionMoviePlay
// primary vtable: 0x80795358  (2 virtuals)
// base:    atn::SingletonNoStatic<Event::ActionMoviePlay>
#pragma once
#ifndef SCAFFOLD_EVENT_ACTIONMOVIEPLAY
#define SCAFFOLD_EVENT_ACTIONMOVIEPLAY

#include "atn/SingletonNoStatic_Event/ActionMoviePlay_.h"

namespace Event {
struct MoviePlayChain {
    unsigned char mReserved[8];
    MoviePlayChain* mNext;
};
struct MoviePlayEntry {
    int mType;
    int mValue;
};
struct MoviePlayParam {
    unsigned char mReserved0[8];
    MoviePlayChain* mNext;
    unsigned char mReservedC[0xC];
    int mField18;
    int mField1C;
    unsigned char mReserved20[0xC];
    MoviePlayEntry* mEntries;
    int mCount;
};
struct MoviePlayObject {
    unsigned char mReserved[8];
    int mState;
};
struct MoviePlayItemSub {
    unsigned char mReserved[0x4C];
    MoviePlayObject* mObject;
};
struct MoviePlayItem {
    unsigned char mReserved[0x14];
    int mId;
    MoviePlayItemSub* mSub;
};
struct MoviePlayRoot {
    unsigned char mReserved[0x144];
    MoviePlayItem* mItems;
    int mItemCount;
};
struct MoviePlayGlobal540 {
    unsigned char mReserved0[0x1F6C];
    float mFloatValue;
    unsigned char mReserved1F70[0x494];
    unsigned char mByte2404;
};
class ActionMoviePlay : public atn::SingletonNoStatic_Event::ActionMoviePlay_ {
public:
    virtual int vfunc0(MoviePlayParam* param, int mode);
    virtual int vfunc1(MoviePlayParam* param, int mode);
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTIONMOVIEPLAY
