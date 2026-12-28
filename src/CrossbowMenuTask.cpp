#include "CrossbowMenuTask.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GameTask.h"
#include "GameUI.h"
#include "Inventory.h"
#include "MP/Manager2.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "atn/D2A_Task.h"
#include "atn/StringUtil.h"
#include "db/ArrowSet.h"
#include "db/Item.h"
#include "db/Skill.h"

CrossbowMenuTask* gCrossbowMenuTask = 0;

static CrossbowMenuTask::ArrowIcon sUnk80782900[7] = {
    { 0, atn::Color(190.0f / 255.0f, 100.0f / 255.0f, 240.0f / 255.0f, 1.0f) },
    { 1, atn::Color(1.0f, 100.0f / 255.0f, 100.0f / 255.0f, 1.0f) },
    { 2, atn::Color(1.0f, 180.0f / 255.0f, 0.0f, 1.0f) },
    { 3, atn::Color(220.0f / 255.0f, 220.0f / 255.0f, 220.0f / 255.0f, 1.0f) },
    { 4, atn::Color(208.0f / 255.0f, 240.0f / 255.0f, 95.0f / 255.0f, 1.0f) },
    { 5, atn::Color(240.0f / 255.0f, 170.0f / 255.0f, 170.0f / 255.0f, 1.0f) },
    { 6, atn::Color(240.0f / 255.0f, 240.0f / 255.0f, 90.0f / 255.0f, 1.0f) },
};

CrossbowMenuTask* CrossbowMenuTask::SetTask(atn::Task* parent) {
    if (gCrossbowMenuTask == 0) {
        gCrossbowMenuTask = new (MEMORY_TAG_1, "", "", 0) CrossbowMenuTask(parent);
    }
    return gCrossbowMenuTask;
}

CrossbowMenuTask::CrossbowMenuTask(atn::Task* parent)
    : atn::Task(parent), mUnk150(0), mUnk154(1), mUnk158(101), mUnk15C(1), mUnk160(1) {
    mUnk48 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_bowgun_select.d2a", 0);
    mUnk48->SetTaskPause(1);
}

CrossbowMenuTask::~CrossbowMenuTask() {
    if (gCrossbowMenuTask != 0) {
        gCrossbowMenuTask = 0;
    }
}

bool CrossbowMenuTask::Query() {
    if (!IsChildTaskAllQueried()) {
        return false;
    }
    mUnk48->SetTaskPause(0);
    mUnk48->SetTimerStep(0.0f);
    mUnk48->SetLoop(0);
    MakeItemList();
    return true;
}

void CrossbowMenuTask::MakeItemList() {
    mUnk158 = GameTask::instance_->GetGlobalFlag(0x6D);
    if (mUnk158 == 0) {
        mUnk158 = 101;
    } else if (mUnk160 != 0) {
        mUnk150 = 0;
    }
    mItemIds.clear();
    mUnk160 = 1;
    const ArrowSet* arrowSet = GetArrowSet(GameTask::instance_->GetGlobalFlag(0x64));
    if (arrowSet == 0 || arrowSet->mItemIds.size() == 0) {
        mItemIds.push_back(mUnk158);
        for (int i = 0; i < db::GetSkillNum(); i++) {
            int itemId = Inventory::Order()->fn_804446BC(5, db::GetSkillList()[i].mId);
            if (itemId != 0 && itemId != mUnk158) {
                mItemIds.push_back(itemId);
                mUnk160 = 0;
            }
        }
        mItemIds.push_back(412);
    } else {
        int found = 0;
        for (unsigned int i = 0; i < arrowSet->mItemIds.size(); i++) {
            if (mUnk158 == arrowSet->mItemIds[i]) {
                mItemIds.insert(mItemIds.begin(), arrowSet->mItemIds[i]);
                found = 1;
            } else {
                mItemIds.push_back(arrowSet->mItemIds[i]);
            }
        }
        if (!found && !mItemIds.empty()) {
            mUnk158 = mItemIds[0];
        }
    }
}

void CrossbowMenuTask::ResetCursor() {
    mUnk150 = 0;
}

void CrossbowMenuTask::LoopExecute() {
    if (mUnk154 != 0) {
        MakeItemList();
        mUnk154 = 0;
    }
    int count = 1;
    for (unsigned int i = 1; i < mItemIds.size(); i++) {
        const db::Item* item = db::GetItem(mItemIds[i]);
        if (item != 0 && (fn_80211734(item) != 0 || Inventory::instance_->GetItemNum(mItemIds[i]) > 0)) {
            count++;
        }
    }
    mUnk160 = count <= 1;
    if (mUnk15C == 1) {
        if (mUnk48->GetTimer() >= 10.0f) {
            mUnk15C = 0;
            mUnk48->SetTimer(10.0f);
            mUnk48->SetTimerStep(0.0f);
        }
    } else if (mUnk15C == 2) {
        if (mUnk48->GetTimer() >= 15.0f) {
            mUnk15C = 0;
            mUnk48->SetTimer(10.0f);
            mUnk48->SetTimerStep(0.0f);
        }
    } else if (mUnk15C == 3) {
        if (mUnk48->GetTimer() >= 20.0f) {
            mUnk15C = 0;
            mUnk48->SetTimer(10.0f);
            mUnk48->SetTimerStep(0.0f);
        }
    }
}

void CrossbowMenuTask::Draw() {
    if (mItemIds.empty() || mUnk154 != 0) {
        return;
    }
    if (mUnk15C == 2) {
        MoveSelection(-1, 0);
        SetArrowSlot(mUnk150, 1);
        MoveSelection(1, 0);
        SetArrowSlot(mUnk150, 2);
        MoveSelection(1, 0);
        SetArrowSlot(mUnk150, 3);
        MoveSelection(1, 0);
        SetArrowSlot(mUnk150, 4);
        MoveSelection(-1, 0);
        MoveSelection(-1, 0);
    } else {
        MoveSelection(-1, 0);
        MoveSelection(-1, 0);
        SetArrowSlot(mUnk150, 1);
        MoveSelection(1, 0);
        SetArrowSlot(mUnk150, 2);
        MoveSelection(1, 0);
        SetArrowSlot(mUnk150, 3);
        MoveSelection(1, 0);
        SetArrowSlot(mUnk150, 4);
        MoveSelection(-1, 0);
    }
    if (mUnk160 != 0) {
        mUnk48->GetVars().SetVariableFloat("multiArrow", 0.0f);
    } else {
        mUnk48->GetVars().SetVariableFloat("multiArrow", 1.0f);
    }
    if (mItemIds[mUnk150] == 412) {
        GameUI::instance_->mIsRotateRingShown = 1;
    }
}

void CrossbowMenuTask::SetArrowSlot(int index, int slot) {
    wchar_t nameBuf[64];
    char arrowName[64];
    char arrowNum[64];
    char iconIndex[64];
    char showIcon[64];
    char iconColor[64];
    sprintf(arrowName, "arrowName%02d", slot);
    sprintf(arrowNum, "arrowNum%02d", slot);
    sprintf(iconIndex, "iconIndex%02d", slot);
    sprintf(showIcon, "showIcon%02d", slot);
    sprintf(iconColor, "iconColor%02d", slot);
    const db::Item* item = db::GetItem(mItemIds[index]);
    if (item == 0) {
        return;
    }
    int num = Inventory::instance_->GetItemNum(mItemIds[index]);
    ArrowIcon icon = GetArrowIcon(item);
    mUnk48->GetVars().SetVariableFloat(showIcon, icon.mIndex < 0 ? 0.0f : 1.0f);
    mUnk48->GetVars().SetVariableFloat(iconIndex, (float)icon.mIndex);
    mUnk48->SetVColorRGB(iconColor, 255.0f * icon.mColor.r, 255.0f * icon.mColor.g, 255.0f * icon.mColor.b);
    char numStr[32];
    sprintf(numStr, "%d", num);
    if (fn_80211734(item) != 0) {
        strcpy(numStr, "--");
    }
    int flag = GameTask::instance_->GetGlobalFlag(0xDA);
    if (flag > 0 && item->mId == 101) {
        atn::swprintf(nameBuf, L"%s + %d", item->mName, flag / 10);
    } else {
        atn::swprintf(nameBuf, L"%s", item->mName);
    }
    if (gManager2 != 0 && item->mId == 101) {
        PlayerTask* player = PlayerManager::instance_->GetCharaTop();
        int skillId = 0;
        if (player->mParam->mArmsType == 3 || player->mCharaId == 700018) {
            const db::Skill* skill = db::GetSkill(player->mStatus.mSkillPacks[0].mSkillIds[0]);
            if (skill != 0 && skill->mBaseSkillId > 0) {
                skillId = skill->mBaseSkillId;
            }
        } else if (player->mCharaId == 700022 || player->mCharaId == 700023) {
            skillId = player->mStatus.mSkillPacks[1].mSkillIds[0];
        }
        if (skillId > 0) {
            const db::Skill* skill = db::GetSkill(skillId);
            atn::swprintf(nameBuf, L"%s", skill->mName);
        }
    }
    mUnk48->GetVars().SetVariableString(arrowName, nameBuf);
    mUnk48->SetVString(arrowNum, numStr);
}

void CrossbowMenuTask::Open() {
    mUnk154 = 1;
    mUnk48->SetTimer(0.0f);
    mUnk48->SetTimerStep(1.0f);
    mUnk15C = 1;
}

void CrossbowMenuTask::MoveSelection(int step, int animate) {
    if (animate != 0 && mUnk160 != 0) {
        return;
    }
    if (step != 0) {
        int dir = step > 0 ? 1 : -1;
        if (animate != 0) {
            if (dir < 0) {
                mUnk15C = 2;
                mUnk48->SetTimerStep(1.0f);
                mUnk48->SetTimer(10.0f);
            } else if (dir > 0) {
                mUnk15C = 3;
                mUnk48->SetTimerStep(1.0f);
                mUnk48->SetTimer(15.0f);
            }
        }
        for (unsigned int i = 0; i < mItemIds.size(); i++) {
            mUnk150 += dir;
            if (mUnk150 < 0) {
                mUnk150 = mItemIds.size() - 1;
            }
            if ((unsigned int)mUnk150 >= mItemIds.size()) {
                mUnk150 = 0;
            }
            if (mUnk150 == 0) {
                return;
            }
            const db::Item* item = db::GetItem(mItemIds[mUnk150]);
            if (item != 0 && (fn_80211734(item) != 0 || Inventory::instance_->GetItemNum(item->mId) > 0)) {
                return;
            }
        }
    }
    mUnk150 = 0;
}

int CrossbowMenuTask::GetSelectedSkillId() const {
    int skillId = -1;
    int itemId = mItemIds[mUnk150];
    if (itemId != 0 && Inventory::instance_->GetItemNum(itemId) > 0) {
        const db::Item* item = db::GetItem(itemId);
        skillId = item->mSkillId;
        if (itemId == 0x71) {
            skillId += rand() % 3;
        }
    }
    return skillId;
}

void CrossbowMenuTask::UseSelectedArrow() {
    int itemId = mItemIds[mUnk150];
    if (itemId != 0) {
        const db::Item* item = db::GetItem(itemId);
        if (item != 0 && fn_80211734(item) == 0) {
            Inventory::instance_->SubItem(itemId, 1);
        }
    }
}

CrossbowMenuTask::ArrowIcon CrossbowMenuTask::GetArrowIcon(const db::Item* item) {
    if (item != 0) {
        if (item->mId == 0x69) {
            return sUnk80782900[1];
        }
        if (item->mId == 0x71) {
            return sUnk80782900[4];
        }
        if (item->mId == 0x6F) {
            return sUnk80782900[5];
        }
        if (item->mId == 0x70) {
            return sUnk80782900[6];
        }
        if (item->mId == 0x6C) {
            return sUnk80782900[1];
        }
        if (item->mId == 0x72) {
            return sUnk80782900[4];
        }
        for (int i = 0; i < 2; i++) {
            if (item->mSPs[i].mCondition == 5 || item->mSPs[i].mCondition == 6) {
                return sUnk80782900[0];
            }
        }
        const db::Skill* skill = db::GetSkill(item->mSkillId);
        if (skill != 0 && skill->mCondition.mFlags != 0) {
            return sUnk80782900[2];
        }
    }
    return sUnk80782900[3];
}
