#include "ShopIdentify.h"

#include <stdio.h>
#include <string.h>

#include <macros.h>

#include "Config.h"
#include "GameTextList.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/Font.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/SoundHandle.h"
#include "db/EquipParam.h"
#include "db/Item.h"
#include "std/basic_string.h"

extern "C" {
void fn_80580D84(atn::D2A_Task* task);
void fn_80580DB4(ShopIdentify::Layout* layout);
const wchar_t* fn_801170C8(int list, int index, const wchar_t* argument);  // a menu text with an argument

// std::vector<ShopIdentify::Entry>::insert, which include/std/vector.h does not have yet.
ShopIdentify::Entry* fn_8058A3B0(std::vector<ShopIdentify::Entry>* list, ShopIdentify::Entry* position,
                                 const ShopIdentify::Entry& value, const std::__vec_bool<false>& tag);
}

ShopIdentify* lbl_8087F9D8;  // the instance, the original name is unknown

ShopIdentify* ShopIdentify::fn_80588688(atn::Task* parent, int arg1, int arg2) {
    if (lbl_8087F9D8 == 0) {
        lbl_8087F9D8 = new (MEMORY_TAG_1, "", "", 0) ShopIdentify(parent, arg1, arg2);
    }
    return lbl_8087F9D8;
}

ShopIdentify::ShopIdentify(atn::Task* parent, int arg1, int arg2)
    : ShopBase(parent, 2, arg1, arg2), mUnk25C18(0), mUnk25C1C(0), mUnk25C20(0), mUnk25C24(0) {
    mUnk25B68 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_identify_top_base.d2a", 0);
    mUnk25B68->SetTaskPause(1);
    mUnk25B6C = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_identify_content.d2a", 0);
    mUnk25B6C->SetTaskPause(1);
    mUnk25B70 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_list_base.d2a", 0);
    mUnk25B70->SetTaskPause(1);
    for (int i = 0; i < ROW_MAX; i++) {
        mUnk25B74[i] = Layout::SetTask(this, "/data/d2anime/shop_material_list.d2a");
        mUnk25B74[i]->SetTaskPause(1);
    }
    mUnk25B9C = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_identify.d2a", 0);
    mUnk25B9C->SetTaskPause(1);
}

ShopIdentify::~ShopIdentify() {
    if (lbl_8087F9D8 != 0) {
        lbl_8087F9D8 = 0;
    }
}

// Makes the list of the items that are not identified, the last one first.
inline void ShopIdentify::MakeList() {
    mUnk25C28.clear();
    Inventory* inventory = Inventory::instance_;
    int num = inventory->fn_8044D560();
    for (int i = 0; i < num; i++) {
        Entry entry;
        entry.mIndex = i;
        entry.mItemId = inventory->fn_8044D500(i);
        entry.mIsIdentified = 0;
        entry.mPrice = fn_80584F48(db::GetItem(entry.mItemId), 1.0f);
        fn_8058A3B0(&mUnk25C28, mUnk25C28.begin().base(), entry, std::__vec_bool<false>());
    }
}

bool ShopIdentify::Query() {
    if (IsChildTaskAllQueried() && !fn_8057F884()) {
        fn_8057F8FC();
        VFunc12(mUnk58.GetBuffer(), mUnk58.GetSize());
        MakeList();

        fn_804A39EC(mUnk25B68, 0.0f, 1, 1.0f, 0);
        mUnk25B68->FreezeTask();
        mUnk25B6C->SetTaskPause(0);
        mUnk25B6C->SetLoop(0);
        mUnk25B6C->FreezeTask();
        fn_804A39EC(mUnk25B70, 0.0f, 1, 0.0f, 0);
        for (int i = 0; i < ROW_MAX; i++) {
            fn_804A3A68(mUnk25B74[i], 0.0f, 1, 1.0f, 0);
            mUnk25B74[i]->FreezeTask();
        }
        mUnk25B9C->SetTaskPause(0);
        mUnk25B9C->SetLoop(0);
        mUnk25B9C->FreezeTask();
        mUnk25C18 = 1;
        return true;
    }
    return false;
}

void ShopIdentify::LoopExecute() {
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
        fn_80589450();
        break;
    case 7:
        fn_805895B8();
        break;
    case 8:
        fn_805897D8();
        break;
    case 5:
        fn_8057FF3C();
        break;
    case 6:
        fn_80580100();
        break;
    }
    fn_80580268();
}

void ShopIdentify::Draw() {
    fn_80580DE4();
    mUnk25B68->FreezeTask();
    fn_80580D84(mUnk25B6C);
    mUnk25B70->FreezeTask();
    for (int i = 0; i < ROW_MAX; i++) {
        fn_80580DB4(mUnk25B74[i]);
    }
    mUnk25B9C->FreezeTask();

    switch (mUnkE4) {
    case 4: {
        mUnk25B68->MeltTask();
        char name[64];
        sprintf(name, "lw_list_text_select%02d", mUnk25C1C);
        lbl_8087F580->fn_804A5824(mUnk25B68, name, 0);
        break;
    }
    case 7: {
        fn_80589AF8();
        if (mUnk25C20 < (int)mUnk25C28.size()) {
            fn_80589DE4(&mUnk25C28[mUnk25C20], 1);
        }
        char name[64];
        sprintf(name, "list_cursor%d", mUnk25C20 - mUnk25C24 + 1);
        atn::D2ARect rect = mUnk25B70->GetRect(name);
        lbl_8087F580->fn_804A55FC(mUnk25B74[mUnk25C20 - mUnk25C24], 0, &rect, 0);
        break;
    }
    case 8:
        fn_80589AF8();
        if (mUnk25C20 < (int)mUnk25C28.size()) {
            Entry* entry = &mUnk25C28[mUnk25C20];
            fn_80589DE4(entry, 0);
            fn_8058A0F4(entry);
        }
        break;
    case 2:
    case 3:
        fn_8058995C();
        break;
    case 5:
        fn_80580584();
        break;
    case 6:
        fn_80580694();
        break;
    }
}

void ShopIdentify::VFunc05(int state) {
    mUnk25B40 = 1;
    mUnkE8 = mUnkE4;
    mUnkE4 = state;
    switch (state) {
    case 1:
        mUnk25B40 = 0;
        fn_8057FB24();
        break;
    case 4:
        mUnk25B04 = mUnk25C1C;
        mUnk25B08 = 3;
        mUnk25B0C = 0;
        mUnk25B10 = 3;
        break;
    case 7:
        if (mUnkE8 == 4) {
            MakeList();
            mUnk25C20 = 0;
            mUnk25C24 = 0;
            mUnk25B0C = 0;
        }
        if (mUnk25C28.empty()) {
            fn_80117228(11);
            fn_80581820(1, 11, 0);
            mUnkE4 = 4;
            VFunc05(2);
        } else {
            mUnk25B04 = mUnk25C20;
            mUnk25B0C = mUnk25C24;
            mUnk25B08 = mUnk25C28.size();
            mUnk25B10 = ROW_MAX;
        }
        break;
    case 5:
        mUnk25B04 = mUnkDC;
        mUnk25B0C = mUnkE0;
        mUnk25B10 = ROW_MAX;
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
    case 6:
        mUnk25B40 = 0;
        mUnk25B24 = 1;
        if (mUnk32FC[mUnkDC].mUnk48 != 0) {
            mUnk25B28 = Inventory::instance_->GetItemNum(mUnk32FC[mUnkDC].mUnk00);
        } else {
            mUnk25B28 = 1;
        }
        mUnk25B2C->SetTimer(0.0f);
        break;
    case 8:
        mUnk25B40 = 0;
        mUnk25B9C->SetTimer(0.0f);
        break;
    case 3:
        mUnk25B40 = 0;
        break;
    }
}

void ShopIdentify::VFunc06(int state) {
    Entry* entry = &mUnk25C28[mUnk25C20];
    if (state == 3) {
        fn_80117228(28);
        VFunc05(8);
        Inventory::instance_->fn_8044D6AC(entry->mPrice);
    } else if (state == 5) {
        fn_80584D7C(&mUnk32FC[mUnkDC], mUnk25B24);
        fn_80581FDC();
        fn_80117228(25);
        VFunc05(5);
    } else if (state == 4) {
        int next = fn_805892D0(mUnk25C20, 1);
        fn_80117228(25);
        VFunc05(next);
    } else {
        fn_80117228(1);
        VFunc05(7);
    }
}

void ShopIdentify::VFunc07(int no) {
    if (no == 17) {
        mUnkE8 = fn_805892D0(mUnk25C20, 0);
        fn_80117228(25);
    }
}

int ShopIdentify::fn_805892D0(int& index, int takeItem) {
    Entry* entry = &mUnk25C28[index];
    int price = fn_80584DDC(db::GetItem(entry->mItemId), 1, 1.0f, 1.0f, 1.0f);
    if (takeItem) {
        Inventory::instance_->fn_8044441C(entry->mItemId, 1);
    }
    Inventory::instance_->fn_8044D678(price);
    mUnk25C28.erase(mUnk25C28.begin() + index);
    if (!mUnk25C28.empty()) {
        if (mUnk25C28.size() <= ROW_MAX) {
            index = MIN(index, ROW_MAX - 1);
            mUnk25C24 = 0;
            if ((int)mUnk25C28.size() <= index) {
                index = mUnk25C28.size() - 1;
            }
        } else {
            if ((int)mUnk25C28.size() < index + ROW_MAX) {
                index = mUnk25C28.size() - ROW_MAX;
            }
            if ((int)mUnk25C28.size() <= index) {
                index = mUnk25C28.size() - 1;
            }
        }
        return 7;
    }
    return 4;
}

void ShopIdentify::fn_80589450() {
    fn_805847F0(1);
    mUnk25C1C = mUnk25B04;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        switch (mUnk25C1C) {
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

void ShopIdentify::fn_805895B8() {
    fn_8058480C(1);
    mUnk25C20 = mUnk25B04;
    mUnk25C24 = mUnk25B0C;
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        int message = GetMessage(&mUnk25C28[mUnk25C20]);
        if (message == 0) {
            fn_80117228(1);
            fn_80581968(1, 3, 0);
            VFunc05(3);
        } else if (message == 6) {
            fn_80117228(1);
            fn_80581968(1, 4, 0);
            VFunc05(3);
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

void ShopIdentify::fn_805897D8() {
    if (mUnk25B9C->IsFinished()) {
        atn::Pad* pad = atn::Pad::instance_;
        if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
            mUnk25C28[mUnk25C20].mIsIdentified = 1;
            int num = Inventory::instance_->fn_80444564(mUnk25C28[mUnk25C20].mItemId);
            Entry& entry = mUnk25C28[mUnk25C20];
            for (unsigned int i = 0; i < mUnk25C28.size(); i++) {
                if (mUnk25C28[i].mIndex > entry.mIndex) {
                    mUnk25C28[i].mIndex--;
                }
            }
            Inventory::instance_->fn_8044D56C(entry.mIndex);
            fn_80117228(1);
            if (num >= 10) {
                fn_80581820(1, 17, 0);
                VFunc05(2);
            } else {
                VFunc05(7);
            }
        }
    }
}

void ShopIdentify::fn_8058995C() {
    if (mUnkE8 == 4) {
        mUnk25B68->MeltTask();
    } else if (mUnkE8 == 5) {
        fn_805807A8();
    } else if (mUnkE8 == 6) {
        fn_805807A8();
        if (mUnk32FC.size() != 0 && mUnkDC < (int)mUnk32FC.size()) {
            Unk3300* item = &mUnk32FC[mUnkDC];
            fn_8058100C(item->mUnk00);
            fn_805811E0(item->mUnk00);
            fn_80581574(item->mUnk00, item->mUnk48);
        }
        fn_805846C4(mUnkA8, mUnkAC[mUnkDC - mUnkE0], mUnkDC, mUnkE0, 1);
    } else if (mUnkE8 == 7 || mUnkE8 == 8) {
        fn_80589AF8();
        if (mUnk25C20 < (int)mUnk25C28.size()) {
            fn_80589DE4(&mUnk25C28[mUnk25C20], 1);
        }
        char name[64];
        sprintf(name, "list_cursor%d", mUnk25C20 - mUnk25C24 + 1);
        atn::D2ARect rect = mUnk25B70->GetRect(name);
        lbl_8087F580->fn_804A55FC(mUnk25B74[mUnk25C20 - mUnk25C24], 0, &rect, 1);
    }
}

void ShopIdentify::fn_80589AF8() {
    mUnk25B70->MeltTask();
    fn_80584754(mUnk25B70, mUnk25B0C, mUnk25C28.size(), ROW_MAX);
    char name[64];
    atn::D2ARect rect;
    for (int i = 0; i < ROW_MAX; i++) {
        sprintf(name, "list_point%d", i + 1);
        rect = mUnk25B70->GetRect(name);
        mUnk25B74[i]->SetVariableRect("basePos", rect);
        mUnk25B74[i]->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
        int index = i + mUnk25B0C;
        if (index < (int)mUnk25C28.size()) {
            int icon;
            Entry* entry = &mUnk25C28[index];
            const db::Item* item = db::GetItem(entry->mItemId);
            if (entry->mIsIdentified) {
                mUnk25B74[i]->SetVariableString("itemName", item->mName);
                mUnk25B74[i]->SetVariableFloat("showPrice", 0.0f);
                mUnk25B74[i]->SetVariableFloat("nonePrice", 1.0f);
                mUnk25B74[i]->SetVariableString("price", L"");
                mUnk25B74[i]->SetVariableString("num", L"1");
                icon = Inventory::instance_->fn_80444BE8(item);
                if (!fn_80211648(item) || Inventory::instance_->GetItemNum(entry->mItemId) <= 0) {
                    mUnk25B74[i]->SetVariableColor("itemCol", 128.0f, 128.0f, 128.0f);
                }
            } else {
                const ArmsParam* weapon = db::GetWeaponByItemId(entry->mItemId);
                if (weapon != 0) {
                    mUnk25B74[i]->SetVariableString("itemName", lbl_8087F1E4->GetText(weapon->mUnkB8 + 235));
                } else {
                    mUnk25B74[i]->SetVariableString("itemName", L"WEAPON");
                }
                mUnk25B74[i]->SetVariableFloat("showPrice", 1.0f);
                mUnk25B74[i]->SetVariableFloat("nonePrice", 0.0f);
                mUnk25B74[i]->SetVariableNumber("price", entry->mPrice, 0);
                mUnk25B74[i]->SetVariableString("num", L"1");
                icon = Inventory::instance_->fn_80444C48();
            }
            atn::Vector4 uv = Inventory::instance_->fn_80444C50(icon);
            mUnk25B74[i]->SetVariableUv("iconUv", uv);
            mUnk25B74[i]->MeltTask();
        }
    }
}

void ShopIdentify::fn_80589DE4(Entry* entry, int showHelp) {
    mUnk25B6C->MeltTask();
    mUnk25B6C->fn_801F4CB4("myMoney", Inventory::instance_->mMoney, 0);
    const db::Item* item = db::GetItem(entry->mItemId);
    if (entry->mIsIdentified == 0 || (item != 0 && !fn_80211648(item))) {
        mUnk25B6C->GetVars().SetVariableFloat("showSell", 0.0f);
    } else {
        mUnk25B6C->GetVars().SetVariableFloat("showSell", 1.0f);
        mUnk25B6C->fn_801F4CB4("price", fn_80584DDC(item, 1, 1.0f, 1.0f, 1.0f), 0);
    }
    float width = atn::Font::instance_->GetFontSizeUnicode(
        14.0f, mUnk25B6C->GetVars().GetVariableString("string0012(1)")->GetValue(0, 0).c_str(), true, 1, 0.0f);
    mUnk25B6C->GetVars().SetVariablePos("pos0011", 175.0f - width - 16.0f, 0);
    width = atn::Font::instance_->GetFontSizeUnicode(
        14.0f, mUnk25B6C->GetVars().GetVariableString("string0010(1)")->GetValue(0, 0).c_str(), true, 1, 0.0f);
    mUnk25B6C->GetVars().SetVariablePos("pos0009", 175.0f - width - 16.0f, 0);
    if (showHelp) {
        if (entry->mIsIdentified) {
            const db::Item* help = db::GetItem(entry->mItemId);
            if (help != 0) {
                lbl_8087F580->fn_804A3C24(help->mHelp, 0);
            }
        } else {
            MenuCommonTask::GetInstance()->fn_804A3C24(fn_80116FC0(1, 347), 0);
        }
        if (Config::instance_->mUI.mUnk18 != 0) {
            lbl_8087F580->fn_804A7DD4(entry->mItemId);
        }
    }
}

void ShopIdentify::fn_8058A0F4(Entry* entry) {
    mUnk25B9C->MeltTask();
    const db::Item* item = db::GetItem(entry->mItemId);
    const ArmsParam* weapon = db::GetWeaponByItemId(entry->mItemId);
    std::wstring name;
    if (weapon != 0) {
        name = lbl_8087F1E4->GetText(weapon->mUnkB8 + 235);
    }
    mUnk25B9C->GetVars().SetVariableString("before", fn_801170C8(0, 10080, name.c_str()));
    mUnk25B9C->GetVars().SetVariableString("after", item->mName);
    atn::Vector4 uv = Inventory::instance_->fn_80444C50(Inventory::instance_->fn_80444BE8(item));
    mUnk25B9C->SetVariableUv("iconUv01", uv);
    float width = atn::Font::instance_->GetFontSizeUnicode(
        14.0f, mUnk25B9C->GetVars().GetVariableString("string0012(1)(1)")->GetValue(0, 0).c_str(), true, 1, 0.0f);
    mUnk25B9C->GetVars().SetVariablePos("pos0011", 155.0f - width - 16.0f, 0);
}

void ShopIdentify::VFunc14() {
    if (mUnkE4 == 5) {
        fn_80581FDC();
    }
}

int ShopIdentify::GetShopType() {
    return 3;
}
