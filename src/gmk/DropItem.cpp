#include "gmk/DropItem.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Bullet.h"
#include "Config.h"
#include "EventHookList.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickManager.h"
#include "Inventory.h"
#include "MP/Manager2.h"
#include "MP/ManagerMP.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/EquipParam.h"
#include "db/Item.h"
#include "db/Skill.h"
#include "db/TreasureBoxParam.h"

namespace gmk {

// Numbers of items that stand for something else.
enum { ITEM_MONEY = 10004, ITEM_MONEY_2 = 10009 };

// Names of the variables of the layouts. The names here are descriptive.
static const char* const sSeName = "SE_UICOM_008";
static const char* const sPosName = "pos0001(1)";
static const char* const sTextNames[3] = {"arrowName02", "string0006(1)", "string0003(1)"};
static const char* const sColorNames[3] = {"col0001_01", "col0003", "col0006"};

DropItem* DropItem::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) DropItem(parent, id, no);
    }
    return 0;
}

DropItem::DropItem(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mUnk154(0),
      mUnk158(0),
      mUnk15C(0),
      mUnk160(0),
      mUnk164(0.0f),
      mKindNo(-1),
      mUnk17C(0),
      mUnk180(1),
      mUnk184(0.0f, 12.0f, 0.0f),
      mUnk190(0),
      mUnk194(0),
      mUnk198(0),
      mUnk29C(0xFF),
      mUnk2A0(-1) {
    mState = 0;
    mUnk19C.fn_8044D9BC(this);
    mUnk19C.mUnkEC_20 = 0;
    mUnk19C.mUnkEC_10 = 0;
    mUnk19C.mUnkEC_01 = 1;
    mUnk290.Add(atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_slot_ok.d2b"));
    mUnk290.Add(atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_slot_ok_rare.d2b"));
    mUnk290.SetTaskPause(1);
}

bool DropItem::Query() {
    if (CheckCommonState() == 0 && !mUnk19C.fn_8044E1BC() && IsChildTaskAllQueried()) {
        mUnk290.SetTaskPause(0);
        mUnk290.FreezeTask();
        mState = 1;
        return true;
    }
    return false;
}

// Is the game over? The name is descriptive.
static inline int IsGameOver() {
    return GameTask::instance_ != 0 && GameTask::instance_->GetUnk54E4() == 8;
}

void DropItem::LoopExecute() {
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }
    switch (mState) {
    case 3:
        mState = 4;
        mUnk2A0 = -1;
        break;
    case 4: {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
        if (player == 0 || !player->IsVisible() || player->mUnk12AB_02) {
            break;
        }
        int isShown = 0;
        int isNear = 0;
        int isTaken = 0;
        float showRange = 70.0f;
        float nearRange = 40.0f;
        if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0 &&
            GameTask::instance_->GetCurrentMap()->GetMapType() == 1) {
            showRange *= 0.5f;
            nearRange /= 1.5f;
        }
        float squareDistance = (mPosition - atn::RenderManager::instance_->mCamera.GetPosition()).GetSquareLength();
        if (!IsGameOver() && squareDistance < 150.0f * 150.0f) {
            atn::Vector3 position = player->GetColliCapsule()->GetShape().mStart;
            if (mPosition.y - 15.0f < position.y && position.y < 15.0f + mPosition.y) {
                position.y = mPosition.y;
                float distance = (mPosition - position).GetSquareLength();
                if (distance < showRange * showRange) {
                    isShown = 1;
                }
                if (distance < nearRange * nearRange) {
                    isNear = 1;
                }
                if (mUnk190 != 0) {
                    if (mUnk198 != 0) {
                        GameUI::Unk764 help(6, 14);
                        help.mUnk18 = 1;
                        if (GameUI::instance_ != 0) {
                            GameUI::instance_->mUnk764 = help;
                        }
                    }
                    if (mUnk194 != 0) {
                        isTaken = 1;
                    }
                } else if (distance < 7.5f * 7.5f) {
                    isTaken = 1;
                }
            }
        }
        if (BattleTask::instance_ != 0 && mUnk190 == 0) {
            for (int i = 0; i < BattleTask::BULLET_MAX; i++) {
                Bullet& bullet = BattleTask::instance_->mBullet[i];
                if (!bullet.IsUsed() && !bullet.IsUnk2000000()) {
                    continue;
                }
                if (bullet.GetOwner() == 0 || bullet.GetOwner()->mType != 0) {
                    continue;
                }
                if (bullet.GetParam().mSkill != 0 && (bullet.GetParam().mSkill->mUnkAC & 0x8000) == 0x8000) {
                    continue;
                }
                if (bullet.IsUnk200000()) {
                    continue;
                }
                if (atn::fn_80011220(bullet.GetUnk20().GetSquareLength()) < FLT_EPSILON) {
                    continue;
                }
                atn::ColliSegment line;
                line.mEnd = bullet.GetPosition() + bullet.GetUnk20();
                line.mStart = bullet.GetPosition() - bullet.GetUnk20();
                atn::ColliCapsuleShape capsule;
                capsule.mRadius = 3.5f;
                capsule.mStart = mPosition + atn::Vector3(0.0f, 3.5f, 0.0f);
                capsule.mEnd = mPosition + atn::Vector3(0.0f, 11.0f, 0.0f);
                if (atn::fn_80051BC4(line, capsule)) {
                    isTaken = 1;
                }
            }
        }
        mUnk2A0 = -1;
        if (isTaken) {
            if (mUnk19C.IsUnkB()) {
                mUnk19C.fn_8044EA34(0);
            }
            if (lbl_8087F610 == 0) {
                mUnk19C.fn_8044F14C();
                fn_8040B200();
            } else {
                if (mUnk190 != 0) {
                    player->fn_80161570(492, 0, 0, -1.0f, -1.0f);
                    player->mModel.SetMotionSpeed(0, 0.4f);
                }
                if (mUnk29C == 0xFF) {
                    mUnk29C = lbl_8087F628->GetMyId();
                }
            }
            ScriptParam param(5);
            ScriptTrigger(&param);
            isShown = 0;
            isNear = 0;
        }
        if (squareDistance < 150.0f * 150.0f) {
            if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 != 0) {
                isShown = 0;
            }
            if (mUnk19C.IsUnkB()) {
                isShown = 0;
            }
            if (isShown) {
                if (mUnk164 < 1.0f) {
                    mUnk164 = MIN(1.0f / 15.0f + mUnk164, 1.0f);
                }
            } else {
                if (mUnk164 > 0.0f) {
                    mUnk164 = MAX(mUnk164 - 1.0f / 15.0f, 0.0f);
                }
            }
            if (mUnk164 > 0.8f && (!mUnk19C.mUnkEC_80 || (!mUnk19C.fn_8044E610() && !mUnk19C.IsUnkB())) &&
                (mUnk190 == 0 || lbl_8087F610 == 0)) {
                mUnk19C.mUnkEC_04 = 1;
                mUnk19C.mUnkEC_02 = 0;
            } else {
                mUnk19C.mUnkEC_04 = 0;
                if (isTaken) {
                    mUnk19C.mUnkEC_02 = 0;
                } else {
                    mUnk19C.mUnkEC_02 = 1;
                }
            }
            if (isNear && mUnk19C.fn_8044E610()) {
                mUnk19C.fn_8044E644();
            }
        } else {
            mUnk19C.mUnkEC_04 = 0;
            mUnk164 = 0.0f;
            mUnk19C.mUnkEC_02 = 1;
        }
        int isVisible = !IsGameOver() && squareDistance < 400.0f * 400.0f;
        if (isVisible) {
            if (!atn::EffectManager::instance_->GroupCheck(this, 0)) {
                atn::EffectManager::instance_->SetUnkB8(1);
                atn::eff::nbEffGroup(this, 0);
                atn::EffectManager::instance_->PlayEfp(mUnkF4[mKindNo], mPosition, atn::constant::VEC3_ZERO, 1.0f, mColor);
                atn::EffectManager::instance_->SetUnkB8(0);
            }
        } else if (atn::EffectManager::instance_->GroupCheck(this, 0)) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
        }
        break;
    }
    case 5:
        if (Config::instance_->mDropItemType == 0 || mUnk19C.fn_8044EEC0()) {
            EventHookList::GetInstance()->SetEnabled(0);
            ScriptParam param(6);
            ScriptTrigger(&param);
            EventHookList::GetInstance()->SetEnabled(1);
        }
        break;
    case 6:
        if (!atn::EffectManager::instance_->GroupCheck(this, 0)) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
            if (mUnk2A0 == -1 || lbl_8087F610 == 0) {
                FreezeTask();
            } else {
                mState = 7;
            }
        }
        break;
    case 7: {
        bool isDone = true;
        if (mUnk2A0 == -2) {
            if (mUnk29C == lbl_8087F628->GetMyId()) {
                if (mUnk160 != 0) {
                    mUnk19C.fn_8044F14C();
                }
                fn_8040B200();
            }
        } else if (mUnk2A0 != -1) {
            int state = lbl_8087F610->fn_804F5E3C(mUnk2A0);
            if (state == MP::PendingMessage::WAIT) {
                isDone = false;
            } else if (state == MP::PendingMessage::ANSWERED) {
                int* data = lbl_8087F610->fn_804F5B0C(mUnk2A0);
                if (data != 0 && data[0] == mId && data[1] == mNo) {
                    if (mUnk160 != 0) {
                        mUnk19C.fn_8044F14C();
                    }
                    fn_8040B200();
                }
            }
        }
        if (isDone == true) {
            mState = 8;
            lbl_8087F610->fn_804F5CA0(mUnk2A0);
        }
        break;
    }
    case 8:
        if (Config::instance_->mDropItemType == 0 || mUnk19C.fn_8044EEC0()) {
            FreezeTask();
        }
        break;
    }
    mUnk19C.fn_8044F434();
    mUnk194 = 0;
    mUnk198 = 0;
}

void DropItem::Draw() {
    if (!Slot22() || mUnk160 == 0 || GameTask::instance_ == 0) {
        return;
    }
    if (GimmickManager::instance_ != 0 && GimmickManager::instance_->IsDeletedTask() && mUnk19C.GetUnkEC_04()) {
        mUnk19C.mUnkEC_04 = 0;
        mUnk19C.fn_8044F96C();
    }
    if (GetCurrentModel() != 0) {
        fn_803ED774(GetCurrentModel());
    }
    mUnk290.FreezeTask();
    mUnk290.SetTimer(10.0f);
    mUnk290.SetStep(0.0f);
    if (lbl_8087F610 != 0 && !lbl_8087F610->IsUnkA()) {
        return;
    }
    if (mUnk164 > 0.0f) {
        const atn::Camera& camera = GameTask::instance_->mCamera.mCamera;
        float distance = (mPosition - camera.GetPosition()).fn_8000D3A4();
        atn::Vector3 position = mPosition + mUnk184;
        atn::Vector3 rotation(0.0f, camera.fn_80116E6C().y, 0.0f);
        unsigned int color = mColor.ToArgb();
        float scale = 1.0f;
        wchar_t text[64];
        if (mUnk19C.fn_8044E610()) {
            atn::swprintf(text, L"?\0");
            scale *= 1.5f;
        } else if (mUnk19C.IsUnkB()) {
            atn::swprintf(text, L"\0");
        } else {
            Inventory::fn_80444CF8(text, mUnk158, mUnk15C, mUnk17C);
        }
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
        if (0.0f <= screen.z && screen.z <= 1.0f) {
            if (mUnk19C.fn_80450A78() && ((mUnk19C.mUnkEC_80 && (mUnk19C.IsUnkD() || mUnk19C.fn_8044EEC0())) ||
                                          !mUnk19C.mUnkEC_80)) {
                mUnk290[1]->MeltTask();
            } else {
                mUnk290[0]->MeltTask();
            }
            mUnk290.SetVariablePos(sPosName, screen.x, 0);
            mUnk290.SetVariablePos(sPosName, screen.y, 1);
            mUnk290.SetVariablePos(sPosName, scale, 2);
            mUnk290.SetVariablePos(sPosName, scale, 3);
            for (unsigned int i = 0; i < 3; i++) {
                if (i == 0) {
                    mUnk290.SetVariableString(sTextNames[i], text);
                } else {
                    mUnk290.SetVariableString(sTextNames[i], L"");
                }
            }
            for (unsigned int i = 0; i < 3; i++) {
                mUnk290.SetVariableColor(sColorNames[i], 255.0f * mUnk164, 0);
            }
        }
    }
}

bool DropItem::Slot5() {
    for (int i = 0; i < KIND_MAX; i++) {
        if (mUnkF4[i].IsLoading()) {
            return true;
        }
    }
    return mUnk148.IsLoading() != 0;
}

void DropItem::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    atn::EfpFile* file = mUnkF4;
    do {
        const char* token = csv.GetNextCell();
        if (token[0] == ';') {
            continue;
        }
        if (strcmp(token, "EFP") == 0) {
            file->LoadRequest(csv.GetNextCell());
            file++;
        } else if (strcmp(token, "EFP_GET") == 0) {
            mUnk148.LoadRequest(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

int DropItem::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 3:
    case 4: {
        int hasItem = 0;
        mColor.Set(1.0f, 1.0f, 1.0f, 1.0f);
        mUnk160 = 0;
        if (param->mUnk0C == 0) {
            if (!fn_8021E4E4(&mUnk158, &mUnk15C, mUnk154,
                             Inventory::instance_ != 0 ? Inventory::instance_->GetTreasureBoxItemPatternFlag() : 0)) {
                mUnk158 = 0;
                mUnk15C = 0;
            }
        } else {
            mUnk158 = param->mUnk04;
            mUnk15C = param->mUnk08;
            mUnk154 = 0;
        }
        int itemId = mUnk158;
        if (Inventory::instance_ != 0) {
            Inventory::instance_->CheckRandomDropItem(mUnk158, mUnk15C, 0);
        }
        mUnk160 = db::GetItem(mUnk158);
        if (mUnk160 != 0) {
            mKindNo = fn_8040B394(mUnk158);
            mColor.Set(1.0f, 1.0f, 1.0f, 1.0f);
            mUnk184.y = 14.5f;
            mUnk17C = 1;
            if (db::IsWeaponItemId(mUnk158)) {
                mUnk17C = 0;
                int rate = Inventory::instance_->fn_80448F9C(mUnk158);
                if (rate > rand() % 100) {
                    mUnk17C = 1;
                }
            } else if (!db::IsArmorItemId(mUnk158) && mUnk158 == ITEM_MONEY) {
                mUnk15C = Inventory::GetRandomGold(static_cast<const PlayerTask*>(param->mUnk10));
            }
            hasItem = 1;
        }
        if (param->mUnk0C == 0) {
            if (param->mUnk10 != 0) {
                mPosition = param->mUnk10->mPosition;
                mPosition.y += 0.5f;
                mRotation = param->mUnk10->mRotation;
            }
        } else {
            mPosition = param->mUnk14;
            mPosition.y += 0.5f;
            mRotation = atn::constant::VEC3_ZERO;
            mUnk17C = 1;
        }
        if (mUnk180 != 0) {
            atn::Vector3 hit;
            if (lbl_8087EE98->fn_8004ECC0(&hit, mPosition + atn::Vector3(0.0f, 10.0f, 0.0f),
                                          mPosition + atn::Vector3(0.0f, -200.0f, 0.0f), 0x80000000, 0, 0)) {
                mPosition = hit;
                mPosition.y += 0.5f;
            }
        }
        mUnk190 = 0;
        if (lbl_8087F610 != 0 && mUnk160 != 0 && db::IsWeaponItemId(mUnk160->mId)) {
            mUnk17C = 1;
            const ArmsParam* weapon = db::GetWeaponByItemId(mUnk160->mId);
            if (weapon != 0 && weapon->mCategory == 0) {
                mUnk190 = 1;
            }
        }
        if (hasItem) {
            if (mUnk154 > 0) {
                mUnk19C.mUnkEC_80 = Unk8044D710::fn_80450B84(mUnk154, mUnk158, 0);
            } else {
                mUnk19C.mUnkEC_80 = Unk8044D710::fn_80450B60(itemId);
            }
            mState = param->mState;
            mUnk29C = 0xFF;
            mUnk164 = 0.0f;
            mUnk19C.fn_8044E418(mPosition + mUnk184, 25, 25, mUnk160, mUnk15C, mUnk17C, mUnk154);
            if (!atn::EffectManager::instance_->GroupCheck(this, 0)) {
                atn::EffectManager::instance_->SetUnkB8(1);
                atn::eff::nbEffGroup(this, 0);
                atn::EffectManager::instance_->PlayEfp(mUnkF4[mKindNo], mPosition, atn::constant::VEC3_ZERO, 1.0f, mColor);
                atn::EffectManager::instance_->SetUnkB8(0);
            }
        } else {
            ScriptParam endParam(6);
            ScriptTrigger(&endParam);
        }
        break;
    }
    case 5:
        mState = param->mState;
        mUnk164 = 0.0f;
        if (atn::EffectManager::instance_->GroupCheck(this, 0)) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
        }
        if (param->mUnk0C == 1) {
            mUnk19C.mUnkEC_04 = 0;
            atn::eff::nbEffGroup(this, 1);
            atn::EffectManager::instance_->PlayEfp(mUnk148, mPosition, atn::constant::VEC3_ZERO, 1.0f, mColor);
        }
        break;
    case 6:
        if (atn::EffectManager::instance_->GroupCheck(this, 0)) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
        }
        mUnk164 = 0.0f;
        mState = param->mState;
        break;
    }
    param->mUnk04 = mUnk158;
    param->mUnk08 = mUnk15C;
    param->mUnk14 = mPosition;
    EventHookList::GetInstance()->Call(11, this, param);
    return mState;
}

void DropItem::Slot24(int arg0, int arg1) {
    mUnk154 = arg0;
}

void DropItem::fn_8040B200() {
    if (mUnk160 == 0) {
        return;
    }
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
    const ArmsParam* weapon = db::GetWeaponByItemId(mUnk160->mId);
    atn::EffectManager::instance_->GroupClear(this, 0, 0);
    atn::SE::Play(sSeName, 1.0f, 0, -1);
    atn::eff::nbEffGroup(this, 1);
    atn::EffectManager::instance_->PlayEfp(mUnk148, mPosition, atn::constant::VEC3_ZERO, 1.0f, mColor);
    mUnk19C.fn_80450778();
    if (mUnk190 != 0 && player != 0 && weapon != 0) {
        player->fn_8014F698(weapon->mCategory, weapon->mNumber, 1);
    }
    if (lbl_8087F610 != 0) {
        switch (mUnk160->mId) {
        case 1101:
            lbl_8087F610->fn_804DB1C8(player, 1);
            break;
        case 1102:
            lbl_8087F610->fn_804DB1C8(player, 3);
            break;
        case 1103:
            lbl_8087F610->fn_804DB1C8(player, 5);
            break;
        case 1104:
            lbl_8087F610->fn_804DB1C8(player, 10);
            break;
        }
    }
}

int DropItem::fn_8040B394(int itemId) {
    int kind = 6;
    const db::Item* item = itemId > 0 ? db::GetItem(itemId) : 0;
    if (db::IsWeaponItemId(itemId)) {
        const ArmsParam* weapon = db::GetWeaponByItemId(itemId);
        if (weapon != 0) {
            if (weapon->mCategory == 0) {
                kind = 0;
            } else {
                kind = 1;
            }
        }
    } else if (db::IsArmorItemId(itemId)) {
        const EquipParam* armor = db::GetArmorByItemId(itemId);
        if (armor != 0) {
            if (armor->mCategory == 0 || armor->mCategory == 2) {
                kind = 2;
            } else {
                kind = 3;
            }
        }
    } else if (itemId == ITEM_MONEY || itemId == ITEM_MONEY_2) {
        kind = 5;
    } else if (item != 0 && item->mUnkBC == 5) {
        kind = 4;
    }
    if (item != 0 && item->mId == 411) {
        kind = 5;
    }
    return kind;
}

}  // namespace gmk
