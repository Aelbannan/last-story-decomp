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
    return lbl_8087F610 != 0 && (lbl_8087F610->mMode540 == 0 || lbl_8087F610->mMode540 == 1);
}

// 0x8012AE50
CharaStatusBase::CharaStatusBase() {
    memset(this, 0, sizeof(*this));
}

// 0x8012AFE8
CharaStatusBase::~CharaStatusBase() {}

// 0x8012B028
int CharaStatus::fn_8012B028() {
    return (int)(50.0f * (float)pow((float)MIN(69, mUnk28.mUnk78), 2.0)) - mGrowth.mUnk04;
}

// 0x8012B0B0
CharaStatus::CharaStatus()
    : mUnk240(0), mUnk248(0), mOwner(0), mUnk2F4(0.0f), mUnk2F8(0.0f), mUnk2FC(1.0f), mUnk300(0), mUnk428(0.0f),
      mExplosion(0.0f), mHateAttLv(0), mUnk434(0.0f), mUnk438(0.0f) {
    memset(mUnk24C, 0, sizeof(mUnk24C));
}

// 0x8012B3A8
CharaStatus::~CharaStatus() {}

// 0x8012B3E8
void CharaStatus::CalcNakedParam() {
    if (mOwner == 0 || mOwner->GetParam() == 0) {
        return;
    }
    mUnk28 = *mOwner->GetParam();
    mUnk28.SetParamFlag(mOwner->mUnkC10);
    const db::ChapterTable* chapter = GameTask::Order() != 0 ? GameTask::Order()->mChapter : 0;
    int addLevel = 0;
    int addAttack = 0;
    if (Config::instance_->mPlayer.mUnk40 != 0 && mOwner->mType == 2 && chapter != 0 &&
        db::GetGrowthCurve(mOwner->GetParam()->mUnkC8) != 0) {
        if (mOwner->mUnk12A5_40 == 1 || mOwner->GetParam()->CheckParamFlag(0x20000)) {
            addLevel = chapter->mUnk58 * Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelMulBoss +
                       0.2f;
            addLevel += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAddBoss;
            addAttack = MAX(0, (addLevel - 70) * 20 + 1000);
        } else {
            addLevel =
                chapter->mUnk58 * Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelMul + 0.2f;
            addLevel += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAdd;
            addLevel = MIN(addLevel, MAX(chapter->mUnk58, 60));
        }
    }
    if (GameTask::Order() != 0 && mOwner->mType == 2) {
        addLevel += GameTask::instance_->fn_80375B78(true);
    }
    int curveId = mOwner->GetParam()->mUnkC8;
    int level = addLevel + mUnk28.mUnk78;
    int growLevel = mGrowth.mUnk08;
    fn_8012C6D4(&mUnk28, growLevel + level, mUnk1C - (CheckCondition(0x400) ? 3 : 0), curveId);
    mUnk28.mUnk84 += (int)mGrowth.mUnk0C;
    mUnk28.mUnk00 += mGrowth.mUnk10 + addAttack;
    mUnk28.mUnk04 += mGrowth.mUnk14 + addAttack;
    mUnk28.mUnk08 += mGrowth.mUnk18;
    mUnk28.mUnk0C += mGrowth.mUnk1C;
    mUnk28.mUnk94 += mGrowth.mUnk20;
    if (Config::instance_->mPlayer.mUnk40 != 0 && mOwner->mType == 2 && chapter != 0 &&
        db::GetGrowthCurve(mOwner->GetParam()->mUnkC8) == 0) {
        mUnk28.mUnk84 =
            mUnk28.mUnk84 * Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mHPMul + 0.2f;
        mUnk28.mUnk84 += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mHPAdd;
        mUnk28.mUnk00 *= Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mAttack;
        mUnk28.mUnk00 += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mAttackAdd;
        mUnk28.mUnk04 *= Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mAttack;
        mUnk28.mUnk04 += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mAttackAdd;
    }
    fn_8012D180();
}

inline int CharaStatus::GetBuffNum(int id) {
    int count = 0;
    for (unsigned int i = 0; i < mUnk380.size(); i++) {
        const db::wp::BuffSP& buff = mUnk380[i];
        if (buff.mUnk00->mUnk00 == id) {
            count++;
        }
    }
    return count;
}

inline void CharaStatus::UpdateWeaponCondition() {
    if (mOwner == 0) {
        return;
    }
    mUnk0C &= ~0x100000;
    mUnk10 &= ~0x100000;
    for (unsigned int i = 0; i < mOwner->fn_80266FA4().size(); i++) {
        if (mOwner->fn_80266FA4()[i]->mParam->mUnkF0 != 0) {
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
    mUnkE8 = mUnk28;
    mUnkE8.mUnk78 = MAX(1, mUnkE8.mUnk78 + mUnk1C - (CheckCondition(0x400) ? 3 : 0));
    if (mOwner->mType == 2 && (Config::instance_->mGameOver.mEasyModeType == 2 ||
                               db::GetGrowthCurve(mOwner->GetParam()->mUnkC8) == 0) &&
        GameTask::Order() != 0) {
        int num = GameTask::instance_->GetGlobalFlag(282);
        if (num > 0) {
            float rate = MAX(0.1f, 1.0f - 0.2f * num);
            mUnkE8.mUnk84 *= rate;
            mUnkE8.mUnk00 *= rate;
            mUnkE8.mUnk04 *= rate;
        }
    }
    if (mOwner != 0 && mOwner->mType == 2 && mOwner->GetParam()->mUnkC8 >= 0) {
        mUnkE8.mUnk7C += mUnk424;
    }
    int type = db::GetPlayerTypeFromCharaId(mOwner->mCharaId);
    const Arms* arms = mOwner->mUnk648;
    if (type == 3) {
        const Arms* subArms = mOwner->mUnk64C;
        if (arms != 0 && subArms != 0) {
            fn_8012D714(&mUnkE8, arms->mParam, subArms->mParam);
        }
    } else if (arms != 0) {
        fn_8012D628(&mUnkE8, arms->mParam);
    }
    if (!IsMode0Or1()) {
        for (int i = 0; i < 5; i++) {
            const Protector* equipment = mOwner->mUnk680[i];
            if (equipment != 0) {
                fn_8012D628(&mUnkE8, equipment->mParam);
            }
        }
    }
    float add8C = 0.0f;
    float add08 = 0.0f;
    float add00 = 0.0f;
    float add04 = 0.0f;
    float add0C = 0.0f;
    add8C += 0.005f * GetBuffNum(2);
    add08 += mUnkE8.mUnk08 * CalcBuffSPTotal(28, -1) / 100.0f;
    add08 += mUnkE8.mUnk08 * CalcBuffSPTotal(29, -1) / 100.0f;
    add08 += mUnkE8.mUnk08 * CalcBuffSPTotal(36, -1) / 100.0f;
    add0C += mUnkE8.mUnk0C * CalcBuffSPTotal(30, -1) / 100.0f;
    add0C += mUnkE8.mUnk0C * CalcBuffSPTotal(31, -1) / 100.0f;
    add0C += mUnkE8.mUnk0C * CalcBuffSPTotal(36, -1) / 100.0f;
    add00 += mUnkE8.mUnk00 * CalcBuffSPTotal(32, -1) / 100.0f;
    add00 += mUnkE8.mUnk00 * CalcBuffSPTotal(33, -1) / 100.0f;
    add04 += mUnkE8.mUnk04 * CalcBuffSPTotal(32, -1) / 100.0f;
    add04 += mUnkE8.mUnk04 * CalcBuffSPTotal(33, -1) / 100.0f;
    float rate = 1.0f - GetHPRate();
    rate *= rate;
    add00 += mUnkE8.mUnk00 * rate * GetBuffNum(39);
    mUnkE8.mUnk84 += (int)(mUnkE8.mUnk84 * CalcBuffSPTotal(58, -1) / 100.0f);
    mUnkE8.mUnk8C += add8C;
    mUnkE8.mUnk08 = MAX(mUnkE8.mUnk08 + add08, 1.0f);
    mUnkE8.mUnk00 = MAX(mUnkE8.mUnk00 + add00, 1.0f);
    mUnkE8.mUnk0C = MAX(mUnkE8.mUnk0C + add0C, 1.0f);
    mUnkE8.mUnk04 = MAX(mUnkE8.mUnk04 + add04, 1.0f);
    if (mOwner->mType != 2) {
        mUnkE8.mUnk84 = MIN(mUnkE8.mUnk84, 99999);
        mUnkE8.mUnk08 = MIN(mUnkE8.mUnk08, 9999.0f);
        mUnkE8.mUnk00 = MIN(mUnkE8.mUnk00, 9999.0f);
        mUnkE8.mUnk0C = MIN(mUnkE8.mUnk0C, 9999.0f);
        mUnkE8.mUnk04 = MIN(mUnkE8.mUnk04, 9999.0f);
        mUnkE8.mUnk94 = MIN(mUnkE8.mUnk94, 9999);
    }
    if (FindBuffSP(70) != 0) {
        mUnkE8.mUnk98 = MIN(MAX(mUnkE8.mUnk98 + CalcBuffSPTotal(70, -1), 1), 5);
        mUnk224 = MIN(mUnk224, mUnkE8.mUnk98);
    }
    if (fn_80267B30()) {
        mUnkE8.mUnk08 -= mUnkE8.mUnk08 * mUnk428;
        mUnkE8.mUnk0C -= mUnkE8.mUnk0C * mUnk428;
    }
    mHP = MIN(mHP, mUnkE8.mUnk84);
    mUnk14 = 0;
    UpdateWeaponCondition();
}

// 0x8012C6D4
void CharaStatus::fn_8012C6D4(CharaParamBase* param, int level, int levelOffset, int curveId) {
    param->mUnk78 = MAX(1, level);
    int curveLevel = MAX(1, level + levelOffset);
    if (mOwner == 0 || mOwner->mType != 2) {
        param->mUnk78 = MIN(99, MAX(1, level));
        curveLevel = MIN(99, MAX(1, level + levelOffset));
    }
    if (lbl_8087F610 == 0 && mOwner != 0 && mOwner->mType == 2) {
        if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(283) == 0) {
            param->mUnk78 = MIN(69, MAX(1, level));
            curveLevel = MIN(69, MAX(1, level + levelOffset));
        } else {
            param->mUnk78 = MIN(999, MAX(1, level));
            curveLevel = MIN(999, MAX(1, level + levelOffset));
        }
    }
    db::GrowthCurve* curve = db::GetGrowthCurve(curveId);
    if (curve == 0) {
        return;
    }
    if (lbl_8087F610 != 0) {
        int limit = 60;
        if (mOwner != 0 && mOwner->mType == 2) {
            limit = 120;
        }
        if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(283) > 0) {
            limit = 120;
        }
        int over = MAX(0, curveLevel - limit);
        curveLevel = MIN(curveLevel, limit);
        param->mUnk84 = MAX(1, (int)curve->mUnk40.Calculate(curveLevel)) + over * 50;
        param->mUnk00 = MAX(1.0f, curve->mUnk04.Calculate(curveLevel)) + over * 3;
        param->mUnk08 = MAX(1.0f, curve->mUnk1C.Calculate(curveLevel)) + over * 3;
        param->mUnk04 = MAX(1.0f, curve->mUnk10.Calculate(curveLevel)) + over * 3;
        param->mUnk0C = MAX(1.0f, curve->mUnk28.Calculate(curveLevel)) + over * 3;
        param->mUnk94 = MAX(1, (int)curve->mUnk34.Calculate(curveLevel)) + over * 3;
    } else {
        param->mUnk84 = MAX(1, (int)curve->mUnk40.Calculate(curveLevel));
        param->mUnk00 = MAX(1.0f, curve->mUnk04.Calculate(curveLevel));
        param->mUnk08 = MAX(1.0f, curve->mUnk1C.Calculate(curveLevel));
        param->mUnk04 = MAX(1.0f, curve->mUnk10.Calculate(curveLevel));
        param->mUnk0C = MAX(1.0f, curve->mUnk28.Calculate(curveLevel));
        param->mUnk94 = MAX(1, (int)curve->mUnk34.Calculate(curveLevel));
    }
}


// 0x8012CE4C
void CharaStatus::fn_8012CE4C(int playerType) {
    const PlayerSkillParam* param = fn_80219160(playerType, mUnk28.mUnk78);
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
                        GameTask::Order()->GetGlobalFlag(283) == 0 && Config::instance_->mUnk194 == 0) {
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
void CharaStatus::fn_8012D180() {
    int type = db::GetPlayerTypeFromCharaId(mOwner->mCharaId);
    if (0 > type || type >= 7) {
        return;
    }
    const PlayerSkillParam* param = fn_80219160(type, mUnk28.mUnk78);
    if (param == 0) {
        return;
    }
    if (lbl_8087F610 != 0) {
        return;
    }
    fn_8012CE4C(type);
    int ids[6];
    const db::Skill* skills[6];
    AiTarget* targets[6];
    for (int i = 0; i < 6; i++) {
        ids[i] = fn_8021AF98(param->mSkills[i]);
        skills[i] = fn_8021AFF4(param->mSkills[i]);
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
void CharaStatus::fn_8012D628(ParamCommon* param, const ParamCommon* add) {
    if (add == 0) {
        return;
    }
    param->mUnk00 += add->mUnk00;
    param->mUnk04 += add->mUnk04;
    param->mUnk08 += add->mUnk08;
    param->mUnk0C += add->mUnk0C;
    param->mUnk10 *= add->mUnk10;
    param->mUnk14 *= add->mUnk14;
    param->mUnk28 += add->mUnk28;
    param->mUnk2C += add->mUnk2C;
    param->mUnk20 += add->mUnk20;
    param->mUnk24 += add->mUnk24;
    param->mUnk18 += add->mUnk18;
    param->mUnk1C += add->mUnk1C;
    param->mUnk30 += add->mUnk30;
    param->mUnk34 += add->mUnk34;
}

// 0x8012D714
void CharaStatus::fn_8012D714(ParamCommon* param, const ParamCommon* a, const ParamCommon* b) {
    if (a == 0 || b == 0) {
        return;
    }
    param->mUnk00 += (a->mUnk00 + b->mUnk00) / 2.0f;
    param->mUnk04 += (a->mUnk04 + b->mUnk04) / 2.0f;
    param->mUnk08 += (a->mUnk08 + b->mUnk08) / 2.0f;
    param->mUnk0C += (a->mUnk0C + b->mUnk0C) / 2.0f;
    param->mUnk10 *= (a->mUnk10 + b->mUnk10) / 2.0f;
    param->mUnk14 *= (a->mUnk14 + b->mUnk14) / 2.0f;
    param->mUnk28 += (a->mUnk28 + b->mUnk28) / 2.0f;
    param->mUnk2C += (a->mUnk2C + b->mUnk2C) / 2.0f;
    param->mUnk20 += (a->mUnk20 + b->mUnk20) / 2;
    param->mUnk24 += (a->mUnk24 + b->mUnk24) / 2;
    param->mUnk18 += (a->mUnk18 + b->mUnk18) / 2.0f;
    param->mUnk1C += (a->mUnk1C + b->mUnk1C) / 2.0f;
    param->mUnk30 += (a->mUnk30 + b->mUnk30) / 2;
    param->mUnk34 += (a->mUnk34 + b->mUnk34) / 2;
}

// 0x8012D8B8
void CharaStatus::ResetHpMp() {
    mHP = mUnkE8.mUnk84;
    if (mOwner != 0 && mOwner->mType == 0) {
        mMP = 0.0f;
    } else {
        mMP = mUnkE8.mUnk88;
    }
    ClearCondition(0xFFFFFFFF);
    if (mOwner != 0) {
        mOwner->ClearConditionEffect();
    }
    mUnk300 = CalcBuffSPTotal(57, -1);
    mUnk428 = 0.0f;
    mUnk244 = mHP;
    mUnk14 = 0;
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
    if ((mUnk18 & 0x8) == 0 && (mUnk18 & 0x800000) == 0) {
        if (CheckCondition(0x800) && mUnk434 < 180.0f) {
            speed = MIN(MAX(speed - 0.6f * (180.0f - mUnk434) / 180.0f, 0.05f), 1.0f);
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
void CharaStatus::fn_8012DD70() {
    if (CheckCondition(0x20)) {
        return;
    }
    mHP = 0.0f;
    if (CheckCondition(0x100)) {
        mOwner->fn_80167038();
    }
    if (CheckCondition(0x10000)) {
        mOwner->fn_80167640();
    }
    if (CheckCondition(0x40)) {
        mOwner->fn_80166544();
    }
    ClearCondition(0xFFFFFFFF);
    mUnk0C |= 0x20;
    if (mUnk300 <= 0 && mUnk224 > 0) {
        mUnk224--;
    }
    mUnk428 = 0.0f;
    mHateAttLv = 0;
    mUnk434 = 0.0f;
    mUnk438 = 0.0f;
}

// 0x8012DF7C
void CharaStatus::ApplyDamage(int a, unsigned int b, const db::SkillBase* skill) {
    int recover = 0;
    int flag8 = 0;
    int flag9 = 0;
    int show = 0;
    int time = 0;
    if (skill != 0) {
        recover = skill->mType == 2;
        time = skill->mCondition.mUnk04;
        flag8 = (skill->mUnkAC & 0x100) == 0x100;
        flag9 = (skill->mUnkAC & 0x200) == 0x200;
        show = (skill->mUnkAC & 0x200000) != 0x200000;
    }
    if (!CheckCondition(0x1000) || (skill != 0 && fn_8021A8D0(skill))) {
        if (!recover && (b & 0x20) == 0x20 && flag8) {
            mHP = 0.0f;
        } else {
            mHP -= a;
        }
        fn_801333E4();
        if (mHP <= 0.0f) {
            fn_8012DD70();
            return;
        }
    }
    int change = SetConditionChange(b, time, recover, a, flag8, flag9, show);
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
    magic = attack = skill->mUnk98[0] / 100.0f;
    if ((skill->mUnkAC & 0x20) == 0x20) {
        attack = 0.0f;
    }
    if ((skill->mUnkAC & 2) == 2) {
        magic = 0.0f;
    }
    mUnkE8.mUnk00 += mUnkE8.mUnk00 * attack;
    mUnkE8.mUnk04 += mUnkE8.mUnk04 * magic;
    float defense = skill->mUnk98[1] / 100.0f;
    mUnkE8.mUnk08 += mUnkE8.mUnk08 * defense;
    mUnkE8.mUnk0C += mUnkE8.mUnk0C * defense;
    mUnk14 |= skill->mUnkAC;
}

// 0x8012E244
void CharaStatus::fn_8012E244(const db::SkillBase* skill) {
    if (mOwner != 0 && mOwner->mUnk12A7_04) {
        AddSkillParam(skill);
        return;
    }
    if (skill->mUnk98[2] < 0.0f) {
        if (mOwner->GetParam()->CheckParamFlag(0x40000)) {
            mUnkE8.mUnk8C -= 0.0001f;
        } else if (fn_80040588(skill->mUnk74, this, 0) <= 0.0f) {
            mUnkE8.mUnk8C += skill->mUnk98[2] / 100.0f;
        }
    } else {
        mUnkE8.mUnk8C += skill->mUnk98[2] / 100.0f;
    }
    mUnkE8.mUnk90 += skill->mUnk98[3] / 100.0f;
    AddSkillParam(skill);
    int recover = 0;
    if (fn_8021A8D0(skill)) {
        recover = 1;
    }
    SetConditionChange(skill->mCondition.mUnk00, skill->mCondition.mUnk04, recover, 0, (skill->mUnkAC & 0x100) == 0x100,
                       (skill->mUnkAC & 0x200) == 0x200, (skill->mUnkAC & 0x200000) != 0x200000);
}

// 0x8012E534
bool CharaStatus::fn_8012E534() const {
    return (mUnk0C >> 12) & 1;
}

// The controls 13 and 14 keep the MP from rising. Inlined in 0x8012E540, the name is descriptive.
static inline bool IsFree(const CharaTask* chara) {
    bool free = true;
    if (chara->mCtrlMode == 6) {
        switch (chara->mUnk560) {
            case 13:
            case 14:
                free = false;
                break;
        }
    }
    return free;
}

// 0x8012E540
void CharaStatus::fn_8012E540() {
    if (!CheckCondition(0x1000) && (mUnk0C & 0x20) != 0x20 && mOwner != 0 && !mOwner->mUnk12A7_04) {
        mHP += mUnkE8.mUnk84 * mUnkE8.mUnk8C / 30.0f;
        if (mHP < 1.0f) {
            CharaTask* attacker = 0;
            const atn::static_vector<CharaTask::BufferedSkill, 8>& skills = mOwner->mBufferedSkills;
            for (const CharaTask::BufferedSkill* p = skills.begin(); p != skills.end(); p++) {
                if (fn_8021A960(p->mSkill) && p->mSkill->mUnk98[2] < 0.0f && (p->mSkill->mUnkAC & 0x20) == 0x20) {
                    attacker = p->mChara;
                    break;
                }
            }
            if (attacker != 0 && BattleTask::Order() != 0) {
                unsigned char old = 0;
                if (lbl_8087F610 != 0) {
                    old = lbl_8087F610->mUnk99BC;
                    if (!old) {
                        lbl_8087F610->mUnk99BC = 1;
                    }
                }
                BattleTask::instance_->ExecDeadDamage(attacker, mOwner, -mOwner->GetFront());
                if (lbl_8087F610 != 0) {
                    lbl_8087F610->mUnk99BC = old;
                }
            } else {
                mHP = 1.0f;
            }
        } else {
            mHP = MIN(mHP, mUnkE8.mUnk84);
        }
    }
    if (!CheckCondition(0x20) && !CheckCondition(0x4000000)) {
        if (mOwner != 0 && mOwner->mType == 0) {
            if (mOwner->mAIData.mUnkC0 != 0 && IsFree(mOwner)) {
                float rate = BattleTask::Order() != 0 ? BattleTask::instance_->fn_8010CCD0(mOwner) : 1.0f;
                if (FindBuffSP(5) != 0) {
                    rate *= 1.0f + CalcBuffSPTotal(5, -1) / 100.0f;
                }
                mMP += rate * (mUnkE8.mUnk88 * mUnkE8.mUnk90 / 30.0f);
            }
        } else {
            mMP += mUnkE8.mUnk88 * mUnkE8.mUnk90 / 30.0f;
        }
        if (mMP > mUnkE8.mUnk88) {
            mMP = mUnkE8.mUnk88;
        }
        if (mMP < 0.0f) {
            mMP = 0.0f;
        }
    }
    for (int i = 0; i < 32; i++) {
        int bit = 1 << i;
        if (CheckCondition(bit) && mUnk24C[i] > 0) {
            mUnk24C[i]--;
            if (mOwner != 0 && mOwner->mType == 0) {
                if (Config::instance_->mUnk48C.fn_8012476C(0x22) && (bit & 0x80) == bit) {
                    mUnk24C[i] -= 4;
                }
                mUnk24C[i] = MAX(mUnk24C[i], 0);
            }
            if (mUnk24C[i] == 0) {
                ClearCondition(1 << i);
                if ((bit & 1) == bit) {
                    atn::Vector3 direction(0.0f, 0.0f, -0.001f);
                    direction.Transform(atn::RotMatrixY(mOwner->mRotation.y));
                    mOwner->SetDead();
                    mOwner->StartKnockdown(direction, -1, 0);
                } else if ((bit & (1 << 31)) == bit) {
                    mOwner->StartBombDead();
                } else if ((bit & 0x80) == bit) {
                    mOwner->fn_80166A54();
                } else if ((bit & 0x400000) == bit) {
                    mOwner->fn_80168190();
                } else if ((bit & 2) == bit) {
                    mOwner->fn_80168EA0();
                } else if ((bit & 0x8000) == bit) {
                    mOwner->fn_801687D8();
                } else if ((bit & 4) == bit) {
                    mOwner->fn_80168E60();
                } else if ((bit & 0x10000) == bit) {
                    mOwner->fn_80167640();
                } else if ((bit & 0x80000) == bit) {
                    mOwner->fn_80168F3C();
                    mUnk428 = 0.0f;
                } else if ((bit & 0x400) == bit) {
                    mOwner->fn_80168F94();
                } else if ((bit & 0x2000000) == bit) {
                    if (BattleTask::Order() != 0) {
                        BattleTask::Order()->fn_80107FC8(&mOwner->mModel);
                    }
                }
            }
            if ((bit & 0x400000) == bit && mUnk24C[i] % 90 == 0) {
                Battle::ApplyResult result;
                result.mKind = 1;
                result.mAmount = MAX(mUnkE8.mUnk84 / 20, 1);
                if (mHP <= result.mAmount) {
                    result.mAmount = mHP - 1.0f;
                }
                if (result.mAmount > 0) {
                    if (BattleTask::Order() != 0) {
                        BattleTask::Order()->PopupDamage(result, mOwner->GetChantCountPos(), 0, mOwner, 0, 0);
                    }
                    if (mOwner == 0 || !mOwner->mUnk12A7_04) {
                        ApplyDamage(result.mAmount, 0, 0);
                    }
                }
            }
        }
    }
    if (SkillEffectManager::GetInstance() != 0 && !SkillEffectManager::GetInstance()->IsDeletedTask() &&
        !SkillEffectManager::GetInstance()->IsFreezeTask() && HasUnk2F4() &&
        !(mOwner->mCtrlMode == 6 && mOwner->mUnk560 == 0x84)) {
        mUnk2F4 -= atn::RenderConfig::instance_->GetFrameStep();
    }
    db::wp::BuffSP* buff = mUnk380.begin();
    while (buff != mUnk380.end()) {
        if (buff->mCount == 0) {
            mUnk380.erase(buff);
        } else if (buff->mCount > 0) {
            buff->mCount--;
            buff++;
        } else {
            buff++;
        }
    }
    if (CheckCondition(0x800)) {
        mUnk434 += atn::RenderConfig::instance_->GetFrameStep();
    } else if (mHateAttLv > 0) {
        mUnk438 -= atn::RenderConfig::instance_->GetFrameStep();
        if (mUnk438 < 0.0f) {
            mHateAttLv = 0;
        }
    }
    mUnk244 += MIN(0.005f * mHP, mHP - mUnk244);
}

// 0x8012F034
void CharaStatus::AddTension(float rate) {
    static const float sRates[5] = {0.6f, 0.8f, 1.0f, 1.2f, 1.4f};
    if (mOwner->IsMainChara()) {
        if (GetCharaSkill(mOwner, 5) == 0) {
            return;
        }
    } else if (mUnk2CC[3].mUnk00[0] <= 0) {
        return;
    }
    float before = mTension;
    rate *= mUnk2FC;
    rate *= 1.0f + CalcBuffSPTotal(0x35, -1) / 100.0f;
    if (mOwner != 0 && mOwner->mCharaId == 1) {
        rate *= sRates[MIN(4, mGrowth.mUnk54[0])];
    }
    mTension += rate;
    if (before < 1.0f && mTension >= 1.0f) {
        mOwner->fn_8017AC2C();
    }
}

// 0x8012F188
void CharaStatus::fn_8012F188(float rate) {
    if (GameTask::Order() != 0 && !GameTask::Order()->IsBattle()) {
        return;
    }
    if (mOwner == 0 || !mOwner->mUnk12A4_10) {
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
    int before = fn_8012F3D8();
    float scale = 1.0f;
    if (mOwner->HasBufferedSkill(0, 0x2000)) {
        scale *= 1.5f;
    }
    mExplosion = MIN(MAX(mExplosion + rate * scale, 0.0f), max - 0.1f);
    int after = fn_8012F3D8();
    if (before < after && after > 1 && BattleTask::Order() != 0) {
        BattleTask::instance_->fn_8010652C(mOwner);
        BattleTask::instance_->fn_801061BC(mOwner, &mOwner->mModel, after - 1);
    }
}

// 0x8012F3D8
int CharaStatus::fn_8012F3D8() const {
    if (mOwner == 0 || !mOwner->mUnk12A4_10) {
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
    unsigned int before = mUnk0C;
    if (damage > 0) {
        ClearCondition(0x10);
    }
    if (clear != 0) {
        if (permanent != 0 || (mUnk10 & condition) == 0) {
            ClearCondition(condition);
        } else {
            for (int i = 0; i < 32; i++) {
                unsigned int bit = 1 << i;
                if ((condition & bit) == bit && (mUnk10 & bit) != bit) {
                    ClearCondition(bit);
                }
            }
        }
    } else {
        SetCondition(condition, permanent);
    }
    int change = 0;
    unsigned int immune = mUnk18 | mUnk240;
    if ((before & 0x20) == 0x20 && (mUnk0C & 0x20) != 0x20) {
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
    if ((before & 0x20) != 0x20 && (mUnk0C & 0x20) == 0x20) {
        mUnk0C &= ~0x20;
        fn_8012DD70();
    }
    if ((before & 1) == 1 && (mUnk0C & 1) != 1) {
        mOwner->fn_80168048();
    } else if ((before & 1) != 1 && (mUnk0C & 1) == 1) {
        if ((immune & 1) == 0 && mOwner->GetUnk12A5_40() != 1) {
            if (a != 0) {
                SetConditionWithTime(1, 1, permanent);
            } else {
                SetConditionWithTime(1, time > 0 ? time : 900, permanent);
            }
            mOwner->fn_80167F1C();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 1);
            }
            change = 1;
        } else {
            ClearCondition(1);
            change = -1;
        }
    }
    if ((before & 0x400000) == 0x400000 && (mUnk0C & 0x400000) != 0x400000) {
        mOwner->fn_80168190();
    } else if ((before & 0x400000) != 0x400000 && (mUnk0C & 0x400000) == 0x400000) {
        if ((immune & 0x400001) == 0) {
            SetConditionWithTime(0x400000, time > 0 ? time : 900, permanent);
            mOwner->fn_80168170();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x400000);
            }
            change = 1;
        } else {
            ClearCondition(0x400000);
            change = -1;
        }
    }
    if ((before & 0x8000) == 0x8000 && (mUnk0C & 0x8000) != 0x8000) {
        mOwner->fn_801687D8();
    } else if ((before & 0x8000) != 0x8000 && (mUnk0C & 0x8000) == 0x8000) {
        if ((immune & 0x8000) == 0) {
            SetConditionWithTime(0x8000, time > 0 ? time : 300, permanent);
            mOwner->fn_80168788();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x8000);
            }
            change = 1;
        } else {
            ClearCondition(0x8000);
            change = -1;
        }
    }
    if ((before & 0x100) == 0x100 && (mUnk0C & 0x100) != 0x100) {
        mOwner->fn_80167038();
    } else if ((before & 0x100) != 0x100 && (mUnk0C & 0x100) == 0x100) {
        if ((immune & 0x100) == 0 && (mUnk0C & 0x40) != 0x40 && (mUnk0C & 0x10000) != 0x10000 &&
            (mUnk0C & 0x10) != 0x10 && !mOwner->IsPlayer()) {
            if (mOwner->GetType() == 2) {
                mOwner->fn_80166D3C(0);
                change = 1;
            } else if (mOwner->IsPlayer() || mOwner->GetType() == 3) {
                mOwner->fn_80166D3C(1);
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
    if ((before & 0x40) == 0x40 && (mUnk0C & 0x40) != 0x40) {
        mOwner->fn_80166544();
    } else if ((before & 0x40) != 0x40 && (mUnk0C & 0x40) == 0x40) {
        if ((immune & 0x40) == 0) {
            if (a != 0) {
                mOwner->fn_8016624C(1);
            } else {
                mOwner->fn_80166760();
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
    if ((before & 0x80) == 0x80 && (mUnk0C & 0x80) != 0x80) {
        mOwner->fn_80166A54();
    } else if (clear == 0 && (condition & 0x80) == 0x80) {
        if ((immune & 0x80) == 0 && (mUnk0C & 0x40) != 0x40 && (mUnk0C & 0x100) != 0x100 &&
            (mUnk0C & 0x4000) != 0x4000 &&
            (mUnk0C & 0x10000) != 0x10000 && (mUnk0C & 0x10) != 0x10) {
            SetConditionWithTime(0x80, time > 0 ? time : 150, permanent);
            if ((before & 0x80) != 0x80) {
                mOwner->fn_8016676C();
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
    if ((before & 0x10000) == 0x10000 && (mUnk0C & 0x10000) != 0x10000) {
        mOwner->fn_80167640();
    } else if ((before & 0x10000) != 0x10000 && (mUnk0C & 0x10000) == 0x10000) {
        if ((immune & 0x10000) == 0 && (mUnk0C & 0x40) != 0x40 && (mUnk0C & 0x100) != 0x100 &&
            (mUnk0C & 0x4000) != 0x4000 && (mUnk0C & 0x80) != 0x80 && (mUnk0C & 0x10) != 0x10) {
            if (mOwner->mType == 2) {
                mOwner->fn_80167344(0);
                change = 1;
            } else if (mOwner->mType == 0 || mOwner->mType == 3) {
                mOwner->fn_80167344(1);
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
    if ((before & 0x10) == 0x10 && (mUnk0C & 0x10) != 0x10) {
        if (mOwner->mCtrlMode == 6 && mOwner->mUnk560 == 0x6A) {
            mOwner->fn_80167C34();
        }
    } else if ((before & 0x10) != 0x10 && (mUnk0C & 0x10) == 0x10) {
        if ((immune & 0x10) == 0) {
            mOwner->fn_8016794C();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x10);
            }
            change = 1;
        } else {
            ClearCondition(0x10);
            change = -1;
        }
    }
    if ((before & 0x4000) == 0x4000 && (mUnk0C & 0x4000) != 0x4000) {
        mOwner->fn_801684A0();
    } else if ((before & 0x4000) != 0x4000 && (mUnk0C & 0x4000) == 0x4000) {
        if ((immune & 0x4000) == 0 && (mUnk0C & 0x40) != 0x40 && (mUnk0C & 0x100) != 0x100 &&
            (mUnk0C & 0x10000) != 0x10000 && (mUnk0C & 0x80) != 0x80 && (mUnk0C & 0x10) != 0x10) {
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x4000);
            }
            change = 1;
        } else {
            ClearCondition(0x4000);
            change = -1;
        }
    }
    if ((before & 0x20000) == 0x20000 && (mUnk0C & 0x20000) != 0x20000) {
    } else if ((before & 0x20000) != 0x20000 && (mUnk0C & 0x20000) == 0x20000) {
        if ((immune & 0x20000) == 0) {
            change = 1;
        } else {
            ClearCondition(0x20000);
            change = -1;
        }
    }
    if ((before & 4) == 4 && (mUnk0C & 4) != 4) {
        mOwner->fn_80168E60();
    } else if ((before & 4) != 4 && (mUnk0C & 4) == 4) {
        if ((immune & 4) == 0) {
            SetConditionWithTime(4, time > 0 ? time : 600, permanent);
            mOwner->fn_80168E04();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 4);
            }
            change = 1;
        } else {
            ClearCondition(4);
            change = -1;
        }
    }
    if ((before & 2) == 2 && (mUnk0C & 2) != 2) {
        mOwner->fn_80168E60();
    } else if ((before & 2) != 2 && (mUnk0C & 2) == 2) {
        if ((immune & 2) == 0) {
            SetConditionWithTime(2, time > 0 ? time : 450, permanent);
            mOwner->fn_80168E80();
            if (show != 0) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 2);
            }
            change = 1;
        } else {
            ClearCondition(2);
            change = -1;
        }
    }
    if ((before & 8) == 8 && (mUnk0C & 8) != 8) {
    } else if ((before & 8) != 8 && (mUnk0C & 8) == 8) {
        if ((immune & 8) == 0) {
            SetConditionWithTime(8, time > 0 ? time : 600, permanent);
            if (show != 0 && ((before & 0x400) == 0x400 || (mUnk0C & 0x400) != 0x400)) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 8);
            }
            change = 1;
        } else {
            ClearCondition(8);
            change = -1;
        }
    }
    if ((before & 0x200) == 0x200 && (mUnk0C & 0x200) != 0x200) {
    } else if ((before & 0x200) != 0x200 && (mUnk0C & 0x200) == 0x200) {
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
    if ((before & 0x80000) == 0x80000 && (mUnk0C & 0x80000) != 0x80000) {
        mOwner->fn_80168F3C();
    } else if ((before & 0x80000) != 0x80000 && (mUnk0C & 0x80000) == 0x80000) {
        if ((immune & 0x80000) == 0) {
            BattleTask::Order()->fn_801067D0(mOwner, &mOwner->mModel);
            SetConditionWithTime(0x80000, time > 0 ? time : 600, permanent);
            mOwner->fn_80168EC0();
            if (permanent != 0) {
                mUnk428 = 0.2f;
            } else {
                mUnk428 = 0.1f;
            }
        } else {
            ClearCondition(0x80000);
            mUnk428 = 0.0f;
        }
    }
    if ((before & 0x40000) == 0x40000 && (mUnk0C & 0x40000) != 0x40000) {
    } else if ((before & 0x40000) != 0x40000 && (mUnk0C & 0x40000) == 0x40000) {
        if ((immune & 0x40000) == 0) {
            BattleTask::Order()->fn_801067D0(mOwner, &mOwner->mModel);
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
    if ((before & 0x400) == 0x400 && (mUnk0C & 0x400) != 0x400) {
        mOwner->fn_80168F94();
    } else if ((before & 0x400) != 0x400 && (mUnk0C & 0x400) == 0x400) {
        if ((immune & 0x400) == 0) {
            SetConditionWithTime(0x400, time > 0 ? time : 600, permanent);
            mOwner->fn_80168F5C();
            if (show != 0 && ((before & 0x1000000) == 0x1000000 || (mUnk0C & 0x1000000) != 0x1000000)) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x400);
            }
            change = 1;
        } else {
            ClearCondition(0x400);
            change = -1;
        }
    }
    if ((before & 0x1000000) == 0x1000000 && (mUnk0C & 0x1000000) != 0x1000000) {
    } else if ((before & 0x1000000) != 0x1000000 && (mUnk0C & 0x1000000) == 0x1000000) {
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
    if ((before & 0x800000) == 0x800000 && (mUnk0C & 0x800000) != 0x800000) {
    } else if ((before & 0x800000) != 0x800000 && (mUnk0C & 0x800000) == 0x800000) {
        if ((immune & 0x800008) == 0) {
            SetConditionWithTime(0x800000, time > 0 ? time : 600, permanent);
            if (show != 0 && ((before & 0x1000000) == 0x1000000 || (mUnk0C & 0x1000000) != 0x1000000)) {
                BattleTask::Order()->PopupCondition(mOwner->GetCapsuleCenter(), 0x800000);
            }
            change = 1;
        } else {
            ClearCondition(0x800000);
            change = -1;
        }
    }
    if ((before & 0x2000000) == 0x2000000 && (mUnk0C & 0x2000000) != 0x2000000) {
        if (BattleTask::Order() != 0) {
            BattleTask::Order()->fn_80107FC8(&mOwner->mModel);
        }
    } else if ((before & 0x2000000) != 0x2000000 && (mUnk0C & 0x2000000) == 0x2000000) {
        if ((immune & 0x2000000) == 0) {
            if (BattleTask::Order() != 0) {
                BattleTask::Order()->fn_80107F20(&mOwner->mModel, &mOwner->mModel, mOwner->GetConditionEffScale());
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
        BattleTask::instance_->fn_80101524(position, mOwner->mRotation, before, mUnk0C, mOwner);
    }
    return change;
}

// 0x8013310C
void CharaStatus::SetCondition(unsigned int condition, int a) {
    mUnk0C |= condition;
    if (a != 0) {
        mUnk10 |= condition;
    }
}

// 0x80133130
void CharaStatus::SetConditionWithTime(unsigned int condition, int time, int a) {
    SetCondition(condition, a);
    for (int i = 0; i < 32; i++) {
        if ((condition & (1 << i)) == (1 << i)) {
            mUnk24C[i] = time;
        }
    }
}

// 0x8013322C
void CharaStatus::ClearCondition(unsigned int condition) {
    mUnk0C &= ~condition;
    mUnk10 &= ~condition;
    for (int i = 0; i < 32; i++) {
        if ((condition & (1 << i)) == (1 << i)) {
            mUnk24C[i] = 0;
        }
    }
    UpdateWeaponCondition();
}

// 0x801333A4
int CharaStatus::fn_801333A4(unsigned int condition) const {
    for (int i = 0; i < 32; i++) {
        if ((condition & (1 << i)) == (1 << i)) {
            return mUnk24C[i];
        }
    }
    return -1;
}

// 0x801333E4
void CharaStatus::fn_801333E4() {
    mHP = MIN(MAX(mHP, 0.0f), mUnkE8.mUnk84);
    mMP = MIN(MAX(mMP, 0.0f), mUnkE8.mUnk88);
}

// 0x801334CC
int CharaStatus::GetNextLevelExp(int level) {
    if (level >= 99) {
        return 0;
    }
    return 50.0f * powf(MIN(69, level), 2.0f);
}

// 0x8013354C
int CharaStatus::fn_8013354C(int exp, CharaGrowth* growth) {
    int oldLevel = mUnk28.mUnk78;
    if (oldLevel >= 99) {
        return 0;
    }
    exp += (int)(exp * CalcBuffSPTotal(44, -1) / 100.0f);
    int num = 0;
    int next = GetNextLevelExp(oldLevel);
    mGrowth.mUnk00 += exp;
    mGrowth.mUnk04 += exp;
    while (mGrowth.mUnk04 >= next) {
        if (mUnk28.mUnk78 >= 99) {
            break;
        }
        mUnk28.mUnk78++;
        mGrowth.mUnk08 += 1.0f;
        mGrowth.mUnk04 -= next;
        next = GetNextLevelExp(mUnk28.mUnk78);
        num++;
    }
    if (num > 0) {
        CalcNakedParam();
    }
    if (num > 0) {
        CharaParam before;
        fn_8012C6D4(&before, oldLevel, 0, mOwner->GetParam()->mUnkC8);
        CharaParam after;
        fn_8012C6D4(&after, mUnk28.mUnk78, 0, mOwner->GetParam()->mUnkC8);
        growth->mUnk08 = after.mUnk78 - before.mUnk78;
        growth->mUnk0C = after.mUnk84 - before.mUnk84;
        growth->mUnk10 = after.mUnk00 - before.mUnk00;
        growth->mUnk18 = after.mUnk08 - before.mUnk08;
        growth->mUnk14 = after.mUnk04 - before.mUnk04;
        growth->mUnk1C = after.mUnk0C - before.mUnk0C;
        growth->mUnk20 = after.mUnk94 - before.mUnk94;
    }
    return num;
}

// 0x80133B30
void CharaStatus::fn_80133B30(int levelOffset) {
    bool higher = levelOffset > mUnk1C;
    mUnk1C = levelOffset;
    CalcNakedParam();
    CalcBaseParam();
    if (!higher) {
        mHP = MIN(mHP, mUnkE8.mUnk84);
    }
}

// 0x80133BD8
int CharaStatus::fn_80133BD8(int a) const {
    int level = mUnkE8.mUnk78;
    if (GameTask::Order() != 0 && GameTask::Order()->mChapter != 0) {
        level = GameTask::Order()->mChapter->mUnk54;
        level += mUnkE8.mUnk7C;
        level += GameTask::Order()->fn_80375B78(true);
    }
    if (db::GetGrowthCurve(mOwner->GetParam()->mUnkC8) != 0) {
        if (mOwner->mUnk12A5_40 == 1 || mOwner->GetParam()->CheckParamFlag(0x20000)) {
            level += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAddBoss;
        } else {
            level += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAdd;
        }
    }
    level += (int)mGrowth.mUnk08;
    if (lbl_8087F610 == 0 || a != 0) {
        const LevelEntry* entry = FindLevelEntry(mOwner->mCharaId);
        if (entry != 0) {
            if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(283) == 0) {
                level = entry->mLevel0;
            } else {
                level = entry->mLevel1;
            }
        }
    }
    if (lbl_8087F610 == 0 && mOwner != 0 && mOwner->mType == 2) {
        if (GameTask::Order() != 0 && GameTask::Order()->GetGlobalFlag(283) == 0) {
            level = MIN(69, MAX(1, level));
        } else {
            level = MIN(999, MAX(1, level));
        }
    }
    return MAX(1, level);
}

// 0x80133E24
void CharaStatus::RemoveWeaponSP(int id, int a) {
    db::wp::SP* sp = mUnk304.begin();
    while (sp != mUnk304.end()) {
        if ((a < 0 || sp->mUnk08 == a) && (id < 0 || sp->mUnk00 == id)) {
            mUnk304.erase(sp);
        } else {
            sp++;
        }
    }
}

// 0x80133EE8
db::wp::SP* CharaStatus::FindWeaponSP(int id) {
    for (unsigned int i = 0; i < mUnk304.size(); i++) {
        db::wp::SP& sp = mUnk304[i];
        if (sp.mUnk00 == id) {
            return &sp;
        }
    }
    return 0;
}

// 0x80133F18
int CharaStatus::CalcWeaponSPTotal(int id, int a) const {
    int sum = 0;
    for (unsigned int i = 0; i < mUnk304.size(); i++) {
        const db::wp::SP& sp = mUnk304[i];
        if ((id < 0 || sp.mUnk00 == id) && (a < 0 || sp.mUnk08 == a)) {
            sum += sp.mUnk04;
        }
    }
    return sum;
}

// 0x80133F6C
int CharaStatus::GetWeaponSPNum(int id, int a) const {
    int count = 0;
    for (unsigned int i = 0; i < mUnk304.size(); i++) {
        const db::wp::SP& sp = mUnk304[i];
        if ((id < 0 || sp.mUnk00 == id) && (a < 0 || sp.mUnk08 == a)) {
            count++;
        }
    }
    return count;
}

// Element of mUnk380 with this id and mUnk04 or null (inlined, the name is descriptive).
inline db::wp::BuffSP* CharaStatus::FindBuff(int id, unsigned int a) {
    for (unsigned int i = 0; i < mUnk380.size(); i++) {
        db::wp::BuffSP& buff = mUnk380[i];
        if (buff.mUnk00->mUnk00 == id && buff.mUnk04 == a) {
            return &buff;
        }
    }
    return 0;
}

// 0x80133FBC
void CharaStatus::AddBuffSP(const db::wp::BuffSP& buff, int merge) {
    if (merge != 0) {
        db::wp::BuffSP* found = FindBuff(buff.mUnk00->mUnk00, buff.mUnk04);
        if (found != 0) {
            found->mCount = buff.mCount;
            return;
        }
    }
    if (!mUnk380.full()) {
        mUnk380.push_back(buff);
    }
}

// 0x8013407C
void CharaStatus::fn_8013407C() {
    if (mOwner == 0) {
        return;
    }
    db::wp::BuffSP* buff = mUnk380.begin();
    while (buff != mUnk380.end()) {
        if (buff->mUnk08 == mOwner) {
            mUnk380.erase(buff);
        } else {
            buff++;
        }
    }
}

// 0x80134134
const db::wp::BuffSP* CharaStatus::FindBuffSP(int id) const {
    for (unsigned int i = 0; i < mUnk380.size(); i++) {
        const db::wp::BuffSP& buff = mUnk380[i];
        if (buff.mUnk00->mUnk00 == id) {
            return &buff;
        }
    }
    return 0;
}

// 0x80134168
int CharaStatus::CalcBuffSPTotal(int id, int a) const {
    int sum = 0;
    for (unsigned int i = 0; i < mUnk380.size(); i++) {
        const db::wp::BuffSP& buff = mUnk380[i];
        if (buff.mUnk00->mUnk00 == id && (a < 0 || buff.mUnk00->mUnk08 == a)) {
            sum += buff.mUnk00->mUnk04;
        }
    }
    return sum;
}

// 0x801341B8
int CharaStatus::fn_801341B8(int id, int a) const {
    int sum = 0;
    for (unsigned int i = 0; i < mUnk380.size(); i++) {
        const db::wp::BuffSP& buff = mUnk380[i];
        if (buff.mUnk00->mUnk00 == id && (a < 0 || buff.mUnk00->mUnk08 == a)) {
            sum += buff.mUnk00->mUnk10;
        }
    }
    return sum;
}

// 0x80134208
bool CharaStatus::fn_80134208() const {
    return mOwner->GetParam()->mUnk122 == 1 || mOwner->GetParam()->mUnk122 == 0;
}

// 0x80134234
bool CharaStatus::fn_80134234() const {
    return mOwner->GetParam()->mUnk11C == 2;
}

// 0x80134250
bool CharaStatus::fn_80134250() const {
    return mOwner->GetParam()->mUnk122 == 4;
}

// 0x80134270
bool CharaStatus::fn_80134270() const {
    return mOwner->GetParam()->mUnk122 == 2;
}

// 0x80134290
bool CharaStatus::fn_80134290() const {
    return mOwner->GetParam()->mUnk122 == 3;
}

// 0x801342B0
bool CharaStatus::fn_801342B0() const {
    return mOwner->GetParam()->mUnk122 == 3;
}

// 0x801342D0
void CharaStatus::fn_801342D0(const db::Item* item, int a) {
    float value = 0.0f;
    int kind = item->mDoping.mUnk00;
    float add = item->mDoping.mUnk04;
    if (1 <= kind && kind <= 7) {
        value = add;
        kind = a;
    } else if (8 <= kind && kind <= 10) {
        if (db::GetSkillGrowth(a) != 0) {
            value = add;
        }
    } else if (kind == 11) {
        value = add;
    }
    int message = -1;
    switch (kind) {
        case 1:
            mGrowth.mUnk10 += value;
            mUnk28.mUnk00 += value;
            mUnkE8.mUnk00 += value;
            message = 24;
            break;
        case 2:
            mGrowth.mUnk18 += value;
            mUnk28.mUnk08 += value;
            mUnkE8.mUnk08 += value;
            message = 25;
            break;
        case 3:
            mGrowth.mUnk14 += value;
            mUnk28.mUnk04 += value;
            mUnkE8.mUnk04 += value;
            message = 26;
            break;
        case 4:
            mGrowth.mUnk1C += value;
            mUnk28.mUnk0C += value;
            mUnkE8.mUnk0C += value;
            message = 27;
            break;
        case 5:
            mGrowth.mUnk20 += (int)value;
            mUnk28.mUnk94 += (int)value;
            mUnkE8.mUnk94 += (int)value;
            message = 28;
            break;
        case 6:
            mGrowth.mUnk0C += value;
            mUnk28.mUnk84 += (int)value;
            mUnkE8.mUnk84 += (int)value;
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
void CharaStatus::fn_8013459C() {
    if (Config::instance_->mPlayer.mLvBonusEnemyRandOfs == 0) {
        return;
    }
    bool enable = false;
    if (GameTask::Order() != 0 && GameTask::Order()->mUnk5694 != 0) {
        enable = true;
    }
    if (enable) {
        int value = rand() % 100;
        for (int i = 0; i < 6; i++) {
            if (value < sLevelRates[i][0]) {
                mUnk424 = sLevelRates[i][1];
                break;
            }
        }
    } else {
        mUnk424 = 0;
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
    return (mGrowth.mUnk44[no / 32] & bit) == bit;
}

// 0x80134724
void CharaStatus::fn_80134724(int add) {
    mHateAttLv = MIN(MAX(mHateAttLv + add, 0), 4);
    mUnk434 = 0.0f;
    if (mHateAttLv > 0) {
        mUnk438 = 150.0f;
    }
}

// 0x80134774
void CharaStatus::fn_80134774(int no, int on) {
    if (no < 0) {
        return;
    }
    if (no >= 4) {
        return;
    }
    if (on != 0) {
        mUnk230 |= 1 << no;
    } else {
        mUnk230 &= ~(1 << no);
    }
}

// 0x801347C8
bool CharaStatus::fn_801347C8(int no) const {
    if (0 <= no) {
        if (no < 4) {
            int bit = 1 << no;
            return (mUnk230 & bit) == bit;
        }
    }
    return false;
}

// 0x80134800
CharaParamBase CharaStatus::fn_80134800(int playerType, int kind0, int slot0, int number0, int kind1, int slot1,
                                        int number1) {
    CharaParamBase param;
    const CharaParam* base = fn_8020A888(playerType);
    if (base == 0) {
        return param;
    }
    param = *base;
    fn_8012C6D4(&param, param.mUnk78 + (int)mGrowth.mUnk08, mUnk1C - (CheckCondition(0x400) ? 3 : 0), base->mUnkC8);
    param.mUnk84 += (int)mGrowth.mUnk0C;
    param.mUnk00 += mGrowth.mUnk10;
    param.mUnk04 += mGrowth.mUnk14;
    param.mUnk08 += mGrowth.mUnk18;
    param.mUnk0C += mGrowth.mUnk1C;
    param.mUnk94 += mGrowth.mUnk20;
    param.mUnk78 = MAX(1, param.mUnk78 + mUnk1C - (CheckCondition(0x400) ? 3 : 0));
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
        fn_8012D714(&param, arms0, arms1);
    } else {
        int weapon = equipment.mWeapon[0].mNumber;
        if (kind0 == 1 && slot0 == 0) {
            weapon = number0;
        }
        if (kind1 == 1 && slot1 == 0) {
            weapon = number1;
        }
        fn_8012D628(&param, GetArmsParam(0, weapon));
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
            fn_8012D628(&param, db::GetEquipParam(i, armor));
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
                const db::wp::SP& sp = arms->mUnkC4[j];
                if (sp.mUnk00 == 32 && sp.mUnk08 == 1) {
                    rate00 += 0.01f * sp.mUnk04;
                    rate04 += 0.01f * sp.mUnk04;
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
                const db::wp::SP& sp = equip->mUnkE4[j];
                if (sp.mUnk00 == 36 && sp.mUnk08 == 1) {
                    rate08 += 0.01f * sp.mUnk04;
                    rate0C += 0.01f * sp.mUnk04;
                }
                if (sp.mUnk00 == 58 && sp.mUnk08 == 1) {
                    rate84 += 0.01f * sp.mUnk04;
                }
            }
        }
    }
    rate08 *= param.mUnk08;
    rate0C *= param.mUnk0C;
    rate00 *= param.mUnk00;
    rate04 *= param.mUnk04;
    param.mUnk84 += (int)(param.mUnk84 * rate84);
    param.mUnk84 = MIN(MAX(param.mUnk84, 1), 99999);
    param.mUnk08 = MIN(MAX(param.mUnk08 + rate08, 1.0f), 9999.0f);
    param.mUnk00 = MIN(MAX(param.mUnk00 + rate00, 1.0f), 9999.0f);
    param.mUnk0C = MIN(MAX(param.mUnk0C + rate0C, 1.0f), 9999.0f);
    param.mUnk04 = MIN(MAX(param.mUnk04 + rate04, 1.0f), 9999.0f);
    param.mUnk94 = MIN(MAX(param.mUnk94, 1.0f), 9999.0f);
    param.mUnk84 = MIN(param.mUnk84, 99999);
    param.mUnk08 = MIN(param.mUnk08, 9999.0f);
    param.mUnk00 = MIN(param.mUnk00, 9999.0f);
    param.mUnk0C = MIN(param.mUnk0C, 9999.0f);
    param.mUnk04 = MIN(param.mUnk04, 9999.0f);
    param.mUnk94 = MIN(param.mUnk94, 9999);
    return param;
}
