#include "ShopIdentify.h"

#include <stdio.h>
#include <string.h>

#include <macros.h>

#include "Config.h"
#include "GameTextList.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "CampCommon.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/Font.h"
#include "atn/Pad.h"
#include "atn/SoundHandle.h"
#include "db/EquipParam.h"
#include "db/Item.h"
#include "std/basic_string.h"

ShopIdentify* gShopIdentify;

ShopIdentify* ShopIdentify::CreateInstance(atn::Task* parent, int shopNo, int town) {
    if (gShopIdentify == 0) {
        gShopIdentify = new (MEMORY_TAG_1, "", "", 0) ShopIdentify(parent, shopNo, town);
    }
    return gShopIdentify;
}

ShopIdentify::ShopIdentify(atn::Task* parent, int shopNo, int town)
    : ShopBase(parent, 2, shopNo, town), mIsLoaded(0), mMenuCursor(0), mListCursor(0), mListTop(0) {
    mTopBase = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_identify_top_base.d2a", 0);
    mTopBase->SetTaskPause(1);
    mIdentifyContent = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_identify_content.d2a", 0);
    mIdentifyContent->SetTaskPause(1);
    mIdentifyListBase = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_list_base.d2a", 0);
    mIdentifyListBase->SetTaskPause(1);
    for (int i = 0; i < ROW_MAX; i++) {
        mIdentifyList[i] = Layout::SetTask(this, "/data/d2anime/shop_material_list.d2a");
        mIdentifyList[i]->SetTaskPause(1);
    }
    mIdentify = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_identify.d2a", 0);
    mIdentify->SetTaskPause(1);
}

ShopIdentify::~ShopIdentify() {
    if (gShopIdentify != 0) {
        gShopIdentify = 0;
    }
}

// Makes the list of the items that are not identified, the last one first.
inline void ShopIdentify::MakeList() {
    mEntries.clear();
    Inventory* inventory = Inventory::instance_;
    int num = inventory->GetAppraiseNum();
    for (int i = 0; i < num; i++) {
        Entry entry;
        entry.mIndex = i;
        entry.mItemId = inventory->GetLostItemId(i);
        entry.mIsIdentified = 0;
        entry.mPrice = GetLostWeaponPrice(db::GetItem(entry.mItemId), 1.0f);
        mEntries.insert(mEntries.begin(), entry);
    }
}

bool ShopIdentify::Query() {
    if (IsChildTaskAllQueried() && !IsLoadingLayouts()) {
        fn_8057F8FC();
        ParseFile(mShopFile.GetBuffer(), mShopFile.GetSize());
        MakeList();

        StartTextLayout(mTopBase, 0.0f, 1, 1.0f, 0);
        mTopBase->FreezeTask();
        mIdentifyContent->SetTaskPause(0);
        mIdentifyContent->SetLoop(0);
        mIdentifyContent->FreezeTask();
        StartTextLayout(mIdentifyListBase, 0.0f, 1, 0.0f, 0);
        for (int i = 0; i < ROW_MAX; i++) {
            PlayLayout(mIdentifyList[i], 0.0f, 1, 1.0f, 0);
            mIdentifyList[i]->FreezeTask();
        }
        mIdentify->SetTaskPause(0);
        mIdentify->SetLoop(0);
        mIdentify->FreezeTask();
        mIsLoaded = 1;
        return true;
    }
    return false;
}

void ShopIdentify::LoopExecute() {
    switch (mState) {
    case 0:
        UpdateOpen();
        break;
    case 1:
        UpdateClose();
        break;
    case 2:
        UpdateMessage();
        break;
    case 3:
        UpdateQuestion();
        break;
    case 4:
        UpdateTopMenu();
        break;
    case 7:
        UpdateItemList();
        break;
    case 8:
        UpdateResult();
        break;
    case 5:
        UpdateSellList();
        break;
    case 6:
        UpdateSellCount();
        break;
    }
    fn_80580268();
}

void ShopIdentify::Draw() {
    fn_80580DE4();
    mTopBase->FreezeTask();
    HideLayout(mIdentifyContent);
    mIdentifyListBase->FreezeTask();
    for (int i = 0; i < ROW_MAX; i++) {
        HideLayout(mIdentifyList[i]);
    }
    mIdentify->FreezeTask();

    switch (mState) {
    case 4: {
        mTopBase->MeltTask();
        char name[64];
        sprintf(name, "lw_list_text_select%02d", mMenuCursor);
        gMenuCommonTask->SetTextCursor(mTopBase, name, 0);
        break;
    }
    case 7: {
        DrawItemList();
        if (mListCursor < (int)mEntries.size()) {
            DrawDetails(&mEntries[mListCursor], 1);
        }
        char name[64];
        sprintf(name, "list_cursor%d", mListCursor - mListTop + 1);
        atn::D2ARect rect = mIdentifyListBase->GetRect(name);
        gMenuCommonTask->SetLayoutCursor(mIdentifyList[mListCursor - mListTop], 0, &rect, 0);
        break;
    }
    case 8:
        DrawItemList();
        if (mListCursor < (int)mEntries.size()) {
            Entry* entry = &mEntries[mListCursor];
            DrawDetails(entry, 0);
            DrawResult(entry);
        }
        break;
    case 2:
    case 3:
        DrawTopMenu();
        break;
    case 5:
        fn_80580584();
        break;
    case 6:
        fn_80580694();
        break;
    }
}

void ShopIdentify::ChangeState(int state) {
    mIsActive = 1;
    mLastState = mState;
    mState = state;
    switch (state) {
    case 1:
        mIsActive = 0;
        fn_8057FB24();
        break;
    case 4:
        mCursor = mMenuCursor;
        mItemNum = 3;
        mTop = 0;
        mRowNum = 3;
        break;
    case 7:
        if (mLastState == 4) {
            MakeList();
            mListCursor = 0;
            mListTop = 0;
            mTop = 0;
        }
        if (mEntries.empty()) {
            PlaySystemSe(11);
            ShowMessage(1, 11, 0);
            mState = 4;
            ChangeState(2);
        } else {
            mCursor = mListCursor;
            mTop = mListTop;
            mItemNum = mEntries.size();
            mRowNum = ROW_MAX;
        }
        break;
    case 5:
        mCursor = mSellCursor;
        mTop = mSellTop;
        mRowNum = ROW_MAX;
        MakeSellList();
        if (mLastState == 4) {
            mCursor = 0;
            mTop = 0;
            mSellCursor = 0;
            mSellTop = 0;
        }
        if (mSellItems.size() == 0) {
            PlaySystemSe(11);
            ShowMessage(1, 10, 0);
            mState = 4;
            ChangeState(2);
        }
        break;
    case 6:
        mIsActive = 0;
        mCount = 1;
        if (mSellItems[mSellCursor].mIsOwned != 0) {
            mCountMax = Inventory::instance_->GetItemNum(mSellItems[mSellCursor].mItemId);
        } else {
            mCountMax = 1;
        }
        mMaterialCount->SetTimer(0.0f);
        break;
    case 8:
        mIsActive = 0;
        mIdentify->SetTimer(0.0f);
        break;
    case 3:
        mIsActive = 0;
        break;
    }
}

void ShopIdentify::AcceptQuestion(int state) {
    Entry* entry = &mEntries[mListCursor];
    if (state == 3) {
        PlaySystemSe(28);
        ChangeState(8);
        Inventory::instance_->SubMoney(entry->mPrice);
    } else if (state == 5) {
        SellItem(&mSellItems[mSellCursor], mCount);
        MakeSellList();
        PlaySystemSe(25);
        ChangeState(5);
    } else if (state == 4) {
        int next = SellIdentifiedItem(mListCursor, 1);
        PlaySystemSe(25);
        ChangeState(next);
    } else {
        PlaySystemSe(1);
        ChangeState(7);
    }
}

void ShopIdentify::CloseMessage(int no) {
    if (no == 17) {
        mLastState = SellIdentifiedItem(mListCursor, 0);
        PlaySystemSe(25);
    }
}

int ShopIdentify::SellIdentifiedItem(int& index, int takeItem) {
    Entry* entry = &mEntries[index];
    int price = GetSellPrice(db::GetItem(entry->mItemId), 1, 1.0f, 1.0f, 1.0f);
    if (takeItem) {
        Inventory::instance_->SubItem(entry->mItemId, 1);
    }
    Inventory::instance_->AddMoney(price);
    mEntries.erase(mEntries.begin() + index);
    if (!mEntries.empty()) {
        if (mEntries.size() <= ROW_MAX) {
            index = MIN(index, ROW_MAX - 1);
            mListTop = 0;
            if ((int)mEntries.size() <= index) {
                index = mEntries.size() - 1;
            }
        } else {
            if ((int)mEntries.size() < index + ROW_MAX) {
                index = mEntries.size() - ROW_MAX;
            }
            if ((int)mEntries.size() <= index) {
                index = mEntries.size() - 1;
            }
        }
        return 7;
    }
    return 4;
}

void ShopIdentify::UpdateTopMenu() {
    MoveCursor(1);
    mMenuCursor = mCursor;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        switch (mMenuCursor) {
        case 0:
            PlaySystemSe(1);
            ChangeState(7);
            break;
        case 1:
            PlaySystemSe(1);
            ChangeState(5);
            break;
        case 2:
            PlaySystemSe(2);
            ChangeState(1);
            break;
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        PlaySystemSe(2);
        ChangeState(1);
    }
}

inline int ShopIdentify::GetMessage(Entry* entry) {
    Inventory* inventory = Inventory::instance_;
    if (entry->mIsIdentified) {
        const db::Item* item = db::GetItem(entry->mItemId);
        if (item != 0 && !fn_80211648(item)) {
            return 3;
        }
        if (Inventory::instance_->GetItemNum(entry->mItemId) <= 0) {
            return 16;
        }
        return 6;
    }
    return inventory->mMoney < entry->mPrice;
}

void ShopIdentify::UpdateItemList() {
    MoveListCursorScroll(1);
    mListCursor = mCursor;
    mListTop = mTop;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        int message = GetMessage(&mEntries[mListCursor]);
        if (message == 0) {
            PlaySystemSe(1);
            ShowQuestion(1, 3, 0);
            ChangeState(3);
        } else if (message == 6) {
            PlaySystemSe(1);
            ShowQuestion(1, 4, 0);
            ChangeState(3);
        } else {
            PlaySystemSe(11);
            ShowMessage(1, message, 0);
            ChangeState(2);
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        PlaySystemSe(2);
        ChangeState(4);
    }
}

inline void ShopIdentify::RemoveUnidentified(const Entry& entry) {
    for (unsigned int i = 0; i < mEntries.size(); i++) {
        if (mEntries[i].mIndex > entry.mIndex) {
            mEntries[i].mIndex--;
        }
    }
    Inventory::instance_->FinishAppraise(entry.mIndex);
}

void ShopIdentify::UpdateResult() {
    if (mIdentify->IsFinished()) {
        atn::Pad* pad = atn::Pad::instance_;
        if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
            mEntries[mListCursor].mIsIdentified = 1;
            int num = Inventory::instance_->GetTotalItemNum(mEntries[mListCursor].mItemId);
            RemoveUnidentified(mEntries[mListCursor]);
            PlaySystemSe(1);
            if (num >= 10) {
                ShowMessage(1, 17, 0);
                ChangeState(2);
            } else {
                ChangeState(7);
            }
        }
    }
}

void ShopIdentify::DrawTopMenu() {
    if (mLastState == 4) {
        mTopBase->MeltTask();
    } else if (mLastState == 5) {
        fn_805807A8();
    } else if (mLastState == 6) {
        fn_805807A8();
        if (mSellItems.size() != 0 && mSellCursor < (int)mSellItems.size()) {
            Unk3300* item = &mSellItems[mSellCursor];
            fn_8058100C(item->mItemId);
            fn_805811E0(item->mItemId);
            SetHelpText(item->mItemId, item->mIsOwned);
        }
        SetListCursor(mMaterialListBase, mMaterialList[mSellCursor - mSellTop], mSellCursor, mSellTop, 1);
    } else if (mLastState == 7 || mLastState == 8) {
        DrawItemList();
        if (mListCursor < (int)mEntries.size()) {
            DrawDetails(&mEntries[mListCursor], 1);
        }
        char name[64];
        sprintf(name, "list_cursor%d", mListCursor - mListTop + 1);
        atn::D2ARect rect = mIdentifyListBase->GetRect(name);
        gMenuCommonTask->SetLayoutCursor(mIdentifyList[mListCursor - mListTop], 0, &rect, 1);
    }
}

void ShopIdentify::DrawItemList() {
    mIdentifyListBase->MeltTask();
    MoveScrollBar(mIdentifyListBase, mTop, mEntries.size(), ROW_MAX);
    char name[64];
    atn::D2ARect rect;
    for (int i = 0; i < ROW_MAX; i++) {
        sprintf(name, "list_point%d", i + 1);
        rect = mIdentifyListBase->GetRect(name);
        mIdentifyList[i]->SetVariableRect("basePos", rect);
        mIdentifyList[i]->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
        int index = i + mTop;
        if (index < (int)mEntries.size()) {
            int icon;
            Entry* entry = &mEntries[index];
            const db::Item* item = db::GetItem(entry->mItemId);
            if (entry->mIsIdentified) {
                mIdentifyList[i]->SetVariableString("itemName", item->mName);
                mIdentifyList[i]->SetVariableFloat("showPrice", 0.0f);
                mIdentifyList[i]->SetVariableFloat("nonePrice", 1.0f);
                mIdentifyList[i]->SetVariableString("price", L"");
                mIdentifyList[i]->SetVariableString("num", L"1");
                icon = Inventory::instance_->GetIconCell(item);
                if (!fn_80211648(item) || Inventory::instance_->GetItemNum(entry->mItemId) <= 0) {
                    mIdentifyList[i]->SetVariableColor("itemCol", 128.0f, 128.0f, 128.0f);
                }
            } else {
                const ArmsParam* weapon = db::GetWeaponByItemId(entry->mItemId);
                if (weapon != 0) {
                    mIdentifyList[i]->SetVariableString("itemName", gGameTextList->GetText(weapon->mKind + 235));
                } else {
                    mIdentifyList[i]->SetVariableString("itemName", L"WEAPON");
                }
                mIdentifyList[i]->SetVariableFloat("showPrice", 1.0f);
                mIdentifyList[i]->SetVariableFloat("nonePrice", 0.0f);
                mIdentifyList[i]->SetVariableNumber("price", entry->mPrice, 0);
                mIdentifyList[i]->SetVariableString("num", L"1");
                icon = Inventory::instance_->GetUnknownIconCell();
            }
            atn::Vector4 uv = Inventory::instance_->GetIconUv(icon);
            mIdentifyList[i]->SetVariableUv("iconUv", uv);
            mIdentifyList[i]->MeltTask();
        }
    }
}

void ShopIdentify::DrawDetails(Entry* entry, int showHelp) {
    mIdentifyContent->MeltTask();
    mIdentifyContent->SetVInt("myMoney", Inventory::instance_->mMoney, 0);
    const db::Item* item = db::GetItem(entry->mItemId);
    if (entry->mIsIdentified == 0 || (item != 0 && !fn_80211648(item))) {
        mIdentifyContent->GetVars().SetVariableFloat("showSell", 0.0f);
    } else {
        mIdentifyContent->GetVars().SetVariableFloat("showSell", 1.0f);
        mIdentifyContent->SetVInt("price", GetSellPrice(item, 1, 1.0f, 1.0f, 1.0f), 0);
    }
    float width = atn::Font::instance_->GetFontSizeUnicode(
        14.0f, mIdentifyContent->GetVariableString("string0012(1)")->GetValue(0, 0).c_str(), true, 1, 0.0f);
    mIdentifyContent->GetVars().SetVariablePos("pos0011", 175.0f - width - 16.0f, 0);
    width = atn::Font::instance_->GetFontSizeUnicode(
        14.0f, mIdentifyContent->GetVariableString("string0010(1)")->GetValue(0, 0).c_str(), true, 1, 0.0f);
    mIdentifyContent->GetVars().SetVariablePos("pos0009", 175.0f - width - 16.0f, 0);
    if (showHelp) {
        if (entry->mIsIdentified) {
            const db::Item* help = db::GetItem(entry->mItemId);
            if (help != 0) {
                gMenuCommonTask->SetHelp(help->mHelp, 0);
            }
        } else {
            MenuCommonTask::GetInstance()->SetHelp(GetMenuText(1, 347), 0);
        }
        if (Config::instance_->mUI.mUnk18 != 0) {
            gMenuCommonTask->DrawItemName(entry->mItemId);
        }
    }
}

void ShopIdentify::DrawResult(Entry* entry) {
    mIdentify->MeltTask();
    const db::Item* item = db::GetItem(entry->mItemId);
    const ArmsParam* weapon = db::GetWeaponByItemId(entry->mItemId);
    std::wstring name;
    if (weapon != 0) {
        name = gGameTextList->GetText(weapon->mKind + 235);
    }
    mIdentify->GetVars().SetVariableString("before", GetMenuTextFormat(0, 10080, name.c_str()));
    mIdentify->GetVars().SetVariableString("after", item->mName);
    atn::Vector4 uv = Inventory::instance_->GetIconUv(Inventory::instance_->GetIconCell(item));
    mIdentify->SetVariableUv("iconUv01", uv);
    float width = atn::Font::instance_->GetFontSizeUnicode(
        14.0f, mIdentify->GetVars().GetVariableString("string0012(1)(1)")->GetValue(0, 0).c_str(), true, 1, 0.0f);
    mIdentify->GetVars().SetVariablePos("pos0011", 155.0f - width - 16.0f, 0);
}

void ShopIdentify::RefreshList() {
    if (mState == 5) {
        MakeSellList();
    }
}

int ShopIdentify::GetShopType() {
    return 3;
}
