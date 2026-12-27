#include "AIManager.h"

#include "CharaTask.h"
#include "SkillEffect.h"

extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)

void AiTarget::fn_8003E918() {
    mOwner = 0;
    mType = 4;
    mChara = 0;
    mUnk1C.Set(0.0f, 0.0f, 0.0f);
    mSkill = 0;
    mUnk2C = 0;
    mTime = -1;
}

atn::Vector3 AiTarget::fn_8003E950() const {
    if (mType == 0 && mChara != 0) {
        return mChara->mPosition + mUnk1C;
    }
    if (mType == 3) {
        return mUnk10 + mUnk1C;
    }
    if (mType == 2 && mSkillEffect != 0) {
        return mSkillEffect->mPosition + mUnk1C;
    }
    return lbl_807C7030;
}
