#include "ShopBase.h"

#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "GameCamera.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GameUI.h"
#include "Inventory.h"
#include "MenuCommonTask.h"
#include "atn/Csv.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/Font.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/EquipParam.h"
#include "db/Item.h"

class MarketTask;

extern "C" {
void fn_80470364(atn::MotionSetRefHolder* holder, const char* name, int a, int b, int c);

int fn_8011728C(int category, const db::Item* item);  // is the item in a category of the menu
int fn_801173A8(const db::Item* item);                // place of the category of an item
int fn_8021150C(int id);                              // index of an item
int fn_8021C6A4(wchar_t* text, const db::wp::SP* skill);  // text of a skill, 0 if there is none

// Picture of the owner. The names are unknown.

// The market
int fn_804A24C4(const MarketTask* market, int id);  // is the item in the market
int fn_804A251C(const MarketTask* market, int id);  // its price
void fn_804A26DC(MarketTask* market);
int fn_804A2724(const MarketTask* market, int id);  // what the player has paid on average
void fn_804A2800(MarketTask* market, int id, int num);

// Hide a layout and set it back to the first frame. Whether they are static members is unknown.
void fn_80580D84(atn::D2A_Task* task);
void fn_80580DB4(MenuCommonTask::Layout* layout);
}

extern MarketTask* lbl_8087F578;

enum {
    MENU_TEXT_WEAPON = 235,  // names of the kinds of weapons
    MENU_TEXT_SHOP = 465,    // titles and names of the shops
    ITEM_TYPE_MARKET = 9,
    MONEY_MAX = 999999,
    ROW_MAX = 10
};

// Texts of the five values: attack, magic, unused, and two defenses.
static const int sParamTexts[5] = {401, 402, 405, 404, 403};
static const int sWeaponParams[3] = {0, 4, 2};
static const int sArmorParams[3] = {1, 3, 2};

ShopBase::ShopBase(atn::Task* parent, int shopType, int arg2, int arg3)
    : atn::Task(parent), mUnk48(parent), mUnk4C(shopType), mUnk50(arg2), mUnk54(arg3), mUnk60(0), mUnk64(0),
      mUnk6C(0), mUnk78(0), mUnk7C(-1), mUnk84(0), mUnk8C(0), mUnkDC(0), mUnkE0(0), mUnkE4(0), mUnkEC(0), mUnkF0(0),
      mUnk25B04(0), mUnk25B08(0), mUnk25B0C(0), mUnk25B10(0), mUnk25B14(0), mUnk25B18(0), mUnk25B1C(0),
      mUnk25B20(0), mUnk25B24(0), mUnk25B28(0), mUnk25B3C(0), mUnk25B40(1), mGameChapter(0), mDisableAppraise(0),
      mDisableChapter(0), mDisableGlobalFlag(0), mUnk25B5C(0), mUnk25B60(0), mUnk25B64(0) {
    fn_80470364(&mUnk25B44, "/preload/shop.pk", 0, 0, 1);
    mUnk25B00 = 6;
    mUnkF8.clear();
    mUnk32FC.clear();
    mUnk25B30.clear();
    if (mUnk54 > 0 && GameUI::instance_ != 0 && GameUI::instance_->mUnk2638 == 0) {
        GameUI::instance_->fn_803E627C(arg3);
        mUnk25B3C = 1;
    }

    mUnk68 = atn::D2A_TaskInstance::SetTask(this, "scroll_bar.d2a");
    mUnk68->SetTaskPause(1);
    mUnk70 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_logo.d2a", 0);
    mUnk70->SetTaskPause(1);
    mUnk74 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info.d2a", 0);
    mUnk74->SetTaskPause(1);
    mUnk80 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info2.d2a", 0);
    mUnk80->SetTaskPause(1);
    mUnk90 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_content2.d2a", 0);
    mUnk90->SetTaskPause(1);
    mUnk94 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_content3.d2a", 0);
    mUnk94->SetTaskPause(1);
    for (int i = 0; i < 2; i++) {
        mUnk98[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/shop_upgrade_skill_list.d2a");
        mUnk98[i]->SetTaskPause(1);
    }
    mUnkA8 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_list_base.d2a", 0);
    mUnkA8->SetTaskPause(1);
    for (int i = 0; i < ROW_MAX; i++) {
        mUnkAC[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/shop_material_list.d2a");
        mUnkAC[i]->SetTaskPause(1);
    }
    mUnkD4 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_content.d2a", 0);
    mUnkD4->SetTaskPause(1);
    mUnkD8 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_noitem.d2a", 0);
    mUnkD8->SetTaskPause(1);
    mUnk25B2C = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_count.d2a", 0);
    mUnk25B2C->SetTaskPause(1);

    atn::MindowsFolder* folder = mUnk25B48.CreateFolder("ShopParam");
    folder->AddBool("disableAppraise", &mDisableAppraise, 0, 0);
    folder->AddBool("disableChapter", &mDisableChapter, 0, 0);
    folder->AddBool("disableGlobalFlag", &mDisableGlobalFlag, 0, 0);
    folder->AddInt("gameChapter", &mGameChapter, 0, MONEY_MAX, 1, 0, 0);

    if (mUnk4C == 2 && arg2 == 2) {
        mUnk58.VFunc01("database/shop/color_shop.csv");
    } else {
        char path[256];
        if (mUnk4C == 0 && mUnk50 == 0) {
            sprintf(path, "database/shop/shop_00_00.csv");
        } else {
            sprintf(path, "database/shop/shop_%02d_%02d.csv", mUnk4C + 1, mUnk50);
        }
        mUnk58.VFunc01(path);
    }
}

ShopBase::~ShopBase() {}

int ShopBase::fn_8057F884() {
    if (!IsChildTaskAllQueried()) {
        return 1;
    }
    if (mUnk58.IsLoading()) {
        return 1;
    }
    if (GameUI::instance_ != 0 && GameUI::instance_->fn_803E644C()) {
        return 1;
    }
    return 0;
}

void ShopBase::fn_8057F8FC() {
    fn_80470528(&mUnk25B44);
    if (mUnk54 > 0) {
        VFunc05(0);
        if (GameUI::instance_ != 0 && mUnk25B3C != 0) {
            GameUI::instance_->fn_803E64F0();
        }
    } else {
        VFunc05(4);
        fn_80117228(30);
    }
    fn_804A39EC(mUnk74, 0.0f, 1, -3.0f, 0);
    fn_804A39EC(mUnk80, 0.0f, 1, -3.0f, 0);
    fn_804A39EC(mUnk70, 0.0f, 1, 1.0f, 0);
    fn_804A3A68(mUnk68, 0.0f, 1, 1.0f, 0);
    fn_804A39EC(mUnk90, 0.0f, 1, 1.0f, 0);
    fn_804A39EC(mUnk94, 0.0f, 1, 1.0f, 0);
    for (int i = 0; i < 2; i++) {
        fn_804A3A68(mUnk98[i], 0.0f, 1, 1.0f, 0);
    }
    fn_804A39EC(mUnkD4, 0.0f, 1, 1.0f, 0);
    fn_804A39EC(mUnkD8, 0.0f, 1, 1.0f, 0);
    fn_804A39EC(mUnk25B2C, 0.0f, 1, 0.0f, 0);
    fn_804A39EC(mUnkA8, 0.0f, 1, 0.0f, 0);
    for (int i = 0; i < ROW_MAX; i++) {
        fn_804A3A68(mUnkAC[i], 0.0f, 1, 1.0f, 0);
        mUnkAC[i]->FreezeTask();
    }
    fn_80580370();
}

void ShopBase::fn_8057FB24() {
    mUnkF4 = 2;
    if (GameUI::instance_ != 0) {
        mUnkF4 = 0;
        mUnkF0 = 0;
        if (GameUI::instance_ != 0 && mUnk25B3C != 0) {
            GameUI::instance_->fn_803E65F8();
        }
    }
}

void ShopBase::VFunc08() {
    if (mUnkEC == 0) {
        mUnkEC = 1;
        if (GameUI::instance_ != 0 && mUnk25B3C != 0) {
            GameUI::instance_->fn_803E656C();
        }
    } else if (mUnkEC == 1) {
        if (GameUI::instance_ == 0 || GameUI::instance_->mUnk2638 == 2 || mUnk25B3C == 0) {
            mUnkEC = 2;
            VFunc05(4);
            fn_80117228(30);
        }
    }
}

void ShopBase::VFunc09() {
    if (mUnkF4 == 0) {
        mUnkF4 = 1;
        if (GameUI::instance_ != 0 && mUnk25B3C != 0) {
            GameUI::instance_->fn_803E65F8();
        }
    } else if (mUnkF4 == 1) {
        if (GameUI::instance_ == 0 || GameUI::instance_->mUnk2638 == 0 || mUnk25B3C == 0) {
            mUnkF4 = 2;
        }
    } else {
        mUnk58.Release();
        if (GameUI::instance_ != 0 && mUnk25B3C != 0) {
            GameUI::instance_->fn_803E63D0();
        }
        if (GameTask::instance_ != 0) {
            GameTask::instance_->fn_8036E89C();
        }
    }
}

void ShopBase::VFunc10() {
    atn::Pad* pad = atn::Pad::instance_;
    bool isOpen = mUnk78 == 0 || mUnk74->IsFinished();
    if (isOpen && (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5))) {
        VFunc07(mUnk7C);
        fn_80581820(0, 0, 0);
        VFunc05(mUnkE8);
    }
}

void ShopBase::VFunc07(int state) {}

void ShopBase::VFunc11() {
    mUnk25B08 = 2;
    mUnk25B04 = mUnk8C;
    fn_805847F0(1);
    mUnk8C = mUnk25B04;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnk8C == 0) {
            VFunc06(mUnk88);
        } else {
            fn_80117228(2);
            VFunc05(mUnkE8);
        }
        fn_80581968(0, 0, 0);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc05(mUnkE8);
        fn_80581968(0, 0, 0);
    }
}

void ShopBase::fn_8057FF3C() {
    fn_8058480C(1);
    mUnkDC = mUnk25B04;
    mUnkE0 = mUnk25B0C;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnk32FC.size() == 0) {
            fn_80117228(11);
        } else {
            Inventory* inventory = Inventory::instance_;
            Unk3300* item = &mUnk32FC[mUnkDC];
            int message;
            if (item->mUnk48 != 0 && inventory->GetItemNum(item->mUnk00) <= 0) {
                message = 10;
            } else {
                message = item->mUnk50 != 0 ? 0 : 3;
            }
            if (message == 0) {
                fn_80117228(1);
                VFunc05(6);
            } else {
                fn_80117228(11);
                fn_80581820(1, message, 0);
                VFunc05(2);
            }
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc05(4);
    }
}

void ShopBase::fn_80580100() {
    fn_80580B54();
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        Unk3300* item = &mUnk32FC[mUnkDC];
        int price = item->mUnk04 * mUnk25B24;
        if (price + Inventory::instance_->mMoney >= MONEY_MAX) {
            fn_80581968(1, 5, 0);
            VFunc05(3);
        } else {
            fn_80584D7C(item, mUnk25B24);
            fn_80581FDC();
            fn_80117228(25);
            VFunc05(5);
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc05(5);
    }
}

void ShopBase::fn_80580268() {
    char name[64];

    fn_80580370();
    if (mUnk74 != 0) {
        if (mUnk78 != 0) {
            mUnk74->SetTimerStep(3.0f);
        } else {
            mUnk74->SetTimerStep(-3.0f);
        }
    }
    if (mUnk80 != 0) {
        if (mUnk84 != 0) {
            mUnk80->SetTimerStep(3.0f);
            if (mUnk80->IsFinished()) {
                sprintf(name, "cursor_point%d", mUnk8C + 1);
                atn::D2ARect rect = mUnk80->GetRect(name);
                lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
            }
        } else {
            mUnk80->SetTimerStep(-3.0f);
        }
    }
    fn_80581678();
}

void ShopBase::fn_80580370() {
    mUnk70->FreezeTask();
    if (mUnkE4 != 0 && mUnkE4 != 1) {
        mUnk70->MeltTask();
    }
    mUnk68->FreezeTask();
    if (mUnk6C != 0) {
        mUnk68->MeltTask();
        mUnk6C = 0;
    }
    mUnk70->GetVars().SetVariableString("title", lbl_8087F1E4->GetText(mUnk60 + MENU_TEXT_SHOP));
    mUnk70->GetVars().SetVariableString("shopName", lbl_8087F1E4->GetText(mUnk64 + MENU_TEXT_SHOP));
    switch (GetShopType()) {
    case 0:
        mUnk70->GetVars().SetVariableFloat("iconType", 0.0f);
        break;
    case 1:
        mUnk70->GetVars().SetVariableFloat("iconType", 1.0f);
        break;
    case 2:
        mUnk70->GetVars().SetVariableFloat("iconType", 2.0f);
        break;
    case 3:
        mUnk70->GetVars().SetVariableFloat("iconType", 3.0f);
        break;
    }
}

int ShopBase::GetShopType() { return 0; }

void ShopBase::fn_80580584() {
    fn_805807A8();
    if (mUnk32FC.size() != 0 && mUnkDC < (int)mUnk32FC.size()) {
        Unk3300* item = &mUnk32FC[mUnkDC];
        fn_8058100C(item->mUnk00);
        if (item->mUnk48 != 0) {
            fn_805811E0(item->mUnk00);
        }
        fn_80581574(item->mUnk00, item->mUnk48);
    }
    if (mUnk32FC.size() == 0) {
        mUnkD8->MeltTask();
    } else {
        fn_805846C4(mUnkA8, mUnkAC[mUnkDC - mUnkE0], mUnkDC, mUnkE0, 0);
    }
}

void ShopBase::fn_80580694() {
    fn_805807A8();
    if (mUnk32FC.size() != 0 && mUnkDC < (int)mUnk32FC.size()) {
        Unk3300* item = &mUnk32FC[mUnkDC];
        fn_8058100C(item->mUnk00);
        if (item->mUnk48 != 0) {
            fn_805811E0(item->mUnk00);
        }
        fn_80581574(item->mUnk00, item->mUnk48);
    }
    fn_805846C4(mUnkA8, mUnkAC[mUnkDC - mUnkE0], mUnkDC, mUnkE0, 1);
    fn_80581664(mUnkDC - mUnkE0);
}

void ShopBase::fn_805807A8() {
    char name[64];

    Inventory* inventory = Inventory::instance_;
    mUnkA8->MeltTask();
    mUnkD4->MeltTask();
    mUnkD4->fn_801F4CB4("myMoney", Inventory::instance_->mMoney, 0);
    if (mUnkDC < (int)mUnk32FC.size()) {
        Unk3300* item = &mUnk32FC[mUnkDC];
        if (item->mUnk48 != 0) {
            mUnkD4->fn_801F4CB4("itemNum", inventory->GetItemNum(item->mUnk00), 0);
        } else {
            mUnkD4->fn_801F4CB4("itemNum", 1, 0);
        }
    }
    fn_80584754(mUnkA8, mUnk25B0C, mUnk32FC.size(), ROW_MAX);

    atn::D2ARect rect;
    for (int i = 0; i < ROW_MAX; i++) {
        sprintf(name, "list_point%d", i + 1);
        rect = mUnkA8->GetRect(name);
        mUnkAC[i]->SetVariableRect("basePos", rect);
        int index = i + mUnk25B0C;
        if (index < (int)mUnk32FC.size()) {
            const Unk3300* entry = &mUnk32FC[index];
            const db::Item* item = db::GetItem(entry->mUnk00);
            int cell;
            if (entry->mUnk48 != 0) {
                mUnkAC[i]->SetVariableString("itemName", item->mName);
                mUnkAC[i]->SetVariableNumber("num", inventory->GetItemNum(entry->mUnk00), 0);
                cell = Inventory::instance_->fn_80444BE8(item);
            } else {
                const ArmsParam* weapon = db::GetWeaponByItemId(entry->mUnk00);
                if (weapon != 0) {
                    mUnkAC[i]->SetVariableString("itemName", lbl_8087F1E4->GetText(weapon->mUnkB8 + MENU_TEXT_WEAPON));
                } else {
                    mUnkAC[i]->SetVariableString("itemName", L"WEAPON");
                }
                mUnkAC[i]->SetVariableString("num", L"1");
                cell = Inventory::instance_->fn_80444C48();
            }
            if (entry->mUnk50 != 0) {
                mUnkAC[i]->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
                mUnkAC[i]->SetVariableFloat("nonePrice", 0.0f);
                mUnkAC[i]->SetVariableFloat("showPrice", 1.0f);
            } else {
                mUnkAC[i]->SetVariableColor("itemCol", 100.0f, 100.0f, 100.0f);
                mUnkAC[i]->SetVariableFloat("nonePrice", 1.0f);
                mUnkAC[i]->SetVariableFloat("showPrice", 0.0f);
            }
            mUnkAC[i]->SetVariableNumber("price", entry->mUnk04, 0);
            atn::Vector4 uv = Inventory::instance_->fn_80444C50(cell);
            mUnkAC[i]->SetVariableUv("iconUv", uv);
            mUnkAC[i]->MeltTask();
        }
    }
}

void ShopBase::fn_80580B54() {
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26)) {
        mUnk25B24 = MIN(mUnk25B24 + 1, mUnk25B28);
        mUnk25B1C = 5;
        mUnk25B20 = 1;
        fn_80117228(3);
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25)) {
        mUnk25B24 = MAX(mUnk25B24 - 1, 1);
        mUnk25B1C = 5;
        mUnk25B20 = 2;
        fn_80117228(3);
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23)) {
        mUnk25B24 = MIN(mUnk25B24 + 10, mUnk25B28);
        mUnk25B1C = 5;
        mUnk25B20 = 1;
        fn_80117228(3);
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24)) {
        mUnk25B24 = MAX(mUnk25B24 - 10, 1);
        mUnk25B1C = 5;
        mUnk25B20 = 2;
        fn_80117228(3);
    }
}

void fn_80580D84(atn::D2A_Task* task) {
    if (task != 0) {
        if (task->IsFreezeTask()) {
            task->SetTimer(0.0f);
        }
        task->FreezeTask();
    }
}

void fn_80580DB4(MenuCommonTask::Layout* layout) {
    if (layout != 0) {
        if (layout->IsFreezeTask()) {
            layout->SetTimer(0.0f);
        }
        layout->FreezeTask();
    }
}

void ShopBase::fn_80580DE4() {
    fn_80580D84(mUnkD4);
    fn_80580D84(mUnkD8);
    fn_80580D84(mUnk90);
    fn_80580D84(mUnk94);
    for (int i = 0; i < 2; i++) {
        fn_80580DB4(mUnk98[i]);
    }
    mUnkA8->FreezeTask();
    for (int i = 0; i < ROW_MAX; i++) {
        fn_80580DB4(mUnkAC[i]);
    }
}

void ShopBase::fn_8058100C(int id) {
    char text[32];

    if (!fn_804A24C4(lbl_8087F578, id)) {
        return;
    }
    mUnk90->MeltTask();
    int num = Inventory::instance_->GetItemNum(id);
    int average = fn_804A2724(lbl_8087F578, id);
    int price = fn_804A251C(lbl_8087F578, id);
    if (mUnk4C == 4) {
        price = 1.2f * price;
    }
    int profit = 0;
    if (num > 0 && average > 0) {
        profit = price - average;
    }
    if (profit < 0) {
        profit -= profit * 2;
        sprintf(text, "%d\0", profit);  // the literal has two zeros at its end, 0x807615E3
        mUnk90->GetVars().SetVariableFloat("priceUnit", strlen(text));
        mUnk90->GetVars().SetVariableFloat("minus", 1.0f);
    } else {
        mUnk90->GetVars().SetVariableFloat("minus", 0.0f);
    }
    mUnk90->fn_801F4CB4("average", average, 0);
    mUnk90->fn_801F4CB4("profit", profit, 0);
}

void ShopBase::fn_805811E0(int id) {
    char name[64];
    wchar_t text[256];

    if (db::GetItem(id) == 0) {
        return;
    }
    if (db::GetArmorByItemId(id) == 0 && db::GetWeaponByItemId(id) == 0) {
        return;
    }
    mUnk94->MeltTask();

    atn::D2ARect rect;
    for (int i = 0; i < 2; i++) {
        sprintf(name, "skill_point%d", i + 1);
        rect = mUnk94->GetRect(name);
        mUnk98[i]->SetVariableRect("basePos", rect);
    }

    int isWeapon;
    const EquipParam* armor = db::GetArmorByItemId(id);
    const ArmsParam* weapon = db::GetWeaponByItemId(id);
    for (int i = 0; i < 2; i++) {
        const db::wp::SP* skill = 0;
        if (armor != 0) {
            skill = &armor->mUnkE4[i];
        } else if (weapon != 0) {
            skill = &weapon->mUnkC4[i];
        }
        if (skill != 0 && fn_8021C6A4(text, skill)) {
            mUnk98[i]->MeltTask();
            mUnk98[i]->SetVariableString("skillName", text);
        }
    }

    const ParamCommon* param;
    const EquipParam* lower = 0;
    if (armor != 0) {
        if (db::IsArmorDress(armor)) {
            lower = db::GetEquipParam(1, armor->mNumber);
        }
        param = armor;
        isWeapon = 0;
    } else {
        param = weapon;
        isWeapon = 1;
    }
    int values[5];
    memset(values, 0, sizeof(values));
    if (param != 0) {
        values[0] = param->mUnk00;
        values[1] = param->mUnk08;
        values[2] = 0;
        values[3] = param->mUnk0C;
        values[4] = param->mUnk04;
    }
    if (lower != 0) {
        values[0] += (int)lower->mUnk00;
        values[1] += (int)lower->mUnk08;
        values[3] += (int)lower->mUnk0C;
        values[4] += (int)lower->mUnk04;
    }
    for (int i = 0; i < 3; i++) {
        int line = isWeapon != 0 ? sWeaponParams[i] : sArmorParams[i];
        sprintf(name, "param%02d", i);
        mUnk94->GetVars().SetVariableString(name, fn_80116FC0(0, sParamTexts[line]));
        sprintf(name, "param%02d_before", i);
        mUnk94->fn_801F4CB4(name, values[line], 0);
    }
}

void ShopBase::fn_80581574(int id, int isKnown) {
    const db::Item* item = db::GetItem(id);
    if (item == 0) {
        return;
    }
    if (db::IsWeaponItemId(item->mId)) {
        if (isKnown != 0) {
            const ArmsParam* weapon = db::GetWeaponByItemId(item->mId);
            if (weapon != 0) {
                lbl_8087F580->fn_804A3C24(weapon->mHelp, 0);
            }
        } else {
            MenuCommonTask::GetInstance()->fn_804A3C24(fn_80116FC0(1, 347), 0);
        }
    } else if (db::IsArmorItemId(item->mId)) {
        const EquipParam* armor = db::GetArmorByItemId(item->mId);
        if (armor != 0) {
            lbl_8087F580->fn_804A3C24(armor->mHelp, 0);
        }
    } else {
        lbl_8087F580->fn_804A3C24(item->mHelp, 0);
    }
}

void ShopBase::fn_80581664(int row) {
    mUnk25B14 = 1;
    mUnk25B18 = row;
}

void ShopBase::fn_80581678() {
    char name[64];

    mUnk25B2C->FreezeTask();
    if (mUnk25B14 != 0) {
        mUnk25B2C->MeltTask();
        sprintf(name, "list_cursor%d", mUnk25B18 + 1);
        atn::D2ARect rect = mUnkA8->GetRect(name);
        mUnk25B2C->GetVars().SetVariablePos("basePos", rect.mField00, 0);
        mUnk25B2C->GetVars().SetVariablePos("basePos", rect.mField04, 1);
        mUnk25B2C->fn_801F4CB4("num", mUnk25B24, 0);
        if (mUnk25B1C > 0) {
            mUnk25B1C--;
            mUnk25B2C->SetTimer(mUnk25B20 + 5);
        } else if (mUnk25B2C->GetTimer() >= 5.0f) {
            mUnk25B2C->SetTimer(5.0f);
        } else {
            mUnk25B2C->SetTimer(mUnk25B2C->GetTimer() + 1.0f);
        }
    }
    mUnk25B14 = 0;
}

static const int sMessages[18] = {0,   324, 325, 326, 327, 328, 329, 330, 331,
                                  332, 333, 334, 335, 336, 337, 338, 339, 340};
static const int sQuestions[6] = {341, 342, 343, 344, 345, 346};

void ShopBase::fn_80581820(int show, int no, const wchar_t* name) {
    if (mUnk74 == 0) {
        return;
    }
    if (show != 0) {
        mUnk7C = no;
        mUnk78 = 1;
        mUnk74->SetTimerStep(3.0f);
        if (name != 0) {
            wchar_t text[256];
            atn::swprintf(text, lbl_8087F1E4->GetText(sMessages[no]), name);
            mUnk74->GetVars().SetVariableString("warning_msg", text);
        } else {
            const wchar_t* text = lbl_8087F1E4->GetText(sMessages[no]);
            if (text != 0) {
                mUnk74->GetVars().SetVariableString("warning_msg", text);
            }
        }
    } else {
        mUnk7C = -1;
        mUnk78 = 0;
        mUnk74->SetTimerStep(-3.0f);
    }
}

void ShopBase::fn_80581968(int show, int no, int cancel) {
    if (mUnk80 == 0) {
        return;
    }
    if (show != 0) {
        mUnk8C = 0;
        if (cancel != 0) {
            mUnk8C = 1;
        }
        mUnk84 = 1;
        mUnk88 = no;
        mUnk80->SetTimerStep(3.0f);
        const wchar_t* text = lbl_8087F1E4->GetText(sQuestions[no]);
        if (text != 0) {
            mUnk80->GetVars().SetVariableString("check_msg", text);
        }
    } else {
        mUnk8C = 0;
        mUnk88 = -1;
        mUnk84 = 0;
        mUnk80->SetTimerStep(-3.0f);
    }
}

// Price at which the shop sells an item.
static int GetBuyPrice(const db::Item* item, int num, float rate) {
    if (item == 0) {
        return 0;
    }
    if (item->mUnkBC == ITEM_TYPE_MARKET && lbl_8087F578 != 0) {
        return rate * (num * fn_804A251C(lbl_8087F578, item->mId));
    }
    return rate * (item->mUnkC8 * num);
}

void ShopBase::VFunc12(const char* text, unsigned int size) {
    atn::Csv csv;
    UnkFC entry;

    if (lbl_8087F578 != 0) {
        fn_804A26DC(lbl_8087F578);
    }
    mUnkF8.clear();
    int gameChapter = 0;
    if (GameTask::instance_ != 0) {
        gameChapter = GameTask::instance_->mSceneNo;
    }
    if (mGameChapter == 0) {
        mGameChapter = gameChapter;
    }
    csv.SetData(text, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strncmp(cell, ";", 1) == 0) {
            continue;
        }
        if (strcmp(cell, "shopTitle") == 0) {
            mUnk60 = ::atoi(csv.GetNextCell());
            continue;
        }
        if (strcmp(cell, "shopName") == 0) {
            mUnk64 = ::atoi(csv.GetNextCell());
            continue;
        }
        if (cell[0] != 0) {
            continue;
        }
        entry.mUnk48 = 1.0f;
        entry.mUnk4C = 0;
        entry.mUnk50 = 100;
        entry.mUnk54 = 1;
        entry.mUnk5C = 0;
        entry.mUnk60 = 1;
        entry.mUnk00 = atn::atoi(csv.GetNextCell());
        const db::Item* item = db::GetItem(entry.mUnk00);
        if (item == 0) {
            continue;
        }
        if (!fn_8011728C(mUnk25B00, item)) {
            continue;
        }
        entry.mUnk48 = atn::atof(csv.GetNextCell());
        if (entry.mUnk48 <= 0.0f) {
            entry.mUnk48 = 1.0f;
        }
        int chapter = atn::atoi(csv.GetNextCell());
        int flag = atn::atoi(csv.GetNextCell());
        if (chapter != 0 && mGameChapter < chapter && mDisableChapter == 0) {
            continue;
        }
        if (flag != 0 && GameTask::instance_->GetGlobalFlag(flag) == 0 && mDisableGlobalFlag == 0) {
            continue;
        }
        chapter = atn::atoi(csv.GetNextCell());
        flag = atn::atoi(csv.GetNextCell());
        if (chapter != 0 && mGameChapter >= chapter && mDisableChapter == 0) {
            if ((flag == 0 || GameTask::instance_->GetGlobalFlag(flag) != 0) && mDisableGlobalFlag == 0) {
                continue;
            }
        }
        entry.mUnk54 = atn::atoi(csv.GetNextCell()) == 0;
        entry.mUnk58 = atn::atoi(csv.GetNextCell());
        if (entry.mUnk58 <= 0) {
            entry.mUnk58 = 1;
        }
        atn::Font::GetInstance()->ConvertUnicode(entry.mUnk08, csv.GetNextCell(), 32);
        int price = atn::atoi(csv.GetNextCell());
        if (price > 0) {
            entry.mUnk04 = entry.mUnk48 * (price * entry.mUnk58);
        } else {
            entry.mUnk04 = GetBuyPrice(item, entry.mUnk58, entry.mUnk48);
        }
        mUnkF8.push_back(entry);
    } while (csv.NextLine());
}

namespace {

// Order of the items that the player can sell. The name is descriptive.
struct SellItemLess {
    bool operator()(const ShopBase::Unk3300& a, const ShopBase::Unk3300& b) const {
        const db::Item* itemA = a.mUnk54;
        const db::Item* itemB = b.mUnk54;
        int categoryA = fn_801173A8(itemA);
        int categoryB = fn_801173A8(itemB);
        if (categoryA != categoryB) {
            return categoryA < categoryB;
        }
        if (itemA->mUnkBC != itemB->mUnkBC) {
            return itemA->mUnkBC < itemB->mUnkBC;
        }
        if (itemA->mUnkBC != 2 && itemB->mUnkBC != 2 && itemA->mUnkBC != 3 && itemB->mUnkBC != 3) {
            return a.mUnk58 < b.mUnk58;
        }
        if (a.mUnk48 != 0 && b.mUnk48 == 0) {
            return true;
        }
        if (a.mUnk48 == 0 && b.mUnk48 != 0) {
            return false;
        }
        const ArmsParam* weaponA = 0;
        const ArmsParam* weaponB = 0;
        if (db::IsWeaponItemId(a.mUnk00)) {
            weaponA = db::GetWeaponByItemId(a.mUnk00);
        }
        if (db::IsWeaponItemId(b.mUnk00)) {
            weaponB = db::GetWeaponByItemId(b.mUnk00);
        }
        if (weaponA != 0 && weaponB != 0 && weaponA->mCategory != weaponB->mCategory) {
            return weaponA->mCategory < weaponB->mCategory;
        }
        const wchar_t* nameA = itemA->mName;
        if (a.mUnk48 == 0 && weaponA != 0) {
            nameA = lbl_8087F1E4->GetText(weaponA->mUnkB8 + MENU_TEXT_WEAPON);
        }
        const wchar_t* nameB = itemB->mName;
        if (b.mUnk48 == 0 && weaponB != 0) {
            nameB = lbl_8087F1E4->GetText(weaponB->mUnkB8 + MENU_TEXT_WEAPON);
        }
        // The names without the number of upgrades
        wchar_t textA[64];
        wchar_t textB[64];
        atn::swprintf(textA, L"%s", nameA);
        wchar_t* plusA = wcschr(textA, L'+');
        if (plusA != 0) {
            *plusA = 0;
        }
        atn::swprintf(textB, L"%s", nameB);
        wchar_t* plusB = wcschr(textB, L'+');
        if (plusB != 0) {
            *plusB = 0;
        }
        if (wcscmp(textA, textB) == 0) {
            if (a.mUnk48 == 0 && b.mUnk48 == 0) {
                if (wcscmp(itemA->mName, itemB->mName) == 0) {
                    return a.mUnk4C > b.mUnk4C;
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

}  // namespace

void ShopBase::fn_80581FDC() {
    Unk3300 entry;
    float itemRate = mUnk4C == 4 ? 2.0f : 1.0f;
    float marketRate = mUnk4C == 4 ? 1.2f : 1.0f;

    mUnk32FC.clear();
    for (int i = 0; i < Inventory::ITEM_MAX; i++) {
        const Inventory::ItemStruct* owned = Inventory::instance_->GetItemStructForIndex(i);
        if (owned == 0) {
            continue;
        }
        const db::Item* item;
        int id = owned->mId;
        item = db::GetItem(id);
        if (item == 0) {
            continue;
        }
        if (!fn_8011728C(mUnk25B00, item)) {
            continue;
        }
        if (owned->mNum <= 0) {
            continue;
        }
        entry.mUnk00 = id;
        entry.mUnk48 = 1;
        entry.mUnk4C = -1;
        entry.mUnk04 = fn_80584DDC(db::GetItem(id), 1, 1.0f, itemRate, marketRate);
        entry.mUnk50 = fn_80211648(item);
        entry.mUnk54 = item;
        entry.mUnk58 = fn_8021150C(entry.mUnk00);
        mUnk32FC.push_back(entry);
    }
    int num = Inventory::instance_->fn_8044D560();
    for (int i = 0; i < num; i++) {
        const db::Item* item;
        int id = Inventory::instance_->fn_8044D500(i);
        item = db::GetItem(id);
        if (item == 0) {
            continue;
        }
        if (!fn_8011728C(mUnk25B00, item)) {
            continue;
        }
        entry.mUnk00 = id;
        entry.mUnk48 = 0;
        entry.mUnk4C = i;
        entry.mUnk04 = fn_80584DDC(db::GetItem(id), 0, 1.0f, 1.0f, 1.0f);
        entry.mUnk50 = 1;
        entry.mUnk54 = item;
        entry.mUnk58 = fn_8021150C(entry.mUnk00);
        mUnk32FC.push_back(entry);
    }
    std::sort(mUnk32FC.begin(), mUnk32FC.end(), SellItemLess());

    mUnk25B08 = mUnk32FC.size();
    if (mUnk25B04 >= mUnk25B08) {
        mUnk25B04 = mUnk25B08 - 1 < 0 ? 0 : mUnk25B08 - 1;
    }
    if (mUnk25B0C >= mUnk25B08 - mUnk25B10) {
        mUnk25B0C = mUnk25B08 - mUnk25B10 < 0 ? 0 : mUnk25B08 - mUnk25B10;
    }
}

void ShopBase::fn_805846C4(atn::D2A_Task* base, atn::D2A_TaskInstanceBase<32, 8>* list, int cursor, int scroll,
                           int arg) {
    char name[64];

    sprintf(name, "list_cursor%d", cursor - scroll + 1);
    atn::D2ARect rect = base->GetRect(name);
    lbl_8087F580->fn_804A55FC(list, 0, &rect, arg);
}

void ShopBase::fn_80584754(atn::D2A_Task* base, int scroll, int num, int rowNum) {
    mUnk6C = 1;
    atn::D2ARect rect = base->GetRect("scroll_point");
    mUnk68->SetVariableRect("basePos", rect);
    mUnk68->SetVariableFloat("s_hightMax", 250.0f);
    fn_804A4930(mUnk68, scroll, num, rowNum);
}

void ShopBase::fn_805847F0(int loop) { fn_804A436C(&mUnk25B04, mUnk25B08, mUnk25B10, loop, 3); }

void ShopBase::fn_8058480C(int loop) { fn_804A4494(&mUnk25B04, &mUnk25B0C, mUnk25B08, mUnk25B10, loop, 3); }

int ShopBase::fn_80584830(UnkFC* item) {
    if (Inventory::instance_->mMoney < item->mUnk04) {
        return 1;
    }
    if (db::IsWeaponItemId(item->mUnk00) || db::IsArmorItemId(item->mUnk00)) {
        if (Inventory::instance_->fn_80444564(item->mUnk00) >= 10) {
            return 2;
        }
    } else if (Inventory::instance_->GetItemNum(item->mUnk00) >= 99) {
        return 2;
    }
    if (item->mUnk60 == 0) {
        return 5;
    }
    return 0;
}

int ShopBase::fn_805848E4(UnkFC* item) {
    Inventory* inventory = Inventory::instance_;
    bool isEquip = db::IsWeaponItemId(item->mUnk00) || db::IsArmorItemId(item->mUnk00);
    int max = isEquip ? 10 : 99;
    int num = isEquip ? inventory->fn_80444564(item->mUnk00) : inventory->GetItemNum(item->mUnk00);
    int room = max - num;
    if (item->mUnk58 > 1) {
        if (room % item->mUnk58 != 0) {
            room /= item->mUnk58;
            room++;
        } else {
            room /= item->mUnk58;
        }
    }
    int payable = inventory->mMoney / item->mUnk04;
    return MAX(1, MIN(room, payable));
}

void ShopBase::fn_805849EC(UnkFC* item, int num) {
    int price = item->mUnk04 * num;
    Inventory::instance_->mUnkDB0C = 0;
    Inventory::instance_->fn_804439FC(item->mUnk00, item->mUnk58 * num, item->mUnk54, 0, 0, 1, 1);
    Inventory::instance_->mUnkDB0C = 1;
    if (item->mUnk5C != 0) {
        Unk25B30 entry;
        entry.mUnk00 = item->mUnk00;
        entry.mUnk04 = item->mUnk5C;
        mUnk25B30.push_back(entry);
    }
    Inventory::instance_->fn_8044D6AC(price);
    if (fn_804A24C4(lbl_8087F578, item->mUnk00)) {
        fn_804A2800(lbl_8087F578, item->mUnk00, num);
    }
}

void ShopBase::fn_80584D7C(Unk3300* item, int num) {
    int price = item->mUnk04 * num;
    if (item->mUnk48 != 0) {
        Inventory::instance_->fn_8044441C(item->mUnk00, num);
    } else {
        Inventory::instance_->fn_8044D490(item->mUnk4C);
    }
    Inventory::instance_->fn_8044D678(price);
}

int ShopBase::fn_80584DDC(const db::Item* item, int isOwned, float rate, float itemRate, float marketRate) {
    if (item == 0) {
        return 0;
    }
    if (item->mUnkBC == ITEM_TYPE_MARKET) {
        if (lbl_8087F578 != 0) {
            return marketRate * (rate * fn_804A251C(lbl_8087F578, item->mId));
        }
        return marketRate * (item->mUnkC8 * rate);
    }
    if (isOwned == 0) {
        const ArmsParam* weapon = db::GetWeaponByItemId(item->mId);
        if (weapon != 0) {
            return weapon->mUnk124 * rate;
        }
        return 10;
    }
    return itemRate * (0.5f * item->mUnkC8 * rate);
}

int ShopBase::fn_80584F48(const db::Item* item, float rate) {
    if (item == 0) {
        return 0;
    }
    const ArmsParam* weapon = db::GetWeaponByItemId(item->mId);
    if (weapon != 0) {
        return weapon->mUnk124 * rate;
    }
    return 0;
}

void ShopBase::VFunc14() {
    if (mUnkE4 == 5) {
        fn_80581FDC();
    }
}
