#include "SkillEffect.h"

#include "BattleTask.h"
#include "CharaTask.h"
#include "atn/EffectManager.h"
#include "atn/EfpFile.h"

extern "C" const atn::EfpFile* fn_800EFC64(int id);  // effect of the table 0x8087F030 or 0

// 0x80598878
SkillEffect::SkillEffect()
    : mState(3),
      mSkill(0),
      mOwner(0),
      mPosition(0.0f, 0.0f, 0.0f),
      mRotation(0.0f, 0.0f, 0.0f),
      mScale(1.0f),
      mUnk60(0),
      mUnk7C(0),
      mUnk13C(0) {}

// 0x80598904
SkillEffect::~SkillEffect() {}

// 0x80599C94
void SkillEffect::fn_80599C70() {
    if (!IsActive()) {
        return;
    }
}

bool SkillEffect::fn_80599C94(const CharaTask* chara) const {
    const db::SkillBase* skill = GetSkill();
    if (skill->mEffect.mUnk50 == 0) {
        if (chara != mOwner) {
            return false;
        }
    } else if (skill->mEffect.mUnk50 >= 1 && skill->mEffect.mUnk50 <= 2) {
        if (!chara->fn_8016F3D0(mOwner, 0)) {
            return false;
        }
    } else if (skill->mEffect.mUnk50 >= 3 && skill->mEffect.mUnk50 <= 4) {
        if (chara->fn_8016F3D0(mOwner, 1)) {
            return false;
        }
    }
    return true;
}

// 0x80599D64
bool SkillEffect::fn_80599D64(const CharaTask* chara, int checkSide) const {
    if (mState != 1) {
        return false;
    }
    if (checkSide != 0 && !fn_80599C94(chara)) {
        return false;
    }
    const db::SkillBase* skill = GetSkill();
    if ((skill->mUnkAC & 0x100000) == 0x100000) {
        const CharaStatus& status = mOwner->mStatus;
        if (status.fn_8013A16C(0x20) || status.fn_8013A16C(0x10) || status.fn_8013A16C(0x40) || status.fn_8013A16C(0x80) ||
            status.fn_8013A16C(0x100) || status.fn_8013A16C(0x4000) || status.fn_8013A16C(0x10000)) {
            return false;
        }
    }
    switch (skill->mUnk02) {
        case 0:
        case 3:
        case 4:
        case 5: {
            float radius = GetRadius();
            if ((chara->mPosition - mPosition).GetSquareLength() <= radius * radius) {
                return true;
            }
            break;
        }
    }
    return false;
}

// 0x80599FB8
float SkillEffect::fn_80599FB8(int a) const {
    float scale = 1.0f;
    if (a == 0 || (15.0f <= mRadius && mRadius <= 150.0f)) {
        scale = mRadius / 15.0f;
    }
    return scale * mScale;
}

// 0x8059A000
void SkillEffect::fn_8059A000(const atn::Vector3& position) {
    if (mSkill == 0) {
        return;
    }
    const atn::EfpFile* effect = fn_800EFC64(mSkill->mUnkB0);
    if (effect != 0) {
        atn::eff::nbEffGroup(this, mSkill->mId);
        atn::EffectManager::instance_->PlayEfp(*effect, position, lbl_807C7030, 1.0f);
    }
}

// 0x8059A200
void SkillEffect::fn_8059A200(int a) {
    if (mUnk7C != 0) {
        atn::EffectManager::instance_->mUnkD0 = 1;
        atn::EffectManager::instance_->GroupClear(&mMatrix, 1, a == 0);
        atn::EffectManager::instance_->mUnkD0 = 0;
        mUnk7C = 0;
    }
}

// 0x8059A268
bool SkillEffect::fn_8059A268() const {
    return mOwner != 0 && mSkill != 0 && mUnk13C != 0;
}
