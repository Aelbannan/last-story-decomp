#include "NewCampPartsItem.h"

#include <algorithm>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include <macros.h>

#include "Config.h"
#include "GameTextList.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "NewCampTask.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/EquipParam.h"

extern "C" {
int fn_8021150C(int id);                              // index of an item
int fn_8021175C(const db::Item* item);                // is it item 101
int fn_8011728C(int category, const db::Item* item);  // is the item in a category of the menu
int fn_801173A8(const db::Item* item);                // place of the category of an item
const wchar_t* fn_8011745C(int category);             // name of a category

// Start an animation. The arguments are visible, first frame, loop and speed.
void fn_805113EC(atn::D3Anime* anime, int visible, float timer, int loop, float step);
void fn_805114D8(atn::D3AnimeInstance* anime, int visible, float timer, int loop, float step);
void fn_805115D4(atn::D2A_Task* task, int visible, float timer, int loop, float step);

void fn_804A3C24(MenuCommonTask* menu, const wchar_t* text, int arg);  // text of the help line
float fn_804A4264(MenuCommonTask* menu);                               // place of the help line
// Move a cursor with the pad and play a sound.
void fn_804A436C(int* cursor, int num, int width, int loop, int sound);
void fn_804A4494(int* cursor, int* top, int num, int rowNum, int loop, int sound);
void fn_804A4930(atn::D2A_TaskInstanceBase<32, 8>* model, int top, int num, int rowNum);  // sets a scroll bar
void fn_804A7DD4(MenuCommonTask* menu, int itemId);
}

static const NewCampPartsBase::PartName sPartNames[NewCampPartsItem::PART_NUM] = {
    {"shop_board01_0001", "item_logo.d2a", false},
    {"item_board01_0001", "", false},
    {"shop_board03_1001", "item_sort.d2a", false},
    {"protector_in_board18_1001", "", false},
    {"protector_in_board18_1002", "", false},
    {"shop_board04_1001", "item_menu.d2a", false},
    {"shop_board04_1002", "item_menu.d2a", false},
    {"shop_board04_1003", "item_menu.d2a", false},
    {"shop_board04_1004", "item_menu.d2a", false},
    {"shop_board04_1005", "item_menu.d2a", false},
    {"shop_board04_1006", "item_menu.d2a", false},
    {"shop_board04_1007", "item_menu_all.d2a", false},
};

static const char* const sLocatorSetName = "item_board";

// Moves the board away while the hints are shown.
static const atn::Vector3 sHintOffset(0.0f, 340.0f, 0.0f);

// Name of an item without the "+1" at its end.
static void GetBaseName(wchar_t* text, const wchar_t* name) {
    atn::swprintf(text, L"%s\0", name);
    wchar_t* plus = wcschr(text, L'+');
    if (plus != 0) {
        *plus = 0;
    }
}

// Orders of the list. The names are descriptive.
struct ItemTypeLess {
    bool operator()(const NewCampPartsItem::Entry& a, const NewCampPartsItem::Entry& b) const {
        const db::Item* itemA = a.mItem;
        const db::Item* itemB = b.mItem;
        int categoryA = fn_801173A8(itemA);
        int categoryB = fn_801173A8(itemB);
        if (categoryA != categoryB) {
            return categoryA < categoryB;
        }
        if (itemA->mUnkBC != itemB->mUnkBC) {
            return itemA->mUnkBC < itemB->mUnkBC;
        }
        if (itemA->mUnkBC != 2 && itemB->mUnkBC != 2 && itemA->mUnkBC != 3 && itemB->mUnkBC != 3) {
            return a.mItemIndex < b.mItemIndex;
        }
        if (a.mIsOwned != 0 && b.mIsOwned == 0) {
            return true;
        }
        if (a.mIsOwned == 0 && b.mIsOwned != 0) {
            return false;
        }
        const ArmsParam* weaponA = 0;
        const ArmsParam* weaponB = 0;
        if (db::IsWeaponItemId(a.mItemId)) {
            weaponA = db::GetWeaponByItemId(a.mItemId);
        }
        if (db::IsWeaponItemId(b.mItemId)) {
            weaponB = db::GetWeaponByItemId(b.mItemId);
        }
        if (weaponA != 0 && weaponB != 0 && weaponA->mCategory != weaponB->mCategory) {
            return weaponA->mCategory < weaponB->mCategory;
        }
        const wchar_t* nameA = itemA->mName;
        if (a.mIsOwned == 0 && weaponA != 0) {
            nameA = lbl_8087F1E4->GetText(weaponA->mUnkB8 + 235);
        }
        const wchar_t* nameB = itemB->mName;
        if (b.mIsOwned == 0 && weaponB != 0) {
            nameB = lbl_8087F1E4->GetText(weaponB->mUnkB8 + 235);
        }
        wchar_t baseA[64];
        wchar_t baseB[64];
        GetBaseName(baseA, nameA);
        GetBaseName(baseB, nameB);
        if (wcscmp(baseA, baseB) == 0) {
            if (a.mIsOwned == 0 && b.mIsOwned == 0) {
                if (wcscmp(itemA->mName, itemB->mName) == 0) {
                    return a.mOrder < b.mOrder;
                }
                return wcscmp(itemA->mName, itemB->mName) < 0;
            }
            int lengthA = wcslen(nameA);
            int lengthB = wcslen(nameB);
            if (lengthA != lengthB) {
                return lengthA < lengthB;
            }
        }
        return wcscmp(nameA, nameB) < 0;
    }
};

struct ItemOrderLess {
    bool operator()(const NewCampPartsItem::Entry& a, const NewCampPartsItem::Entry& b) const {
        return a.mOrder < b.mOrder;
    }
};

NewCampPartsItem* NewCampPartsItem::SetTask(NewCampTask* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) NewCampPartsItem(parent);
    }
    return 0;
}

NewCampPartsItem::NewCampPartsItem(NewCampTask* parent)
    : NewCampPartsBase(parent), mUnkE0(0), mUnkEC(0), mUnk11C(0), mUnk120(0), mUnk124(0), mUnk128(0.0f, 0.0f, 0.0f) {
    mUnk98 = "item_board";
    mUnkE4 = 0;
    mUnkE8 = 0;
    mUnk4C = PART_NUM;
    if (mUnk4C > 0) {
        mUnk50.Reset(new (MEMORY_TAG_1, "", "", 0) LayoutPart[mUnk4C]);
        fn_8050FB3C(mUnk4C, mUnk50.Get(), sPartNames, 0, 0);
        fn_8050FC8C(mUnk4C, mUnk50.Get(), 1);
    }
    mUnk5C.VFunc01("camera/ui/item_camera.xsca");
    mUnkD4.clear();
    mUnk11C = atn::D3Anime::SetTask(this, "/data/d2anime/item_list_base.d2a", 1);
    mUnk11C->SetTaskPause(1);
    mUnk120 = atn::D3Anime::SetTask(this, "/data/d2anime/shop_text_noitem.d2a", 1);
    mUnk120->SetTaskPause(1);
    for (int i = 0; i < ROW_NUM; i++) {
        mUnkF4[i] = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/item_list.d2a", 1);
        mUnkF4[i]->SetTaskPause(1);
    }
    mUnk124 = atn::D3AnimeInstance::SetTask(this, "scroll_bar.d2a", 1);
    mUnk124->SetTaskPause(1);
    mUnkF0 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_sort.d2a", 0);
    mUnkF0->SetTaskPause(1);
}

NewCampPartsItem::~NewCampPartsItem() {}

int NewCampPartsItem::VFunc17() {
    return 0;
}

void NewCampPartsItem::VFunc05(MapTask* map) {
    fn_8050FD3C(map, mUnk50.Get(), sPartNames, mUnk4C, sLocatorSetName);
    mUnk80 = 0;
    mUnk84 = CATEGORY_NUM;
    mUnk88 = 0;
    mUnk8C = CATEGORY_NUM;
    mUnkE4 = 0;
    mUnkE8 = 0;
    mUnk11C->SetTaskPause(0);
    mUnk120->SetTaskPause(0);
    for (int i = 0; i < ROW_NUM; i++) {
        mUnkF4[i]->SetTaskPause(0);
    }
    mUnk124->SetTaskPause(0);
    mUnkF0->SetTaskPause(0);
}

void NewCampPartsItem::LoopExecute() {
    VFunc06();
}

void NewCampPartsItem::Draw() {
    int isActive = 0;
    if (fn_8050FD24() && mUnk48->mUnk11F8 != 1) {
        isActive = 1;
    }
    VFunc13(isActive);

    atn::Vector3 offset = mUnk48->mUnk464 == 8 ? sHintOffset : lbl_807C7030;
    mUnk128 = atn::Lerp(mUnk128, offset, 0.2f);
    for (int i = 0; i < mUnk4C; i++) {
        LayoutPart* part = &mUnk50[i];
        VFunc22(part, 0, 7, 0.0f);
        if (part->GetInstance() != 0) {
            atn::Matrix3x4 matrix(part->GetInstance()->mMtx);
            matrix.SetTranslation(matrix.GetTranslation() + mUnk128);
            part->GetInstance()->fn_8009EE30(matrix);
        }
        VFunc20(part, "reference");
        VFunc19(part, "reference");
        VFunc21(part);
    }

    char name[0x40];
    atn::D2ARect rect;
    LayoutPart* cursor = &mUnk50[mUnkE0 + PART_CATEGORY];
    for (int i = 0; i < CATEGORY_NUM; i++) {
        LayoutPart* part = &mUnk50[i + PART_CATEGORY];
        if (part->mAnime->GetModel() != 0) {
            if (mUnkE0 == i) {
                part->mAnime->GetModel()->SetTimer(11.0f);
                if (isActive) {
                    int isList = mUnk7C != STATE_CATEGORY;
                    sprintf(name, "cursor_point");
                    rect = cursor->mAnime->GetModel()->GetRect(name);
                    fn_805118B8(cursor->mAnime->GetModel(), 0, cursor, rect, isList);
                }
            } else {
                part->mAnime->GetModel()->SetTimer(10.0f);
            }
        }
    }

    fn_8051125C(&mUnk50[PART_ALL], mUnk11C, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f),
                "reference");
    fn_8051125C(&mUnk50[PART_ALL], mUnk120, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f),
                "reference");
    fn_805112AC(&mUnk50[PART_ALL], mUnk124, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f),
                "reference");
    if (mUnk11C->GetModel() != 0) {
        for (int i = 0; i < ROW_NUM; i++) {
            if (mUnkF4[i]->GetModel() != 0) {
                sprintf(name, "item_list%d", i + 1);
                rect = mUnk11C->GetModel()->GetRect(name);
                mUnkF4[i]->GetModel()->SetVariableRect("base_point", rect);
                fn_805112AC(&mUnk50[PART_ALL], mUnkF4[i], atn::Vector3(0.0f, 0.0f, 0.0f),
                            atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
            }
        }
        if (mUnk7C == STATE_LIST) {
            int row = mUnkE4 - mUnkE8;
            sprintf(name, "item_cursor%d", row + 1);
            rect = mUnk11C->GetModel()->GetRect(name);
            fn_805119CC(mUnkF4[row]->GetModel(), 0, &mUnk50[PART_ALL], rect, 0);
        }
        if (mUnk124->GetModel() != 0) {
            sprintf(name, "scroll_point");
            rect = mUnk11C->GetModel()->GetRect(name);
            mUnk124->GetModel()->SetVariableRect("basePos", rect);
            mUnk124->GetModel()->SetVariableFloat("s_hightMax", 245.0f);
            fn_804A4930(mUnk124->GetModel(), mUnkE8, mUnkD4.size(), ROW_NUM);
        }
    }

    if (mUnkF0 != 0) {
        mUnkF0->FreezeTask();
        if (mUnk7C == STATE_LIST && fn_804A4264(lbl_8087F580) >= -5.0f) {
            mUnkF0->MeltTask();
            rect.mField00 = 515.0f;
            rect.mField04 = 360.0f;
            rect.mField08 = rect.mField0C = 1.0f;
            mUnkF0->fn_801F4728("basePos", rect);
            mUnkF0->GetVars().SetVariableString("sortMainName", fn_80116FC0(0, 406));
            mUnkF0->GetVars().SetVariableString("sortSubName", fn_80116FC0(0, 407));
            if (mUnkEC == 0) {
                mUnkF0->GetVars().SetVariableFloat("sortID", 1.0f);
                mUnkF0->GetVars().SetVariableFloat("sortSub", 0.0f);
            } else if (mUnkEC == 1) {
                mUnkF0->GetVars().SetVariableFloat("sortID", 0.0f);
                mUnkF0->GetVars().SetVariableFloat("sortSub", 1.0f);
            }
        }
    }
}

void NewCampPartsItem::VFunc06() {
    if (!mUnk96) {
        return;
    }
    int isLoaded = 1;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->IsLoading()) {
            isLoaded = 0;
            break;
        }
    }
    if (mUnk11C->IsLoading()) {
        isLoaded = 0;
    }
    if (mUnk120->IsLoading()) {
        isLoaded = 0;
    }
    for (int i = 0; i < ROW_NUM; i++) {
        if (mUnkF4[i]->IsLoading()) {
            isLoaded = 0;
        }
    }
    if (!isLoaded) {
        return;
    }

    for (int i = 0; i < mUnk4C; i++) {
        fn_805113EC(mUnk50[i].mAnime, 1, 0.0f, 0, 1.0f);
    }
    fn_805113EC(mUnk11C, 1, 0.0f, 0, 1.0f);
    fn_805113EC(mUnk120, 0, 0.0f, 0, 1.0f);
    for (int i = 0; i < ROW_NUM; i++) {
        fn_805114D8(mUnkF4[i], 0, 0.0f, 0, 1.0f);
    }
    fn_805114D8(mUnk124, 1, 0.0f, 0, 1.0f);
    fn_805115D4(mUnkF0, 1, 0.0f, 0, 1.0f);
    for (int i = 0; i < CATEGORY_NUM; i++) {
        LayoutPart* part = &mUnk50[i + PART_CATEGORY];
        if (part->mAnime->GetModel() != 0) {
            part->mAnime->GetModel()->SetVariableString("name", fn_8011745C(i));
            part->mAnime->GetModel()->SetTimerStep(0.0f);
            part->mAnime->GetModel()->SetTimer(10.0f);
        }
    }
    if (mUnk120->GetModel() != 0) {
        mUnk120->GetModel()->SetVariableString("message", fn_80116FC0(0, 10049));
    }
    fn_80517B40();
    fn_8051B168();
    VFunc16();
    mUnk96 = false;
}

void NewCampPartsItem::VFunc07() {
    mUnk96 = true;
    mUnkEC = 0;
    mUnk80 = 0;
    mUnkE0 = 0;
    mUnkE4 = 0;
    mUnkE8 = 0;
    fn_80517B40();
    fn_8051B168();
}

void NewCampPartsItem::VFunc08() {
    mUnk58 = -1.0f;
    mUnkD4.clear();
    SetState(STATE_CATEGORY);
    mUnkEC = 0;
    mUnk128 = lbl_807C7030;
    mUnk96 = false;
}

void NewCampPartsItem::VFunc13(int visible) {
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mUnk3C) {
            if (mUnk50[i].mAnime != 0) {
                mUnk50[i].mAnime->SetVisible(visible);
            }
            if (mUnk50[i].mUnk08 != 0) {
                mUnk50[i].mUnk08->mUnk88_31 = visible == 0;
            }
        }
    }
}

void NewCampPartsItem::VFunc09() {
    switch (mUnk7C) {
        case STATE_CATEGORY:
            fn_8051B440();
            break;
        case STATE_LIST:
            fn_8051B548();
            break;
    }
}

void NewCampPartsItem::VFunc10() {
    mUnk80 = 0;
    mUnkE0 = 0;
    mUnkE4 = 0;
    mUnkE8 = 0;
    fn_80517B40();
    fn_8051B168();
}

void NewCampPartsItem::fn_80517B40() {
    int lastOrder = Inventory::ITEM_MAX;
    mUnkD4.clear();
    Inventory* inventory = Inventory::instance_;
    for (int i = 0; i < Inventory::ITEM_MAX; i++) {
        Inventory::ItemStruct* itemStruct = inventory->GetItemStructForIndex(i);
        if (itemStruct != 0 && itemStruct->mNum > 0) {
            const db::Item* item = db::GetItemByIndex(i);
            if (fn_8011728C(mUnkE0, item)) {
                Entry entry;
                entry.mItemId = item->mId;
                entry.mOrder = itemStruct->mOrder;
                entry.mNum = itemStruct->mNum;
                entry.mIsOwned = 1;
                entry.mIndex = -1;
                entry.mItem = item;
                entry.mItemIndex = fn_8021150C(entry.mItemId);
                mUnkD4.push_back(entry);
                if (entry.mOrder > lastOrder) {
                    lastOrder = entry.mOrder;
                }
            }
        }
    }
    if (mUnkE0 == 6 || mUnkE0 == 1) {
        int num = inventory->fn_8044D560();
        for (int i = 0; i < num; i++) {
            Entry entry;
            entry.mItemId = inventory->fn_8044D500(i);
            entry.mOrder = lastOrder + num - i;
            entry.mNum = 1;
            entry.mIsOwned = 0;
            entry.mIndex = i;
            entry.mItem = db::GetItem(entry.mItemId);
            entry.mItemIndex = fn_8021150C(entry.mItemId);
            mUnkD4.push_back(entry);
        }
    }
    switch (mUnkEC) {
        case 0:
            std::sort(mUnkD4.begin(), mUnkD4.end(), ItemTypeLess());
            break;
        case 1:
            std::sort(mUnkD4.begin(), mUnkD4.end(), ItemOrderLess());
            break;
    }
}

void NewCampPartsItem::fn_8051B168() {
    for (int i = 0; i < ROW_NUM; i++) {
        atn::D2A_TaskInstanceBase<32, 8>* model = mUnkF4[i]->GetModel();
        if (model != 0) {
            int isVisible = 0;
            int index = mUnkE8 + i;
            if (index < (int)mUnkD4.size()) {
                const Entry& entry = mUnkD4[index];
                const db::Item* item = db::GetItem(entry.mItemId);
                if (item != 0) {
                    int icon;
                    if (entry.mIsOwned != 0) {
                        if (fn_8021175C(item)) {
                            model->SetVariableString("num", L"--");
                        } else {
                            model->SetVariableNumber("num", Inventory::instance_->GetItemNum(item->mId), 0);
                        }
                        model->SetVariableString("item", item->mName);
                        icon = Inventory::instance_->fn_80444BE8(item);
                        // The game does not use this one.
                        atn::Vector4 uv = Inventory::instance_->fn_80444C50(icon);
                    } else {
                        const ArmsParam* weapon = db::GetWeaponByItemId(item->mId);
                        model->SetVariableString("num", L"1");
                        model->SetVariableString("item", lbl_8087F1E4->GetText(weapon->mUnkB8 + 235));
                        icon = Inventory::instance_->fn_80444C48();
                    }
                    atn::Vector4 uv = Inventory::instance_->fn_80444C50(icon);
                    model->SetVariableUv("iconUv", uv);
                    isVisible = 1;
                }
            }
            mUnkF4[i]->SetVisible(isVisible);
        }
    }
    if (mUnkD4.size() != 0) {
        mUnk120->SetVisible(0);
    } else {
        mUnk120->SetVisible(1);
    }
}

void NewCampPartsItem::fn_8051B368(const Entry& entry, int* cursor, int* top) {
    int row = *cursor - *top;
    for (int i = 0; i < (int)mUnkD4.size(); i++) {
        const Entry& other = mUnkD4[i];
        if (other.mItemId == entry.mItemId && other.mIsOwned == entry.mIsOwned && other.mIndex == entry.mIndex) {
            *cursor = i;
            *top = MAX(i - row, 0);
            if (mUnkD4.size() < ROW_NUM) {
                *top = 0;
            }
        }
    }
    int num = mUnkD4.size();
    if (*cursor >= num) {
        *cursor = MAX(0, num - 1);
    }
    if (num >= ROW_NUM && num - 1 <= *top + (ROW_NUM - 1)) {
        *top = num - ROW_NUM;
    }
}

void NewCampPartsItem::fn_8051B440() {
    atn::Pad* pad = atn::Pad::instance_;
    int category = mUnkE0;
    fn_804A436C(&mUnkE0, CATEGORY_NUM, CATEGORY_NUM, 1, 4);
    if (category != mUnkE0) {
        mUnkE8 = 0;
        mUnkE4 = 0;
        fn_80517B40();
        fn_8051B168();
    }
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnkD4.size() != 0) {
            SetState(STATE_LIST);
            fn_80117228(1);
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        mUnk48->fn_8052DEF0(0);
        fn_80117228(8);
    }
}

void NewCampPartsItem::fn_8051B548() {
    atn::Pad* pad = atn::Pad::instance_;
    int cursor = mUnkE4;
    if (mUnkD4.size() != 0) {
        fn_804A4494(&mUnkE4, &mUnkE8, mUnkD4.size(), ROW_NUM, 1, 3);
        if (cursor != mUnkE4) {
            fn_8051B168();
        }
    }
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        SetState(STATE_CATEGORY);
        fn_80117228(2);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_12)) {
        fn_80117228(18);
        mUnkEC = 0;
        Entry entry = mUnkD4[mUnkE4];
        fn_80517B40();
        fn_8051B368(entry, &mUnkE4, &mUnkE8);
        fn_8051B168();
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_13)) {
        fn_80117228(18);
        mUnkEC = 1;
        Entry entry = mUnkD4[mUnkE4];
        fn_80517B40();
        fn_8051B368(entry, &mUnkE4, &mUnkE8);
        fn_8051B168();
    }
    if (mUnkE4 < (int)mUnkD4.size()) {
        const Entry& entry = mUnkD4[mUnkE4];
        if (entry.mIsOwned != 0) {
            const db::Item* item = db::GetItem(entry.mItemId);
            if (item != 0) {
                fn_804A3C24(lbl_8087F580, item->mHelp, 0);
            }
        } else {
            fn_804A3C24(MenuCommonTask::GetInstance(), fn_80116FC0(1, 347), 0);
        }
        if (Config::instance_->mUI.mUnk18 != 0) {
            fn_804A7DD4(lbl_8087F580, entry.mItemId);
        }
    }
}

void NewCampPartsItem::VFunc16() {
    float frameOn = 0.0f;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mUnk04 == 1) {
            if (mUnk50[i].mAnimeInstance != 0 && mUnk50[i].mAnimeInstance->GetModel() != 0) {
                mUnk50[i].mAnimeInstance->GetModel()->SetVariableFloat("frameOn", frameOn);
            }
        } else {
            if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->GetModel() != 0) {
                mUnk50[i].mAnime->GetModel()->SetVariableFloat("frameOn", frameOn);
            }
        }
    }
    if (mUnk11C->GetModel() != 0) {
        mUnk11C->GetModel()->SetVariableFloat("frameOn", frameOn);
    }
}
