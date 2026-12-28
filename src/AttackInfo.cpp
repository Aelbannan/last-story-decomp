#include "AttackInfo.h"
#include "atn/MathConstant.h"

// 0x800E2A24
void AttackInfo::fn_800E2A24() {
    mAttacker = 0;
    mTarget = 0;
    mSkill = 0;
    mUnk0C = 0;
    mUnk1C = atn::constant::VEC3_ZERO;
    mUnk28 = atn::constant::VEC3_ZERO;
    mUnk10 = atn::constant::VEC3_ZERO;
    mUnk34 = 0;
    mUnk38 = 0;
    mUnk3C = 3;
    mUnk40 = -1;
    mUnk44 = 4;
    mUnk48 = 0;
    mUnk4C = 1;
    mUnk50 = 0;
    mUnk54 = -1;
    mUnk58 = -1;
    mUnk5C = 1.0f;
    mUnk60 = 1.0f;
    mUnk64.Clear();
    mUnk84 = 3;
    mUnk88 = 2;
    mUnk8C = 0;
    mUnk90 = 0;
    mUnk94 = 0;
}
