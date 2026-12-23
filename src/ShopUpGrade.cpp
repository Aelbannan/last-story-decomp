#include "ShopUpGrade.h"

#include <algorithm>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "BattleTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Color.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/Loader.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/SoundHandle.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/EquipParam.h"
#include "db/Item.h"

// Part of a character's armor, sizeof 0x43C. Destructor 0x805638C0. The names are descriptive.
struct CharaTask::Unk680 {
    Unk680(int category, int number, int slot, CharaTask* owner, Inventory::Unk8450::Unk00C* color, int arg6, int hidden, int arg8,
           int arg9);  // 0x805634D4

    int mCategory;                 // +0x000, EquipParam::mCategory
    unsigned char mUnk004[0x438];  // +0x004, unknown
};

// Members of the party by chapter, sizeof 0x14. The names are descriptive.
struct PartyMemberTable {
    int mChapter;               // +0x00
    int mUnk04;                 // +0x04
    int mUnk08;                 // +0x08
    unsigned char mMembers[8];  // +0x0C, by player type
};

extern "C" {
wchar_t* wcsstr(const wchar_t* text, const wchar_t* part);  // missing in wchar.h

const PartyMemberTable* fn_80217D9C(int chapter);

// db::Item
const wchar_t* fn_80211770(int id, int arg);     // makes the name of an upgraded item
int fn_80211940(const db::Item* item, int num);  // makes the record of an upgraded item, returns its id
int fn_802124B4(const db::Item* item, int num);  // is there room for one
void fn_80212840(ArmsParam* result, const ArmsParam* weapon, int num);
void fn_80212C34(EquipParam* result, const EquipParam* armor, int num);
int fn_8021C6A4(wchar_t* text, const db::wp::SP* skill);  // text of a skill, 0 if there is none

// Inventory

// Characters
void fn_8010C00C(BattleTask* battle, CharaTask* chara);
void fn_8014F5D4(CharaTask* chara, int slot, int category, int number);
void fn_80150178(CharaTask* chara, int category, CharaTask::Unk680* protector);
int fn_80564060(CharaTask::Unk680* protector);  // is it still loading
void fn_805659B8(CharaTask::Unk680* protector);
void fn_80566014(CharaTask::Unk680* protector);

void fn_8046ECDC(atn::Loader* loader, int arg);

// Menus
void fn_804A39EC(atn::D2A_Task* task, float timer, int arg, float step, int loop);
void fn_804A3C24(MenuCommonTask* menu, const wchar_t* text, int arg);
void fn_804A3A68(ShopUpGrade::Layout* task, float timer, int arg, float step, int loop);
void fn_804A4CE4(ShopUpGrade::Layout* layout, int playerType, int arg2, int arg3);  // face of a member
void fn_804A55FC(MenuCommonTask* menu, ShopUpGrade::Layout* layout, int arg, const atn::D2ARect* rect, int arg4);
void fn_804A5824(MenuCommonTask* menu, atn::D2A_Task* task, const char* name, int arg);
void fn_804A7DD4(MenuCommonTask* menu, int itemId);
void fn_80580D84(atn::D2A_Task* task);
void fn_80580DB4(ShopUpGrade::Layout* layout);
void fn_8058AAC0();  // deletes the records of upgraded items that nobody has
}

extern ShopUpGrade* lbl_8087F9E0;    // the instance, the original name is unknown
extern const atn::Color lbl_807C7898;  // better
extern const atn::Color lbl_807C78A8;  // worse
extern const atn::Color lbl_807C78C8;  // the same

enum {
    FLAG_SHOP_B = 215,        // the second shop is open
    FLAG_DISCOUNT = 219,      // percent
    FLAG_EXTRA_UPGRADE = 283,  // items can be upgraded beyond their last record
    FLAG_TUTORIAL = 284,
    MATERIAL_EXTRA = 323,     // item that such an upgrade costs
    EXTRA_ITEM_ID = 1000000
};

// Texts of the five values: attack, magic, unused, and two defenses.
static const int sParamTexts[5] = {401, 402, 405, 404, 403};
static const int sWeaponParams[ShopUpGrade::PARAM_MAX] = {0, 4, 2};
static const int sArmorParams[ShopUpGrade::PARAM_MAX] = {1, 3, 2};

static const int sMenuNormal[4] = {0, 1, 3, 4};
static const int sMenuCrossbow[5] = {0, 1, 2, 3, 4};
static const int sMenuArmor[3] = {1, 3, 4};

static const struct {
    const int* mLines;
    int mNum;
} sMenus[4] = {{sMenuNormal, 4}, {sMenuCrossbow, 5}, {sMenuArmor, 3}, {sMenuArmor, 3}};

ShopUpGrade* ShopUpGrade::fn_8058ABF8(atn::Task* parent, int arg1, int arg2, int arg3) {
    if (lbl_8087F9E0 == 0) {
        lbl_8087F9E0 = new (MEMORY_TAG_1, "", "", 0) ShopUpGrade(parent, arg1, arg2, arg3);
    }
    return lbl_8087F9E0;
}

ShopUpGrade::ShopUpGrade(atn::Task* parent, int arg1, int arg2, int arg3)
    : ShopBase(parent, 2, arg1, arg2), mUnk25B68(arg3), mUnk26070(0), mUnk26074(0), mUnk26078(0), mUnk2607C(0),
      mUnk26080(-1), mUnk26084(0), mUnk26088(0), mUnk26108(-1), mUnk2610C(-1), mUnk26110(-1) {
    if (mUnk25B68 == 1 && !GameTask::instance_->GetGlobalFlag(FLAG_SHOP_B)) {
        mUnk25B68 = 0;
    }
    memset(mUnk2608C, 0, sizeof(mUnk2608C));
    memset(mUnk26098, 0, sizeof(mUnk26098));

    switch (mUnk25B68) {
    case 0:
        mUnk25B6C = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_upgrade_top_base.d2a", 0);
        mUnk25B6C->SetTaskPause(1);
        break;
    case 1:
        mUnk25B6C = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_rotta_top_base.d2a", 0);
        mUnk25B6C->SetTaskPause(1);
        break;
    case 2:
    case 3:
        mUnk25B6C = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_upgrade_extra_top_base.d2a", 0);
        mUnk25B6C->SetTaskPause(1);
        break;
    }
    mUnk25B70 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_upgrade_content.d2a", 0);
    mUnk25B70->SetTaskPause(1);
    mUnk25B74 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_noitem.d2a", 0);
    mUnk25B74->SetTaskPause(1);
    mUnk25B78 = atn::D2A_Task::SetTask(this, "/data/d2anime/shop_material_list_base.d2a", 0);
    mUnk25B78->SetTaskPause(1);
    for (int i = 0; i < ROW_MAX; i++) {
        mUnk25B7C[i] = Layout::SetTask(this, "/data/d2anime/shop_color_list.d2a");
        mUnk25B7C[i]->SetTaskPause(1);
    }
    mUnk25BA4 = Layout::SetTask(this, "/data/d2anime/shop_color_list.d2a");
    mUnk25BA4->SetTaskPause(1);
    mUnk25BB8 = Layout::SetTask(this, "/data/d2anime/shop_color_list_noitem.d2a");
    mUnk25BB8->SetTaskPause(1);
    for (int i = 0; i < SKILL_MAX; i++) {
        mUnk25BA8[i] = Layout::SetTask(this, "/data/d2anime/shop_upgrade_skill_list.d2a");
        mUnk25BA8[i]->SetTaskPause(1);
        mUnk25BB0[i] = Layout::SetTask(this, "/data/d2anime/shop_upgrade_skill_blue.d2a");
        mUnk25BB0[i]->SetTaskPause(1);
    }
    for (int i = 0; i < MATERIAL_MAX; i++) {
        mUnk25BBC[i] = Layout::SetTask(this, "/data/d2anime/shop_color_list.d2a");
        mUnk25BBC[i]->SetTaskPause(1);
    }
    for (int i = 0; i < PARAM_MAX; i++) {
        mUnk25BC8[i] = Layout::SetTask(this, "data/d2anime/weapon_status_up_loop.d2a");
        mUnk25BC8[i]->SetTaskPause(1);
        mUnk25BD4[i] = Layout::SetTask(this, "data/d2anime/weapon_status_down_loop.d2a");
        mUnk25BD4[i]->SetTaskPause(1);
    }
    mUnk25BE0[0] = 0;
    mUnk25BE0[1] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_upgrade00.d2a", 0);
    mUnk25BE0[1]->SetTaskPause(1);
    mUnk25BE8 = atn::D2A_Task::SetTask(this, "data/d2anime/camp_cursor_upgrade.d2a", 0);
    mUnk25BE8->SetTaskPause(1);
    mUnk25BEC = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_sort.d2a", 0);
    mUnk25BEC->SetTaskPause(1);
}

ShopUpGrade::~ShopUpGrade() {
    if (lbl_8087F9E0 != 0) {
        lbl_8087F9E0 = 0;
    }
}

bool ShopUpGrade::Query() {
    if (IsChildTaskAllQueried() && !fn_8057F884()) {
        fn_8057F8FC();
        VFunc12(mUnk58.GetBuffer(), mUnk58.GetSize());
        fn_8058DB14();

        fn_804A39EC(mUnk25B6C, 0.0f, 1, 1.0f, 0);
        mUnk25B6C->FreezeTask();
        mUnk25B70->SetTaskPause(0);
        mUnk25B70->SetLoop(0);
        mUnk25B70->FreezeTask();
        mUnk25B74->SetTaskPause(0);
        mUnk25B74->SetLoop(0);
        mUnk25B74->FreezeTask();
        fn_804A39EC(mUnk25B78, 0.0f, 1, 0.0f, 0);
        for (int i = 0; i < ROW_MAX; i++) {
            fn_804A3A68(mUnk25B7C[i], 0.0f, 1, 1.0f, 0);
            mUnk25B7C[i]->FreezeTask();
        }
        mUnk25BA4->SetTaskPause(0);
        mUnk25BA4->SetLoop(false);
        mUnk25BA4->FreezeTask();
        mUnk25BB8->SetTaskPause(0);
        mUnk25BB8->SetLoop(false);
        mUnk25BB8->FreezeTask();
        for (int i = 0; i < SKILL_MAX; i++) {
            mUnk25BA8[i]->SetTaskPause(0);
            mUnk25BA8[i]->SetLoop(false);
            mUnk25BA8[i]->FreezeTask();
            mUnk25BB0[i]->SetTaskPause(0);
            mUnk25BB0[i]->SetLoop(true);
            mUnk25BB0[i]->FreezeTask();
        }
        for (int i = 0; i < MATERIAL_MAX; i++) {
            mUnk25BBC[i]->SetTaskPause(0);
            mUnk25BBC[i]->SetLoop(false);
            mUnk25BBC[i]->FreezeTask();
        }
        for (int i = 0; i < PARAM_MAX; i++) {
            mUnk25BC8[i]->SetTaskPause(0);
            mUnk25BC8[i]->FreezeTask();
            mUnk25BD4[i]->SetTaskPause(0);
            mUnk25BD4[i]->FreezeTask();
        }
        for (int i = 0; i < 2; i++) {
            if (mUnk25BE0[i] != 0) {
                mUnk25BE0[i]->SetTaskPause(0);
                mUnk25BE0[i]->SetLoop(0);
                mUnk25BE0[i]->SetTimer(mUnk25BE0[i]->GetLastFrame());
                mUnk25BE0[i]->FreezeTask();
            }
        }
        mUnk25BE8->SetTaskPause(0);
        mUnk25BE8->SetLoop(0);
        mUnk25BE8->FreezeTask();
        mUnk25BEC->SetTaskPause(0);
        mUnk25BEC->SetLoop(0);
        mUnk25BEC->FreezeTask();
        mUnk26070 = 1;
        return true;
    }
    return false;
}

void ShopUpGrade::LoopExecute() {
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
        fn_8058C750();
        break;
    case 7:
        fn_8058CA48();
        break;
    case 8:
        fn_8058CF64();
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

void ShopUpGrade::Draw() {
    char name[64];

    fn_80580DE4();
    mUnk25B6C->FreezeTask();
    fn_80580D84(mUnk25B70);
    mUnk25B74->FreezeTask();
    mUnk25B78->FreezeTask();
    for (int i = 0; i < ROW_MAX; i++) {
        fn_80580DB4(mUnk25B7C[i]);
    }
    fn_80580DB4(mUnk25BA4);
    fn_80580DB4(mUnk25BB8);
    for (int i = 0; i < SKILL_MAX; i++) {
        fn_80580DB4(mUnk25BA8[i]);
        fn_80580DB4(mUnk25BB0[i]);
    }
    for (int i = 0; i < MATERIAL_MAX; i++) {
        fn_80580DB4(mUnk25BBC[i]);
    }
    for (int i = 0; i < PARAM_MAX; i++) {
        mUnk25BC8[i]->FreezeTask();
        mUnk25BD4[i]->FreezeTask();
    }
    for (int i = 0; i < 2; i++) {
        if (mUnk25BE0[i] != 0) {
            mUnk25BE0[i]->FreezeTask();
        }
    }
    fn_80580D84(mUnk25BE8);
    mUnk25BEC->FreezeTask();

    switch (mUnkE4) {
    case 2:
    case 3:
        fn_8058D6DC();
        break;
    case 4:
        mUnk25B6C->MeltTask();
        sprintf(name, "lw_list_text_select%02d", mUnk26074);
        fn_804A5824(lbl_8087F580, mUnk25B6C, name, 0);
        break;
    case 7:
        fn_8058D170();
        break;
    case 8:
        fn_8058D45C();
        break;
    case 5:
        fn_80580584();
        break;
    case 6:
        fn_80580694();
        break;
    }
}

void ShopUpGrade::VFunc05(int state) {
    mUnk25B40 = 1;
    mUnkE8 = mUnkE4;
    mUnkE4 = state;
    switch (state) {
    case 1:
        mUnk25B40 = 0;
        fn_8057FB24();
        break;
    case 4:
        mUnk25B04 = mUnk26074;
        mUnk25B08 = sMenus[mUnk25B68].mNum;
        mUnk25B0C = 0;
        mUnk25B10 = sMenus[mUnk25B68].mNum;
        break;
    case 7:
        fn_8058DB14();
        mUnk25B08 = mUnk260A4.size();
        mUnk25B10 = ROW_MAX;
        fn_8059709C(mUnk26108, mUnk2610C, mUnk26088);
        if (mUnk2608C[mUnk26088] >= mUnk25B08) {
            mUnk2608C[mUnk26088] = mUnk25B08 - 1 < 0 ? 0 : mUnk25B08 - 1;
        }
        if (mUnk25B08 >= mUnk25B10 && mUnk25B08 - 1 <= mUnk25B10 + mUnk26098[mUnk26088] - 1) {
            mUnk26098[mUnk26088] = mUnk25B08 - mUnk25B10;
        }
        mUnk25B04 = mUnk2608C[mUnk26088];
        mUnk25B0C = mUnk26098[mUnk26088];
        mUnk26108 = -1;
        mUnk2610C = -1;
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
        if (mUnk26080 >= 0 && mUnk25BE0[mUnk26080] != 0) {
            mUnk25BE0[mUnk26080]->SetTimer(0.0f);
        }
        mUnk25BE8->SetTimer(0.0f);
        break;
    case 3:
        mUnk25B40 = 0;
        break;
    }
}

// Is the item one of the six that have an animation of their own?
static bool IsSpecialItem(int id) {
    const int ids[] = {100399, 100400, 100401, 100402, 100403, 100404, -1};
    for (const int* p = ids; *p >= 0; p++) {
        if (id == *p) {
            return true;
        }
    }
    return false;
}

void ShopUpGrade::ChangeProtector(int playerType, const EquipParam* armor, int number) {
    int charaId = db::GetCharaIdFromPlayerType(playerType);
    int slot = armor->mCategory + playerType * 4;
    PlayerTask* player = PlayerManager::instance_->fn_8054A340(playerType);
    if (player != 0) {
        Inventory::Unk8450::Unk00C* color = Inventory::instance_->fn_8044D034(slot);
        bool hidden = Inventory::instance_->mStatus[playerType].fn_801347C8(armor->mCategory);
        CharaTask::Unk680* protector = new (MEMORY_TAG_6, "", "", 0)
            CharaTask::Unk680(armor->mCategory, number, slot, player, color, 0, hidden, 1, 1);
        Loading loading;
        loading.mType = 0;
        loading.mProtector = protector;
        loading.mChara = player;
        mUnk260B0.push_back(loading);
    }
    Inventory::instance_->fn_8044D060(armor->mCategory, number, slot, charaId);
}

void ShopUpGrade::ChangeWeapon(int playerType, int slot, const ArmsParam* weapon) {
    int charaId = db::GetCharaIdFromPlayerType(playerType);
    PlayerTask* player = PlayerManager::instance_->fn_8054A340(playerType);
    Inventory::instance_->fn_8044D104(slot, weapon->mNumber, -1, charaId);
    if (player != 0) {
        int arms = player->mUnk674;
        player->fn_8014EEC4(1);
        fn_8014F5D4(player, slot, weapon->mCategory, weapon->mNumber);
        if (arms >= 0) {
            player->ChangeArms(arms, 0, 1);
        }
        Loading loading;
        loading.mType = 1;
        loading.mProtector = 0;
        loading.mChara = player;
        mUnk260B0.push_back(loading);
    }
}

void ShopUpGrade::VFunc06(int state) {
    if (state == 0 || state == 1) {
        Entry* entry = &mUnk260A4[mUnk2608C[mUnk26088]];
        const db::Item* item = db::GetItem(entry->mItemId);
        if (item != 0) {
            int newId = item->mUnk134;
            if (entry->mPlayerType < 0) {
                newId = fn_8058D998(entry, 1);
            } else {
                if (newId == 0) {
                    fn_8058AAC0();
                    newId = fn_80211940(item, 1);
                }
                if (db::IsArmorItemId(newId)) {
                    const EquipParam* armor = db::GetArmorByItemId(newId);
                    int number = armor != 0 ? armor->mNumber : 0;
                    const EquipParam* other = 0;
                    if (armor->mCategory == 0) {
                        other = db::GetEquipParam(2, armor->mNumber);
                    } else if (armor->mCategory == 1) {
                        other = db::GetEquipParam(3, armor->mNumber);
                    }
                    ChangeProtector(entry->mPlayerType, armor, number);
                    ChangeProtector(entry->mPlayerType, other, number);
                    if (armor->mCategory == 0 && db::IsArmorDress(armor)) {
                        const EquipParam* lower = db::GetEquipParam(1, armor->mNumber);
                        const EquipParam* lowerOther = db::GetEquipParam(3, armor->mNumber);
                        ChangeProtector(entry->mPlayerType, lower, number);
                        ChangeProtector(entry->mPlayerType, lowerOther, number);
                    }
                    fn_8058D998(entry, 0);
                } else if (db::IsWeaponItemId(newId)) {
                    const ArmsParam* weapon = db::GetWeaponByItemId(newId);
                    int playerType = entry->mPlayerType;
                    int slot = entry->mSlot;
                    ChangeWeapon(playerType, slot, weapon);
                    fn_8058D998(entry, 0);
                }
            }
            mUnk26110 = entry->mItemId;
            mUnk26108 = newId;
            mUnk2610C = entry->mPlayerType;
        }
        if (GameTask::instance_->GetGlobalFlag(FLAG_TUTORIAL)) {
            GameTask::instance_->SetGlobalFlag(FLAG_TUTORIAL, 0, 0);
        }
        mUnk26080 = -1;
        if (state == 1) {
            fn_80117228(27);
        } else {
            fn_80117228(28);
            if (IsSpecialItem(mUnk26108)) {
                mUnk26080 = 1;
                fn_80117228(29);
            } else {
                mUnk26080 = 0;
            }
        }
        VFunc05(8);
    } else if (state == 2) {
        if (GameTask::instance_->GetGlobalFlag(FLAG_TUTORIAL)) {
            GameTask::instance_->SetGlobalFlag(FLAG_TUTORIAL, 0, 0);
        }
        fn_80117228(1);
        VFunc05(1);
    } else if (state == 5) {
        fn_80584D7C(&mUnk32FC[mUnkDC], mUnk25B24);
        fn_80581FDC();
        fn_80117228(25);
        VFunc05(5);
    } else {
        fn_80117228(2);
        VFunc05(4);
    }
}

void ShopUpGrade::fn_8058C750() {
    fn_805847F0(1);
    mUnk26074 = mUnk25B04;
    mUnk26078 = sMenus[mUnk25B68].mLines[mUnk25B04];

    const atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        switch (mUnk26078) {
        case 0:
        case 1:
        case 2:
            if (mUnk26078 == 0) {
                mUnk26088 = CATEGORY_WEAPON;
            } else if (mUnk26078 == 2) {
                mUnk26088 = CATEGORY_CROSSBOW;
            } else {
                mUnk26088 = CATEGORY_ARMOR;
            }
            fn_8058DB14();
            if (mUnk260A4.size() == 0) {
                fn_80117228(11);
                if (mUnk26078 == 2) {
                    fn_80581820(1, 13, 0);
                } else {
                    fn_80581820(1, 12, 0);
                }
                VFunc05(2);
            } else {
                fn_80117228(1);
                VFunc05(7);
            }
            break;
        case 3:
            fn_80117228(1);
            VFunc05(5);
            break;
        case 4:
            if (GameTask::instance_->GetGlobalFlag(FLAG_TUTORIAL)) {
                fn_80117228(2);
                fn_80581968(1, 2, 0);
                VFunc05(3);
            } else {
                fn_80117228(2);
                VFunc05(1);
            }
            break;
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        if (GameTask::instance_->GetGlobalFlag(FLAG_TUTORIAL)) {
            fn_80117228(2);
            fn_80581968(1, 2, 1);
            VFunc05(3);
        } else {
            fn_80117228(2);
            VFunc05(1);
        }
    }
}

void ShopUpGrade::fn_8058CA48() {
    if (mUnk260A4.size() == 0) {
        VFunc05(4);
        fn_80117228(11);
        fn_80581820(1, 13, 0);
        VFunc05(2);
        return;
    }
    fn_8058480C(1);
    if (mUnk25B04 != mUnk2608C[mUnk26088]) {
        for (int i = 0; i < SKILL_MAX; i++) {
            mUnk25BB0[i]->SetTimer(0.0f);
        }
    }
    mUnk2608C[mUnk26088] = mUnk25B04;
    mUnk26098[mUnk26088] = mUnk25B0C;

    const atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        int message = fn_8058D7FC(&mUnk260A4[mUnk2608C[mUnk26088]]);
        if (message == 0) {
            fn_80117228(1);
            if (mUnk26088 == CATEGORY_CROSSBOW) {
                fn_80581968(1, 1, 0);
            } else {
                fn_80581968(1, 0, 0);
            }
            VFunc05(3);
        } else {
            fn_80117228(11);
            fn_80581820(1, message, 0);
            VFunc05(2);
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc05(4);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_12)) {
        if (mUnk26084 == 1) {
            mUnk26084 = 0;
            Entry entry = mUnk260A4[mUnk2608C[mUnk26088]];
            fn_8058DB14();
            fn_80597168(entry, mUnk25B04, mUnk25B0C);
            mUnk2608C[mUnk26088] = mUnk25B04;
            mUnk26098[mUnk26088] = mUnk25B0C;
        }
        fn_80117228(18);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_13)) {
        if (mUnk26084 == 0) {
            mUnk26084 = 1;
            Entry entry = mUnk260A4[mUnk2608C[mUnk26088]];
            fn_8058DB14();
            fn_80597168(entry, mUnk25B04, mUnk25B0C);
            mUnk2608C[mUnk26088] = mUnk25B04;
            mUnk26098[mUnk26088] = mUnk25B0C;
        }
        fn_80117228(18);
    }
}

void ShopUpGrade::fn_8058CF64() {
    if (mUnk260B0.size() != 0) {
        fn_8046ECDC(atn::Loader::sInstance, 0);
        bool isLoading = false;
        for (unsigned int i = 0; i < mUnk260B0.size(); i++) {
            if (mUnk260B0[i].mType == 0) {
                if (fn_80564060(mUnk260B0[i].mProtector)) {
                    isLoading = true;
                    break;
                }
            } else if (mUnk260B0[i].mType == 1) {
                if (mUnk260B0[i].mChara->IsLoadingArms()) {
                    isLoading = true;
                    break;
                }
            }
        }
        if (!isLoading) {
            for (unsigned int i = 0; i < mUnk260B0.size(); i++) {
                if (mUnk260B0[i].mType == 0) {
                    fn_80566014(mUnk260B0[i].mProtector);
                    fn_80150178(mUnk260B0[i].mChara, mUnk260B0[i].mProtector->mCategory, mUnk260B0[i].mProtector);
                    fn_805659B8(mUnk260B0[i].mProtector);
                    if (BattleTask::instance_ != 0) {
                        mUnk260B0[i].mChara->mStatus.fn_8013407C();
                        fn_8010C00C(BattleTask::instance_, mUnk260B0[i].mChara);
                    }
                    mUnk260B0[i].mChara->mStatus.CalcBaseParam();
                    if (mUnk260B0[i].mChara->mUnk674 < 0) {
                        mUnk260B0[i].mChara->mStatus.ResetHpMp();
                    }
                }
                if (mUnk260B0[i].mChara != 0) {
                    mUnk260B0[i].mChara->fn_80148B38(0.0f);
                }
            }
            mUnk260B0.clear();
            atn::Loader::sInstance->fn_8046EED8();
        }
    } else if (mUnk26080 < 0) {
        VFunc05(7);
        if (mUnk26088 == CATEGORY_CROSSBOW) {
            const db::Item* item = db::GetItem(mUnk26110);
            if (item != 0) {
                fn_80581820(1, 15, item->mName);
                VFunc05(2);
            }
        }
    }
}

void ShopUpGrade::fn_8058D170() {
    char name[64];

    fn_8059726C(1);
    if (mUnk2608C[mUnk26088] < (int)mUnk260A4.size()) {
        fn_80597558(&mUnk260A4[mUnk2608C[mUnk26088]]);
    }
    if (mUnk260A4.size() != 0) {
        int row = mUnk2608C[mUnk26088] - mUnk26098[mUnk26088];
        sprintf(name, "list_cursor%d", row + 1);
        atn::D2ARect rect = mUnk25B78->GetRect(name);
        fn_804A55FC(lbl_8087F580, mUnk25B7C[row], 0, &rect, 0);
    }
    mUnk25BEC->MeltTask();
    atn::D2ARect rect;
    rect.mField00 = 515.0f;
    rect.mField04 = 360.0f;
    rect.mField08 = rect.mField0C = 1.0f;
    mUnk25BEC->fn_801F4728("basePos", rect);
    if (mUnk26088 == CATEGORY_ARMOR) {
        mUnk25BEC->mData.mVars.SetVariableString("sortMainName", fn_80116FC0(0, 402));
        mUnk25BEC->mData.mVars.SetVariableString("sortSubName", fn_80116FC0(0, 406));
    } else {
        mUnk25BEC->mData.mVars.SetVariableString("sortMainName", fn_80116FC0(0, 401));
        mUnk25BEC->mData.mVars.SetVariableString("sortSubName", fn_80116FC0(0, 406));
    }
    if (mUnk26084 == 0) {
        mUnk25BEC->mData.mVars.SetVariableFloat("sortID", 1.0f);
        mUnk25BEC->mData.mVars.SetVariableFloat("sortSub", 0.0f);
    } else if (mUnk26084 == 1) {
        mUnk25BEC->mData.mVars.SetVariableFloat("sortID", 0.0f);
        mUnk25BEC->mData.mVars.SetVariableFloat("sortSub", 1.0f);
    }
}

void ShopUpGrade::fn_8058D45C() {
    char name[64];

    int showItems = 0;
    if (mUnk26080 >= 0) {
        atn::D2A_Task* task = mUnk25BE0[mUnk26080];
        if (task == 0 || task->IsFinished()) {
            if (mUnk25BE8->GetTimer() <= 0.0f) {
                fn_8058DB14();
                mUnk25B08 = mUnk260A4.size();
                mUnk25B10 = ROW_MAX;
                fn_8059709C(mUnk26108, mUnk2610C, mUnk26088);
                mUnk25B04 = mUnk2608C[mUnk26088];
                mUnk25B0C = mUnk26098[mUnk26088];
            }
            sprintf(name, "list_cursor%d", mUnk2608C[mUnk26088] - mUnk26098[mUnk26088] + 1);
            atn::D2ARect rect = mUnk25B78->GetRect(name);
            mUnk25BE8->MeltTask();
            mUnk25BE8->mData.mVars.SetVariablePos("cursor_pos", rect.mField00, 0);
            mUnk25BE8->mData.mVars.SetVariablePos("cursor_pos", rect.mField04, 1);
            mUnk25BE8->mData.mVars.SetVariablePos("cursor_pos", rect.mField10, 4);
            mUnk25BE8->mData.mVars.SetVariableFloat("wRate", rect.mField08);
            mUnk25BE8->mData.mVars.SetVariableFloat("hRate", rect.mField0C);
            if (mUnk25BE8->IsFinished()) {
                mUnk26080 = -1;
            }
            showItems = 1;
        } else if (task != 0) {
            task->MeltTask();
        }
    }
    fn_8059726C(showItems);
}

void ShopUpGrade::fn_8058D6DC() {
    if (mUnkE8 == 4) {
        mUnk25B6C->MeltTask();
    } else if (mUnkE8 == 5) {
        fn_805807A8();
    } else if (mUnkE8 == 6) {
        fn_805807A8();
        if (mUnk32FC.size() != 0 && mUnkDC < (int)mUnk32FC.size()) {
            const Unk3300* item = &mUnk32FC[mUnkDC];
            fn_8058100C(item->mUnk00);
            fn_805811E0(item->mUnk00);
            fn_80581574(item->mUnk00, item->mUnk48);
        }
        fn_805846C4(mUnkA8, mUnkAC[mUnkDC - mUnkE0], mUnkDC, mUnkE0, 1);
    } else {
        fn_8059726C(1);
        if (mUnk2608C[mUnk26088] < (int)mUnk260A4.size()) {
            fn_80597558(&mUnk260A4[mUnk2608C[mUnk26088]]);
        }
    }
}

int ShopUpGrade::fn_8058D7FC(Entry* entry) {
    const db::Item* item = db::GetItem(entry->mItemId);
    const db::Item* next = db::GetItem(item->mUnk134);
    if (entry->mIsKnown == 0) {
        return 8;
    }
    if (entry->mCanUpgrade == 0) {
        return 7;
    }
    if (entry->mPrice > Inventory::instance_->mMoney) {
        return 1;
    }
    if (next == 0 && GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(FLAG_EXTRA_UPGRADE) > 0) {
        if (Inventory::instance_->GetItemNum(MATERIAL_EXTRA) < 1) {
            return 14;
        }
        if (!fn_802124B4(item, 1)) {
            return 2;
        }
        if (Inventory::instance_->fn_80444564(item->mId + EXTRA_ITEM_ID) >= 10) {
            return 2;
        }
    } else {
        for (int i = 0; i < MATERIAL_MAX; i++) {
            const db::Item* material = db::GetItem(item->mUnk11C[i]);
            if (material != 0 && item->mUnk11C[i] != 0) {
                if (Inventory::instance_->GetItemNum(material->mId) < item->mUnk12C[i]) {
                    return 14;
                }
            }
        }
        if (Inventory::instance_->fn_80444564(next->mId) >= 10) {
            return 2;
        }
    }
    return 0;
}

int ShopUpGrade::fn_8058D998(Entry* entry, int addItem) {
    int newId = 0;
    const db::Item* item = db::GetItem(entry->mItemId);
    if (item != 0) {
        newId = item->mUnk134;
        const db::Item* next = db::GetItem(newId);
        if (next == 0) {
            Inventory::instance_->fn_8044441C(MATERIAL_EXTRA, 1);
            Inventory::instance_->fn_8044D6AC(entry->mPrice);
            if (addItem != 0) {
                fn_8058AAC0();
                int id = fn_80211940(item, 1);
                if (id >= 0) {
                    Inventory::instance_->fn_804439FC(id, 1, 1, 0, 0, 1, 1);
                    newId = id;
                }
            }
        } else {
            for (int i = 0; i < MATERIAL_MAX; i++) {
                const db::Item* material = db::GetItem(item->mUnk11C[i]);
                if (material != 0 && item->mUnk11C[i] != 0) {
                    Inventory::instance_->fn_8044441C(material->mId, item->mUnk12C[i]);
                }
            }
            Inventory::instance_->fn_8044D6AC(entry->mPrice);
            if (addItem != 0) {
                Inventory::instance_->fn_804439FC(next->mId, 1, 1, 0, 0, 1, 1);
            } else {
                Inventory::instance_->fn_804438E0(next->mId);
            }
        }
        if (addItem != 0) {
            Inventory::instance_->fn_8044441C(item->mId, 1);
        }
    }
    return newId;
}

// Name of an item without the "+1" at its end.
static void GetBaseName(wchar_t* text, const db::Item* item) {
    atn::swprintf(text, L"%s", item->mName);
    wchar_t* plus = wcschr(text, L'+');
    if (plus != 0) {
        *plus = 0;
    }
}

// Orders of the list. The names are descriptive.
struct ArmorNameLess {
    bool operator()(const ShopUpGrade::Entry& a, const ShopUpGrade::Entry& b) const {
        const EquipParam* armorA = db::GetArmorByItemId(a.mItemId);
        const EquipParam* armorB = db::GetArmorByItemId(b.mItemId);
        if (armorA != 0 && armorB == 0) {
            return true;
        }
        if (armorA == 0 && armorB != 0) {
            return false;
        }
        if (a.mItemId == b.mItemId) {
            if (a.mPlayerType >= 0 && b.mPlayerType >= 0) {
                return a.mPlayerType < b.mPlayerType;
            }
            if (a.mPlayerType >= 0) {
                return true;
            }
            return false;
        }
        const db::Item* itemA = db::GetItem(a.mItemId);
        const db::Item* itemB = db::GetItem(b.mItemId);
        wchar_t nameA[64];
        wchar_t nameB[64];
        GetBaseName(nameA, itemA);
        GetBaseName(nameB, itemB);
        if (wcscmp(nameA, nameB) == 0) {
            int lengthA = wcslen(itemA->mName);
            int lengthB = wcslen(itemB->mName);
            if (lengthA != lengthB) {
                return lengthA < lengthB;
            }
        }
        return wcscmp(itemA->mName, itemB->mName) < 0;
    }
};

struct ArmorValueLess {
    bool operator()(const ShopUpGrade::Entry& a, const ShopUpGrade::Entry& b) const {
        const EquipParam* armorA = db::GetArmorByItemId(a.mItemId);
        const EquipParam* armorB = db::GetArmorByItemId(b.mItemId);
        if (armorA != 0 && armorB == 0) {
            return true;
        }
        if (armorA == 0 && armorB != 0) {
            return false;
        }
        if (a.mItemId == b.mItemId) {
            if (a.mPlayerType >= 0 && b.mPlayerType >= 0) {
                return a.mPlayerType < b.mPlayerType;
            }
            if (a.mPlayerType >= 0) {
                return true;
            }
            return false;
        }
        if (fabsf(armorA->mUnk08 - armorB->mUnk08) < FLT_EPSILON) {
            const db::Item* itemA = db::GetItem(a.mItemId);
            const db::Item* itemB = db::GetItem(b.mItemId);
            return wcscmp(itemA->mName, itemB->mName) < 0;
        }
        return armorA->mUnk08 > armorB->mUnk08;
    }
};

struct WeaponNameLess {
    bool operator()(const ShopUpGrade::Entry& a, const ShopUpGrade::Entry& b) const {
        const ArmsParam* weaponA = db::GetWeaponByItemId(a.mItemId);
        const ArmsParam* weaponB = db::GetWeaponByItemId(b.mItemId);
        if (weaponA != 0 && weaponB == 0) {
            return true;
        }
        if (weaponA == 0 && weaponB != 0) {
            return false;
        }
        if (a.mItemId == b.mItemId) {
            if (a.mPlayerType >= 0 && b.mPlayerType >= 0) {
                return a.mPlayerType < b.mPlayerType;
            }
            if (a.mPlayerType >= 0) {
                return true;
            }
            return false;
        }
        const db::Item* itemA = db::GetItem(a.mItemId);
        const db::Item* itemB = db::GetItem(b.mItemId);
        wchar_t nameA[64];
        wchar_t nameB[64];
        GetBaseName(nameA, itemA);
        GetBaseName(nameB, itemB);
        if (wcscmp(nameA, nameB) == 0) {
            int lengthA = wcslen(itemA->mName);
            int lengthB = wcslen(itemB->mName);
            if (lengthA != lengthB) {
                return lengthA < lengthB;
            }
        }
        return wcscmp(itemA->mName, itemB->mName) < 0;
    }
};

struct WeaponValueLess {
    bool operator()(const ShopUpGrade::Entry& a, const ShopUpGrade::Entry& b) const {
        const ArmsParam* weaponA = db::GetWeaponByItemId(a.mItemId);
        const ArmsParam* weaponB = db::GetWeaponByItemId(b.mItemId);
        if (weaponA != 0 && weaponB == 0) {
            return true;
        }
        if (weaponA == 0 && weaponB != 0) {
            return false;
        }
        if (a.mItemId == b.mItemId) {
            if (a.mPlayerType >= 0 && b.mPlayerType >= 0) {
                return a.mPlayerType < b.mPlayerType;
            }
            if (a.mPlayerType >= 0) {
                return true;
            }
            return false;
        }
        if (fabsf(weaponA->mUnk00 - weaponB->mUnk00) < FLT_EPSILON) {
            const db::Item* itemA = db::GetItem(a.mItemId);
            const db::Item* itemB = db::GetItem(b.mItemId);
            return wcscmp(itemA->mName, itemB->mName) < 0;
        }
        return weaponA->mUnk00 > weaponB->mUnk00;
    }
};

// Does this kind of shop upgrade the armor?
static bool IsShopArmor(int shopType, const EquipParam* armor) {
    bool result = false;
    if (armor != 0) {
        switch (shopType) {
        case 0:
        case 1:
            if (!(armor->mUnkA8 >= 8 && armor->mUnkA8 <= 10)) {
                result = true;
            }
            break;
        case 2:
            if (armor->mUnkA8 == 9 || armor->mUnkA8 == 10) {
                result = true;
            }
            break;
        case 3:
            if (armor->mUnkA8 == 8) {
                result = true;
            }
            break;
        }
    }
    return result;
}

void ShopUpGrade::fn_8058DB14() {
    Inventory* inventory = Inventory::instance_;
    mUnk260A4.clear();

    atn::static_vector<int, 8> members;
    members.push_back(0);
    const PartyMemberTable* party = fn_80217D9C(GameTask::instance_->mSceneNo);
    if (party != 0) {
        for (int i = 1; i < Inventory::PARTY_MAX; i++) {
            if (party->mMembers[i]) {
                members.push_back(i);
            }
        }
    }

    if (mUnk26088 == CATEGORY_WEAPON || mUnk26088 == CATEGORY_CROSSBOW) {
        int isCrossbow = mUnk26088 == CATEGORY_CROSSBOW;
        for (unsigned int i = 0; i < members.size(); i++) {
            const Inventory::Equipment* equipment = &Inventory::instance_->mEquipment[members[i]];
            for (int j = 0; j < 2; j++) {
                const ArmsParam* weapon = fn_80206B14(0, equipment->mWeapon[j].mNumber);
                if (members[i] == 0 && j == 1) {
                    weapon = fn_80206B14(1, equipment->mWeapon[j].mNumber);
                }
                if (weapon != 0 && weapon->mUnkF0 == isCrossbow) {
                    fn_805969D8(fn_80206BE4(weapon), members[i], j, 1);
                }
            }
        }
        for (int i = 0; i < Inventory::ITEM_MAX; i++) {
            const db::Item* item = db::GetItemByIndex(i);
            if (item != 0) {
                int id = item->mId;
                if (db::IsWeaponItemId(id) && inventory->fn_8044453C(i) > 0) {
                    const ArmsParam* weapon = db::GetWeaponByItemId(id);
                    if (weapon != 0 && weapon->mUnkF0 == isCrossbow) {
                        fn_805969D8(id, -1, -1, 1);
                    }
                }
            }
        }
    } else if (mUnk26088 == CATEGORY_ARMOR) {
        for (unsigned int i = 0; i < members.size(); i++) {
            const Inventory::Equipment* equipment = &Inventory::instance_->mEquipment[members[i]];
            for (int j = 0; j < 2; j++) {
                const EquipParam* armor = db::GetEquipParam(j, equipment->mArmor[j].mNumber);
                if (armor != 0 && IsShopArmor(mUnk25B68, armor)) {
                    fn_805969D8(db::GetItemIdByArmor(armor), members[i], j, 1);
                }
            }
        }
        for (int i = 0; i < Inventory::ITEM_MAX; i++) {
            const db::Item* item = db::GetItemByIndex(i);
            if (item != 0) {
                int id = item->mId;
                if (db::IsArmorItemId(id) && IsShopArmor(mUnk25B68, db::GetArmorByItemId(id)) &&
                    inventory->fn_8044453C(i) > 0) {
                    fn_805969D8(id, -1, -1, 1);
                }
            }
        }
    }

    if (mUnk26088 == CATEGORY_WEAPON || mUnk26088 == CATEGORY_CROSSBOW) {
        if (mUnk26084 == 0) {
            std::sort(mUnk260A4.begin(), mUnk260A4.end(), WeaponValueLess());
        } else {
            std::sort(mUnk260A4.begin(), mUnk260A4.end(), WeaponNameLess());
        }
    } else if (mUnk26088 == CATEGORY_ARMOR) {
        if (mUnk26084 == 0) {
            std::sort(mUnk260A4.begin(), mUnk260A4.end(), ArmorValueLess());
        } else {
            std::sort(mUnk260A4.begin(), mUnk260A4.end(), ArmorNameLess());
        }
    }

    if (mUnk26088 == CATEGORY_WEAPON) {
        int num = inventory->fn_8044D560();
        for (int i = 0; i < num; i++) {
            fn_805969D8(inventory->fn_8044D500(i), -1, -1, 0);
        }
    }
    fn_8058AAC0();
}

void ShopUpGrade::fn_805969D8(int id, int playerType, int slot, int isKnown) {
    Entry entry;
    int hasExtra = 0;
    const db::Item* item = db::GetItem(id);
    if (item == 0) {
        return;
    }
    if (db::GetItem(item->mUnk134) == 0) {
        hasExtra = 0;
        if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(FLAG_EXTRA_UPGRADE) > 0) {
            hasExtra = 1;
        }
        if (db::IsWeaponItemId(item->mId) && db::GetWeaponByItemId(item->mId) != 0 &&
            db::GetWeaponByItemId(item->mId)->mCategory != 0) {
            hasExtra = 0;
        }
        if (wcsstr(item->mName, L"+99") != 0) {
            hasExtra = 0;
        }
        if (hasExtra != 0 && isKnown != 0) {
            entry.mPrice = item->mUnkC8 / 500 * 100 + 500;
            entry.mCanUpgrade = 1;
        } else {
            entry.mPrice = 0;
            entry.mCanUpgrade = 0;
        }
    } else if (isKnown == 0) {
        entry.mPrice = 0;
        entry.mCanUpgrade = 0;
    } else {
        hasExtra = 0;
        if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(FLAG_EXTRA_UPGRADE) > 0) {
            hasExtra = 1;
        }
        if (hasExtra == 0 && item->mUnk11C[0] == MATERIAL_EXTRA) {
            entry.mPrice = 0;
            entry.mCanUpgrade = 0;
        } else {
            entry.mPrice = item->mUnk130;
            if (GameTask::instance_ != 0) {
                entry.mPrice = entry.mPrice * (100 - GameTask::instance_->GetGlobalFlag(FLAG_DISCOUNT)) / 100;
            }
            entry.mCanUpgrade = 1;
        }
    }
    if (GameTask::instance_->GetGlobalFlag(FLAG_TUTORIAL)) {
        entry.mPrice = 0;
    }
    entry.mItemId = id;
    entry.mPlayerType = playerType;
    entry.mSlot = slot;
    entry.mIsKnown = isKnown;
    mUnk260A4.push_back(entry);
}

void ShopUpGrade::fn_8059709C(int id, int playerType, int category) {
    if (id < 0) {
        return;
    }
    int cursor = mUnk2608C[category];
    int scroll = mUnk26098[category];
    for (unsigned int i = 0; i < mUnk260A4.size(); i++) {
        const Entry& entry = mUnk260A4[i];
        if (entry.mItemId == id && entry.mPlayerType == playerType) {
            cursor = i;
            break;
        }
    }
    if (cursor < scroll) {
        scroll = cursor;
    } else if (cursor >= scroll + ROW_MAX) {
        scroll = cursor - ROW_MAX + 1;
    }
    if (cursor >= mUnk25B08) {
        cursor = mUnk25B08 - 1 < 0 ? 0 : mUnk25B08 - 1;
    }
    if (cursor >= ROW_MAX && mUnk25B08 - 1 <= scroll + ROW_MAX - 1) {
        scroll = mUnk25B08 - ROW_MAX;
    }
    mUnk2608C[category] = cursor;
    mUnk26098[category] = scroll;
}

void ShopUpGrade::fn_80597168(const Entry& entry, int& cursor, int& scroll) {
    int row = cursor - scroll;
    for (int i = 0; i < (int)mUnk260A4.size(); i++) {
        const Entry& other = mUnk260A4[i];
        if (other.mItemId == entry.mItemId) {
            if ((other.mPlayerType < 0 && entry.mPlayerType < 0) ||
                (other.mPlayerType == entry.mPlayerType && other.mSlot == entry.mSlot)) {
                cursor = i;
                scroll = i - row > 0 ? i - row : 0;
                if (mUnk260A4.size() < ROW_MAX) {
                    scroll = 0;
                }
                break;
            }
        }
    }
    int num = mUnk260A4.size();
    if (cursor >= num) {
        cursor = num - 1 < 0 ? 0 : num - 1;
    }
    if (num >= ROW_MAX && num - 1 <= scroll + ROW_MAX - 1) {
        scroll = num - ROW_MAX;
    }
}

void ShopUpGrade::fn_8059726C(int showItems) {
    char name[64];

    Inventory* inventory = Inventory::instance_;
    mUnk25B78->MeltTask();
    mUnk25B78->mData.mVars.SetVariableFloat("ofsOn", 1.0f);
    mUnk25B70->MeltTask();
    mUnk25B70->fn_801F4CB4("myMoney", Inventory::instance_->mMoney, 0);
    fn_80584754(mUnk25B78, mUnk25B0C, mUnk260A4.size(), ROW_MAX);

    atn::D2ARect rect;
    for (int i = 0; i < ROW_MAX; i++) {
        sprintf(name, "list_point%d", i + 1);
        rect = mUnk25B78->GetRect(name);
        mUnk25B7C[i]->SetVariableRect("basePos", rect);
        int index = i + mUnk25B0C;
        if (index < (int)mUnk260A4.size()) {
            Entry* entry = &mUnk260A4[index];
            const db::Item* item = db::GetItem(entry->mItemId);
            int num = inventory->GetItemNum(item->mId);
            if (showItems != 0) {
                if (entry->mPlayerType < 0) {
                    mUnk25B7C[i]->SetVariableFloat("faceOn", 0.0f);
                } else {
                    fn_804A4CE4(mUnk25B7C[i], entry->mPlayerType, 4, 2);
                    mUnk25B7C[i]->SetVariableFloat("faceOn", 1.0f);
                    num = -1;
                }
                if (entry->mCanUpgrade != 0) {
                    mUnk25B7C[i]->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
                    mUnk25B7C[i]->SetVariableFloat("subColorR", 180.0f);
                    mUnk25B7C[i]->SetVariableFloat("subColorR", 180.0f);
                    mUnk25B7C[i]->SetVariableFloat("subColorR", 180.0f);
                } else {
                    mUnk25B7C[i]->SetVariableColor("itemCol", 128.0f, 128.0f, 128.0f);
                    mUnk25B7C[i]->SetVariableFloat("subColorR", 100.0f);
                    mUnk25B7C[i]->SetVariableFloat("subColorR", 100.0f);
                    mUnk25B7C[i]->SetVariableFloat("subColorR", 100.0f);
                }
                fn_80598534(mUnk25B7C[i], item, -1, num, -1, entry->mIsKnown);
            } else {
                mUnk25B7C[i]->MeltTask();
            }
        }
    }
}

void ShopUpGrade::fn_80597558(Entry* entry) {
    char name[64];

    Inventory* inventory = Inventory::instance_;
    mUnk25B70->fn_801F4CB4("upgradeMoney", entry->mPrice, 0);

    atn::D2ARect rect;
    rect = mUnk25B70->GetRect("AfterItem");
    mUnk25BA4->SetVariableRect("basePos", rect);
    mUnk25BA4->SetVariableFloat("faceOn", 0.0f);
    mUnk25BB8->SetVariableRect("basePos", rect);
    for (int i = 0; i < SKILL_MAX; i++) {
        sprintf(name, "skill_point%d", i + 1);
        rect = mUnk25B70->GetRect(name);
        mUnk25BA8[i]->SetVariableRect("basePos", rect);
        mUnk25BB0[i]->SetVariableRect("basePos", rect);
    }
    for (int i = 0; i < MATERIAL_MAX; i++) {
        sprintf(name, "NeedItem%d", i + 1);
        rect = mUnk25B70->GetRect(name);
        mUnk25BBC[i]->SetVariableRect("basePos", rect);
        mUnk25BBC[i]->SetVariableFloat("faceOn", 0.0f);
    }

    int isExtra = 0;
    const db::Item* item = db::GetItem(entry->mItemId);
    const db::Item* next = db::GetItem(item->mUnk134);
    const EquipParam* newArmor = 0;
    const EquipParam* newLower = 0;
    const ArmsParam* newWeapon = 0;
    if (next != 0) {
        if (entry->mCanUpgrade != 0) {
            newArmor = db::GetArmorByItemId(next->mId);
            newWeapon = db::GetWeaponByItemId(next->mId);
            if (newArmor != 0 && db::IsArmorDress(newArmor)) {
                newLower = db::GetEquipParam(1, newArmor->mNumber);
            }
        }
    } else if (entry->mCanUpgrade != 0 && GameTask::instance_ != 0 &&
               GameTask::instance_->GetGlobalFlag(FLAG_EXTRA_UPGRADE) > 0) {
        mUnk25BF0 = *item;
        next = &mUnk25BF0;
        if (db::IsArmorItemId(next->mId)) {
            newArmor = db::GetArmorByItemId(next->mId);
        }
        if (db::IsWeaponItemId(next->mId)) {
            newWeapon = db::GetWeaponByItemId(next->mId);
        }
        if (newArmor != 0) {
            fn_80212C34(&mUnk25E58, newArmor, 1);
            newArmor = &mUnk25E58;
        }
        if (newWeapon != 0) {
            fn_80212840(&mUnk25D28, newWeapon, 1);
            newWeapon = &mUnk25D28;
        }
        mUnk25BF0.mId += EXTRA_ITEM_ID;
        mUnk25BF0.mName = fn_80211770(mUnk25BF0.mId, -1);
        if (newArmor != 0 && db::IsArmorDress(newArmor)) {
            newLower = db::GetEquipParam(1, newArmor->mNumber);
        }
        isExtra = 1;
    }

    if (entry->mCanUpgrade != 0) {
        int num = inventory->GetItemNum(next->mId) < 0 ? 0 : inventory->GetItemNum(next->mId);
        fn_80598534(mUnk25BA4, next, -1, num, -1, 1);
        mUnk25BA4->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
        if (isExtra != 0) {
            const db::Item* material = db::GetItem(MATERIAL_EXTRA);
            if (material != 0) {
                int num = inventory->GetItemNum(material->mId);
                fn_80598534(mUnk25BBC[0], material, -1, 1, num, 1);
                if (num >= 1) {
                    mUnk25BBC[0]->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
                } else {
                    mUnk25BBC[0]->SetVariableColor("itemCol", 128.0f, 128.0f, 128.0f);
                }
            }
        } else {
            for (int i = 0; i < MATERIAL_MAX; i++) {
                const db::Item* material = db::GetItem(item->mUnk11C[i]);
                if (material != 0 && item->mUnk11C[i] != 0) {
                    int num = inventory->GetItemNum(material->mId);
                    fn_80598534(mUnk25BBC[i], material, -1, item->mUnk12C[i], num, 1);
                    if (item->mUnk12C[i] <= num) {
                        mUnk25BBC[i]->SetVariableColor("itemCol", 255.0f, 255.0f, 255.0f);
                    } else {
                        mUnk25BBC[i]->SetVariableColor("itemCol", 128.0f, 128.0f, 128.0f);
                    }
                }
            }
        }
    } else {
        mUnk25BB8->MeltTask();
    }

    for (int i = 0; i < SKILL_MAX; i++) {
        const db::wp::SP* skill = 0;
        if (newArmor != 0) {
            skill = &newArmor->mUnkE4[i];
        } else if (newWeapon != 0) {
            skill = &newWeapon->mUnkC4[i];
        }
        wchar_t text[256];
        mUnk25BB0[i]->MeltTask();
        if (entry->mCanUpgrade != 0 && entry->mIsKnown != 0 && skill != 0 && fn_8021C6A4(text, skill)) {
            mUnk25BA8[i]->MeltTask();
            mUnk25BA8[i]->SetVariableString("skillName", text);
        } else {
            mUnk25BB0[i]->SetTimer(0.0f);
        }
    }

    int isWeapon = 0;
    const ParamCommon* param = 0;
    const ParamCommon* newParam = 0;
    const ParamCommon* lowerParam = 0;
    const ParamCommon* newLowerParam = 0;
    if (db::IsWeaponItemId(item->mId)) {
        isWeapon = 1;
        const ArmsParam* weapon = db::GetWeaponByItemId(item->mId);
        param = weapon;
        newParam = newWeapon;
        if (weapon != 0) {
            if (entry->mIsKnown != 0) {
                fn_804A3C24(lbl_8087F580, weapon->mHelp, 0);
            } else {
                fn_804A3C24(lbl_8087F580, fn_80116FC0(1, 347), 0);
            }
        }
    } else if (db::IsArmorItemId(item->mId)) {
        isWeapon = 0;
        const EquipParam* armor = db::GetArmorByItemId(item->mId);
        param = armor;
        newParam = newArmor;
        if (db::IsArmorDress(armor)) {
            lowerParam = db::GetEquipParam(1, armor->mNumber);
            newLowerParam = newLower;
        }
        if (armor != 0) {
            if (entry->mIsKnown != 0) {
                fn_804A3C24(lbl_8087F580, armor->mHelp, 0);
            } else {
                fn_804A3C24(lbl_8087F580, fn_80116FC0(1, 347), 0);
            }
        }
    }

    int before[5];
    int after[5];
    memset(before, 0, sizeof(before));
    memset(after, 0, sizeof(after));
    if (param != 0) {
        before[0] = (int)param->mUnk00;
        before[1] = (int)param->mUnk08;
        before[2] = 0;
        before[3] = (int)param->mUnk0C;
        before[4] = (int)param->mUnk04;
    }
    if (lowerParam != 0) {
        before[0] += (int)lowerParam->mUnk00;
        before[1] += (int)lowerParam->mUnk08;
        before[3] += (int)lowerParam->mUnk0C;
        before[4] += (int)lowerParam->mUnk04;
    }
    int change[5];
    memset(change, 0, sizeof(change));
    if (param != 0 && newParam != 0) {
        change[0] = (int)newParam->mUnk00 - (int)param->mUnk00;
        change[1] = (int)newParam->mUnk08 - (int)param->mUnk08;
        change[2] = 0;
        change[3] = (int)newParam->mUnk0C - (int)param->mUnk0C;
        change[4] = (int)newParam->mUnk04 - (int)param->mUnk04;
        if (lowerParam != 0 && newLowerParam != 0) {
            change[0] += (int)newLowerParam->mUnk00 - (int)lowerParam->mUnk00;
            change[1] += (int)newLowerParam->mUnk08 - (int)lowerParam->mUnk08;
            change[3] += (int)newLowerParam->mUnk0C - (int)lowerParam->mUnk0C;
            change[4] += (int)newLowerParam->mUnk04 - (int)lowerParam->mUnk04;
        }
        for (int i = 0; i < 5; i++) {
            after[i] = before[i] + change[i];
        }
    }

    for (int i = 0; i < PARAM_MAX; i++) {
        Layout* arrow = 0;
        int index;
        if (isWeapon != 0) {
            index = sWeaponParams[i];
        } else {
            index = sArmorParams[i];
        }
        sprintf(name, "param%02d", i);
        mUnk25B70->mData.mVars.SetVariableString(name, fn_80116FC0(0, sParamTexts[index]));
        if (entry->mIsKnown != 0) {
            sprintf(name, "param%02d_color", i);
            if (change[index] > 0) {
                arrow = mUnk25BC8[i];
                mUnk25B70->SetVColorRGB(name, lbl_807C7898.r, lbl_807C7898.g, lbl_807C7898.b);
            } else if (change[index] == 0) {
                mUnk25B70->SetVColorRGB(name, lbl_807C78C8.r, lbl_807C78C8.g, lbl_807C78C8.b);
            } else {
                arrow = mUnk25BD4[i];
                mUnk25B70->SetVColorRGB(name, lbl_807C78A8.r, lbl_807C78A8.g, lbl_807C78A8.b);
            }
            sprintf(name, "param%02d_before", i);
            mUnk25B70->fn_801F4CB4(name, before[index], 0);
            sprintf(name, "param%02d_after", i);
            if (newParam != 0) {
                mUnk25B70->fn_801F4CB4(name, after[index], 0);
            } else {
                mUnk25B70->mData.mVars.SetVariableString(name, L"");
            }
        } else {
            sprintf(name, "param%02d_color", i);
            mUnk25B70->SetVColorRGB(name, lbl_807C78C8.r, lbl_807C78C8.g, lbl_807C78C8.b);
            sprintf(name, "param%02d_before", i);
            mUnk25B70->mData.mVars.SetVariableString(name, L"???");
            sprintf(name, "param%02d_after", i);
            mUnk25B70->mData.mVars.SetVariableString(name, L"???");
        }
        if (arrow != 0) {
            char arrowName[64];
            sprintf(arrowName, "param%02d_updw_pos", i);
            atn::D2ARect arrowRect = mUnk25B70->GetRect(arrowName);
            arrow->MeltTask();
            arrow->SetVariableRect("basePos", arrowRect);
        }
    }
    if (Config::instance_->mUI.mUnk18 != 0) {
        fn_804A7DD4(lbl_8087F580, entry->mItemId);
    }
}

void ShopUpGrade::fn_80598534(Layout* layout, const db::Item* item, int price, int needNum, int num, int isKnown) {
    int icon = 0;
    layout->MeltTask();
    if (item != 0) {
        if (isKnown == 0) {
            const ArmsParam* weapon = db::GetWeaponByItemId(item->mId);
            if (weapon != 0) {
                const wchar_t* name = lbl_8087F1E4->GetText(weapon->mUnkB8 + 235);
                layout->SetVariableString("itemName", name);
            } else {
                layout->SetVariableString("itemName", L"--");
            }
            layout->SetVariableString("needNum", L"-");
            layout->SetVariableFloat("showNum2", 0.0f);
            layout->SetVariableString("num", L"");
            icon = Inventory::instance_->fn_80444C48();
        } else {
            layout->SetVariableString("itemName", item->mName);
            if (needNum < 0) {
                layout->SetVariableString("needNum", L"-");
            } else {
                layout->SetVariableNumber("needNum", needNum, 0);
            }
            if (num < 0) {
                layout->SetVariableFloat("showNum2", 0.0f);
                layout->SetVariableString("num", L"");
            } else {
                layout->SetVariableFloat("showNum2", 1.0f);
                layout->SetVariableNumber("num", num, 0);
            }
            icon = Inventory::instance_->fn_80444BE8(item);
        }
    }
    if (price < 0) {
        layout->SetVariableFloat("showPrice", 0.0f);
        layout->SetVariableString("price", L"");
    } else {
        layout->SetVariableFloat("showPrice", 1.0f);
        layout->SetVariableNumber("price", price, 0);
    }
    atn::Vector4 uv = Inventory::instance_->fn_80444C50(icon);
    layout->SetVariableUv("iconUv", uv);
}

void ShopUpGrade::VFunc14() {
    if (mUnkE4 == 7) {
        fn_8058DB14();
        mUnk25B08 = mUnk260A4.size();
        if (mUnk25B04 >= mUnk25B08) {
            mUnk25B04 = mUnk25B08 - 1 < 0 ? 0 : mUnk25B08 - 1;
        }
        if (mUnk25B04 >= mUnk25B10 && mUnk25B08 - 1 <= mUnk25B10 + mUnk25B0C - 1) {
            mUnk25B0C = mUnk25B08 - mUnk25B10;
        }
    } else if (mUnkE4 == 5) {
        fn_80581FDC();
    }
}

int ShopUpGrade::GetShopType() { return 2; }
