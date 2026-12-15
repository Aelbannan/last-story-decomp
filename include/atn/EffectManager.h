#pragma once
#ifndef ATN_EFFECTMANAGER_H
#define ATN_EFFECTMANAGER_H

namespace atn {

struct EffectManagerDebugGlobal {
    char mPad[4];
};

struct EffectManagerField48 {
    char mPad[4];
};

struct EffectManagerMember4C {
    char mPad[0x64];
};

class EffectManager {
public:
    virtual ~EffectManager();
    virtual int GetObjectType();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void EmptySlot4();

    char mPad00[0x44];
    EffectManagerField48 mField48;
    EffectManagerMember4C mField4C;
    unsigned int mFlagsB0;
};

}  // namespace atn

#endif  // ATN_EFFECTMANAGER_H
