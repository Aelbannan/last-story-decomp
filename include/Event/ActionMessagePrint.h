// Auto-generated scaffold for Event::ActionMessagePrint
// primary vtable: 0x807954E0  (2 virtuals)
// base:    atn::SingletonNoStatic<Event::ActionMessagePrint>
#pragma once
#ifndef SCAFFOLD_EVENT_ACTIONMESSAGEPRINT
#define SCAFFOLD_EVENT_ACTIONMESSAGEPRINT

#include "atn/SingletonNoStatic_Event/ActionMessagePrint_.h"

namespace Event {
struct MessagePrintChain {
    unsigned char mReserved[8];
    MessagePrintChain* mNext;
};
struct MessagePrintEntry {
    int mType;
    int mValue;
};
struct MessagePrintParam {
    unsigned char mReserved0[8];
    MessagePrintChain* mNext;
    unsigned char mReservedC[4];
    int mPosX;
    int mPosY;
    unsigned char mReserved18[0x14];
    MessagePrintEntry* mEntries;
    int mCount;
};
struct MessagePrintRootSub {
    int mValue;
};
struct MessagePrintRoot {
    unsigned char mReserved0[0x50];
    int mStyle;
    unsigned char mReserved54[0x180];
    MessagePrintRootSub mMessage;
};
struct MessagePrintGlobal540 {
    unsigned char mReserved[0x238C];
    int mState;
};
struct MessagePrintGlobal490 {
    unsigned char mReserved[0x2640];
    int mState;
};
struct MessagePrintPoint {
    float mX;
    float mY;
};
class ActionMessagePrint : public atn::SingletonNoStatic_Event::ActionMessagePrint_ {
public:
    virtual int vfunc0(MessagePrintParam* param, int mode);
    virtual int vfunc1(MessagePrintParam* param, int mode);
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTIONMESSAGEPRINT
