#ifndef GMK_PLAYEFFECTPART_H
#define GMK_PLAYEFFECTPART_H

#include "GimmickCommon.h"

namespace gmk {

struct PlayEffectPartA {
    int mField00;
    unsigned char mPad04[8];
    int IsActiveA();
};

struct PlayEffectPartB {
    int mField00;
    unsigned char mPad04[8];
    int IsActiveB();
};

struct PlayEffectElem {
    PlayEffectPartA mPartA; // +0x00
    PlayEffectPartB mPartB; // +0x0C
    char mName[0x20];       // +0x18
};

struct PlayEffectGlobal {
    unsigned char mPad00[0xB8];
    int mFieldB8; // +0xB8
};

extern PlayEffectGlobal* gPlayEffectGlobal;
void BeginPlayEffect(PlayEffectGlobal* global, GimmickCommon* self, int a, int b);

struct PlayEffectSub {
    void Reset(int a, int b);

    unsigned int mField00;
    unsigned int mField04;
};

void DestroyPlayEffectSub(PlayEffectSub* sub, int flag);

}  // namespace gmk

#endif  // GMK_PLAYEFFECTPART_H
