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
    union {
        int mValue;
        float mFloatValue;
    };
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
class MoviePlayObject {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13(int value, float amount);

    unsigned char mReserved4[4];
    int mState;
    int mFieldC;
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
    unsigned char mReserved0[0x144];
    MoviePlayItem* mItems;
    int mItemCount;
    unsigned char mReserved148[0x44];
    int mField190;
};
struct MoviePlayGlobal540 {
    unsigned char mReserved0[0x1F6C];
    float mFloatValue;
    unsigned char mReserved1F70[0x494];
    unsigned char mByte2404;
};
struct MoviePlayGlobal448Field {
    unsigned char mReserved[8];
    int mField8;
};
struct MoviePlayGlobal448 {
    unsigned char mReserved0[0x74];
    MoviePlayGlobal448Field* mField74;
    MoviePlayGlobal448Field* mField78;
    unsigned char mReserved7C[8];
    int mField84;
    unsigned char mReserved88[4];
    int mField8C;
    unsigned char mReserved90[0x34];
    int mFieldC4;
};
struct MoviePlayGlobal0A8 {
    unsigned char mReserved[0x194];
    int mField194;
};
struct MoviePlayGlobal430 {
    unsigned char mReserved[8];
};
class ActionMoviePlay : public atn::SingletonNoStatic_Event::ActionMoviePlay_ {
public:
    virtual int vfunc0(MoviePlayParam* param, int mode);
    virtual int vfunc1(MoviePlayParam* param, int mode);
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTIONMOVIEPLAY
