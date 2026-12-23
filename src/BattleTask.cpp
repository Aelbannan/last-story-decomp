#include "BattleTask.h"

#include <stdlib.h>

#include "CharaTask.h"
#include "GameTask.h"
#include "MP/Manager2.h"
#include "MemoryTag.h"
#include "atn/EffectManager.h"
#include "db/Database.h"

BattleTask* BattleTask::instance_;

// 0x800F13BC
BattleTask* BattleTask::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) BattleTask(parent);
    }
    return instance_;
}

// 0x800F8548
int BattleTask::GetHitId() {
    int id = mHitId++;
    if (mHitId > 100000) {
        mHitId = 0;
    }
    return id;
}

// 0x80100BB8
int BattleTask::fn_80100BB8() {
    return 0;
}

// 0x801021B4
void BattleTask::fn_801021B4(Unk3E2E8* arg1, int arg2, int arg3) {
    mUnk3E2E8 = arg1;
    mUnk3E2E0 = 0;
    mUnk3E2E4 = 0;
    mUnk3E2EC = arg3;
    mUnk3E2F0 = arg2;
    if (arg1 != 0) {
        if ((arg1->mFlags & 2) == 2) {
            mUnk3E2E0 = arg1->mUnk0C;
        } else if ((arg1->mFlags & 8) == 8) {
            mUnk3E2E4 = arg1->mUnk0C;
        }
    }
}

// 0x80102890
int BattleTask::GetCharaIndex(const CharaTask* chara) {
    if (chara == 0) {
        return -1;
    }
    for (int i = 0; i < mCharaNum; i++) {
        if (mHate[i].mChara == chara) {
            return i;
        }
    }
    return -1;
}

// 0x801028E4
void BattleTask::fn_801028E4(const CharaTask* chara, const CharaTask* target, int hate) {
    int index = GetCharaIndex(chara);
    int targetIndex = GetCharaIndex(target);
    if (targetIndex < 0) {
        return;
    }
    if (index >= 0) {
        mHate[index].mHate[targetIndex] = hate;
    } else {
        for (int i = 0; i < CHARA_MAX; i++) {
            mHate[i].mHate[targetIndex] = hate;
        }
    }
}

// 0x8010337C
void BattleTask::fn_8010337C(const CharaTask* chara, const CharaTask* target) {
    int index = GetCharaIndex(chara);
    int targetIndex = GetCharaIndex(target);
    if (targetIndex < 0) {
        return;
    }
    if (index >= 0) {
        mHate[index].mUnk6E4[targetIndex] = 0.0f;
    } else {
        for (int i = 0; i < mCharaNum; i++) {
            mHate[i].mUnk6E4[targetIndex] = 0.0f;
        }
    }
}

// 0x80103F60
BattleTask::HateStruct* BattleTask::GetHateStruct(const CharaTask* chara) {
    int index = GetCharaIndex(chara);
    return index >= 0 ? &mHate[index] : 0;
}

// 0x80105510
void BattleTask::SetHateAttRange(int range) {
    if (range > 300) {
        if (mHateAttRange < range) {
            mHateAttRange = 9999;
        } else {
            mHateAttRange = 300;
        }
    } else if (range < 20) {
        mHateAttRange = 20;
    } else {
        mHateAttRange = range;
    }
    if (GameTask::instance_ != 0) {
        if (mHateAttRange == 9999) {
            GameTask::instance_->SetGlobalFlag(10, 1, 0);
        } else {
            GameTask::instance_->SetGlobalFlag(10, 0, 0);
        }
    }
}

// 0x801059F8
void BattleTask::fn_801059F8(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 0, 1);
}

// 0x80105B3C
void BattleTask::fn_80105B3C(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 0, 0);
}

// 0x80105F3C
void BattleTask::fn_80105F3C(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 4, 1);
}

// 0x8010607C
void BattleTask::fn_8010607C(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 3, 1);
}

// 0x8010652C
void BattleTask::fn_8010652C(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 30, 1);
}

// 0x80107574
void BattleTask::fn_80107574() {
    mUnk3E300 = 2;
}

// 0x80107850
void BattleTask::fn_80107850(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 21, 1);
}

// 0x801079B0
void BattleTask::fn_801079B0(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 23, 1);
}

// 0x80107B20
void BattleTask::fn_80107B20(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 25, 1);
}

// 0x80107BD8
void BattleTask::fn_80107BD8(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 26, 1);
}

// 0x80107CA8
void BattleTask::fn_80107CA8(const CharaTask* chara, unsigned int arg2) {
    atn::EffectManager::instance_->mUnkB8 = 2;
    atn::EffectManager::instance_->GroupClear(chara, 27, arg2);
    atn::EffectManager::instance_->mUnkB8 = 0;
}

// 0x80107D94
void BattleTask::fn_80107D94(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 28, 1);
}

// 0x80107E58
void BattleTask::fn_80107E58(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 29, 1);
}

// 0x80107F10
void BattleTask::fn_80107F10(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 30, 1);
}

// 0x80107FC8
void BattleTask::fn_80107FC8(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 31, 1);
}

// 0x80108090
BattleTask::HateStruct::HateStruct() : mUnk6D0(0), mUnk6D4(0), mUnk6D8(0) {
    mUnk6D8 = lbl_8087F610 == 0 ? 5 : 10;
    mUnk6D0 = new (MEMORY_TAG_3, "", "", 0) short[mUnk6D8];
    mUnk6D4 = new (MEMORY_TAG_3, "", "", 0) short[mUnk6D8];
    mChara = 0;
    mUnk92D = false;
    mUnk248 = 1.0f;
    mUnk92E = false;
    mUnk92F = false;
    Reset();
}

// 0x80108150
BattleTask::HateStruct::~HateStruct() {
    if (mUnk6D0 != 0) {
        delete[] mUnk6D0;
        mUnk6D0 = 0;
    }
    if (mUnk6D4 != 0) {
        delete[] mUnk6D4;
        mUnk6D4 = 0;
    }
    mUnk6D8 = 0;
}

// 0x801081D8
void BattleTask::HateStruct::Reset() {
    for (int i = 0; i < CHARA_MAX; i++) {
        mHate[i] = 0;
        mUnk128[i] = 1.0f;
        mUnk48C[i] = 0;
        mUnk5AC[i] = 0;
        mUnk36C[i] = 0;
        mUnk24C[i] = 0.0f;
        mUnk80C[i] = 0;
        mUnk6E4[i] = 0.0f;
    }
    for (int i = 0; i < mUnk6D8; i++) {
        mUnk6D0[i] = 0;
        mUnk6D4[i] = -1;
    }
    mUnk6CC = rand() / 32767.0f * 70.0f;
    mUnk6DC = 0;
    mUnk6E0 = 0;
    mUnk804 = 0;
    mUnk808 = 0;
    mUnk92F = false;
    mUnk930 = 0;
}

// 0x8010AB34
void BattleTask::fn_8010AB34() {
    AddFriendMorale(mUnk38A28);
}

// 0x8010AB94
void BattleTask::fn_8010AB94() {
    AddFriendMorale(mUnk38A2C);
}

// 0x8010ABF4
void BattleTask::fn_8010ABF4() {
    mMorale = 0.0f;
    fn_8010ACCC();
    mBaseBattlePower = mBattlePower;
    fn_8010AEF4();
}

// 0x8010AEF4
void BattleTask::fn_8010AEF4() {
    mPrevSituation = mSituation;
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_80375184()) {
        if (mBattlePower.IsBattle() && mBaseBattlePower.IsBattle() && !mBattlePower.mUnk10) {
            if ((mBaseBattlePower.mEnemyNum >= 3 && mBaseBattlePower.mEnemyHp / 2 >= mBattlePower.mEnemyHp) ||
                (mBaseBattlePower.mPlayerNum >= 2 && mBaseBattlePower.mPlayerHp * 2 <= mBattlePower.mPlayerHp)) {
                mSituation = SITUATION_ADVANTAGE;
                mBaseBattlePower = mBattlePower;
            } else if ((mBaseBattlePower.mPlayerNum >= 3 &&
                        mBaseBattlePower.mPlayerHp / 2 >= mBattlePower.mPlayerHp) ||
                       (mBaseBattlePower.mEnemyNum >= 2 && mBaseBattlePower.mEnemyHp * 2 <= mBattlePower.mEnemyHp)) {
                mSituation = SITUATION_DISADVANTAGE;
                mBaseBattlePower = mBattlePower;
            }
            if (!mBaseBattlePower.IsBattle() && mBattlePower.IsBattle()) {
                mBaseBattlePower = mBattlePower;
            }
        }
    } else {
        mSituation = SITUATION_NONE;
        if (mBaseBattlePower.IsBattle()) {
            mBaseBattlePower.Clear();
        }
    }
}

// 0x8010CA24
float BattleTask::fn_8010CA24() {
    return 2.4f;
}

// 0x8010CA2C
float BattleTask::fn_8010CA2C() {
    return 0.15f;
}

// 0x8010CA34
float BattleTask::fn_8010CA34() {
    return 1.5f;
}

// 0x8010CCD0
float BattleTask::fn_8010CCD0() {
    return 0.75f;
}

// 0x8010D770
bool BattleTask::fn_8010D770(const db::Skill* skill) {
    if (skill != 0 && (skill->mId == 0xCC || skill->mId == 0xD1 || skill->mId == 0xD5 ||
                       skill->mId == 0x5BC || skill->mId == 0x658)) {
        return true;
    }
    return false;
}

// 0x8010D7B4
bool BattleTask::fn_8010D7B4(const db::Skill* skill) {
    if (skill == 0) {
        return false;
    }
    if (skill->mId == 0x136 || skill->mId == 0x139 || skill->mId == 0x13C || skill->mId == 0x146 ||
        skill->mId == 0x15A || skill->mId == 9004) {
        return true;
    }
    return false;
}
