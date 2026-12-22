#ifndef GMK_PLAYEFFECTPART_H
#define GMK_PLAYEFFECTPART_H

#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/static_string.h"

namespace gmk {

struct PlayEffectElem {
    atn::EffFile mEff;      // +0x00
    atn::EfpFile mEfp;      // +0x0C
    atn::static_string<32, char> mName;  // +0x18
};

// Stands in for atn::SoundHandle plus the int that follows it in MarketTask, its only user.
struct PlayEffectSub {
    void Reset(int a, int b);  // 0x800CB5C8

    unsigned int mField00;
    unsigned int mField04;
};

void DestroyPlayEffectSub(PlayEffectSub* sub, int flag);  // 0x800CB3A0

}  // namespace gmk

#endif  // GMK_PLAYEFFECTPART_H
