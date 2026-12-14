// Auto-generated scaffold for Event::ActionMessageChoice
// primary vtable: 0x80795550  (2 virtuals)
// base:    atn::SingletonNoStatic<Event::ActionMessageChoice>
#pragma once
#ifndef SCAFFOLD_EVENT_ACTIONMESSAGECHOICE
#define SCAFFOLD_EVENT_ACTIONMESSAGECHOICE

#include "atn/SingletonNoStatic_Event/ActionMessageChoice_.h"

namespace Event {
struct MessageChoiceChain {
    unsigned char mReserved[8];
    MessageChoiceChain* mNext;
};
struct MessageChoiceEntry {
    int mType;
    int mValue;
};
struct MessageChoiceParam {
    unsigned char mReserved0[8];
    MessageChoiceChain* mNext;
    unsigned char mReservedC[0x20];
    MessageChoiceEntry* mEntries;
    int mCount;
};
struct MessageChoiceSub {
    unsigned char mReserved[0x7C];
    int mIndex;
};
struct MessageChoiceMessage {
    unsigned char mReserved[0x54];
    MessageChoiceSub* mSub;
};
struct MessageChoiceRootSub {
    int mValue;
};
struct MessageChoiceRoot {
    unsigned char mReserved0[0x1D4];
    MessageChoiceRootSub mTextSub;
    unsigned char mReserved1D8[0x14];
    MessageChoiceMessage* mMessage;
};
struct MessageChoiceGlobal540 {
    unsigned char mReserved[0x238C];
    int mState;
};
class ActionMessageChoice : public atn::SingletonNoStatic_Event::ActionMessageChoice_ {
public:
    virtual int vfunc0(MessageChoiceParam* param, int mode);
    virtual int vfunc1(MessageChoiceParam* param, int mode);
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTIONMESSAGECHOICE
