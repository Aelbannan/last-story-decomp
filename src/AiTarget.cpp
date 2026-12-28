#include "AIManager.h"

#include "CharaTask.h"
#include "SkillEffect.h"
#include "atn/MathConstant.h"

void AiTarget::fn_8003E918() {
    mOwner = 0;
    mType = 4;
    mChara = 0;
    mOffset.Set(0.0f, 0.0f, 0.0f);
    mSkill = 0;
    mUnk2C = 0;
    mTime = -1;
}

atn::Vector3 AiTarget::fn_8003E950() const {
    if (mType == 0 && mChara != 0) {
        return mChara->mPosition + mOffset;
    }
    if (mType == 3) {
        return mPosition + mOffset;
    }
    if (mType == 2 && mSkillEffect != 0) {
        return mSkillEffect->mPosition + mOffset;
    }
    return atn::constant::VEC3_ZERO;
}
