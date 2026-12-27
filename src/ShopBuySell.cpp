#include "ShopBuySell.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <macros.h>

#include "GameTask.h"
#include "GameTextList.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/SoundHandle.h"
#include "db/CharaParam.h"
#include "db/EquipParam.h"
#include "db/Item.h"
#include "db/MemberTable.h"
#include "std/basic_string.h"

extern "C" {
void fn_80580D84(atn::D2A_Task* task);
}

ShopBuySell* lbl_8087F9C8;  // the instance, the original name is unknown

static const int sUnk80761670[5] = {19, 22, 21, 20, 18};
static const int sUnk80761684[3] = {0, 4, 2};
static const int sUnk80761690[3] = {1, 3, 2};

ShopBuySell* ShopBuySell::fn_80584FE8(atn::Task* parent, int shopType, int arg2, int arg3) {
    if (lbl_8087F9C8 == 0) {
        lbl_8087F9C8 = new (MEMORY_TAG_1, "", "", 0) ShopBuySell(parent, shopType, arg2, arg3);
    }
    return lbl_8087F9C8;
}

ShopBuySell::ShopBuySell(atn::Task* parent, int shopType, int arg2, int arg3)
    : ShopBase(parent, shopType, arg2, arg3), mUnk25C88(0), mUnk25C8C(0), mUnk25C90(0), mUnk25C94(0) {
    if (shopType == 4) {
        mUnk25B68 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_sell_top_base.d2a", 0);
        mUnk25B68->SetTaskPause(1);
    } else {
        mUnk25B68 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_top_base.d2a", 0);
        mUnk25B68->SetTaskPause(1);
    }

    mUnk25B6C = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_status_base.d2a", 0);
    mUnk25B6C->SetTaskPause(1);

    for (int i = 0; i < MEMBER_MAX; i++) {
        mUnk25B70[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_status_list.d2a", 0);
        mUnk25B70[i]->SetTaskPause(1);
    }

    for (int i = 0; i < MEMBER_MAX; i++) {
        for (int j = 0; j < PARAM_MAX; j++) {
            mUnk25B8C[i][j] = Layout::SetTask(this, "data/d2anime/shop_status_up_loop.d2a");
            mUnk25B8C[i][j]->SetTaskPause(1);
            mUnk25BE0[i][j] = Layout::SetTask(this, "data/d2anime/shop_status_down_loop.d2a");
            mUnk25BE0[i][j]->SetTaskPause(1);
            mUnk25C34[i][j] = Layout::SetTask(this, "data/d2anime/shop_status_even_loop.d2a");
            mUnk25C34[i][j]->SetTaskPause(1);
        }
    }

    if (shopType == 4) {
        switch (arg2) {
        case 1:
            mUnk25B00 = 1;
            break;
        case 2:
            mUnk25B00 = 2;
            break;
        case 3:
            mUnk25B00 = 3;
            break;
        case 4:
            mUnk25B00 = 0;
            break;
        case 5:
            mUnk25B00 = 4;
            break;
        case 98:
            mUnk25B00 = 98;
            break;
        case 99:
            mUnk25B00 = 99;
            break;
        default:
            mUnk25B00 = 6;
            break;
        }
    }
}

ShopBuySell::~ShopBuySell() {
    if (lbl_8087F9C8 != 0) {
        lbl_8087F9C8 = 0;
    }
}

bool ShopBuySell::Query() {
    if (IsChildTaskAllQueried() && !fn_8057F884()) {
        fn_8057F8FC();
        VFunc12(mUnk58.GetBuffer(), mUnk58.GetSize());

        fn_804A39EC(mUnk25B68, 0.0f, 1, 1.0f, 0);
        mUnk25B68->FreezeTask();
        mUnk25B6C->SetTaskPause(0);
        mUnk25B6C->SetLoop(0);
        mUnk25B6C->FreezeTask();

        for (int i = 0; i < MEMBER_MAX; i++) {
            mUnk25B70[i]->SetTaskPause(0);
            mUnk25B70[i]->SetLoop(0);
            mUnk25B70[i]->FreezeTask();
        }

        for (int i = 0; i < MEMBER_MAX; i++) {
            for (int j = 0; j < PARAM_MAX; j++) {
                mUnk25B8C[i][j]->SetTaskPause(0);
                mUnk25B8C[i][j]->SetLoop(1);
                mUnk25B8C[i][j]->SetStep(0.0f);
                mUnk25B8C[i][j]->SetTimer(10.0f);
                mUnk25B8C[i][j]->FreezeTask();

                mUnk25BE0[i][j]->SetTaskPause(0);
                mUnk25BE0[i][j]->SetLoop(1);
                mUnk25BE0[i][j]->SetStep(0.0f);
                mUnk25BE0[i][j]->SetTimer(10.0f);
                mUnk25BE0[i][j]->FreezeTask();

                mUnk25C34[i][j]->SetTaskPause(0);
                mUnk25C34[i][j]->SetLoop(1);
                mUnk25C34[i][j]->SetStep(0.0f);
                mUnk25C34[i][j]->SetTimer(10.0f);
                mUnk25C34[i][j]->FreezeTask();
            }
        }

        mUnk25C88 = 1;
        return true;
    }
    return false;
}

void ShopBuySell::LoopExecute() {
    switch (mUnkE4) {
    case 0:
        VFunc08();
        break;
    case 1:
        VFunc09();
        break;
    case 2:
        VFunc10();
        break;
    case 3:
        VFunc11();
        break;
    case 4:
        fn_80585D0C();
        break;
    case 7:
        fn_80585E84();
        break;
    case 5:
        fn_8057FF3C();
        break;
    case 8:
        fn_80585FD8();
        break;
    case 6:
        fn_80580100();
        break;
    }
    fn_80580268();
}

void ShopBuySell::Draw() {
    fn_80580DE4();
    mUnk25B68->FreezeTask();
    fn_80580D84(mUnk25B6C);
    for (int i = 0; i < MEMBER_MAX; i++) {
        fn_80580D84(mUnk25B70[i]);
    }
    for (int i = 0; i < MEMBER_MAX; i++) {
        for (int j = 0; j < PARAM_MAX; j++) {
            mUnk25B8C[i][j]->FreezeTask();
            mUnk25BE0[i][j]->FreezeTask();
            mUnk25C34[i][j]->FreezeTask();
        }
    }

    switch (mUnkE4) {
    case 4: {
        mUnk25B68->MeltTask();
        char name[64];
        sprintf(name, "lw_list_text_select%02d", mUnk25C8C);
        lbl_8087F580->fn_804A5824(mUnk25B68, name, 0);
        break;
    }
    case 7:
        fn_80586220();
        if (mUnkF8.size() != 0 && mUnk25C90 < (int)mUnkF8.size()) {
            UnkFC* item = &mUnkF8[mUnk25C90];
            fn_80586624(item->mItemId);
            fn_8058100C(item->mItemId);
            fn_80581574(item->mItemId, item->mUnk54);
        }
        if (mUnkF8.size() == 0) {
            mUnkD8->MeltTask();
        } else {
            fn_805846C4(mUnkA8, mUnkAC[mUnk25C90 - mUnk25C94], mUnk25C90, mUnk25C94, 0);
        }
        break;
    case 5:
        fn_80580584();
        break;
    case 2:
    case 3:
        fn_805860F4();
        break;
    case 8:
        fn_80586220();
        if (mUnkF8.size() != 0 && mUnk25C90 < (int)mUnkF8.size()) {
            UnkFC* item = &mUnkF8[mUnk25C90];
            fn_80586624(item->mItemId);
            fn_80581574(item->mItemId, item->mUnk54);
        }
        fn_805846C4(mUnkA8, mUnkAC[mUnk25C90 - mUnk25C94], mUnk25C90, mUnk25C94, 1);
        fn_80581664(mUnk25C90 - mUnk25C94);
        break;
    case 6:
        fn_80580694();
        break;
    }
}

void ShopBuySell::VFunc05(int state) {
    mUnk25B40 = 1;
    mUnkE8 = mUnkE4;
    mUnkE4 = state;
    switch (state) {
    case 1:
        mUnk25B40 = 0;
        fn_8057FB24();
        break;
    case 4:
        mUnk25B04 = mUnk25C8C;
        mUnk25B0C = 0;
        if (mUnk4C == 4) {
            mUnk25B08 = 2;
            mUnk25B10 = 2;
        } else {
            mUnk25B08 = 3;
            mUnk25B10 = 3;
        }
        break;
    case 7:
        mUnk25B04 = mUnk25C90;
        mUnk25B0C = mUnk25C94;
        mUnk25B10 = 10;
        VFunc12(mUnk58.GetBuffer(), mUnk58.GetSize());
        mUnk25B08 = mUnkF8.size();
        if (mUnk25B04 >= (int)mUnkF8.size()) {
            mUnk25B04 = MAX(0, (int)mUnkF8.size() - 1);
        }
        if (mUnkE8 == 4) {
            mUnk25B04 = 0;
            mUnk25B0C = 0;
            mUnk25C90 = 0;
            mUnk25C94 = 0;
        }
        if (mUnkF8.size() == 0) {
            fn_80117228(11);
            fn_80581820(1, 9, 0);
            mUnkE4 = 4;
            VFunc05(2);
        }
        break;
    case 5:
        mUnk25B04 = mUnkDC;
        mUnk25B0C = mUnkE0;
        mUnk25B10 = 10;
        fn_80581FDC();
        if (mUnkE8 == 4) {
            mUnk25B04 = 0;
            mUnk25B0C = 0;
            mUnkDC = 0;
            mUnkE0 = 0;
        }
        if (mUnk32FC.size() == 0) {
            fn_80117228(11);
            fn_80581820(1, 10, 0);
            mUnkE4 = 4;
            VFunc05(2);
        }
        break;
    case 8:
        mUnk25B40 = 0;
        mUnk25B24 = 1;
        mUnk25B28 = fn_805848E4(&mUnkF8[mUnk25C90]);
        mUnk25B2C->SetTimer(0.0f);
        break;
    case 6:
        mUnk25B40 = 0;
        mUnk25B24 = 1;
        if (mUnk32FC[mUnkDC].mUnk48 != 0) {
            mUnk25B28 = Inventory::instance_->GetItemNum(mUnk32FC[mUnkDC].mItemId);
        } else {
            mUnk25B28 = 1;
        }
        mUnk25B2C->SetTimer(0.0f);
        break;
    }
}

void ShopBuySell::VFunc06(int state) {
    if (state == 5) {
        fn_80584D7C(&mUnk32FC[mUnkDC], mUnk25B24);
        fn_80581FDC();
        fn_80117228(25);
        VFunc05(5);
    } else {
        VFunc05(4);
    }
}

void ShopBuySell::fn_80585D0C() {
    fn_805847F0(1);
    mUnk25C8C = mUnk25B04;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        int cursor = mUnk25C8C;
        if (mUnk4C == 4) {
            cursor++;
        }
        switch (cursor) {
        case 0:
            fn_80117228(1);
            VFunc05(7);
            break;
        case 1:
            fn_80117228(1);
            VFunc05(5);
            break;
        case 2:
            fn_80117228(2);
            VFunc05(1);
            break;
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc05(1);
    }
}

void ShopBuySell::fn_80585E84() {
    fn_8058480C(1);
    mUnk25C90 = mUnk25B04;
    mUnk25C94 = mUnk25B0C;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        int message = fn_80584830(&mUnkF8[mUnk25C90]);
        if (message == 0) {
            fn_80117228(1);
            VFunc05(8);
        } else {
            fn_80117228(11);
            fn_80581820(1, message, 0);
            VFunc05(2);
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc05(4);
    }
}

void ShopBuySell::fn_80585FD8() {
    fn_80580B54();
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        fn_805849EC(&mUnkF8[mUnk25C90], mUnk25B24);
        VFunc12(mUnk58.GetBuffer(), mUnk58.GetSize());
        fn_80117228(25);
        VFunc05(7);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc05(7);
    }
}

void ShopBuySell::fn_805860F4() {
    if (mUnkE8 == 4) {
        mUnk25B68->MeltTask();
    } else if (mUnkE8 == 7) {
        fn_80586220();
        if (mUnkF8.size() != 0 && mUnk25C90 < (int)mUnkF8.size()) {
            UnkFC* item = &mUnkF8[mUnk25C90];
            fn_80586624(item->mItemId);
            fn_8058100C(item->mItemId);
        }
    } else if (mUnkE8 == 5) {
        fn_805807A8();
    } else if (mUnkE8 == 6) {
        fn_805807A8();
        if (mUnk32FC.size() != 0 && mUnkDC < (int)mUnk32FC.size()) {
            Unk3300* item = &mUnk32FC[mUnkDC];
            fn_8058100C(item->mItemId);
            fn_805811E0(item->mItemId);
            fn_80581574(item->mItemId, item->mUnk48);
        }
        fn_805846C4(mUnkA8, mUnkAC[mUnkDC - mUnkE0], mUnkDC, mUnkE0, 1);
    }
}

void ShopBuySell::fn_80586220() {
    char name[64];

    Inventory* inventory = Inventory::instance_;
    mUnkA8->MeltTask();
    mUnkD4->MeltTask();
    mUnkD4->fn_801F4CB4("myMoney", Inventory::instance_->mMoney, 0);
    if (mUnk25C90 < (int)mUnkF8.size()) {
        mUnkD4->fn_801F4CB4("itemNum", inventory->fn_80444564(mUnkF8[mUnk25C90].mItemId), 0);
    }
    fn_80584754(mUnkA8, mUnk25B0C, mUnkF8.size(), 10);

    atn::D2ARect rect;
    for (int i = 0; i < 10; i++) {
        sprintf(name, "list_point%d", i + 1);
        rect = mUnkA8->GetRect(name);
        mUnkAC[i]->SetVariableRect("basePos", rect);
        int index = i + mUnk25B0C;
        if (index < (int)mUnkF8.size()) {
            int icon;
            const UnkFC* shopItem = &mUnkF8[index];
            const db::Item* item = db::GetItem(shopItem->mItemId);
            if (shopItem->mUnk54 != 0) {
                std::wstring itemName(item->mName);
                if (shopItem->mName[0] != 0) {
                    itemName += shopItem->mName;
                }
                mUnkAC[i]->SetVariableString("itemName", itemName.c_str());
                mUnkAC[i]->SetVariableNumber("num", inventory->fn_80444564(shopItem->mItemId), 0);
                icon = Inventory::instance_->fn_80444BE8(item);
            } else {
                const ArmsParam* weapon = db::GetWeaponByItemId(shopItem->mItemId);
                if (weapon != 0) {
                    mUnkAC[i]->SetVariableString("itemName", lbl_8087F1E4->GetText(weapon->mUnkB8 + 235));
                } else {
                    mUnkAC[i]->SetVariableString("itemName", L"WEAPON");
                }
                mUnkAC[i]->SetVariableString("num", L"--");
                icon = Inventory::instance_->fn_80444C48();
            }
            if (shopItem->mUnk60 != 0) {
                mUnkAC[i]->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
            } else {
                mUnkAC[i]->SetVariableColor("itemCol", 100.0f, 100.0f, 100.0f);
            }
            mUnkAC[i]->SetVariableFloat("nonePrice", 0.0f);
            mUnkAC[i]->SetVariableFloat("showPrice", 1.0f);
            mUnkAC[i]->SetVariableNumber("price", shopItem->mPrice, 0);
            atn::Vector4 uv = Inventory::instance_->fn_80444C50(icon);
            mUnkAC[i]->SetVariableUv("iconUv", uv);
            mUnkAC[i]->MeltTask();
        }
    }
}

void ShopBuySell::fn_80586624(int itemId) {
    const db::Item* item = db::GetItem(itemId);
    if (item != 0 && (item->mUnkBC == 2 || item->mUnkBC == 3 || item->mUnkBC == 6)) {
        mUnk25B6C->MeltTask();
        int row = 0;
        fn_805866F8(itemId, 0, row++);
        const db::MemberTable* member = fn_80217D9C(GameTask::instance_->mSceneNo);
        if (member != 0) {
            for (unsigned int i = 1; i < db::NUM_MEMBERS; i++) {
                if (member->mCampMembers[i] != 0) {
                    fn_805866F8(itemId, i, row++);
                }
            }
        }
    }
}

void ShopBuySell::fn_805866F8(int itemId, int playerType, int row) {
    char name[64];
    atn::D2ARect rect;
    const CharaIdTable* chara = db::GetCharaIdTableFromCharaId(db::GetCharaIdFromPlayerType(playerType));
    atn::D2A_Task* base = mUnk25B6C;
    atn::D2A_Task* list = mUnk25B70[row];
    Inventory::Equipment& equip = Inventory::GetInstance()->GetEquipment(playerType);

    list->MeltTask();
    sprintf(name, "list_point%d", row + 1);
    rect = base->GetRect(name);
    list->fn_801F4728("basePos", rect);
    list->GetVars().SetVariableString("name", chara->mShortName);

    if (chara->mUnk2C > 0) {
        int col = (chara->mUnk2C - 1) % 4;
        int rowIdx = (chara->mUnk2C - 1) / 4;
        atn::Vector4 uv(0.25f * col, 0.5f * rowIdx, 0.25f * (col + 1), 0.5f * (rowIdx + 1));
        list->SetVariableUv("uv0001", uv);
        list->SetVariableUv("mask_uv0001", uv);
    }

    int diff[PARAM_MAX];
    const ParamCommon* current = 0;
    const ParamCommon* target = 0;
    int showDiff = 0;
    memset(diff, 0, sizeof(diff));

    if (db::IsWeaponItemId(itemId)) {
        const ArmsParam* weapon = db::GetWeaponByItemId(itemId);
        if (weapon != 0 && fn_80206D18(weapon, playerType, weapon->mCategory == 1)) {
            list->GetVars().SetVariableFloat("cantEquip", 0.0f);
            current = fn_80206B14(weapon->mCategory, equip.mWeapon[weapon->mCategory == 1].mNumber);
            target = weapon;
            showDiff = 1;
        } else {
            list->GetVars().SetVariableFloat("cantEquip", 1.0f);
        }
        if (current != 0 && target != 0) {
            diff[0] = (int)target->mUnk00 - (int)current->mUnk00;
            diff[1] = (int)target->mUnk04 - (int)current->mUnk04;
            diff[2] = 0;
        }
        for (int i = 0; i < PARAM_MAX; i++) {
            sprintf(name, "param%02d", i);
            base->GetVars().SetVariableString(name, fn_80116FC0(0, sUnk80761670[sUnk80761684[i]]));
        }
    } else if (db::IsArmorItemId(itemId)) {
        list->GetVars().SetVariableFloat("cantEquip", 0.0f);
        const EquipParam* armor = db::GetArmorByItemId(itemId);
        float bonusDef = 0.0f;
        float bonusMdef = 0.0f;
        if (armor != 0) {
            int category = armor->mCategory;
            int number = equip.mArmor[category].mNumber;
            target = armor;
            showDiff = 1;
            const EquipParam* equipParam = db::GetEquipParam(category, number);
            current = equipParam;
            if (db::IsArmorDress(equipParam) && number >= 1000) {
                const EquipParam* dress = db::GetEquipParam(0, number);
                const EquipParam* baseArmor = db::GetEquipParam(0, number % 1000);
                if (dress != 0 && baseArmor != 0) {
                    bonusDef = dress->mUnk08 - baseArmor->mUnk08;
                    bonusMdef = dress->mUnk0C - baseArmor->mUnk0C;
                }
                if (category == 0) {
                    bonusDef *= -0.5f;
                    bonusMdef *= -0.5f;
                } else {
                    bonusDef *= 0.5f;
                    bonusMdef *= 0.5f;
                }
            }
        }
        if (current != 0 && target != 0) {
            diff[0] = (int)target->mUnk08 - (int)(current->mUnk08 + bonusDef);
            diff[1] = (int)target->mUnk0C - (int)(current->mUnk0C + bonusMdef);
            diff[2] = 0;
        }
        for (int i = 0; i < PARAM_MAX; i++) {
            sprintf(name, "param%02d", i);
            base->GetVars().SetVariableString(name, fn_80116FC0(0, sUnk80761670[sUnk80761690[i]]));
        }
    } else {
        list->GetVars().SetVariableFloat("cantEquip", 0.0f);
    }

    if (showDiff) {
        for (int i = 0; i < PARAM_MAX; i++) {
            Layout* icon;
            if (diff[i] > 0) {
                icon = mUnk25B8C[row][i];
            } else if (diff[i] < 0) {
                icon = mUnk25BE0[row][i];
            } else {
                icon = mUnk25C34[row][i];
            }
            if (icon != 0) {
                int val = abs(diff[i]);
                sprintf(name, "param%02d_updw", i);
                atn::D2ARect pos = list->GetRect(name);
                icon->MeltTask();
                icon->SetVariableRect("basePos", pos);
                icon->SetVariableNumber("paramDif", val, 0);
            }
        }
    }
}

int ShopBuySell::GetShopType() {
    return 0;
}
