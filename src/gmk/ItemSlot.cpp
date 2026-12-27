#include <math.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickManager.h"
#include "Inventory.h"
#include "MP/Manager2.h"
#include "MapTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "db/EquipParam.h"
#include "db/Item.h"
#include "db/ItemRare.h"
#include "db/Skill.h"
#include "db/TreasureTable.h"
#include "gmk/ItemSlotAnimeBuffer.h"
#include "gmk/ItemSlotTextCache.h"
#include "gmk/Unk8044D710.h"

struct SkillOption;

extern "C" {
extern const SkillOption lbl_807C6B90;  // default options
// Calculates what a skill does to a character.
int fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                unsigned int flags, const SkillOption* option, int a, int b);
}

namespace gmk {

ItemSlotAnimeBuffer* gItemSlotAnimeBuffer;
ItemSlotTextCache* gItemSlotTextCache;

// Numbers of items that stand for something else.
enum { ITEM_MONEY = 10004, ITEM_MONEY_2 = 10009 };

// Names of the variables of the layouts. The names here are descriptive.
static const char* const sSlotTextNames[7] = {
    "string0009(1)", "string0008(1)", "string0007(1)", "string0006(1)", "string0005(1)", "string0003(1)", "arrowName02",
};
static const char* const sTextName = "arrowName02";
static const char* const sColorName = "col0001_01";
static const char* const sOkTextNames[3] = {"arrowName02", "string0006(1)", "string0003(1)"};
static const char* const sOkColorNames[3] = {"col0001_01", "col0003", "col0006"};
static const char* const sPopTextNames[3] = {"arrowName02", "string0006(1)", "string0003(1)"};
static const char* const sPosName = "pos0001(1)";

inline void Unk8044D710::ReleaseAnime() {
    mUnk04 = 0;
    if (mAnime != 0) {
        if (gItemSlotAnimeBuffer != 0) {
            mAnime->mAll.FreezeTask();
            gItemSlotAnimeBuffer->Release(mAnime);
        }
        mAnime = 0;
    }
}

inline void Unk8044D710::TakeAnime() {
    if (mAnime == 0) {
        mAnime = gItemSlotAnimeBuffer->Get();
    }
}

inline atn::D2A_TaskInstanceBase<32, 8>* Unk8044D710::GetSlotOk() const {
    return fn_80450A78() ? mAnime->mSlotOk[1] : mAnime->mSlotOk[0];
}

inline atn::D2A_TaskInstanceBase<32, 8>* Unk8044D710::GetItemPop() const {
    return fn_80450A78() ? mAnime->mItemPop[1] : mAnime->mItemPop[0];
}

inline void Unk8044D710::MakeText(wchar_t* text) const {
    if (mItem != 0) {
        Inventory::fn_80444CF8(text, mItem->mId, mNum, mUnkEC_40);
    }
}

inline int Unk8044D710::IsRare() const {
    if (mItem == 0) {
        return 0;
    }
    if (mItem->mUnkC2 != 0) {
        return 1;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        MapTask* map = GameTask::instance_->GetCurrentMap();
        return db::IsRareItem(mItem, map->GetMapType(), map->GetMapId(), map->GetMapSubId());
    }
    return 0;
}

// The counterpart of 0x8044F2D4.
inline void Unk8044D710::EndItemPop() {
    if (!mUnkEC_80) {
        return;
    }
    mUnk04 = 5;
    TakeAnime();
    mAnime->mItemPop.SetTimer(10.0f);
    mAnime->mItemPop.SetStep(1.0f);
    fn_8044F96C();
}

Unk8044D710::Unk8044D710()
    : mAnime(0),
      mUnk04(0),
      mUnk08(0.0f, 0.0f, 0.0f),
      mUnk14(1.0f),
      mUnk18(0),
      mUnk1C(0),
      mItem(0),
      mNum(0),
      mUnkEC_80(1),
      mUnkEC_40(1),
      mUnkEC_20(1),
      mUnkEC_10(1),
      mUnkEC_08(1),
      mUnkEC_04(0),
      mUnkEC_02(0),
      mUnkEC_01(0),
      mUnkF0(0) {
    ReleaseAnime();
}

Unk8044D710::~Unk8044D710() {
    ReleaseAnime();
}

void Unk8044D710::fn_8044D9BC(atn::Task* parent) {
    if (gItemSlotAnimeBuffer == 0) {
        ItemSlotAnimeBuffer::SetTask(GimmickManager::instance_);
        gItemSlotAnimeBuffer->Load();
    }
    if (gItemSlotTextCache == 0) {
        ItemSlotTextCache::SetTask(GimmickManager::instance_);
    }
}

int Unk8044D710::fn_8044E1BC() {
    if (mUnk04 > 0) {
        return 0;
    }
    if (gItemSlotAnimeBuffer->IsLoading()) {
        return 1;
    }
    mUnk04 = 1;
    return 0;
}

void Unk8044D710::fn_8044E418(const atn::Vector3& position, int slotTime, int slotTime2, const db::Item* item, int num,
                              int showName, int tableId) {
    mUnk08 = position;
    fn_8044F434();
    mUnk04 = 2;
    mUnk18 = slotTime;
    mUnk1C = slotTime2;
    mItem = item;
    mNum = num;
    mUnkEC_40 = showName;
    mTableId = tableId;
    if (!mUnkEC_80) {
        mUnk04 = 1;
        if (mAnime == 0) {
            mAnime = gItemSlotAnimeBuffer->Get();
            if (mAnime != 0 && fn_80450A78()) {
                mAnime->mSlotOk.SetTimer(0.0f);
            }
        }
    }
}

int Unk8044D710::fn_8044E610() {
    return mUnk04 == 2 && mItem != 0 && mNum > 0;
}

void Unk8044D710::fn_8044E644() {
    if (!mUnkEC_80) {
        return;
    }
    mUnk04 = 3;
    mUnkF0 = 0;
    TakeAnime();
    mAnime->mBase->SetTimer(0.0f);
    mAnime->mBase->SetStep(1.0f);
    for (int i = 0; i < 3; i++) {
        atn::D2A_TaskInstance* slot = mAnime->mSlotH[i];
        slot->SetTimer(3.0f * i + 2.0f);
        slot->SetStep(1.0f);
    }
    for (int i = 0; i < 3; i++) {
        fn_80450590();
    }
    fn_8044F96C();
    if (atn::SoundManager::instance_ != 0) {
        atn::SoundManager::instance_->mUnk34D8 = this;
        atn::SE::Play("SE_UICOM_019", mUnk08, 1.0f, 0, -1);
        atn::SoundManager::instance_->mUnk34D8 = 0;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mSceneNo >= 105000 && GameTask::instance_->GetCurrentMap() != 0 &&
        GameTask::instance_->GetCurrentMap()->GetMapType() == 2) {
        GameTask::instance_->fn_803750E4(186);
    }
}

void Unk8044D710::fn_8044E88C() {
    if (!mUnkEC_80) {
        return;
    }
    mUnk04 = 4;
    mUnk18 = 0;
    TakeAnime();
    mAnime->mBase->fn_803D215C();
    for (int i = 0; i < 3; i++) {
        atn::D2A_TaskInstance* slot = mAnime->mSlotL[i];
        slot->SetTimer(3.0f * i + 2.0f);
        slot->SetStep(1.0f);
        slot->SetVariableColor(sColorName, 200.0f, 0);
    }
    fn_8044F96C();
}

void Unk8044D710::fn_8044EA34(int skip) {
    if (!mUnkEC_80) {
        return;
    }
    mUnk04 = 5;
    mUnk18 = 0;
    TakeAnime();
    mAnime->mBase->SetTimer(10.0f);
    mAnime->mBase->SetStep(1.0f);
    for (int i = 0; i < 3; i++) {
        atn::D2A_TaskInstance* slot = mAnime->mSlotL[i];
        slot->SetTimer(3.0f * i + 2.0f);
        slot->SetStep(0.0f);
    }
    if (skip == 0) {
        mAnime->mSlotOk.SetTimer(5.0f);
        mAnime->mSlotOk.SetStep(0.35f);
        if (atn::SoundManager::instance_ != 0) {
            atn::SoundManager::instance_->fn_800CFD18(this, 0);
            atn::SE::Play("SE_UICOM_020", mUnk08, 1.0f, 0, -1);
        }
    } else {
        mAnime->mBase->fn_803D215C();
        mAnime->mSlotOk.SetTimer(10.0f);
        mAnime->mSlotOk.SetStep(0.35f);
        if (atn::SoundManager::instance_ != 0) {
            atn::SoundManager::instance_->fn_800CFD18(this, 0);
        }
    }
    fn_8044F96C();
    if (mUnkEC_10) {
        fn_8044F14C();
    }
}

int Unk8044D710::fn_8044EEC0() const {
    if (mUnk04 == 1) {
        return 1;
    }
    bool isStopped = mUnk04 == 5 || mUnk04 == 6;
    if (isStopped) {
        atn::D2A_TaskInstanceBase<32, 8>* ok = GetSlotOk();
        atn::D2A_TaskInstanceBase<32, 8>* pop = GetItemPop();
        if ((!ok->IsFreezeTask() && ok->IsFinished()) || (!pop->IsFreezeTask() && pop->IsFinished())) {
            return 1;
        }
        if (mUnk04 == 5 && !ok->IsFreezeTask() && fabsf(ok->GetTimer() - 10.0f) < FLT_EPSILON &&
            mAnime->mBase->IsFinished()) {
            return 1;
        }
    }
    return 0;
}

void Unk8044D710::fn_8044F14C() {
    mUnk04 = 6;
    TakeAnime();
    if (mUnkEC_80) {
        if (mAnime->mBase->GetTimer() < 20.0f) {
            mAnime->mBase->SetTimer(20.0f);
            mAnime->mBase->SetStep(1.0f);
        }
    }
    mAnime->mSlotOk.SetTimer(10.0f);
    mAnime->mSlotOk.SetStep(1.0f);
    fn_80450590();
    fn_8044F96C();
}

void Unk8044D710::fn_8044F2D4() {
    if (!mUnkEC_80) {
        return;
    }
    mUnk04 = 7;
    mUnkF0 = 1;
    TakeAnime();
    mAnime->mItemPop.SetTimer(0.0f);
    mAnime->mItemPop.SetStep(1.0f);
    fn_80450590();
    fn_8044F96C();
}

// Do the layouts stand still? The name is descriptive.
static inline int IsFrozen() {
    return gItemSlotAnimeBuffer != 0 ? gItemSlotAnimeBuffer->IsFreezeTask() : 0;
}

void Unk8044D710::fn_8044F434() {
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 8 &&
        (mUnk04 == 3 || mUnk04 == 4 || (mUnk04 == 5 && !fn_8044EEC0()))) {
        fn_8044EA34(1);
    }
    if (IsFrozen()) {
        return;
    }
    fn_80450590();
    fn_8044F96C();
    if (mUnk04 == 3) {
        if (--mUnk18 <= 0) {
            fn_8044E88C();
        }
    } else if (mUnk04 == 4) {
        if (--mUnk1C <= 0) {
            fn_8044EA34(0);
        }
    } else if (mUnk04 == 5) {
        if (fn_8044EEC0()) {
            mUnk04 = 1;
            if (mAnime != 0 && !fn_80450A78()) {
                mAnime->mSlotOk.FreezeTask();
                gItemSlotAnimeBuffer->Release(mAnime);
                mAnime = 0;
            }
        }
    } else if (mUnk04 == 6) {
        if (fn_8044EEC0()) {
            mUnk04 = 1;
            if (mAnime != 0) {
                mAnime->mAll.FreezeTask();
                gItemSlotAnimeBuffer->Release(mAnime);
                mAnime = 0;
            }
        }
    } else if (mUnk04 == 7) {
        if (GetItemPop()->GetTimer() >= 10.0f) {
            EndItemPop();
        }
    }
}

void Unk8044D710::fn_8044F96C() {
    if ((IsUnkC() && !mUnkEC_04) || mAnime == 0) {
        if (mAnime != 0) {
            if (!mAnime->mSlotRare->IsFreezeTask()) {
                mAnime->mSlotRare->FreezeTask();
            }
            if (mUnk04 == 1) {
                mAnime->mAll.FreezeTask();
            }
        }
        return;
    }
    mAnime->mAll.FreezeTask();

    atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(mUnk08);
    if (0.0f <= position.z && position.z <= 1.0f) {
        mAnime->mAll.SetVariablePos(sPosName, position.x, 0);
        mAnime->mAll.SetVariablePos(sPosName, position.y, 1);
        mAnime->mAll.SetVariablePos(sPosName, mUnk14, 2);
        mAnime->mAll.SetVariablePos(sPosName, mUnk14, 3);
    }
    if (lbl_8087F610 != 0 && !lbl_8087F610->IsUnkA()) {
        return;
    }

    if (mUnkEC_08 && !mUnkEC_02 && fn_80450A78() && (mUnk04 == 5 || mUnk04 == 6 || mUnkEC_04)) {
        if (mUnkEC_20 || (GetSlotOk() != 0 && GetSlotOk()->GetTimer() < 30.0f)) {
            mAnime->mSlotRare->MeltTask();
        } else {
            mAnime->mSlotRare->FreezeTask();
        }
    } else {
        mAnime->mSlotRare->FreezeTask();
    }

    if (mUnk04 == 3) {
        mAnime->mBase->MeltTask();
        if (mAnime->mBase->GetTimer() > 10.0f) {
            mAnime->mBase->SetTimer(10.0f);
        }
        for (int i = 0; i < 3; i++) {
            atn::D2A_TaskInstance* slot = mAnime->mSlotH[i];
            if (mAnime->mBase->GetTimer() >= 10.0f) {
                slot->MeltTask();
                for (int j = 0; j < 7; j++) {
                    slot->SetVariableString(sSlotTextNames[j], mUnk2C[i].c_str());
                }
            }
        }
    } else if (mUnk04 == 4 || mUnk04 == 5) {
        if (mUnkF0 == 0) {
            mAnime->mBase->MeltTask();
            if (mUnk04 == 4 && mAnime->mBase->GetTimer() > 10.0f) {
                mAnime->mBase->SetTimer(10.0f);
            }
            for (int i = 0; i < 3; i++) {
                atn::D2A_TaskInstance* slot = mAnime->mSlotL[i];
                slot->MeltTask();
                if (mUnk04 == 4 || i != 1) {
                    slot->SetVariableString(sTextName, mUnk2C[i].c_str());
                } else {
                    slot->SetVariableString(sTextName, L"");
                }
            }
            if (mUnk04 == 5) {
                atn::D2A_TaskInstanceBase<32, 8>* ok = GetSlotOk();
                ok->MeltTask();
                if (ok->GetTimer() > 10.0f) {
                    ok->SetTimer(10.0f);
                }
                float alpha = 200.0f * MIN(MAX((10.0f - ok->GetTimer()) / 5.0f, 0.0f), 1.0f);
                for (int i = 0; i < 3; i++) {
                    mAnime->mSlotL[i]->SetVariableColor(sColorName, alpha, 0);
                }
                for (int i = 0; i < 3; i++) {
                    ok->SetVariableColor(sOkColorNames[i], alpha, 0);
                    if (mUnkEC_20 || i != 0) {
                        ok->SetVariableString(sOkTextNames[i], mUnk2C[1].c_str());
                    } else {
                        ok->SetVariableString(sOkTextNames[i], L"");
                    }
                }
            }
        } else {
            GetItemPop()->MeltTask();
        }
    } else if (mUnk04 == 6) {
        if (mUnkEC_80) {
            mAnime->mBase->MeltTask();
        }
        atn::D2A_TaskInstanceBase<32, 8>* ok = GetSlotOk();
        ok->MeltTask();
        float alpha = 200.0f * MIN(MAX((5.0f - (ok->GetTimer() - 10.0f)) / 5.0f, 0.0f), 1.0f);
        for (int i = 0; i < 3; i++) {
            mAnime->mSlotL[i]->SetVariableColor(sColorName, alpha, 0);
        }
        for (int i = 0; i < 3; i++) {
            ok->SetVariableColor(sOkColorNames[i], 200.0f, 0);
            if (mUnkEC_20 || i != 0) {
                ok->SetVariableString(sOkTextNames[i], mUnk2C[1].c_str());
            } else {
                ok->SetVariableString(sOkTextNames[i], L"");
            }
        }
    } else if (mUnk04 == 7) {
        atn::D2A_TaskInstanceBase<32, 8>* pop = GetItemPop();
        pop->MeltTask();
        for (int i = 0; i < 3; i++) {
            pop->SetVariableString(sPopTextNames[i], mUnk2C[0].c_str());
        }
    }
}

void Unk8044D710::fn_80450590() {
    bool isWaiting = mUnk04 == 1 || mUnk04 == 2;
    if (!isWaiting && mItem != 0 && mUnk04 >= 3) {
        wchar_t text[64];
        memset(text, 0, sizeof(text));
        if (mUnk04 != 7) {
            if (mUnk04 == 3 || mUnk04 == 4) {
                for (int i = 2; i > 0; i--) {
                    mUnk2C[i] = mUnk2C[i - 1];
                }
                fn_804515A8(text);
                mUnk2C[0] = text;
            } else {
                wchar_t itemText[64];
                memset(itemText, 0, sizeof(itemText));
                MakeText(itemText);
                mUnk2C[1] = itemText;
            }
        } else {
            wchar_t itemText[64];
            memset(itemText, 0, sizeof(itemText));
            MakeText(itemText);
            mUnk2C[0] = itemText;
        }
    }
}

void Unk8044D710::fn_80450778() {
    if (Inventory::instance_ == 0 || mItem == 0) {
        return;
    }
    if (mItem->mId == ITEM_MONEY || mItem->mId == ITEM_MONEY_2) {
        Inventory::instance_->fn_8044D678(mNum);
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_801092C8(3, 0, mNum, 0);
        }
    } else if ((mItem != 0 && mItem->mUnkC0 == 3) || (mItem->mUnkAC & 0x100) == 0x100) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        const db::Skill* skill = mItem->mUnkC4 > 0 ? db::GetSkill(mItem->mUnkC4) : 0;
        if (player != 0 && skill != 0 && (lbl_8087F610 == 0 || player->IsUnkD())) {
            DamageResult result;
            fn_8003EA3C(&result, skill, player, player, 0, &lbl_807C6B90, 0, 0);
            if (BattleTask::instance_ != 0) {
                BattleTask::GetInstance()->fn_80108C10(result, player->GetChantCountPos(), 0, 0, 0, 1);
            }
        }
    } else {
        Inventory::instance_->fn_804439FC(mItem->mId, mNum, mUnkEC_40, 0, 0, 1, 1);
        if (BattleTask::instance_ != 0) {
            if (db::IsWeaponItemId(mItem->mId) && !mUnkEC_40) {
                BattleTask::instance_->fn_801092C8(2, 0, mItem->mId, mNum);
            } else if (mItem->mUnkBC != 6) {
                BattleTask::instance_->fn_801092C8(1, 0, mItem->mId, mNum);
            }
        }
    }
    if (mItem != 0 && mItem->mDoping.mUnk00 != 0 && GameUI::instance_ != 0) {
        GameUI::instance_->fn_803E5E64(mItem->mId, mNum, 1);
    }
}

int Unk8044D710::fn_80450A5C() const {
    return mItem != 0 ? mItem->mId : 0;
}

int Unk8044D710::fn_80450A78() const {
    if (mItem == 0) {
        return 0;
    }
    if (mItem->mId == 301) {
        return 1;
    }
    return IsRare();
}

void Unk8044D710::fn_80450B28() {
    if (gItemSlotAnimeBuffer != 0) {
        gItemSlotAnimeBuffer->FreezeTask();
    }
}

void Unk8044D710::fn_80450B44() {
    if (gItemSlotAnimeBuffer != 0) {
        gItemSlotAnimeBuffer->MeltTask();
    }
}

int Unk8044D710::fn_80450B60(int id) {
    if ((id >= 10001 && id <= 10008) || id == 10010) {
        return 1;
    }
    return 0;
}

int Unk8044D710::fn_80450B84(int tableId, int itemId, int a) {
    if (lbl_8087F610 != 0) {
        return 0;
    }
    const TreasureTable* table = db::GetTreasureTable(tableId);
    if (table != 0) {
        Inventory::CandidateList list;
        if (gItemSlotTextCache != 0) {
            gItemSlotTextCache->GetList(list, tableId, itemId, a);
        } else {
            for (unsigned int i = 0; i < table->mItemNum; i++) {
                const TreasureItem& item = table->mItems[i];
                if (item.mRate > 0.0f && item.mItemId > 0) {
                    Inventory::CandidateList items;
                    if (Inventory::instance_->fn_80445F44(items, item.mItemId, item.mUnk04, a)) {
                        for (unsigned int j = 0; j < items.size(); j++) {
                            list.push_back(items[j]);
                        }
                    }
                }
            }
        }
        if (list.size() > 1) {
            return 1;
        }
    }
    return 0;
}

int Unk8044D710::fn_804515A8(wchar_t* text) {
    if (mItem == 0 || text == 0) {
        return 0;
    }
    if (mTableId > 0) {
        const TreasureTable* table = db::GetTreasureTable(mTableId);
        if (table != 0) {
            Inventory::CandidateList list;
            if (gItemSlotTextCache != 0) {
                gItemSlotTextCache->GetList(list, mTableId, mUnkEC_01 ? mItem->mId : 0, !mUnkEC_01);
            } else {
                for (unsigned int i = 0; i < table->mItemNum; i++) {
                    const TreasureItem& item = table->mItems[i];
                    if (item.mRate > 0.0f && item.mItemId > 0) {
                        Inventory::CandidateList items;
                        if (Inventory::instance_->fn_80445F44(items, item.mItemId, item.mUnk04, 0)) {
                            for (unsigned int j = 0; j < items.size(); j++) {
                                list.push_back(items[j]);
                                list.back().mRate = MAX(item.mRate / items.size(), 1.0f);
                            }
                        }
                    }
                }
            }
            if (!list.empty()) {
                int sum = 0;
                for (unsigned int i = 0; i < list.size(); i++) {
                    sum += list[i].mRate;
                }
                int value = rand() % sum;
                for (unsigned int i = 0; i < list.size(); i++) {
                    const Inventory::Candidate& candidate = list[i];
                    if (value < candidate.mRate) {
                        Inventory::fn_80444CF8(text, candidate.mId, candidate.mNum, mUnkEC_40);
                        break;
                    }
                    value -= candidate.mRate;
                }
            } else {
                int tableId = mTableId;
                mTableId = 0;
                fn_804515A8(text);
                mTableId = tableId;
            }
        }
    } else if (db::IsWeaponItemId(mItem->mId)) {
        const ArmsParam* weapon = db::GetArmsParamByIndex(rand() % db::GetArmsParamNumber());
        if (!mUnkEC_40) {
            rand();
        }
        Inventory::fn_80444CF8(text, fn_80206BE4(weapon), 1, mUnkEC_40);
    } else if (db::IsArmorItemId(mItem->mId)) {
        const EquipParam* armor = db::GetEquipParamByIndex(rand() % db::GetEquipParamNumber());
        if (armor->mCategory == 2) {
            armor = db::GetEquipParam(0, armor->mNumber);
        } else if (armor->mCategory == 3) {
            armor = db::GetEquipParam(1, armor->mNumber);
        }
        Inventory::fn_80444CF8(text, db::GetItemIdByArmor(armor), 1, 1);
    } else if (mItem->mId == ITEM_MONEY) {
        int num = MAX(mNum * (rand() % 5 - 2), 1);
        Inventory::fn_80444CF8(text, mItem->mId, rand() % num, 1);
    } else if (mItem->mId == ITEM_MONEY_2) {
        Inventory::fn_80444CF8(text, mItem->mId, mNum, 1);
    } else {
        const db::Item* item = db::GetItemByIndex(rand() % db::GetItemNum());
        Inventory::fn_80444CF8(text, item->mId, rand() % (mNum * 5), 1);
    }
    return 1;
}

}  // namespace gmk
