#pragma once
#ifndef ATN_EFFECTMANAGER_H
#define ATN_EFFECTMANAGER_H

#include "atn/Task.h"

namespace atn {

struct EffectManagerDebugGlobal {
    char mPad[4];
};

class EffectManagerField48 {
public:
    virtual void VFunc();
};

struct EffectManagerMember4C {
    char mPad[0x64];
};

class EffectManager : public atn::Task, public EffectManagerField48 {
public:
    virtual ~EffectManager();
    virtual int GetObjectType();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void EmptySlot4();

    EffectManagerMember4C mField4C;
    unsigned int mFlagsB0;
    char mPadB4[0xC];
    unsigned int mFieldC0;
};

}  // namespace atn

#endif  // ATN_EFFECTMANAGER_H
