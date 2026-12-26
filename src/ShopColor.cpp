#include "ShopColor.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "GameTextList.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "atn/Csv.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/SoundHandle.h"
#include "atn/StringUtil.h"
#include "db/Item.h"

extern "C" {
void fn_80580D84(atn::D2A_Task* task);
void fn_80580DB4(ShopColor::Layout* layout);
}

ShopColor* lbl_8087F9D0;  // the instance, the original name is unknown

ShopColor* ShopColor::fn_80586DB4(atn::Task* parent, int arg1, int arg2) {
    if (lbl_8087F9D0 == 0) {
        lbl_8087F9D0 = new (MEMORY_TAG_1, "", "", 0) ShopColor(parent, arg1, arg2);
    }
    return lbl_8087F9D0;
}

ShopColor::ShopColor(atn::Task* parent, int arg1, int arg2)
    : ShopBase(parent, 2, arg1, arg2), mUnk25BAC(0), mUnk25BB0(0), mUnk25BB4(0), mUnk25BB8(0) {
    mUnk25B6C = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_color_top_base.d2a", 0);
    mUnk25B6C->SetTaskPause(1);
    mUnk25B70 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_color_content.d2a", 0);
    mUnk25B70->SetTaskPause(1);
    mUnk25B68 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info.d2a", 0);
    mUnk25B68->SetTaskPause(1);
    mUnk25B74 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_list_base.d2a", 0);
    mUnk25B74->SetTaskPause(1);
    for (int i = 0; i < ROW_MAX; i++) {
        mUnk25B78[i] = Layout::SetTask(this, "/data/d2anime/shop_color_list.d2a");
        mUnk25B78[i]->SetTaskPause(1);
    }
    for (int i = 0; i < NEED_MAX; i++) {
        mUnk25BA0[i] = Layout::SetTask(this, "/data/d2anime/shop_color_list.d2a");
        mUnk25BA0[i]->SetTaskPause(1);
    }
}

ShopColor::~ShopColor() {
    if (lbl_8087F9D0 != 0) {
        lbl_8087F9D0 = 0;
    }
}

bool ShopColor::Query() {
    if (IsChildTaskAllQueried() && !fn_8057F884()) {
        fn_8057F8FC();
        VFunc12(mUnk58.GetBuffer(), mUnk58.GetSize());

        fn_804A39EC(mUnk25B6C, 0.0f, 1, 1.0f, 0);
        mUnk25B6C->FreezeTask();
        mUnk25B70->SetTaskPause(0);
        mUnk25B70->SetLoop(0);
        mUnk25B70->FreezeTask();
        mUnk25B68->SetTaskPause(0);
        mUnk25B68->SetLoop(0);
        mUnk25B68->SetTimerStep(-1.0f);
        fn_804A39EC(mUnk25B74, 0.0f, 1, 0.0f, 0);
        for (int i = 0; i < ROW_MAX; i++) {
            fn_804A3A68(mUnk25B78[i], 0.0f, 1, 1.0f, 0);
            mUnk25B78[i]->FreezeTask();
        }
        for (int i = 0; i < NEED_MAX; i++) {
            mUnk25BA0[i]->SetTaskPause(0);
            mUnk25BA0[i]->SetLoop(0);
            mUnk25BA0[i]->FreezeTask();
        }
        mUnk25BAC = 1;
        return true;
    }
    return false;
}

void ShopColor::LoopExecute() {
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
        fn_80587D14();
        break;
    case 7:
        fn_80587E40();
        break;
    case 8: {
        atn::Pad* pad = atn::Pad::instance_;
        if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
            fn_80117228(2);
            VFunc05(7);
        }
        break;
    }
    }
    if (mUnkE4 == 8) {
        mUnk25B68->SetTimerStep(1.0f);
    } else {
        mUnk25B68->SetTimerStep(-1.0f);
    }
    fn_80580268();
}

void ShopColor::Draw() {
    fn_80580DE4();
    mUnk25B6C->FreezeTask();
    fn_80580D84(mUnk25B70);
    mUnk25B74->FreezeTask();
    for (int i = 0; i < ROW_MAX; i++) {
        fn_80580DB4(mUnk25B78[i]);
    }
    for (int i = 0; i < NEED_MAX; i++) {
        fn_80580DB4(mUnk25BA0[i]);
    }

    switch (mUnkE4) {
    case 4: {
        mUnk25B6C->MeltTask();
        char name[64];
        sprintf(name, "lw_list_text_select%02d", mUnk25BB0);
        lbl_8087F580->fn_804A5824(mUnk25B6C, name, 0);
        break;
    }
    case 7: {
        fn_805880F4();
        if (mUnk25BB4 < (int)mUnk25BBC.size()) {
            fn_805883DC(&mUnk25BBC[mUnk25BB4]);
        }
        if (!mUnk25BBC.empty()) {
            char name[64];
            sprintf(name, "list_cursor%d", mUnk25BB4 - mUnk25BB8 + 1);
            atn::D2ARect rect = mUnk25B74->GetRect(name);
            lbl_8087F580->fn_804A55FC(mUnk25B78[mUnk25BB4 - mUnk25BB8], 0, &rect, 0);
        }
        break;
    }
    case 8:
        fn_805880F4();
        if (mUnk25BB4 < (int)mUnk25BBC.size()) {
            fn_805883DC(&mUnk25BBC[mUnk25BB4]);
        }
        break;
    case 2:
        if (mUnkE8 == 4) {
            mUnk25B6C->MeltTask();
        } else {
            fn_805880F4();
            if (mUnk25BB4 < (int)mUnk25BBC.size()) {
                fn_805883DC(&mUnk25BBC[mUnk25BB4]);
            }
        }
        break;
    }
}

void ShopColor::VFunc12(const char* text, unsigned int size) {
    mUnk25BBC.clear();
    atn::Csv csv;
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
        Unk25BBC entry;
        entry.mItemId = atn::atoi(cell);
        if (db::GetItem(entry.mItemId) == 0) {
            continue;
        }
        for (int i = 0; i < NEED_MAX; i++) {
            entry.mNeedItem[i] = atn::atoi(csv.GetNextCell());
            entry.mNeedNum[i] = atn::atoi(csv.GetNextCell());
        }
        if (Inventory::instance_->GetItemNum(entry.mItemId) > 0) {
            entry.mUnk1C = 1;
        } else {
            entry.mUnk1C = 0;
        }
        entry.mUnk20 = 0;
        if (entry.mUnk1C != 0) {
            entry.mUnk20 = 1;
        }
        for (int i = 0; i < NEED_MAX; i++) {
            if (Inventory::instance_->GetItemNum(entry.mNeedItem[i]) > 0) {
                entry.mUnk20 = 1;
                break;
            }
        }
        mUnk25BBC.push_back(entry);
    } while (csv.NextLine());
}

void ShopColor::VFunc05(int state) {
    mUnk25B40 = 1;
    mUnkE8 = mUnkE4;
    mUnkE4 = state;
    switch (state) {
    case 1:
        mUnk25B40 = 0;
        fn_8057FB24();
        break;
    case 4:
        mUnk25B04 = mUnk25BB0;
        mUnk25B08 = 2;
        mUnk25B0C = 0;
        mUnk25B10 = 2;
        break;
    case 7:
        VFunc12(mUnk58.GetBuffer(), mUnk58.GetSize());
        mUnk25B04 = mUnk25BB4;
        mUnk25B0C = mUnk25BB8;
        mUnk25B08 = mUnk25BBC.size();
        mUnk25B10 = ROW_MAX;
        break;
    }
}

void ShopColor::VFunc06(int state) {
    if (state == 5) {
        fn_80584D7C(&mUnk32FC[mUnkDC], mUnk25B24);
        fn_80581FDC();
        fn_80117228(25);
        VFunc05(5);
    } else {
        fn_80117228(2);
        VFunc05(7);
    }
}

void ShopColor::fn_80587D14() {
    fn_805847F0(1);
    mUnk25BB0 = mUnk25B04;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        switch (mUnk25BB0) {
        case 0:
            fn_80117228(1);
            VFunc05(7);
            break;
        case 1:
            fn_80117228(2);
            VFunc05(1);
            break;
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc05(1);
    }
}

void ShopColor::fn_80587E40() {
    fn_8058480C(1);
    mUnk25BB4 = mUnk25B04;
    mUnk25BB8 = mUnk25B0C;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        Unk25BBC* entry = &mUnk25BBC[mUnk25BB4];
        int message = fn_80588008(entry);
        if (message == 0) {
            const db::Item* item = db::GetItem(entry->mItemId);
            if (item != 0) {
                wchar_t text[64];
                atn::swprintf(text, lbl_8087F1E4->GetText(425), item->mName);
                mUnk25B68->GetVars().SetVariableString("warning_msg", text);
            }
            fn_80117228(25);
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

int ShopColor::fn_80588008(Unk25BBC* entry) {
    if (entry->mUnk1C != 0) {
        return 2;
    }
    for (int i = 0; i < NEED_MAX; i++) {
        const db::Item* item = db::GetItem(entry->mNeedItem[i]);
        if (item != 0 && entry->mNeedNum[i] > Inventory::instance_->GetItemNum(item->mId)) {
            return 14;
        }
    }
    Inventory::instance_->fn_804439FC(entry->mItemId, 1, 0, 0, 0, 1, 1);
    for (int i = 0; i < NEED_MAX; i++) {
        if (entry->mNeedItem[i] != 0) {
            Inventory::instance_->fn_8044441C(entry->mNeedItem[i], entry->mNeedNum[i]);
        }
    }
    return 0;
}

void ShopColor::fn_805880F4() {
    Inventory* inventory = Inventory::instance_;
    mUnk25B74->MeltTask();
    mUnk25B74->GetVars().SetVariableFloat("ofsOn", 1.0f);
    fn_80584754(mUnk25B74, mUnk25B0C, mUnk25BBC.size(), ROW_MAX);
    atn::D2ARect rect;
    mUnk25B70->MeltTask();
    for (int i = 0; i < ROW_MAX; i++) {
        char name[64];
        sprintf(name, "list_point%d", i + 1);
        rect = mUnk25B74->GetRect(name);
        mUnk25B78[i]->SetVariableRect("basePos", rect);
        int index = i + mUnk25B0C;
        if (index < (int)mUnk25BBC.size()) {
            const db::Item* item = db::GetItem(mUnk25BBC[index].mItemId);
            if (item != 0) {
                mUnk25B78[i]->SetVariableString("itemName", item->mName);
                int num = inventory->GetItemNum(item->mId);
                mUnk25B78[i]->SetVariableFloat("showPrice", 0.0f);
                mUnk25B78[i]->SetVariableFloat("showNum2", 0.0f);
                mUnk25B78[i]->SetVariableNumber("needNum", num, 0);
                mUnk25B78[i]->SetVariableFloat("faceOn", 0.0f);
                atn::Vector4 uv = Inventory::instance_->fn_80444C50(Inventory::instance_->fn_80444BE8(item));
                mUnk25B78[i]->SetVariableUv("iconUv", uv);
                if (num == 0) {
                    mUnk25B78[i]->SetVariableFloat("colorOn", 0.0f);
                    mUnk25B78[i]->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
                    mUnk25B78[i]->SetVariableFloat("subColorR", 180.0f);
                    mUnk25B78[i]->SetVariableFloat("subColorR", 180.0f);
                    mUnk25B78[i]->SetVariableFloat("subColorR", 180.0f);
                } else {
                    mUnk25B78[i]->SetVariableFloat("colorOn", 0.0f);
                    mUnk25B78[i]->SetVariableColor("itemCol", 128.0f, 128.0f, 128.0f);
                    mUnk25B78[i]->SetVariableFloat("subColorR", 100.0f);
                    mUnk25B78[i]->SetVariableFloat("subColorR", 100.0f);
                    mUnk25B78[i]->SetVariableFloat("subColorR", 100.0f);
                }
                mUnk25B78[i]->MeltTask();
            }
        }
    }
}

void ShopColor::fn_805883DC(Unk25BBC* entry) {
    Inventory* inventory = Inventory::instance_;
    const db::Item* item = db::GetItem(entry->mItemId);
    if (item != 0) {
        lbl_8087F580->fn_804A3C24(item->mHelp, 0);
    }
    atn::D2ARect rect;
    for (int i = 0; i < NEED_MAX; i++) {
        char name[64];
        sprintf(name, "NeedItem%d", i + 1);
        rect = mUnk25B70->GetRect(name);
        mUnk25BA0[i]->SetVariableRect("basePos", rect);
        if (entry->mNeedItem[i] != 0) {
            mUnk25BA0[i]->MeltTask();
            const db::Item* needItem = db::GetItem(entry->mNeedItem[i]);
            if (needItem != 0) {
                mUnk25BA0[i]->SetVariableFloat("showNum2", 1.0f);
                mUnk25BA0[i]->SetVariableNumber("needNum", entry->mNeedNum[i], 0);
                mUnk25BA0[i]->SetVariableNumber("num", inventory->GetItemNum(needItem->mId), 0);
                mUnk25BA0[i]->SetVariableFloat("faceOn", 0.0f);
                mUnk25BA0[i]->SetVariableString("itemName", needItem->mName);
                if (entry->mNeedNum[i] <= inventory->GetItemNum(needItem->mId)) {
                    mUnk25BA0[i]->SetVariableFloat("colorOn", 0.0f);
                    mUnk25BA0[i]->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
                    mUnk25BA0[i]->SetVariableFloat("subColorR", 180.0f);
                    mUnk25BA0[i]->SetVariableFloat("subColorR", 180.0f);
                    mUnk25BA0[i]->SetVariableFloat("subColorR", 180.0f);
                } else {
                    mUnk25BA0[i]->SetVariableFloat("colorOn", 0.0f);
                    mUnk25BA0[i]->SetVariableColor("itemCol", 128.0f, 128.0f, 128.0f);
                    mUnk25BA0[i]->SetVariableFloat("subColorR", 100.0f);
                    mUnk25BA0[i]->SetVariableFloat("subColorR", 100.0f);
                    mUnk25BA0[i]->SetVariableFloat("subColorR", 100.0f);
                }
            }
        }
    }
}

int ShopColor::GetShopType() {
    return 1;
}
