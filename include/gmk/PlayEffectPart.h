#ifndef GMK_PLAYEFFECTPART_H
#define GMK_PLAYEFFECTPART_H

#include "GimmickCommon.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"

namespace gmk {

struct PlayEffectElem {
    atn::EffFile mEff;      // +0x00
    atn::EfpFile mEfp;      // +0x0C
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
