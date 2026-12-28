#include "AIManager.h"

#include "CharaTask.h"
#include "SkillEffect.h"
#include "atn/MathConstant.h"

void AiTarget::Clear() {
    mOwner = 0;
    mType = 4;
    mChara = 0;
    mOffset.Set(0.0f, 0.0f, 0.0f);
    mSkill = 0;
    mUnk2C = 0;
    mTime = -1;
}

atn::Vector3 AiTarget::GetPosition() const {
    if (mType == 0 && mChara != 0) {
        return mChara->GetPosition() + mOffset;
    }
    if (mType == 3) {
        return mPosition + mOffset;
    }
    if (mType == 2 && mSkillEffect != 0) {
        return mSkillEffect->GetPosition() + mOffset;
    }
    return atn::constant::VEC3_ZERO;
}
