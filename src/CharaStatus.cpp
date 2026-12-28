#include "CharaStatus.h"

#include "AIManager.h"
#include "ApplySkill.h"
#include "Arms.h"
#include "BattleTask.h"
#include "Protector.h"
#include "CharaTask.h"
#include "Config.h"
#include "GameTask.h"
#include "Inventory.h"
#include "MP/Manager2.h"
#include "SkillEffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "db/Database.h"

#include <macros.h>

#include <math.h>
#include <stdlib.h>

// Random bonus of the level of an enemy: limit of the percentage and bonus. The name is descriptive.
static const int sLevelRates[6][2] = {{30, 0}, {50, 1}, {70, 2}, {80, 3}, {90, 4}, {100, 5}};

// Level that a character is shown with, by the progress of the story. The names are descriptive.
struct LevelEntry {
    int mCharaId;  // +0x00
    int mLevel0;   // +0x04, until the global flag 283 is set
    int mLevel1;   // +0x08, after that
};

static const LevelEntry sLevels[15] = {
    {201845, 30, 70}, {201842, 35, 75}, {201846, 40, 80}, {202207, 30, 70}, {202208, 35, 75},
    {202209, 40, 80}, {202306, 40, 80}, {207101, 40, 80}, {207102, 35, 75}, {700104, 20, 20},
    {700101, 38, 38}, {700103, 65, 65}, {700102, 77, 77}, {700100, 99, 99}, {700107, 90, 90},
};

static inline const LevelEntry* FindLevelEntry(int charaId) {
    for (int i = 0; i < 15; i++) {
        if (charaId == sLevels[i].mCharaId) {
            return &sLevels[i];
        }
    }
    return 0;
}

static inline bool IsMode0Or1() {
    return gManager2 != 0 && (gManager2->mMode540 == 0 || gManager2->mMode540 == 1);
}

// 0x8012AE50
CharaStatusBase::CharaStatusBase() {
    memset(this, 0, sizeof(*this));
}

// 0x8012AFE8
CharaStatusBase::~CharaStatusBase() {}

// 0x8012B028
int CharaStatus::GetRestExp() {
    return (int)(50.0f * (float)pow((float)MIN(69, mNakedParam.mLv), 2.0)) - mGrowth.mExp;
}

// 0x8012B0B0
CharaStatus::CharaStatus()
    : mSkillImmuneCondition(0), mUnk248(0), mOwner(0), mTensionTime(0.0f), mTensionTimeMax(0.0f), mTensionRate(1.0f), mUnk300(0), mDefenseDownRate(0.0f),
      mExplosion(0.0f), mHateAttLv(0), mHateAttTime(0.0f), mHateAttRest(0.0f) {
    memset(mConditionTimes, 0, sizeof(mConditionTimes));
}

// 0x8012B3A8
CharaStatus::~CharaStatus() {}

// 0x8012B3E8
void CharaStatus::CalcNakedParam() {
    if (mOwner == 0 || mOwner->GetParam() == 0) {
        return;
    }
    mNakedParam = *mOwner->GetParam();
    mNakedParam.SetParamFlag(mOwner->mUnkC10);
    const db::ChapterTable* chapter = GameTask::Order() != 0 ? GameTask::Order()->mChapter : 0;
    int addLevel = 0;
    int addAttack = 0;
    if (Config::instance_->mPlayer.mLevelCorrection != 0 && mOwner->mType == 2 && chapter != 0 &&
        db::GetGrowthCurve(mOwner->GetParam()->mGrowthCurveId) != 0) {
        if (mOwner->mBoss == 1 || mOwner->GetParam()->CheckParamFlag(0x20000)) {
            addLevel = chapter->mAddLevel * Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelMulBoss +
                       0.2f;
            addLevel += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAddBoss;
            addAttack = MAX(0, (addLevel - 70) * 20 + 1000);
        } else {
            addLevel =
                chapter->mAddLevel * Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelMul + 0.2f;
            addLevel += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAdd;
            addLevel = MIN(addLevel, MAX(chapter->mAddLevel, 60));
        }
    }
    if (GameTask::Order() != 0 && mOwner->mType == 2) {
        addLevel += GameTask::instance_->GetDungeonLevel(true);
    }
    int curveId = mOwner->GetParam()->mGrowthCurveId;
    int level = addLevel + mNakedParam.mLv;
    int growLevel = mGrowth.mLv;
    CalcLevelParam(&mNakedParam, growLevel + level, mLevelOffset - (CheckCondition(0x400) ? 3 : 0), curveId);
    mNakedParam.mMaxHP += (int)mGrowth.mMaxHP;
    mNakedParam.mAtk += mGrowth.mAtk + addAttack;
    mNakedParam.mMAtk += mGrowth.mMAtk + addAttack;
    mNakedParam.mDef += mGrowth.mDef;
    mNakedParam.mMDef += mGrowth.mMDef;
    mNakedParam.mAgi += mGrowth.mAgi;
    if (Config::instance_->mPlayer.mLevelCorrection != 0 && mOwner->mType == 2 && chapter != 0 &&
        db::GetGrowthCurve(mOwner->GetParam()->mGrowthCurveId) == 0) {
        mNakedParam.mMaxHP =
            mNakedParam.mMaxHP * Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mHPMul + 0.2f;
        mNakedParam.mMaxHP += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mHPAdd;
        mNakedParam.mAtk *= Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mAttack;
        mNakedParam.mAtk += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mAttackAdd;
        mNakedParam.mMAtk *= Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mAttack;
        mNakedParam.mMAtk += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mAttackAdd;
    }
    SetPlayerSkills();
}

inline int CharaStatus::GetBuffNum(int id) {
    int count = 0;
    for (unsigned int i = 0; i < mBuffSPs.size(); i++) {
        const db::wp::BuffSP& buff = mBuffSPs[i];
        if (buff.mSP->mType == id) {
            count++;
        }
    }
    return count;
}

inline void CharaStatus::UpdateWeaponCondition() {
    if (mOwner == 0) {
        return;
    }
    mCondition &= ~0x100000;
    mPermanentCondition &= ~0x100000;
    for (unsigned int i = 0; i < mOwner->GetArmsList().size(); i++) {
        if (mOwner->GetArmsList()[i]->mParam->mIsCrossbow != 0) {
            SetCondition(0x100000, 1);
            return;
        }
    }
}

// 0x8012B988
void CharaStatus::CalcBaseParam() {
    if (mOwner == 0 || mOwner->GetParam() == 0) {
        return;
    }
    mBaseParam = mNakedParam;
    mBaseParam.mLv = MAX(1, mBaseParam.mLv + mLevelOffset - (CheckCondition(0x400) ? 3 : 0));
    if (mOwner->mType == 2 && (Config::instance_->mGameOver.mEasyModeType == 2 ||
                               db::GetGrowthCurve(mOwner->GetParam()->mGrowthCurveId) == 0) &&
        GameTask::Order() != 0) {
        int num = GameTask::instance_->GetGlobalFlag(282);
        if (num > 0) {
            float rate = MAX(0.1f, 1.0f - 0.2f * num);
            mBaseParam.mMaxHP *= rate;
            mBaseParam.mAtk *= rate;
            mBaseParam.mMAtk *= rate;
        }
    }
    if (mOwner != 0 && mOwner->mType == 2 && mOwner->GetParam()->mGrowthCurveId >= 0) {
        mBaseParam.mLevelAdd += mLevelAdd;
    }
    int type = db::GetPlayerTypeFromCharaId(mOwner->mCharaId);
    const Arms* arms = mOwner->mMainArms;
    if (type == 3) {
        const Arms* subArms = mOwner->mSubArms;
        if (arms != 0 && subArms != 0) {
            AddMeanParam(&mBaseParam, arms->mParam, subArms->mParam);
        }
    } else if (arms != 0) {
        AddParam(&mBaseParam, arms->mParam);
    }
    if (!IsMode0Or1()) {
        for (int i = 0; i < 5; i++) {
            const Protector* equipment = mOwner->mProtectorParts[i];
            if (equipment != 0) {
                AddParam(&mBaseParam, equipment->mParam);
            }
        }
    }
    float add8C = 0.0f;
    float add08 = 0.0f;
    float add00 = 0.0f;
    float add04 = 0.0f;
    float add0C = 0.0f;
    add8C += 0.005f * GetBuffNum(2);
    add08 += mBaseParam.mDef * CalcBuffSPTotal(28, -1) / 100.0f;
    add08 += mBaseParam.mDef * CalcBuffSPTotal(29, -1) / 100.0f;
    add08 += mBaseParam.mDef * CalcBuffSPTotal(36, -1) / 100.0f;
    add0C += mBaseParam.mMDef * CalcBuffSPTotal(30, -1) / 100.0f;
    add0C += mBaseParam.mMDef * CalcBuffSPTotal(31, -1) / 100.0f;
    add0C += mBaseParam.mMDef * CalcBuffSPTotal(36, -1) / 100.0f;
    add00 += mBaseParam.mAtk * CalcBuffSPTotal(32, -1) / 100.0f;
    add00 += mBaseParam.mAtk * CalcBuffSPTotal(33, -1) / 100.0f;
    add04 += mBaseParam.mMAtk * CalcBuffSPTotal(32, -1) / 100.0f;
    add04 += mBaseParam.mMAtk * CalcBuffSPTotal(33, -1) / 100.0f;
    float rate = 1.0f - GetHPRate();
    rate *= rate;
    add00 += mBaseParam.mAtk * rate * GetBuffNum(39);
    mBaseParam.mMaxHP += (int)(mBaseParam.mMaxHP * CalcBuffSPTotal(58, -1) / 100.0f);
    mBaseParam.mHPRecovery += add8C;
    mBaseParam.mDef = MAX(mBaseParam.mDef + add08, 1.0f);
    mBaseParam.mAtk = MAX(mBaseParam.mAtk + add00, 1.0f);
    mBaseParam.mMDef = MAX(mBaseParam.mMDef + add0C, 1.0f);
    mBaseParam.mMAtk = MAX(mBaseParam.mMAtk + add04, 1.0f);
    if (mOwner->mType != 2) {
        mBaseParam.mMaxHP = MIN(mBaseParam.mMaxHP, 99999);
        mBaseParam.mDef = MIN(mBaseParam.mDef, 9999.0f);
        mBaseParam.mAtk = MIN(mBaseParam.mAtk, 9999.0f);
        mBaseParam.mMDef = MIN(mBaseParam.mMDef, 9999.0f);
        mBaseParam.mMAtk = MIN(mBaseParam.mMAtk, 9999.0f);
        mBaseParam.mAgi = MIN(mBaseParam.mAgi, 9999);
    }
    if (FindBuffSP(70) != 0) {
        mBaseParam.mMaxLife = MIN(MAX(mBaseParam.mMaxLife + CalcBuffSPTotal(70, -1), 1), 5);
        mLife = MIN(mLife, mBaseParam.mMaxLife);
    }
    if (IsDefenseDown()) {
        mBaseParam.mDef -= mBaseParam.mDef * mDefenseDownRate;
        mBaseParam.mMDef -= mBaseParam.mMDef * mDefenseDownRate;
    }
    mHP = MIN(mHP, mBaseParam.mMaxHP);
    mSkillFlags = 0;
    UpdateWeaponCondition();
}

// 0x8012C6D4
void CharaStatus::CalcLevelParam(CharaParamBase* param, int level, int levelOffset, int curveId) {
    param->mLv = MAX(1, level);
    int curveLevel = MAX(1, level + levelOffset);
    if (mOwner == 0 || mOwner->mType != 2) {
        param->mLv = MIN(99, MAX(1, level));
        curveLevel = MIN(99, MAX(1, level + levelOffset));
    }
    if (gManager2 == 0 && mOwner != 0 && mOwner->mType == 2) {
        if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(283) == 0) {
            param->mLv = MIN(69, MAX(1, level));
            curveLevel = MIN(69, MAX(1, level + levelOffset));
        } else {
            param->mLv = MIN(999, MAX(1, level));
            curveLevel = MIN(999, MAX(1, level + levelOffset));
        }
    }
    db::GrowthCurve* curve = db::GetGrowthCurve(curveId);
    if (curve == 0) {
        return;
    }
    if (gManager2 != 0) {
        int limit = 60;
        if (mOwner != 0 && mOwner->mType == 2) {
            limit = 120;
        }
        if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(283) > 0) {
            limit = 120;
        }
        int over = MAX(0, curveLevel - limit);
        curveLevel = MIN(curveLevel, limit);
        param->mMaxHP = MAX(1, (int)curve->mMaxHP.Calculate(curveLevel)) + over * 50;
        param->mAtk = MAX(1.0f, curve->mAtk.Calculate(curveLevel)) + over * 3;
        param->mDef = MAX(1.0f, curve->mDef.Calculate(curveLevel)) + over * 3;
        param->mMAtk = MAX(1.0f, curve->mMAtk.Calculate(curveLevel)) + over * 3;
        param->mMDef = MAX(1.0f, curve->mMDef.Calculate(curveLevel)) + over * 3;
        param->mAgi = MAX(1, (int)curve->mAgi.Calculate(curveLevel)) + over * 3;
    } else {
        param->mMaxHP = MAX(1, (int)curve->mMaxHP.Calculate(curveLevel));
        param->mAtk = MAX(1.0f, curve->mAtk.Calculate(curveLevel));
        param->mDef = MAX(1.0f, curve->mDef.Calculate(curveLevel));
        param->mMAtk = MAX(1.0f, curve->mMAtk.Calculate(curveLevel));
        param->mMDef = MAX(1.0f, curve->mMDef.Calculate(curveLevel));
        param->mAgi = MAX(1, (int)curve->mAgi.Calculate(curveLevel));
    }
}


// 0x8012CE4C
void CharaStatus::UpdateLevelSkills(int playerType) {
    const PlayerSkillParam* param = GetPlayerSkillParam(playerType, mNakedParam.mLv);
    if (param == 0) {
        return;
    }
    for (int i = 0; i < 128; i++) {
        bool enable = true;
        if (GameTask::Order() != 0) {
            switch (i) {
                case 10:
                case 13:
                    if (playerType == 2) {
                        if (GameTask::Order()->GetGlobalFlag(283) == 0) {
                            enable = false;
                        }
                    } else if (GameTask::Order()->GetGlobalFlag(5) > 0) {
                        enable = false;
                    }
                    break;
                case 9:
                    if (GameTask::Order()->GetGlobalFlag(136) > 0) {
                        enable = false;
                    }
                    break;
                case 61:
                    if (playerType == 2) {
                        if (GameTask::Order()->GetGlobalFlag(283) == 0) {
                            enable = false;
                        }
                    } else if (GameTask::Order()->GetGlobalFlag(286) > 0) {
                        enable = false;
                    }
                    break;
                case 62:
                case 63:
                    if (playerType == 2 && GameTask::Order()->GetGlobalFlag(283) == 0) {
                        enable = false;
                    }
                    break;
                case 2:
                    if (GameTask::Order()->GetGlobalFlag(287) > 0) {
                        enable = false;
                    }
                    break;
                case 14:
                case 16:
                    if ((playerType == 2 || playerType == 3) &&
                        GameTask::Order()->GetGlobalFlag(283) == 0 && Config::instance_->mIsDemo == 0) {
                        enable = false;
                    }
                    break;
            }
        }
        if (enable && param->mLearned[i] != 0) {
            if (!IsLearnedSkill(i, 0)) {
                LearnSkill(i);
            }
        }
        if (!enable || param->mLearned[i] == 0) {
            if (IsLearnedSkill(i, 0)) {
                ClearLearned(i);
            }
        }
    }
}

// 0x8012D180
void CharaStatus::SetPlayerSkills() {
    int type = db::GetPlayerTypeFromCharaId(mOwner->mCharaId);
    if (0 > type || type >= 7) {
        return;
    }
    const PlayerSkillParam* param = GetPlayerSkillParam(type, mNakedParam.mLv);
    if (param == 0) {
        return;
    }
    if (gManager2 != 0) {
        return;
    }
    UpdateLevelSkills(type);
    int ids[6];
    const db::Skill* skills[6];
    AiTarget* targets[6];
    for (int i = 0; i < 6; i++) {
        ids[i] = GetSkillIdFromGrowthId(param->mSkills[i]);
        skills[i] = GetSkillFromGrowthId(param->mSkills[i]);
        targets[i] =
            AIManager::Instance() != 0 && skills[i] != 0 ? AIManager::Instance()->FindTarget(mOwner, skills[i]) : 0;
    }
    for (int i = 0; i < 4; i++) {
        SetSkillPack(i, SkillPack(0));
    }
    switch (type) {
        case 0:
            SetSkillPack(0, SkillPack(ids[1]));
            SetSkillPack(3, SkillPack(ids[5]));
            break;
        case 1:
            if (targets[3] == 0) {
                SetSkillPack(0, SkillPack(ids[1]));
            } else {
                SetSkillPack(0, SkillPack(ids[3]));
            }
            if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(909) == 1) {
                SetSkillPack(3, SkillPack(1730));
            } else {
                SetSkillPack(3, SkillPack(ids[5]));
            }
            break;
        case 2:
        case 3:
            if (targets[4] != 0) {
                SetSkillPack(0, SkillPack(ids[4]));
            }
            SetSkillPack(3, SkillPack(ids[5]));
            break;
        case 4:
            if (targets[4] == 0) {
                SetSkillPack(0, SkillPack(ids[1]));
            } else {
                SetSkillPack(0, SkillPack(ids[4]));
            }
            if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(908) == 1) {
                SetSkillPack(3, SkillPack(6042));
            } else {
                SetSkillPack(3, SkillPack(ids[5]));
            }
            break;
        case 6:
            if (targets[4] == 0) {
                SetSkillPack(0, SkillPack(ids[1]));
            } else {
                SetSkillPack(0, SkillPack(ids[4]));
            }
            SetSkillPack(3, SkillPack(ids[5]));
            break;
        case 5:
            if (targets[1] == 0) {
                SetSkillPack(0, SkillPack(ids[3]));
            } else {
                SetSkillPack(0, SkillPack(ids[1]));
            }
            SetSkillPack(3, SkillPack(ids[5]));
            break;
    }
}

// 0x8012D628
void CharaStatus::AddParam(ParamCommon* param, const ParamCommon* add) {
    if (add == 0) {
        return;
    }
    param->mAtk += add->mAtk;
    param->mMAtk += add->mMAtk;
    param->mDef += add->mDef;
    param->mMDef += add->mMDef;
    param->mGuardDefRate *= add->mGuardDefRate;
    param->mGuardMDefRate *= add->mGuardMDefRate;
    param->mRange += add->mRange;
    param->mSpread += add->mSpread;
    param->mShotMax += add->mShotMax;
    param->mReloadTime += add->mReloadTime;
    param->mCriticalRate += add->mCriticalRate;
    param->mUnk1C += add->mUnk1C;
    param->mPower += add->mPower;
    param->mPowerResist += add->mPowerResist;
}

// 0x8012D714
void CharaStatus::AddMeanParam(ParamCommon* param, const ParamCommon* a, const ParamCommon* b) {
    if (a == 0 || b == 0) {
        return;
    }
    param->mAtk += (a->mAtk + b->mAtk) / 2.0f;
    param->mMAtk += (a->mMAtk + b->mMAtk) / 2.0f;
    param->mDef += (a->mDef + b->mDef) / 2.0f;
    param->mMDef += (a->mMDef + b->mMDef) / 2.0f;
    param->mGuardDefRate *= (a->mGuardDefRate + b->mGuardDefRate) / 2.0f;
    param->mGuardMDefRate *= (a->mGuardMDefRate + b->mGuardMDefRate) / 2.0f;
    param->mRange += (a->mRange + b->mRange) / 2.0f;
    param->mSpread += (a->mSpread + b->mSpread) / 2.0f;
    param->mShotMax += (a->mShotMax + b->mShotMax) / 2;
    param->mReloadTime += (a->mReloadTime + b->mReloadTime) / 2;
    param->mCriticalRate += (a->mCriticalRate + b->mCriticalRate) / 2.0f;
    param->mUnk1C += (a->mUnk1C + b->mUnk1C) / 2.0f;
    param->mPower += (a->mPower + b->mPower) / 2;
    param->mPowerResist += (a->mPowerResist + b->mPowerResist) / 2;
}

// 0x8012D8B8
void CharaStatus::ResetHpMp() {
    mHP = mBaseParam.mMaxHP;
    if (mOwner != 0 && mOwner->mType == 0) {
        mMP = 0.0f;
    } else {
        mMP = mBaseParam.mMaxMP;
    }
    ClearCondition(0xFFFFFFFF);
    if (mOwner != 0) {
        mOwner->ClearConditionEffect();
    }
    mUnk300 = CalcBuffSPTotal(57, -1);
    mDefenseDownRate = 0.0f;
    mShownHP = mHP;
    mSkillFlags = 0;
}

inline int CharaStatus::GetSlowStage() const {
    int stage = mHateAttLv;
    if (CheckCondition(0x8)) {
        stage += 3;
    } else if (CheckCondition(0x200)) {
        stage += 2;
    }
    if (CheckCondition(0x800000)) {
        stage += 4;
    }
    return stage;
}

// 0x8012DB04
float CharaStatus::GetMotionSpeedRate() const {
    int stage = GetSlowStage();
    float speed = 1.0f - 0.1f * stage;
    if ((mImmuneCondition & 0x8) == 0 && (mImmuneCondition & 0x800000) == 0) {
        if (CheckCondition(0x800) && mHateAttTime < 180.0f) {
            speed = MIN(MAX(speed - 0.6f * (180.0f - mHateAttTime) / 180.0f, 0.05f), 1.0f);
        }
        if (CheckCondition(0x800) && mOwner != 0) {
            if (mOwner->mAIData.GetTarget() != 0 && mOwner->mAIData.GetTarget()->mStatus.FindBuffSP(0x44) != 0) {
                int rate = mOwner->mAIData.GetTarget()->mStatus.CalcBuffSPTotal(0x44, -1);
                speed = MIN(MAX(speed - 0.1f * rate / 100.0f, 0.05f), 1.0f);
            }
        }
    }
    if (CheckCondition(0x1000000)) {
        speed = 0.05f;
    }
    return speed;
}

// 0x8012DD70
void CharaStatus::SetDead() {
    if (CheckCondition(0x20)) {
        return;
    }
    mHP = 0.0f;
    if (CheckCondition(0x100)) {
        mOwner->EndBetray();
    }
    if (CheckCondition(0x10000)) {
        mOwner->EndBetray2();
    }
    if (CheckCondition(0x40)) {
        mOwner->EndStone();
    }
    ClearCondition(0xFFFFFFFF);
    mCondition |= 0x20;
    if (mUnk300 <= 0 && mLife > 0) {
        mLife--;
    }
    mDefenseDownRate = 0.0f;
    mHateAttLv = 0;
    mHateAttTime = 0.0f;
    mHateAttRest = 0.0f;
}

// 0x8012DF7C
void CharaStatus::ApplyDamage(int damage, unsigned int condition, const db::SkillBase* skill) {
    int recover = 0;
    int flag8 = 0;
    int flag9 = 0;
    int show = 0;
    int time = 0;
    if (skill != 0) {
        recover = skill->mType == 2;
        time = skill->mCondition.mTime;
        flag8 = (skill->mFlags & 0x100) == 0x100;
        flag9 = (skill->mFlags & 0x200) == 0x200;
        show = (skill->mFlags & 0x200000) != 0x200000;
    }
    if (!CheckCondition(0x1000) || (skill != 0 && IsHealMagic(skill))) {
        if (!recover && (condition & 0x20) == 0x20 && flag8) {
            mHP = 0.0f;
        } else {
            mHP -= damage;
        }
        ClampHpMp();
        if (mHP <= 0.0f) {
            SetDead();
            return;
        }
    }
    int change = SetConditionChange(condition, time, recover, damage, flag8, flag9, show);
    if (change != 0 && mOwner != 0 && GameTask::Order() != 0 && GameTask::Order()->IsBattle() &&
        BattleTask::Order() != 0) {
        if (change > 0) {
            if (mOwner->mType == 2) {
                BattleTask::instance_->AddLogEvent(8, mOwner, 0, 0);
            } else {
                BattleTask::instance_->AddLogEvent(9, mOwner, 0, 0);
            }
        } else if (change < 0) {
            if (mOwner->mType == 2) {
                BattleTask::instance_->AddLogEvent(10, mOwner, 0, 0);
            } else {
                BattleTask::instance_->AddLogEvent(11, mOwner, 0, 0);
            }
        }
    }
}

inline void CharaStatus::AddSkillParam(const db::SkillBase* skill) {
    float magic;
    float attack;
    magic = attack = skill->mParamRates[0] / 100.0f;
    if ((skill->mFlags & 0x20) == 0x20) {
        attack = 0.0f;
    }
    if ((skill->mFlags & 2) == 2) {
        magic = 0.0f;
    }
    mBaseParam.mAtk += mBaseParam.mAtk * attack;
    mBaseParam.mMAtk += mBaseParam.mMAtk * magic;
    float defense = skill->mParamRates[1] / 100.0f;
    mBaseParam.mDef += mBaseParam.mDef * defense;
    mBaseParam.mMDef += mBaseParam.mMDef * defense;
    mSkillFlags |= skill->mFlags;
}

// 0x8012E244
void CharaStatus::ApplyBufferedSkill(const db::SkillBase* skill) {
    if (mOwner != 0 && mOwner->mRemote) {
        AddSkillParam(skill);
        return;
    }
    if (skill->mParamRates[2] < 0.0f) {
        if (mOwner->GetParam()->CheckParamFlag(0x40000)) {
            mBaseParam.mHPRecovery -= 0.0001f;
        } else if (GetStrongestResistance(skill->mAttributes, this, 0) <= 0.0f) {
            mBaseParam.mHPRecovery += skill->mParamRates[2] / 100.0f;
        }
    } else {
        mBaseParam.mHPRecovery += skill->mParamRates[2] / 100.0f;
    }
    mBaseParam.mMPRecovery += skill->mParamRates[3] / 100.0f;
    AddSkillParam(skill);
    int recover = 0;
    if (IsHealMagic(skill)) {
        recover = 1;
    }
    SetConditionChange(skill->mCondition.mFlags, skill->mCondition.mTime, recover, 0, (skill->mFlags & 0x100) == 0x100,
                       (skill->mFlags & 0x200) == 0x200, (skill->mFlags & 0x200000) != 0x200000);
}

// 0x8012E534
bool CharaStatus::IsInvincible() const {
    return (mCondition >> 12) & 1;
}

// The controls 13 and 14 keep the MP from rising. Inlined in 0x8012E540, the name is descriptive.
static inline bool IsFree(const CharaTask* chara) {
    bool free = true;
    if (chara->mCtrlMode == 6) {
        switch (chara->mCtrlModeSub) {
            case 13:
            case 14:
                free = false;
                break;
        }
    }
    return free;
}

// 0x8012E540
void CharaStatus::Update() {
    if (!CheckCondition(0x1000) && (mCondition & 0x20) != 0x20 && mOwner != 0 && !mOwner->mRemote) {
        mHP += mBaseParam.mMaxHP * mBaseParam.mHPRecovery / 30.0f;
        if (mHP < 1.0f) {
            CharaTask* attacker = 0;
            const atn::static_vector<CharaTask::BufferedSkill, 8>& skills = mOwner->mBufferedSkills;
            for (const CharaTask::BufferedSkill* p = skills.begin(); p != skills.end(); p++) {
                if (IsSkillType4(p->mSkill) && p->mSkill->mParamRates[2] < 0.0f && (p->mSkill->mFlags & 0x20) == 0x20) {
                    attacker = p->mChara;
                    break;
                }
            }
            if (attacker != 0 && BattleTask::Order() != 0) {
                unsigned char old = 0;
                if (gManager2 != 0) {
                    old = gManager2->mUnk99BC;
                    if (!old) {
                        gManager2->mUnk99BC = 1;
                    }
                }
                BattleTask::instance_->ExecDeadDamage(attacker, mOwner, -mOwner->GetFront());
                if (gManager2 != 0) {
                    gManager2->mUnk99BC = old;
                }
            } else {
                mHP = 1.0f;
            }
        } else {
            mHP = MIN(mHP, mBaseParam.mMaxHP);
        }
    }
    if (!CheckCondition(0x20) && !CheckCondition(0x4000000)) {
        if (mOwner != 0 && mOwner->mType == 0) {
            if (mOwner->mAIData.mBattleMode != 0 && IsFree(mOwner)) {
                float rate = BattleTask::Order() != 0 ? BattleTask::instance_->GetPlayerMPRecoveryRate(mOwner) : 1.0f;
                if (FindBuffSP(5) != 0) {
                    rate *= 1.0f + CalcBuffSPTotal(5, -1) / 100.0f;
                }
                mMP += rate * (mBaseParam.mMaxMP * mBaseParam.mMPRecovery / 30.0f);
            }
        } else {
            mMP += mBaseParam.mMaxMP * mBaseParam.mMPRecovery / 30.0f;
        }
        if (mMP > mBaseParam.mMaxMP) {
            mMP = mBaseParam.mMaxMP;
        }
        if (mMP < 0.0f) {
            mMP = 0.0f;
        }
    }
    for (int i = 0; i < 32; i++) {
        int bit = 1 << i;
        if (CheckCondition(bit) && mConditionTimes[i] > 0) {
            mConditionTimes[i]--;
            if (mOwner != 0 && mOwner->mType == 0) {
                if (Config::instance_->mKeyInput.IsShaken(0x22) && (bit & 0x80) == bit) {
                    mConditionTimes[i] -= 4;
                }
                mConditionTimes[i] = MAX(mConditionTimes[i], 0);
            }
            if (mConditionTimes[i] == 0) {
                ClearCondition(1 << i);
                if ((bit & 1) == bit) {
                    atn::Vector3 direction(0.0f, 0.0f, -0.001f);
                    direction.Transform(atn::RotMatrixY(mOwner->mRotation.y));
                    mOwner->SetDead();
                    mOwner->StartKnockdown(direction, -1, 0);
                } else if ((bit & (1 << 31)) == bit) {
                    mOwner->StartBombDead();
                } else if ((bit & 0x80) == bit) {
                    mOwner->StartRestoreParalyzed();
                } else if ((bit & 0x400000) == bit) {
                    mOwner->EndPoison();
                } else if ((bit & 2) == bit) {
                    mOwner->StopPiyoEfp();
                } else if ((bit & 0x8000) == bit) {
                    mOwner->EndBetobeto();
                } else if ((bit & 4) == bit) {
                    mOwner->EndSilence();
                } else if ((bit & 0x10000) == bit) {
                    mOwner->EndBetray2();
                } else if ((bit & 0x80000) == bit) {
                    mOwner->EndDefenseDown();
                    mDefenseDownRate = 0.0f;
                } else if ((bit & 0x400) == bit) {
                    mOwner->EndLevelDown();
                } else if ((bit & 0x2000000) == bit) {
                    if (BattleTask::Order() != 0) {
                        BattleTask::Order()->StopSlipEfp(&mOwner->mModel);
                    }
                }
            }
            if ((bit & 0x400000) == bit && mConditionTimes[i] % 90 == 0) {
                Battle::ApplyResult result;
                result.mKind = 1;
                result.mAmount = MAX(mBaseParam.mMaxHP / 20, 1);
                if (mHP <= result.mAmount) {
                    result.mAmount = mHP - 1.0f;
                }
                if (result.mAmount > 0) {
                    if (BattleTask::Order() != 0) {
                        BattleTask::Order()->PopupDamage(result, mOwner->GetChantCountPos(), 0, mOwner, 0, 0);
                    }
                    if (mOwner == 0 || !mOwner->mRemote) {
                        ApplyDamage(result.mAmount, 0, 0);
                    }
                }
            }
        }
    }
    if (SkillEffectManager::GetInstance() != 0 && !SkillEffectManager::GetInstance()->IsDeletedTask() &&
        !SkillEffectManager::GetInstance()->IsFreezeTask() && HasTensionTime() &&
        !(mOwner->mCtrlMode == 6 && mOwner->mCtrlModeSub == 0x84)) {
        mTensionTime -= atn::RenderConfig::instance_->GetFrameStep();
    }
    db::wp::BuffSP* buff = mBuffSPs.begin();
    while (buff != mBuffSPs.end()) {
        if (buff->mCount == 0) {
            mBuffSPs.erase(buff);
        } else if (buff->mCount > 0) {
            buff->mCount--;
            buff++;
        } else {
            buff++;
        }
    }
    if (CheckCondition(0x800)) {
        mHateAttTime += atn::RenderConfig::instance_->GetFrameStep();
    } else if (mHateAttLv > 0) {
        mHateAttRest -= atn::RenderConfig::instance_->GetFrameStep();
        if (mHateAttRest < 0.0f) {
            mHateAttLv = 0;
        }
    }
    mShownHP += MIN(0.005f * mHP, mHP - mShownHP);
}

// 0x8012F034
void CharaStatus::AddTension(float rate) {
    static const float sRates[5] = {0.6f, 0.8f, 1.0f, 1.2f, 1.4f};
    if (mOwner->IsMainChara()) {
        if (GetCharaSkill(mOwner, 5) == 0) {
            return;
        }
    } else if (mSkillPacks[3].mSkillIds[0] <= 0) {
        return;
    }
    float before = mTension;
    rate *= mTensionRate;
    rate *= 1.0f + CalcBuffSPTotal(0x35, -1) / 100.0f;
    if (mOwner != 0 && mOwner->mCharaId == 1) {
        rate *= sRates[MIN(4, mGrowth.mUnk54[0])];
    }
    mTension += rate;
    if (before < 1.0f && mTension >= 1.0f) {
        mOwner->PlayTensionMaxEfp();
    }
}

// 0x8012F188
void CharaStatus::AddExplosion(float rate) {
    if (GameTask::Order() != 0 && !GameTask::Order()->IsBattle()) {
        return;
    }
    if (mOwner == 0 || !mOwner->mAttractHate) {
        return;
    }
    if (!IsLearnedSkill(61, 0)) {
        return;
    }
    float max = 10.0f;
    if (!IsLearnedSkill(63, 0)) {
        max = 5.0f;
        if (!IsLearnedSkill(62, 0)) {
            max = 3.0f;
        }
    }
    int before = GetExplosionStage();
    float scale = 1.0f;
    if (mOwner->HasBufferedSkill(0, 0x2000)) {
        scale *= 1.5f;
    }
    mExplosion = MIN(MAX(mExplosion + rate * scale, 0.0f), max - 0.1f);
    int after = GetExplosionStage();
    if (before < after && after > 1 && BattleTask::Order() != 0) {
        BattleTask::instance_->StopExplosionLevelEfp(mOwner);
        BattleTask::instance_->PlayExplosionLevelEfp(mOwner, &mOwner->mModel, after - 1);
    }
}

// 0x8012F3D8
int CharaStatus::GetExplosionStage() const {
    if (mOwner == 0 || !mOwner->mAttractHate) {
        return 0;
    }
    if (mExplosion < 0.0f) {
        return 0;
    }
    if (mExplosion < 3.0f) {
        return 1;
    }
    if (mExplosion < 5.0f) {
        return 2;
    }
    return 3;
}

// 0x8012F440
int CharaStatus::SetConditionChange(unsigned int condition, int time, int clear, int damage, int a, int permanent,
                                    int show) {
    unsigned int before = mCondition;
    if (damage > 0) {
        ClearCondition(0x10);
    }
    if (clear != 0) {
        if (permanent != 0 || (mPermanentCondition & condition) == 0) {
            ClearCondition(condition);
        } else {
            for (int i = 0; i < 32; i++) {
                unsigned int bit = 1 << i;
                if ((condition & bit) == bit && (mPermanentCondition & bit) != bit) {
                    ClearCondition(bit);
                }
            }
        }
    } else {
        SetCondition(condition, permanent);
    }
    int change = 0;
    unsigned int immune = mImmuneCondition | mSkillImmuneCondition;
    if ((before & 0x20) == 0x20 && (mCondition & 0x20) != 0x20) {
        mOwner->SetTaskPause(0);
        mOwner->mActionMode = 0;
        if (mOwner->mType == 0) {
            mOwner->StartRevival(45);
        } else {
            mOwner->StartRevival(15);
        }
        if (mUnk300 > 0) {
            mUnk300--;
        }
    }
    if ((before & 0x20) != 0x20 && (mCondition & 0x20) == 0x20) {
        mCondition &= ~0x20;
        SetDead();
    }
    if ((before & 1) == 1 && (mCondition & 1) != 1) {
        mOwner->EndDoom();
    } else if ((before & 1) != 1 && (mCondition & 1) == 1) {
        if ((immune & 1) == 0 && mOwner->GetBoss() != 1) {
            if (a != 0) {
                SetConditionWithTime(1, 1, permanent);
            } else {
                SetConditionWithTime(1, time > 0 ? time : 900, permanent);
            }
            mOwner->StartDoom();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 1);
            }
            change = 1;
        } else {
            ClearCondition(1);
            change = -1;
        }
    }
    if ((before & 0x400000) == 0x400000 && (mCondition & 0x400000) != 0x400000) {
        mOwner->EndPoison();
    } else if ((before & 0x400000) != 0x400000 && (mCondition & 0x400000) == 0x400000) {
        if ((immune & 0x400001) == 0) {
            SetConditionWithTime(0x400000, time > 0 ? time : 900, permanent);
            mOwner->StartPoison();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x400000);
            }
            change = 1;
        } else {
            ClearCondition(0x400000);
            change = -1;
        }
    }
    if ((before & 0x8000) == 0x8000 && (mCondition & 0x8000) != 0x8000) {
        mOwner->EndBetobeto();
    } else if ((before & 0x8000) != 0x8000 && (mCondition & 0x8000) == 0x8000) {
        if ((immune & 0x8000) == 0) {
            SetConditionWithTime(0x8000, time > 0 ? time : 300, permanent);
            mOwner->StartBetobeto();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x8000);
            }
            change = 1;
        } else {
            ClearCondition(0x8000);
            change = -1;
        }
    }
    if ((before & 0x100) == 0x100 && (mCondition & 0x100) != 0x100) {
        mOwner->EndBetray();
    } else if ((before & 0x100) != 0x100 && (mCondition & 0x100) == 0x100) {
        if ((immune & 0x100) == 0 && (mCondition & 0x40) != 0x40 && (mCondition & 0x10000) != 0x10000 &&
            (mCondition & 0x10) != 0x10 && !mOwner->IsPlayer()) {
            if (mOwner->GetType() == 2) {
                mOwner->StartBetray(0);
                change = 1;
            } else if (mOwner->IsPlayer() || mOwner->GetType() == 3) {
                mOwner->StartBetray(1);
                change = 1;
            }
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x100);
            }
        } else {
            ClearCondition(0x100);
            change = -1;
        }
    }
    if ((before & 0x40) == 0x40 && (mCondition & 0x40) != 0x40) {
        mOwner->EndStone();
    } else if ((before & 0x40) != 0x40 && (mCondition & 0x40) == 0x40) {
        if ((immune & 0x40) == 0) {
            if (a != 0) {
                mOwner->StartStone(1);
            } else {
                mOwner->StartStoneTimer();
            }
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x40);
            }
            change = 1;
        } else {
            ClearCondition(0x40);
            change = -1;
        }
    }
    if ((before & 0x80) == 0x80 && (mCondition & 0x80) != 0x80) {
        mOwner->StartRestoreParalyzed();
    } else if (clear == 0 && (condition & 0x80) == 0x80) {
        if ((immune & 0x80) == 0 && (mCondition & 0x40) != 0x40 && (mCondition & 0x100) != 0x100 &&
            (mCondition & 0x4000) != 0x4000 &&
            (mCondition & 0x10000) != 0x10000 && (mCondition & 0x10) != 0x10) {
            SetConditionWithTime(0x80, time > 0 ? time : 150, permanent);
            if ((before & 0x80) != 0x80) {
                mOwner->StartParalyzed();
            }
            if ((before & 0x80) != 0x80 && show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x80);
            }
            change = 1;
        } else {
            ClearCondition(0x80);
            change = -1;
        }
    }
    if ((before & 0x10000) == 0x10000 && (mCondition & 0x10000) != 0x10000) {
        mOwner->EndBetray2();
    } else if ((before & 0x10000) != 0x10000 && (mCondition & 0x10000) == 0x10000) {
        if ((immune & 0x10000) == 0 && (mCondition & 0x40) != 0x40 && (mCondition & 0x100) != 0x100 &&
            (mCondition & 0x4000) != 0x4000 && (mCondition & 0x80) != 0x80 && (mCondition & 0x10) != 0x10) {
            if (mOwner->mType == 2) {
                mOwner->StartBetray2(0);
                change = 1;
            } else if (mOwner->mType == 0 || mOwner->mType == 3) {
                mOwner->StartBetray2(1);
                change = 1;
            }
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x10000);
            }
        } else {
            ClearCondition(0x10000);
            change = -1;
        }
    }
    if ((before & 0x10) == 0x10 && (mCondition & 0x10) != 0x10) {
        if (mOwner->mCtrlMode == 6 && mOwner->mCtrlModeSub == 0x6A) {
            mOwner->StartRestoreSleep();
        }
    } else if ((before & 0x10) != 0x10 && (mCondition & 0x10) == 0x10) {
        if ((immune & 0x10) == 0) {
            mOwner->StartSleep();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x10);
            }
            change = 1;
        } else {
            ClearCondition(0x10);
            change = -1;
        }
    }
    if ((before & 0x4000) == 0x4000 && (mCondition & 0x4000) != 0x4000) {
        mOwner->StartRestorePiyo();
    } else if ((before & 0x4000) != 0x4000 && (mCondition & 0x4000) == 0x4000) {
        if ((immune & 0x4000) == 0 && (mCondition & 0x40) != 0x40 && (mCondition & 0x100) != 0x100 &&
            (mCondition & 0x10000) != 0x10000 && (mCondition & 0x80) != 0x80 && (mCondition & 0x10) != 0x10) {
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x4000);
            }
            change = 1;
        } else {
            ClearCondition(0x4000);
            change = -1;
        }
    }
    if ((before & 0x20000) == 0x20000 && (mCondition & 0x20000) != 0x20000) {
    } else if ((before & 0x20000) != 0x20000 && (mCondition & 0x20000) == 0x20000) {
        if ((immune & 0x20000) == 0) {
            change = 1;
        } else {
            ClearCondition(0x20000);
            change = -1;
        }
    }
    if ((before & 4) == 4 && (mCondition & 4) != 4) {
        mOwner->EndSilence();
    } else if ((before & 4) != 4 && (mCondition & 4) == 4) {
        if ((immune & 4) == 0) {
            SetConditionWithTime(4, time > 0 ? time : 600, permanent);
            mOwner->StartSilence();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 4);
            }
            change = 1;
        } else {
            ClearCondition(4);
            change = -1;
        }
    }
    if ((before & 2) == 2 && (mCondition & 2) != 2) {
        mOwner->EndSilence();
    } else if ((before & 2) != 2 && (mCondition & 2) == 2) {
        if ((immune & 2) == 0) {
            SetConditionWithTime(2, time > 0 ? time : 450, permanent);
            mOwner->PlayPiyoEfp();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 2);
            }
            change = 1;
        } else {
            ClearCondition(2);
            change = -1;
        }
    }
    if ((before & 8) == 8 && (mCondition & 8) != 8) {
    } else if ((before & 8) != 8 && (mCondition & 8) == 8) {
        if ((immune & 8) == 0) {
            SetConditionWithTime(8, time > 0 ? time : 600, permanent);
            if (show != 0 && ((before & 0x400) == 0x400 || (mCondition & 0x400) != 0x400)) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 8);
            }
            change = 1;
        } else {
            ClearCondition(8);
            change = -1;
        }
    }
    if ((before & 0x200) == 0x200 && (mCondition & 0x200) != 0x200) {
    } else if ((before & 0x200) != 0x200 && (mCondition & 0x200) == 0x200) {
        if ((immune & 0x208) == 0) {
            SetConditionWithTime(0x200, time > 0 ? time : 600, permanent);
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x200);
            }
            change = 1;
        } else {
            ClearCondition(0x200);
            change = -1;
        }
    }
    if ((before & 0x80000) == 0x80000 && (mCondition & 0x80000) != 0x80000) {
        mOwner->EndDefenseDown();
    } else if ((before & 0x80000) != 0x80000 && (mCondition & 0x80000) == 0x80000) {
        if ((immune & 0x80000) == 0) {
            BattleTask::Order()->PlayDefenseDownStartEfp(mOwner, &mOwner->mModel);
            SetConditionWithTime(0x80000, time > 0 ? time : 600, permanent);
            mOwner->StartDefenseDown();
            if (permanent != 0) {
                mDefenseDownRate = 0.2f;
            } else {
                mDefenseDownRate = 0.1f;
            }
        } else {
            ClearCondition(0x80000);
            mDefenseDownRate = 0.0f;
        }
    }
    if ((before & 0x40000) == 0x40000 && (mCondition & 0x40000) != 0x40000) {
    } else if ((before & 0x40000) != 0x40000 && (mCondition & 0x40000) == 0x40000) {
        if ((immune & 0x40000) == 0) {
            BattleTask::Order()->PlayDefenseDownStartEfp(mOwner, &mOwner->mModel);
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x40000);
            }
            SetConditionWithTime(0x40000, -1, permanent);
            change = 1;
        } else {
            ClearCondition(0x40000);
            change = -1;
        }
    }
    if ((before & 0x400) == 0x400 && (mCondition & 0x400) != 0x400) {
        mOwner->EndLevelDown();
    } else if ((before & 0x400) != 0x400 && (mCondition & 0x400) == 0x400) {
        if ((immune & 0x400) == 0) {
            SetConditionWithTime(0x400, time > 0 ? time : 600, permanent);
            mOwner->StartLevelDown();
            if (show != 0 && ((before & 0x1000000) == 0x1000000 || (mCondition & 0x1000000) != 0x1000000)) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x400);
            }
            change = 1;
        } else {
            ClearCondition(0x400);
            change = -1;
        }
    }
    if ((before & 0x1000000) == 0x1000000 && (mCondition & 0x1000000) != 0x1000000) {
    } else if ((before & 0x1000000) != 0x1000000 && (mCondition & 0x1000000) == 0x1000000) {
        if ((immune & 0x1000000) == 0) {
            SetConditionWithTime(0x1000000, time > 0 ? time : 240, permanent);
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x1000000);
            }
            change = 1;
        } else {
            ClearCondition(0x1000000);
            change = -1;
        }
    }
    if ((before & 0x800000) == 0x800000 && (mCondition & 0x800000) != 0x800000) {
    } else if ((before & 0x800000) != 0x800000 && (mCondition & 0x800000) == 0x800000) {
        if ((immune & 0x800008) == 0) {
            SetConditionWithTime(0x800000, time > 0 ? time : 600, permanent);
            if (show != 0 && ((before & 0x1000000) == 0x1000000 || (mCondition & 0x1000000) != 0x1000000)) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x800000);
            }
            change = 1;
        } else {
            ClearCondition(0x800000);
            change = -1;
        }
    }
    if ((before & 0x2000000) == 0x2000000 && (mCondition & 0x2000000) != 0x2000000) {
        if (BattleTask::Order() != 0) {
            BattleTask::Order()->StopSlipEfp(&mOwner->mModel);
        }
    } else if ((before & 0x2000000) != 0x2000000 && (mCondition & 0x2000000) == 0x2000000) {
        if ((immune & 0x2000000) == 0) {
            if (BattleTask::Order() != 0) {
                BattleTask::Order()->PlaySlipEfp(&mOwner->mModel, &mOwner->mModel, mOwner->GetConditionEffScale());
            }
            SetConditionWithTime(0x2000000, time > 0 ? time : 240, permanent);
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x2000000);
            }
            change = 1;
        } else {
            ClearCondition(0x2000000);
            change = -1;
        }
    }
    if (mOwner != 0 && BattleTask::Order() != 0 && show != 0) {
        atn::Vector3 position;
        const atn::Matrix3x4* matrix = mOwner->mModel.GetNodeMatrix("spine1");
        if (matrix == 0) {
            matrix = mOwner->mModel.GetNodeMatrix("hips");
        }
        if (matrix != 0) {
            position = atn::GetTranslation(*matrix);
        } else {
            position = mOwner->mPosition;
        }
        BattleTask::instance_->PlayConditionEffect(position, mOwner->mRotation, before, mCondition, mOwner);
    }
    return change;
}

// 0x8013310C
void CharaStatus::SetCondition(unsigned int condition, int permanent) {
    mCondition |= condition;
    if (permanent != 0) {
        mPermanentCondition |= condition;
    }
}

// 0x80133130
void CharaStatus::SetConditionWithTime(unsigned int condition, int time, int permanent) {
    SetCondition(condition, permanent);
    for (int i = 0; i < 32; i++) {
        if ((condition & (1 << i)) == (1 << i)) {
            mConditionTimes[i] = time;
        }
    }
}

// 0x8013322C
void CharaStatus::ClearCondition(unsigned int condition) {
    mCondition &= ~condition;
    mPermanentCondition &= ~condition;
    for (int i = 0; i < 32; i++) {
        if ((condition & (1 << i)) == (1 << i)) {
            mConditionTimes[i] = 0;
        }
    }
    UpdateWeaponCondition();
}

// 0x801333A4
int CharaStatus::GetConditionCount(unsigned int condition) const {
    for (int i = 0; i < 32; i++) {
        if ((condition & (1 << i)) == (1 << i)) {
            return mConditionTimes[i];
        }
    }
    return -1;
}

// 0x801333E4
void CharaStatus::ClampHpMp() {
    mHP = MIN(MAX(mHP, 0.0f), mBaseParam.mMaxHP);
    mMP = MIN(MAX(mMP, 0.0f), mBaseParam.mMaxMP);
}

// 0x801334CC
int CharaStatus::GetNextLevelExp(int level) {
    if (level >= 99) {
        return 0;
    }
    return 50.0f * powf(MIN(69, level), 2.0f);
}

// 0x8013354C
int CharaStatus::AddExp(int exp, CharaGrowth* growth) {
    int oldLevel = mNakedParam.mLv;
    if (oldLevel >= 99) {
        return 0;
    }
    exp += (int)(exp * CalcBuffSPTotal(44, -1) / 100.0f);
    int num = 0;
    int next = GetNextLevelExp(oldLevel);
    mGrowth.mTotalExp += exp;
    mGrowth.mExp += exp;
    while (mGrowth.mExp >= next) {
        if (mNakedParam.mLv >= 99) {
            break;
        }
        mNakedParam.mLv++;
        mGrowth.mLv += 1.0f;
        mGrowth.mExp -= next;
        next = GetNextLevelExp(mNakedParam.mLv);
        num++;
    }
    if (num > 0) {
        CalcNakedParam();
    }
    if (num > 0) {
        CharaParam before;
        CalcLevelParam(&before, oldLevel, 0, mOwner->GetParam()->mGrowthCurveId);
        CharaParam after;
        CalcLevelParam(&after, mNakedParam.mLv, 0, mOwner->GetParam()->mGrowthCurveId);
        growth->mLv = after.mLv - before.mLv;
        growth->mMaxHP = after.mMaxHP - before.mMaxHP;
        growth->mAtk = after.mAtk - before.mAtk;
        growth->mDef = after.mDef - before.mDef;
        growth->mMAtk = after.mMAtk - before.mMAtk;
        growth->mMDef = after.mMDef - before.mMDef;
        growth->mAgi = after.mAgi - before.mAgi;
    }
    return num;
}

// 0x80133B30
void CharaStatus::SetLevelOffset(int levelOffset) {
    bool higher = levelOffset > mLevelOffset;
    mLevelOffset = levelOffset;
    CalcNakedParam();
    CalcBaseParam();
    if (!higher) {
        mHP = MIN(mHP, mBaseParam.mMaxHP);
    }
}

// 0x80133BD8
int CharaStatus::CalcLevel(int a) const {
    int level = mBaseParam.mLv;
    if (GameTask::Order() != 0 && GameTask::Order()->mChapter != 0) {
        level = GameTask::Order()->mChapter->mLevel;
        level += mBaseParam.mLevelAdd;
        level += GameTask::Order()->GetDungeonLevel(true);
    }
    if (db::GetGrowthCurve(mOwner->GetParam()->mGrowthCurveId) != 0) {
        if (mOwner->mBoss == 1 || mOwner->GetParam()->CheckParamFlag(0x20000)) {
            level += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAddBoss;
        } else {
            level += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAdd;
        }
    }
    level += (int)mGrowth.mLv;
    if (gManager2 == 0 || a != 0) {
        const LevelEntry* entry = FindLevelEntry(mOwner->mCharaId);
        if (entry != 0) {
            if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(283) == 0) {
                level = entry->mLevel0;
            } else {
                level = entry->mLevel1;
            }
        }
    }
    if (gManager2 == 0 && mOwner != 0 && mOwner->mType == 2) {
        if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(283) == 0) {
            level = MIN(69, MAX(1, level));
        } else {
            level = MIN(999, MAX(1, level));
        }
    }
    return MAX(1, level);
}

// 0x80133E24
void CharaStatus::RemoveWeaponSP(int id, int condition) {
    db::wp::SP* sp = mSPs.begin();
    while (sp != mSPs.end()) {
        if ((condition < 0 || sp->mCondition == condition) && (id < 0 || sp->mType == id)) {
            mSPs.erase(sp);
        } else {
            sp++;
        }
    }
}

// 0x80133EE8
db::wp::SP* CharaStatus::FindWeaponSP(int id) {
    for (unsigned int i = 0; i < mSPs.size(); i++) {
        db::wp::SP& sp = mSPs[i];
        if (sp.mType == id) {
            return &sp;
        }
    }
    return 0;
}

// 0x80133F18
int CharaStatus::CalcWeaponSPTotal(int id, int condition) const {
    int sum = 0;
    for (unsigned int i = 0; i < mSPs.size(); i++) {
        const db::wp::SP& sp = mSPs[i];
        if ((id < 0 || sp.mType == id) && (condition < 0 || sp.mCondition == condition)) {
            sum += sp.mValue;
        }
    }
    return sum;
}

// 0x80133F6C
int CharaStatus::GetWeaponSPNum(int id, int condition) const {
    int count = 0;
    for (unsigned int i = 0; i < mSPs.size(); i++) {
        const db::wp::SP& sp = mSPs[i];
        if ((id < 0 || sp.mType == id) && (condition < 0 || sp.mCondition == condition)) {
            count++;
        }
    }
    return count;
}

// Element of mBuffSPs with this id and mSource or null (inlined, the name is descriptive).
inline db::wp::BuffSP* CharaStatus::FindBuff(int id, unsigned int source) {
    for (unsigned int i = 0; i < mBuffSPs.size(); i++) {
        db::wp::BuffSP& buff = mBuffSPs[i];
        if (buff.mSP->mType == id && buff.mSource == source) {
            return &buff;
        }
    }
    return 0;
}

// 0x80133FBC
void CharaStatus::AddBuffSP(const db::wp::BuffSP& buff, int merge) {
    if (merge != 0) {
        db::wp::BuffSP* found = FindBuff(buff.mSP->mType, buff.mSource);
        if (found != 0) {
            found->mCount = buff.mCount;
            return;
        }
    }
    if (!mBuffSPs.full()) {
        mBuffSPs.push_back(buff);
    }
}

// 0x8013407C
void CharaStatus::ClearBuffSP() {
    if (mOwner == 0) {
        return;
    }
    db::wp::BuffSP* buff = mBuffSPs.begin();
    while (buff != mBuffSPs.end()) {
        if (buff->mOwner == mOwner) {
            mBuffSPs.erase(buff);
        } else {
            buff++;
        }
    }
}

// 0x80134134
const db::wp::BuffSP* CharaStatus::FindBuffSP(int id) const {
    for (unsigned int i = 0; i < mBuffSPs.size(); i++) {
        const db::wp::BuffSP& buff = mBuffSPs[i];
        if (buff.mSP->mType == id) {
            return &buff;
        }
    }
    return 0;
}

// 0x80134168
int CharaStatus::CalcBuffSPTotal(int id, int condition) const {
    int sum = 0;
    for (unsigned int i = 0; i < mBuffSPs.size(); i++) {
        const db::wp::BuffSP& buff = mBuffSPs[i];
        if (buff.mSP->mType == id && (condition < 0 || buff.mSP->mCondition == condition)) {
            sum += buff.mSP->mValue;
        }
    }
    return sum;
}

// 0x801341B8
int CharaStatus::CalcBuffSPRateTotal(int id, int condition) const {
    int sum = 0;
    for (unsigned int i = 0; i < mBuffSPs.size(); i++) {
        const db::wp::BuffSP& buff = mBuffSPs[i];
        if (buff.mSP->mType == id && (condition < 0 || buff.mSP->mCondition == condition)) {
            sum += buff.mSP->mRate;
        }
    }
    return sum;
}

// 0x80134208
bool CharaStatus::fn_80134208() const {
    return mOwner->GetParam()->mJob == 1 || mOwner->GetParam()->mJob == 0;
}

// 0x80134234
bool CharaStatus::fn_80134234() const {
    return mOwner->GetParam()->mArmsType == 2;
}

// 0x80134250
bool CharaStatus::IsJobArcher() const {
    return mOwner->GetParam()->mJob == 4;
}

// 0x80134270
bool CharaStatus::IsJobMagic() const {
    return mOwner->GetParam()->mJob == 2;
}

// 0x80134290
bool CharaStatus::fn_80134290() const {
    return mOwner->GetParam()->mJob == 3;
}

// 0x801342B0
bool CharaStatus::fn_801342B0() const {
    return mOwner->GetParam()->mJob == 3;
}

// 0x801342D0
void CharaStatus::ApplyDoping(const db::Item* item, int growthKind) {
    float value = 0.0f;
    int kind = item->mDoping.mKind;
    float add = item->mDoping.mValue;
    if (1 <= kind && kind <= 7) {
        value = add;
        kind = growthKind;
    } else if (8 <= kind && kind <= 10) {
        if (db::GetSkillGrowth(growthKind) != 0) {
            value = add;
        }
    } else if (kind == 11) {
        value = add;
    }
    int message = -1;
    switch (kind) {
        case 1:
            mGrowth.mAtk += value;
            mNakedParam.mAtk += value;
            mBaseParam.mAtk += value;
            message = 24;
            break;
        case 2:
            mGrowth.mDef += value;
            mNakedParam.mDef += value;
            mBaseParam.mDef += value;
            message = 25;
            break;
        case 3:
            mGrowth.mMAtk += value;
            mNakedParam.mMAtk += value;
            mBaseParam.mMAtk += value;
            message = 26;
            break;
        case 4:
            mGrowth.mMDef += value;
            mNakedParam.mMDef += value;
            mBaseParam.mMDef += value;
            message = 27;
            break;
        case 5:
            mGrowth.mAgi += (int)value;
            mNakedParam.mAgi += (int)value;
            mBaseParam.mAgi += (int)value;
            message = 28;
            break;
        case 6:
            mGrowth.mMaxHP += value;
            mNakedParam.mMaxHP += (int)value;
            mBaseParam.mMaxHP += (int)value;
            message = 23;
            break;
        case 8:
            mGrowth.mUnk54[0] += (int)value;
            message = 29;
            break;
        case 9:
            mGrowth.mUnk54[1] += (int)value;
            message = 30;
            break;
        case 11:
            if (GameTask::Order() != 0) {
                int num = (int)value;
                num += GameTask::instance_->GetGlobalFlag(218);
                GameTask::instance_->SetGlobalFlag(218, MIN(num, 990), 0);
                message = 31;
            }
            break;
    }
    if (BattleTask::Order() != 0 && message >= 0 && mOwner != 0) {
        BattleTask::instance_->AddLogEvent(message, mOwner, value, 0);
    }
    CalcNakedParam();
}

// 0x8013459C
void CharaStatus::SetRandomLevelAdd() {
    if (Config::instance_->mPlayer.mLvBonusEnemyRandOfs == 0) {
        return;
    }
    bool enable = false;
    if (GameTask::Order() != 0 && GameTask::Order()->mIsDungeonFinished != 0) {
        enable = true;
    }
    if (enable) {
        int value = rand() % 100;
        for (int i = 0; i < 6; i++) {
            if (value < sLevelRates[i][0]) {
                mLevelAdd = sLevelRates[i][1];
                break;
            }
        }
    } else {
        mLevelAdd = 0;
    }
}

// 0x80134674
void CharaStatus::LearnSkill(int no) {
    if (0 > no || no >= 128) {
        return;
    }
    if (!IsLearnedSkill(no, 0)) {
        mGrowth.LearnSkill(no);
    }
}

// 0x801346C8
bool CharaStatus::IsLearnedSkill(int no, int a) const {
    if (0 > no || no >= 128) {
        return false;
    }
    int bit = 1 << (no % 32);
    return (mGrowth.mLearned[no / 32] & bit) == bit;
}

// 0x80134724
void CharaStatus::AddHateAttLv(int add) {
    mHateAttLv = MIN(MAX(mHateAttLv + add, 0), 4);
    mHateAttTime = 0.0f;
    if (mHateAttLv > 0) {
        mHateAttRest = 150.0f;
    }
}

// 0x80134774
void CharaStatus::SetHiddenArmor(int no, int on) {
    if (no < 0) {
        return;
    }
    if (no >= 4) {
        return;
    }
    if (on != 0) {
        mHiddenArmor |= 1 << no;
    } else {
        mHiddenArmor &= ~(1 << no);
    }
}

// 0x801347C8
bool CharaStatus::IsHiddenArmor(int no) const {
    if (0 <= no) {
        if (no < 4) {
            int bit = 1 << no;
            return (mHiddenArmor & bit) == bit;
        }
    }
    return false;
}

// 0x80134800
CharaParamBase CharaStatus::CalcEquipParam(int playerType, int kind0, int slot0, int number0, int kind1, int slot1,
                                           int number1) {
    CharaParamBase param;
    const CharaParam* base = GetCharaParamFromPlayerType(playerType);
    if (base == 0) {
        return param;
    }
    param = *base;
    CalcLevelParam(&param, param.mLv + (int)mGrowth.mLv, mLevelOffset - (CheckCondition(0x400) ? 3 : 0), base->mGrowthCurveId);
    param.mMaxHP += (int)mGrowth.mMaxHP;
    param.mAtk += mGrowth.mAtk;
    param.mMAtk += mGrowth.mMAtk;
    param.mDef += mGrowth.mDef;
    param.mMDef += mGrowth.mMDef;
    param.mAgi += mGrowth.mAgi;
    param.mLv = MAX(1, param.mLv + mLevelOffset - (CheckCondition(0x400) ? 3 : 0));
    const Inventory::Equipment& equipment = Inventory::instance_->mEquipment[playerType];
    if (playerType == 3) {
        int weapon0 = equipment.mWeapon[0].mNumber;
        if (kind0 == 1 && slot0 == 0) {
            weapon0 = number0;
        }
        if (kind1 == 1 && slot1 == 0) {
            weapon0 = number1;
        }
        const ArmsParam* arms0 = GetArmsParam(0, weapon0);
        int weapon1 = equipment.mWeapon[1].mNumber;
        if (kind0 == 1 && slot0 == 1) {
            weapon1 = number0;
        }
        if (kind1 == 1 && slot1 == 1) {
            weapon1 = number1;
        }
        const ArmsParam* arms1 = GetArmsParam(0, weapon1);
        AddMeanParam(&param, arms0, arms1);
    } else {
        int weapon = equipment.mWeapon[0].mNumber;
        if (kind0 == 1 && slot0 == 0) {
            weapon = number0;
        }
        if (kind1 == 1 && slot1 == 0) {
            weapon = number1;
        }
        AddParam(&param, GetArmsParam(0, weapon));
    }
    if (!IsMode0Or1()) {
        for (int i = 0; i < 4; i++) {
            int armor = equipment.mArmor[i].mNumber;
            if (kind0 == 2 && slot0 == i) {
                armor = number0;
            }
            if (kind1 == 2 && slot1 == i) {
                armor = number1;
            }
            AddParam(&param, db::GetEquipParam(i, armor));
        }
    }
    float rate84 = 0.0f;
    float rate08 = 0.0f;
    float rate00 = 0.0f;
    float rate0C = 0.0f;
    float rate04 = 0.0f;
    for (int i = 0; i < 2; i++) {
        if (i == 1 && playerType != 3) {
            break;
        }
        int weapon = equipment.mWeapon[i].mNumber;
        if (kind0 == 1 && slot0 == i) {
            weapon = number0;
        }
        if (kind1 == 1 && slot1 == i) {
            weapon = number1;
        }
        const ArmsParam* arms = GetArmsParam(0, weapon);
        if (arms != 0) {
            for (int j = 0; j < 2; j++) {
                const db::wp::SP& sp = arms->mSPs[j];
                if (sp.mType == 32 && sp.mCondition == 1) {
                    rate00 += 0.01f * sp.mValue;
                    rate04 += 0.01f * sp.mValue;
                }
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        int armor = equipment.mArmor[i].mNumber;
        if (kind0 == 2 && slot0 == i) {
            armor = number0;
        }
        if (kind1 == 2 && slot1 == i) {
            armor = number1;
        }
        const EquipParam* equip = db::GetEquipParam(i, armor);
        if (equip != 0) {
            for (int j = 0; j < 2; j++) {
                const db::wp::SP& sp = equip->mSPs[j];
                if (sp.mType == 36 && sp.mCondition == 1) {
                    rate08 += 0.01f * sp.mValue;
                    rate0C += 0.01f * sp.mValue;
                }
                if (sp.mType == 58 && sp.mCondition == 1) {
                    rate84 += 0.01f * sp.mValue;
                }
            }
        }
    }
    rate08 *= param.mDef;
    rate0C *= param.mMDef;
    rate00 *= param.mAtk;
    rate04 *= param.mMAtk;
    param.mMaxHP += (int)(param.mMaxHP * rate84);
    param.mMaxHP = MIN(MAX(param.mMaxHP, 1), 99999);
    param.mDef = MIN(MAX(param.mDef + rate08, 1.0f), 9999.0f);
    param.mAtk = MIN(MAX(param.mAtk + rate00, 1.0f), 9999.0f);
    param.mMDef = MIN(MAX(param.mMDef + rate0C, 1.0f), 9999.0f);
    param.mMAtk = MIN(MAX(param.mMAtk + rate04, 1.0f), 9999.0f);
    param.mAgi = MIN(MAX(param.mAgi, 1.0f), 9999.0f);
    param.mMaxHP = MIN(param.mMaxHP, 99999);
    param.mDef = MIN(param.mDef, 9999.0f);
    param.mAtk = MIN(param.mAtk, 9999.0f);
    param.mMDef = MIN(param.mMDef, 9999.0f);
    param.mMAtk = MIN(param.mMAtk, 9999.0f);
    param.mAgi = MIN(param.mAgi, 9999);
    return param;
}
