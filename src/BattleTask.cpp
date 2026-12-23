#include "BattleTask.h"

#include <stdlib.h>
#include <string.h>

#include "CharaTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "LogMessageTask.h"
#include "MP/Manager2.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SetConfig.h"
#include "atn/ColliBase.h"
#include "atn/EffectManager.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Database.h"
#include "db/EquipParam.h"
#include "db/Growth.h"
#include "db/Item.h"
#include "db/Skill.h"
#include "macros.h"

class PopupTask;

extern "C" {
// Effects and sound of an entry of the table at 0x8087F030, by the number of the entry. Null if there is none.
const atn::EfpFile* fn_800EFBC4(int id);
const atn::EfpFile* fn_800EFDA0(int id);
const char* fn_800EFE3C(int id);
int fn_8021BE98(wchar_t* name, const db::wp::SP* sp);  // text of a special effect of a weapon; 0 without one
void fn_8054D798(PopupTask* task, int type, const wchar_t* text, const atn::Vector3& position, int a,
                 unsigned int flags, int c, bool d, const CharaTask* attacker, const CharaTask* target, int g, int h, int i);
}

extern PopupTask* lbl_8087F8A8;  // the instance (0x8054A6EC)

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

// 0x800FDE60
int BattleTask::fn_800FDE60(CharaTask* attacker, CharaTask* target, const atn::Vector3& direction) {
    mAttackInfo.fn_800E2A24();
    mAttackInfo.mAttacker = attacker;
    mAttackInfo.mTarget = target;
    mAttackInfo.mSkill = db::GetSkill(10000);
    mAttackInfo.mUnk28 = direction;
    mAttackInfo.mUnk44 = 3;
    mAttackInfo.mUnk48 = 0;
    mAttackInfo.mUnk4C = 0;
    mAttackInfo.mUnk0C |= 0x10000;
    return fn_800FDF14(mAttackInfo);
}

// 0x80100BB8
int BattleTask::fn_80100BB8() {
    return 0;
}

// 0x801010A0
Bullet* BattleTask::fn_801010A0() {
    for (int i = 0; i < BULLET_MAX; i++) {
        if (!mBullet[i].IsUsed()) {
            return &mBullet[i];
        }
    }
    return 0;
}

// 0x801010E8
HomingBullet* BattleTask::fn_801010E8() {
    for (int i = 0; i < HOMING_BULLET_MAX; i++) {
        if (!mHomingBullet[i].IsUsed()) {
            return &mHomingBullet[i];
        }
    }
    return 0;
}

// 0x80101138
void BattleTask::fn_80101138() {
    for (unsigned int i = 0; i < BULLET_MAX; i++) {
        if (mBullet[i].IsUsed()) {
            mBullet[i].vfunc3(0);
        }
    }
}

// 0x801011B8
void BattleTask::fn_801011B8() {
    for (unsigned int i = 0; i < BULLET_MAX; i++) {
        if (mBullet[i].IsUsed()) {
            mBullet[i].vfunc1(0, 1);
        }
    }
    for (unsigned int i = 0; i < HOMING_BULLET_MAX; i++) {
        if (mHomingBullet[i].IsUsed()) {
            mHomingBullet[i].vfunc1(0, 1);
        }
    }
}

// 0x8010129C
void BattleTask::fn_8010129C() {
    for (unsigned int i = 0; i < BULLET_MAX; i++) {
        mBullet[i].vfunc4();
    }
    for (unsigned int i = 0; i < HOMING_BULLET_MAX; i++) {
        mHomingBullet[i].vfunc4();
    }
}

// 0x80101434
void BattleTask::fn_80101434(const atn::Vector3& position, const atn::Vector3& rotation, int type, int size) {
    if (type <= 0 || size < 0) {
        return;
    }
    bool isSmall = size <= 2u;
    fn_80232B7C(this, 0);
    if (isSmall) {
        atn::EffectManager::instance_->mUnkC4 = 1;
    }
    atn::EffectManager::instance_->PlayEx(&mUnk363F0[type - 1][size], -1, 0, 0, &position, &rotation, 1.0f, 0, 0, -1, 1);
    if (isSmall) {
        atn::EffectManager::instance_->mUnkC4 = 0;
    }
}

// 0x80101524
void BattleTask::fn_80101524(const atn::Vector3& position, const atn::Vector3& rotation, unsigned int condition,
                             unsigned int oldCondition, const CharaTask* chara) {
    if (oldCondition & 0x20) {
        return;
    }
    unsigned int changed = condition ^ oldCondition;
    unsigned int ended = oldCondition & changed;
    unsigned int started = condition & changed;
    ended &= ~0x201820;
    started &= ~0x201820;
    if (ended != 0 || started != 0) {
        if (ended & 0x1) {
            fn_80232B7C(this, 0);
            atn::EffectManager::instance_->PlayEx(&mUnk36594[0], -1, 0, 0, &position, &rotation, 1.0f, 0, 0, -1, 1);
        }
        if (ended & 0x400000) {
            fn_80232B7C(this, 0);
            atn::EffectManager::instance_->PlayEx(&mUnk36594[1], -1, 0, 0, &position, &rotation, 1.0f, 0, 0, -1, 1);
        }
        if (ended & 0x40) {
            fn_80232B7C(this, 0);
            atn::EffectManager::instance_->PlayEx(&mUnk36594[2], -1, 0, 0, &position, &rotation, 1.0f, 0, 0, -1, 1);
        }
        if ((ended & 0x1800000) && chara != 0) {
            fn_80232B7C(this, 0);
            atn::EffectManager::instance_->PlayEfp((ended & 0x80000) ? mUnk365C4 : mUnk365B8, &chara->mModel, 1.0f);
        }
        ended &= ~0x1A01820;
        started &= ~0x1A01820;
        if (ended & 1) {
            atn::SE::Play("SE_BTCOM_113", position, 1.0f, 0, -1);
        } else if (ended & 0x400000) {
            atn::SE::Play("SE_BTCOM_086", position, 1.0f, 0, -1);
        } else if (ended & 0x8000) {
            atn::SE::Play("SE_BTCOM_111", position, 1.0f, 0, -1);
        } else if (ended != 0) {
            atn::SE::Play("SE_BTCOM_073", position, 1.0f, 0, -1);
        }
        if (started & 0x400001) {
            atn::SE::Play("SE_BTCOM_087", position, 1.0f, 0, -1);
        } else if (started & 0x40) {
            atn::SE::Play("SE_BTCOM_072", position, 1.0f, 0, -1);
        } else if (started != 0) {
            atn::SE::Play("SE_BTCOM_074", position, 1.0f, 0, -1);
        }
    }
}

// 0x801021B4
void BattleTask::fn_801021B4(atn::ColliBase* arg1, int arg2, int arg3) {
    mUnk3E2E8 = arg1;
    mUnk3E2E0 = 0;
    mUnk3E2E4 = 0;
    mUnk3E2EC = arg3;
    mUnk3E2F0 = arg2;
    if (arg1 != 0) {
        if ((arg1->GetFlags() & 2) == 2) {
            mUnk3E2E0 = arg1->GetOwner();
        } else if ((arg1->GetFlags() & 8) == 8) {
            mUnk3E2E4 = arg1->GetOwner();
        }
    }
}

// 0x801027A4
void BattleTask::fn_801027A4(CharaTask* chara) {
    if (GetCharaIndex(chara) < 0) {
        mHate[mCharaNum].mChara = chara;
        mCharaNum++;
    }
}

// 0x80102824
void BattleTask::fn_80102824(const CharaTask* chara, CharaTask* newChara) {
    int index = GetCharaIndex(chara);
    if (index >= 0) {
        mHate[index].mChara = newChara;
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

// 0x80103484
int BattleTask::fn_80103484(const CharaTask* chara, const CharaTask* target) {
    int index = GetCharaIndex(chara);
    int targetIndex = GetCharaIndex(target);
    if (targetIndex < 0) {
        return -1;
    }
    if (index >= 0) {
        HateStruct* hate = &mHate[index];
        if ((hate->mChara->GetFlags() & 1) == 1) {
            return -1;
        }
        return hate->fn_801083D8(targetIndex);
    }
    int sum = 0;
    int num = 0;
    for (int i = 0; i < mCharaNum; i++) {
        HateStruct* hate = &mHate[i];
        if ((hate->mChara->GetFlags() & 1) != 1) {
            sum += hate->fn_801083D8(targetIndex);
            num++;
        }
    }
    return num > 0 ? sum / num : -1;
}

// 0x80103E60
void BattleTask::fn_80103E60(CharaTask* target) {
    if (target == 0) {
        return;
    }
    int num = 0;
    for (int i = 0; i < mCharaNum; i++) {
        const HateStruct* hate = &mHate[i];
        if (hate->mChara == 0) {
            continue;
        }
        const CharaTask* chara = hate->mChara;
        if (chara->IsUnkD() && (chara->mUnk54C & 0x2000) != 0x2000 &&
            (chara->mType == 0 || chara->mAIData.mUnk00 != 0) && chara->mAIData.mTarget == target) {
            num++;
        }
    }
    target->mUnk102C = num;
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

// 0x801058F8
void BattleTask::fn_801058F8() {
    fn_80103FD4();
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        fn_80103600(player);
    }
}

// 0x80105950
void BattleTask::fn_80105950(const CharaTask* chara, const atn::ModelBase* model) {
    fn_80232B7C(chara, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk363C0, model, 1.0f);
}

// 0x801059F8
void BattleTask::fn_801059F8(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 0, 1);
}

// 0x80105A08
void BattleTask::fn_80105A08(const CharaTask* chara, const atn::ModelBase* model) {
    fn_80232B7C(chara, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk363CC, model, 1.0f);
}

// 0x80105AB0
void BattleTask::fn_80105AB0(const CharaTask* chara, const atn::ModelBase* model, const atn::Color& color) {
    fn_80232B7C(chara, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk363D8, model, 0, lbl_807C7030, lbl_807C7030, 1.0f, color, -1, -1, 1);
}

// 0x80105B3C
void BattleTask::fn_80105B3C(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 0, 0);
}

// 0x80105B4C
void BattleTask::fn_80105B4C(const CharaTask* chara, const atn::ModelBase* model, const atn::Color& color) {
    fn_80232B7C(chara, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk363E4, model, 0, lbl_807C7030, lbl_807C7030, 1.0f, color, -1, -1, 1);
}

// 0x80105BD8
void BattleTask::fn_80105BD8(const atn::ModelBase* model) {
    atn::EffectManager::instance_->mUnkC4 = 1;
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk364EC, model, 1.0f);
    atn::EffectManager::instance_->mUnkC4 = 0;
}

// 0x80105C9C
void BattleTask::fn_80105C9C(const CharaTask* chara, const atn::ModelBase* model) {
    fn_80232B7C(chara, 3);
    if (db::GetPlayerTypeFromCharaId(chara->mCharaId) == 2) {
        atn::EffectManager::instance_->PlayEfp(mUnk38B00, model, 1.0f);
    } else {
        atn::EffectManager::instance_->PlayEfp(mUnk38AF4, model, 1.0f);
    }
}

// 0x80105DCC
void BattleTask::fn_80105DCC(const CharaTask* chara, const atn::ModelBase* model, int no) {
    fn_80232B7C(chara, 4);
    if (db::GetPlayerTypeFromCharaId(chara->mCharaId) == 2) {
        atn::EffectManager::instance_->PlayEfp(mUnk38B30, model, 1.0f);
    } else {
        atn::EffectManager::instance_->PlayEfp(mUnk38B0C[MIN(MAX(no, 0), sizeof(mUnk38B0C) / sizeof(mUnk38B0C[0]))], model, 1.0f);
    }
}

// 0x80105F3C
void BattleTask::fn_80105F3C(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 4, 1);
}

// 0x80105F4C
void BattleTask::fn_80105F4C(const CharaTask* chara, const atn::ModelBase* model) {
    fn_80232B7C(chara, 3);
    if (db::GetPlayerTypeFromCharaId(chara->mCharaId) == 2) {
        atn::EffectManager::instance_->PlayEfp(mUnk38B48, model, 1.0f);
    } else {
        atn::EffectManager::instance_->PlayEfp(mUnk38B3C, model, 1.0f);
    }
}

// 0x8010607C
void BattleTask::fn_8010607C(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 3, 1);
}

// 0x8010608C
void BattleTask::fn_8010608C(const CharaTask* chara, const atn::ModelBase* model) {
    fn_80232B7C(chara, 3);
    if (db::GetPlayerTypeFromCharaId(chara->mCharaId) == 2) {
        atn::EffectManager::instance_->PlayEfp(mUnk38B60, model, 1.0f);
    } else {
        atn::EffectManager::instance_->PlayEfp(mUnk38B54, model, 1.0f);
    }
}

// 0x8010652C
void BattleTask::fn_8010652C(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 30, 1);
}

// 0x8010653C
void BattleTask::fn_8010653C(const CharaTask* chara, const atn::ModelBase* model) {
    fn_80232B7C(chara, 6);
    atn::EffectManager::instance_->PlayEfp(mUnk38C50, model, 1.0f);
}

// 0x801065E4
void BattleTask::fn_801065E4(const CharaTask* chara) {
    atn::EffectManager::instance_->GroupClear(chara, 6, 1);
}

// 0x801065F4
void BattleTask::fn_801065F4(const CharaTask* chara, const atn::ModelBase* model, const atn::Color& color) {
    fn_80232B7C(chara, 7);
    atn::EffectManager::instance_->PlayEfp(mUnk38C5C, model, 0, lbl_807C7030, lbl_807C7030, 1.0f, color, -1, -1, 1);
}

// 0x80106680
void BattleTask::fn_80106680(const CharaTask* chara, const atn::ModelBase* model) {
    fn_80232B7C(chara, 8);
    atn::EffectManager::instance_->PlayEfp(mUnk38C68, model, 1.0f);
}

// 0x80106728
void BattleTask::fn_80106728(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk365D0, model, 1.0f);
}

// 0x801067D0
void BattleTask::fn_801067D0(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk365DC, model, 1.0f);
}

// 0x801070C8
void BattleTask::fn_801070C8(int id, const CharaTask* key, int group, const atn::ModelBase* model,
                             const atn::Vector3& position, const atn::Vector3& rotation, float scale, const atn::Color& color) {
    const atn::EfpFile* efp = fn_800EFBC4(id);
    if (efp != 0) {
        fn_80232B7C(key, group);
        atn::EffectManager::instance_->PlayEfp(*efp, model, 0, position, rotation, scale, color, -1, -1, 1);
    }
}

// 0x80107168
void BattleTask::fn_80107168(int id, const CharaTask* key, int group, const atn::ModelBase* model,
                             const atn::Vector3& position, const atn::Vector3& rotation, float scale, const atn::Color& color) {
    const atn::EfpFile* efp = fn_800EFDA0(id);
    if (efp != 0) {
        fn_80232B7C(key, group);
        atn::EffectManager::instance_->PlayEfp(*efp, model, 0, position, rotation, scale, color, -1, -1, 1);
    }
}

// 0x80107208
void BattleTask::fn_80107208(int id, const atn::Vector3& position, float volume) {
    const char* name = fn_800EFE3C(id);
    if (name != 0) {
        atn::SE::Play(name, position, volume, 0, -1);
    }
}

// 0x80107274
bool BattleTask::fn_80107274(const CharaTask* chara) {
    for (int i = 0; i < 8; i++) {
        if (mBetoModel[i].mUnk000 != 0 && mBetoModel[i].mChara == chara) {
            return false;
        }
    }
    for (int i = 0; i < 8; i++) {
        if (mBetoModel[i].mUnk000 == 0) {
            mBetoModel[i].mUnk000 = 1;
            mBetoModel[i].mChara = chara;
            return true;
        }
    }
    return false;
}

// 0x80107380
void BattleTask::fn_80107380(const CharaTask* chara) {
    for (int i = 0; i < 8; i++) {
        if (mBetoModel[i].mUnk000 != 0 && mBetoModel[i].mChara == chara) {
            mBetoModel[i].mUnk000 = 0;
            mBetoModel[i].mChara = 0;
        }
    }
}

// 0x80107574
void BattleTask::fn_80107574() {
    mUnk3E300 = 2;
}

// 0x801076D0
void BattleTask::fn_801076D0(const atn::ModelBase* key, const atn::ModelBase* model) {
    if (atn::EffectManager::instance_->GroupCheck(key, 20) == 0) {
        fn_80232B7C(key, 20);
        atn::EffectManager::instance_->PlayEfp(mUnk38BB4, model, 1.0f);
    }
}

// 0x80107798
void BattleTask::fn_80107798(const atn::ModelBase* key, unsigned int arg2) {
    atn::EffectManager::instance_->GroupClear(key, 20, arg2);
}

// 0x801077A8
void BattleTask::fn_801077A8(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(key, 21);
    atn::EffectManager::instance_->PlayEfp(mUnk38BC0, model, 1.0f);
}

// 0x80107850
void BattleTask::fn_80107850(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 21, 1);
}

// 0x80107860
void BattleTask::fn_80107860(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(key, 22);
    atn::EffectManager::instance_->PlayEfp(mUnk38BD8, model, 1.0f);
}

// 0x80107908
void BattleTask::fn_80107908(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(key, 23);
    atn::EffectManager::instance_->PlayEfp(mUnk38BE4, model, 1.0f);
}

// 0x801079B0
void BattleTask::fn_801079B0(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 23, 1);
}

// 0x801079C0
void BattleTask::fn_801079C0(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(key, 24);
    atn::EffectManager::instance_->PlayEfp(mUnk38BFC, model, 1.0f);
}

// 0x80107A68
void BattleTask::fn_80107A68(const atn::ModelBase* key) {
    atn::EffectManager::instance_->GroupClear(key, 24, 1);
}

// 0x80107A78
void BattleTask::fn_80107A78(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(key, 25);
    atn::EffectManager::instance_->PlayEfp(mUnk38BCC, model, 1.0f);
}

// 0x80107B20
void BattleTask::fn_80107B20(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 25, 1);
}

// 0x80107B30
void BattleTask::fn_80107B30(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(key, 26);
    atn::EffectManager::instance_->PlayEfp(mUnk38C08, model, 1.0f);
}

// 0x80107BD8
void BattleTask::fn_80107BD8(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 26, 1);
}

// 0x80107BE8
void BattleTask::fn_80107BE8(const CharaTask* chara, const atn::ModelBase* model) {
    atn::EffectManager::instance_->mUnkB8 = 2;
    fn_80232B7C(chara, 27);
    atn::EffectManager::instance_->PlayEfp(mUnk38C14, model, 1.0f);
    atn::EffectManager::instance_->mUnkB8 = 0;
}

// 0x80107CA8
void BattleTask::fn_80107CA8(const CharaTask* chara, unsigned int arg2) {
    atn::EffectManager::instance_->mUnkB8 = 2;
    atn::EffectManager::instance_->GroupClear(chara, 27, arg2);
    atn::EffectManager::instance_->mUnkB8 = 0;
}

// 0x80107CEC
void BattleTask::fn_80107CEC(const atn::ModelBase* key, const atn::ModelBase* model, float scale) {
    fn_80232B7C(key, 28);
    atn::EffectManager::instance_->PlayEfp(mUnk38C20, model, lbl_807C7030, lbl_807C7030, scale);
}

// 0x80107D94
void BattleTask::fn_80107D94(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 28, 1);
}

// 0x80107DA4
void BattleTask::fn_80107DA4(const atn::ModelBase* key, const atn::ModelBase* model, const atn::Vector3& position,
                             float scale) {
    fn_80232B7C(key, 29);
    atn::EffectManager::instance_->PlayEfp(mUnk38C2C, model, position, lbl_807C7030, scale);
}

// 0x80107E58
void BattleTask::fn_80107E58(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 29, 1);
}

// 0x80107E68
void BattleTask::fn_80107E68(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(key, 30);
    atn::EffectManager::instance_->PlayEfp(mUnk38BF0, model, 1.0f);
}

// 0x80107F10
void BattleTask::fn_80107F10(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 30, 1);
}

// 0x80107F20
void BattleTask::fn_80107F20(const atn::ModelBase* key, const atn::ModelBase* model, float scale) {
    fn_80232B7C(key, 31);
    atn::EffectManager::instance_->PlayEfp(mUnk38C38, model, lbl_807C7030, lbl_807C7030, scale);
}

// 0x80107FC8
void BattleTask::fn_80107FC8(const atn::ModelBase* model) {
    atn::EffectManager::instance_->GroupClear(model, 31, 1);
}

// 0x80107FD8
void BattleTask::fn_80107FD8(const atn::ModelBase* key, const atn::ModelBase* model) {
    fn_80232B7C(key, 32);
    atn::EffectManager::instance_->PlayEfp(mUnk38C44, model, 1.0f);
}

// 0x80108080
void BattleTask::fn_80108080(const atn::ModelBase* key) {
    atn::EffectManager::instance_->GroupClear(key, 32, 1);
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

// 0x80108378
int BattleTask::HateStruct::fn_80108378(const CharaTask* chara) {
    if (instance_ != 0) {
        return instance_->GetCharaIndex(chara);
    }
    return -1;
}

// 0x80108C10
void BattleTask::fn_80108C10(const DamageResult& result, const atn::Vector3& position, const CharaTask* attacker,
                             const CharaTask* target, unsigned int flags, int skipZero) {
    if (!result.IsDamage()) {
        return;
    }
    if (skipZero) {
        if (result.mAmount == 0 && result.mUnk0C == 0) {
            return;
        }
    }
    if (lbl_8087F610 == 0) {
        if (target != 0 && (target->mType == 0 || target->mType == 3) && SetConfig::instance_->mUnk64 == 0) {
            return;
        }
        if (target != 0 && target->mType == 2 && SetConfig::instance_->mUnk60 == 0) {
            return;
        }
    } else {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (attacker != 0 && !attacker->mUnk12A7_04) {
            if (lbl_8087F610->mMode540 != 2) {
                if (player != 0) {
                    if (target != 0 && target->fn_8016F3D0(player, 1) && SetConfig::instance_->mUnk64 == 0) {
                        return;
                    }
                    if (target != 0 && !target->fn_8016F3D0(player, 1) && SetConfig::instance_->mUnk60 == 0) {
                        return;
                    }
                }
            } else {
                if (fn_804EB7C8(lbl_8087F610, target) != 0 && SetConfig::instance_->mUnk64 == 0) {
                    return;
                }
                if (fn_804EB818(lbl_8087F610, target) != 0 && SetConfig::instance_->mUnk60 == 0) {
                    return;
                }
            }
        } else if (player != 0) {
            if (attacker != 0 && !attacker->fn_8016F3D0(player, 1) && SetConfig::instance_->mUnk64 == 0) {
                return;
            }
            if (attacker != 0 && attacker->fn_8016F3D0(player, 1) && SetConfig::instance_->mUnk60 == 0) {
                return;
            }
        }
    }
    int amount = result.mAmount;
    int type = 0;
    if (amount < 0) {
        type = 1;
        amount = -amount;
    }
    int g = 1;
    if (attacker != 0 && attacker->mType == 0 && type != 1) {
        g = 0;
    }
    if ((flags & 0x200000) == 0x200000) {
        flags &= ~8;
        if (target != 0 && target->mType == 0) {
            g = 0;
        }
    }
    wchar_t text[32];
    memset(text, 0, sizeof(text));
    swprintf(text, sizeof(text) / sizeof(text[0]), L"%d", amount);
    fn_8054D798(lbl_8087F8A8, type, text, position, 0, flags, result.mUnk10, result.mUnk0C != 0, attacker, target, g,
                result.mUnk14, result.mUnk18);
}

// 0x80108F38
void BattleTask::fn_80108F38(const atn::Vector3& position, unsigned int condition) {
    const wchar_t* text = 0;
    int type = 3;
    switch (condition) {
        case 0x1:
            text = lbl_8087F1E4->GetText(32);
            break;
        case 0x400000:
            text = lbl_8087F1E4->GetText(48);
            break;
        case 0x2:
            text = lbl_8087F1E4->GetText(33);
            break;
        case 0x4:
            text = lbl_8087F1E4->GetText(34);
            break;
        case 0x10:
            text = lbl_8087F1E4->GetText(35);
            break;
        case 0x20:
            text = lbl_8087F1E4->GetText(36);
            break;
        case 0x40:
            text = lbl_8087F1E4->GetText(37);
            break;
        case 0x80:
            text = lbl_8087F1E4->GetText(38);
            break;
        case 0x100:
            text = lbl_8087F1E4->GetText(39);
            break;
        case 0x4000:
            text = lbl_8087F1E4->GetText(40);
            break;
        case 0x8000:
            text = lbl_8087F1E4->GetText(41);
            break;
        case 0x10000:
            text = lbl_8087F1E4->GetText(42);
            break;
        case 0x40000:
            text = lbl_8087F1E4->GetText(43);
            break;
        case 0x80000:
            text = lbl_8087F1E4->GetText(59);
            break;
        case 0x8:
        case 0x200:
            text = lbl_8087F1E4->GetText(45);
            break;
        case 0x800000:
            text = lbl_8087F1E4->GetText(46);
            break;
        case 0x400:
            text = lbl_8087F1E4->GetText(47);
            break;
        case 0x1000000:
            text = lbl_8087F1E4->GetText(49);
            break;
        case 0x2000000:
            text = lbl_8087F1E4->GetText(50);
            type = 4;
            break;
    }
    if (text != 0) {
        fn_8054D798(lbl_8087F8A8, type, text, position, -188, 0, 1, 0, 0, 0, 1, -1, -1);
    }
}

// 0x801092C8
void BattleTask::fn_801092C8(int kind, const CharaTask* chara, int a, int b) {
    if (Config::instance_->mUnk06C <= 0 || LogMessageTask::instance_ == 0) {
        return;
    }
    struct Line {
        int mTextId;
        unsigned int mColor;
        int mUnk08;  // argument 2 of the LogMessageTask
    };
    static const Line LINES[] = {
        {0, 0xFFFFCCFF, 0},
        {1, 0xFF7FFF7F, 0},
        {2, 0xFF7FFF7F, 0},
        {3, 0xFF7FFF7F, 0},
        {4, 0xFF7FFF7F, 0},
        {6, 0xFFFF7F7F, 0},
        {7, 0xFF7FFFFF, 0},
        {8, 0xFFFF7F7F, 1},
        {9, 0xFF7FFFFF, 0},
        {10, 0xFFFF7F7F, 0},
        {11, 0xFF7FFFFF, 0},
        {12, 0xFFFF7F7F, 0},
        {13, 0xFFFF7F7F, 0},
        {14, 0xFF7FFFFF, 0},
        {14, 0xFF7FFFFF, 0},
        {17, 0xFF7F7FFF, 0},
        {18, 0xFFFFD700, 0},
        {19, 0xFFFFD700, 0},
        {20, 0xFFFFD700, 0},
        {21, 0xFFFFD700, 0},
        {22, 0xFFFFD700, 0},
        {0, 0xFFFFD700, 0},
        {30, 0xFF7FFF7F, 0},
        {243, 0xFFFFD700, 0},
        {244, 0xFFFFD700, 0},
        {245, 0xFFFFD700, 0},
        {246, 0xFFFFD700, 0},
        {247, 0xFFFFD700, 0},
        {248, 0xFFFFD700, 0},
        {255, 0xFFFFD700, 0},
        {256, 0xFFFFD700, 0},
        {257, 0xFFFFD700, 0},
    };
    int important = 0;
    wchar_t text[256];
    const Line& line = LINES[kind];
    memset(text, 0, sizeof(text));
    switch (kind) {
        case 21:
            if (a == 67 || a == 68) {
                important = 1;
            }
            wcscpy(text, lbl_8087F1E4->GetText(a));
            break;
        case 1: {
            important = 1;
            const db::Item* item = db::GetItem(a);
            if (item != 0) {
                atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), item->mName, b);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(23), a);
            }
            break;
        }
        case 2: {
            important = 1;
            const ArmsParam* weapon = db::GetWeaponByItemId(a);
            if (weapon != 0) {
                const wchar_t* name = lbl_8087F1E4->GetText(weapon->mUnkB8 + 235);
                atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), name, b);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(23), a);
            }
            break;
        }
        case 3:
        case 4:
            important = 1;
            atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), a);
            break;
        case 5:
            atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId));
            break;
        case 15:
            important = 1;
            atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId));
            break;
        case 6:
        case 7:
            return;
        case 8:
        case 9:
        case 10:
        case 11:
        case 22: {
            const CharaIdTable* table = chara->mUnk60;
            atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), table->mName);
            break;
        }
        case 12:
        case 13: {
            const db::Skill* skill = db::GetSkill(a);
            if (skill != 0 && chara != 0 && chara->mUnk60 != 0) {
                atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), chara->mUnk60->mName, skill->mName);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(24), a);
            }
            break;
        }
        case 14: {
            const db::SkillGrowth* growth = db::GetSkillGrowth(a);
            if (growth != 0 && chara != 0 && chara->mUnk60 != 0) {
                const wchar_t* name = growth->mName.c_str();
                atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), chara->mUnk60->mName, name);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(24), a);
            }
            break;
        }
        case 16:
            if (chara != 0 && chara->mUnk60 != 0) {
                atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), chara->mUnk60->mName, a);
            }
            break;
        case 17:
        case 18:
        case 19:
            atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), a, b);
            break;
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31: {
            const CharaIdTable* table = chara->mUnk60;
            atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), table->mName, a);
            break;
        }
        case 20: {
            const db::SkillGrowth* growth = db::GetSkillGrowth(a);
            if (chara != 0 && chara->mUnk60 != 0 && growth != 0) {
                const wchar_t* name = growth->mName.c_str();
                atn::swprintf(text, lbl_8087F1E4->GetText(line.mTextId), chara->mUnk60->mName, name);
            }
            break;
        }
    }
    LogMessageTask::instance_->fn_8047961C(text, line.mColor, line.mUnk08, important);
}

// 0x80109828
void BattleTask::fn_80109828(const wchar_t* text) {
    if (Config::instance_->mUnk06C <= 0 || LogMessageTask::instance_ == 0) {
        return;
    }
    if (text != 0) {
        LogMessageTask::instance_->fn_8047961C(text, 0xFFFFCCFF, 0, 0);
    }
}

// 0x80109864
void BattleTask::fn_80109864(const db::wp::SP* sp, const CharaTask* chara) {
    if (Config::instance_->mUnk06C <= 0 || LogMessageTask::instance_ == 0) {
        return;
    }
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    const wchar_t* format = lbl_8087F1E4->GetText(69);
    wchar_t name[256];
    memset(name, 0, sizeof(name));
    if (fn_8021BE98(name, sp)) {
        atn::swprintf(text, format, chara->mUnk60->mName, name);
    }
    if (text[0] != 0) {
        LogMessageTask::instance_->fn_8047961C(text, 0xFFCCCCCC, 2, 0);
    }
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

// 0x8010AC60
void BattleTask::fn_8010AC60() {
    mBaseBattlePower.Clear();
    for (int i = 0; i < mCharaNum; i++) {
        HateStruct* hate = &mHate[i];
        if (hate->mChara != 0 && hate->mChara->mAIData.mUnkD0 != 0) {
            hate->mChara->mAIData.mUnkD0 = 0;
        }
        hate->mUnk92E = false;
    }
    SetHateAttRange(40);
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

// 0x8010C948
CharaTask* BattleTask::fn_8010C948(const CharaTask* chara) {
    int index = GetCharaIndex(chara);
    if (index < 0) {
        return 0;
    }
    const int* row = mUnk391E0[index];
    int max = 0;
    int maxIndex = -1;
    for (int i = 0; i < mCharaNum; i++) {
        if (max < row[i]) {
            max = row[i];
            maxIndex = i;
        }
    }
    if (maxIndex < 0 || mCharaNum <= maxIndex) {
        return 0;
    }
    return mHate[maxIndex].mChara;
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

// 0x8010CCD8
float BattleTask::fn_8010CCD8(const CharaTask* chara) {
    if (chara == 0 || chara->mType == 2) {
        return 0.0f;
    }
    float value = 2.0f * mUnk38A48;
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player != 0 && player->mUnk12A4_10) {
        value *= 1.5f;
    }
    return value;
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
