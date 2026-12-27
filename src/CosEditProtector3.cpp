#include "CosEditProtector.h"

#include <algorithm>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "CostumeEditChara.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "Inventory.h"
#include "MenuCommonTask.h"
#include "Unk80116EB8.h"
#include "atn/Color.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/EquipParam.h"
#include "db/Item.h"

// The third source file of CosEditProtector: input and lists of the equipment page. The name of the file is
// descriptive.

static const atn::Vector3 lbl_807C7D38(0.0f, -600.0f, 0.0f);  // its initializer is 0x801E7FD8; not used in this file

extern "C" {
int fn_80206D18(const ArmsParam* weapon, int playerType, int slot);  // can the player use it
int fn_8020F0AC(const EquipParam* armor, int playerType);            // can the player use it
const EquipPriority* fn_80218BB4(int playerType);                    // of the armor
const EquipPriority* fn_80218BC4(int playerType);                    // of the weapons
int fn_8021C6A4(wchar_t* text, const db::wp::SP* skill);             // text for a skill, 0 if there is none
}

extern const atn::Vector4 lbl_807C7040;  // (0, 0, 0, 0)

// Order of the lists. All names are descriptive.
struct ArmorValueLess08 {
    bool operator()(const CosEditProtector::ArmorItem& a, const CosEditProtector::ArmorItem& b) const {
        if (a.mNumber == b.mNumber) {
            if (a.mCharaId >= 0 && b.mCharaId >= 0) {
                return a.mCharaId < b.mCharaId;
            }
            if (a.mCharaId >= 0) {
                return true;
            }
            return false;
        }
        if (fabsf(a.mArmor->mUnk08 - b.mArmor->mUnk08) < FLT_EPSILON) {
            const db::Item* itemA = db::GetItem(db::GetItemIdByArmor(a.mArmor));
            const db::Item* itemB = db::GetItem(db::GetItemIdByArmor(b.mArmor));
            return wcscmp(itemA->mName, itemB->mName) < 0;
        }
        return a.mArmor->mUnk08 > b.mArmor->mUnk08;
    }
};

struct ArmorValueLess0C {
    bool operator()(const CosEditProtector::ArmorItem& a, const CosEditProtector::ArmorItem& b) const {
        if (a.mNumber == b.mNumber) {
            if (a.mCharaId >= 0 && b.mCharaId >= 0) {
                return a.mCharaId < b.mCharaId;
            }
            if (a.mCharaId >= 0) {
                return true;
            }
            return false;
        }
        if (fabsf(a.mArmor->mUnk0C - b.mArmor->mUnk0C) < FLT_EPSILON) {
            const db::Item* itemA = db::GetItem(db::GetItemIdByArmor(a.mArmor));
            const db::Item* itemB = db::GetItem(db::GetItemIdByArmor(b.mArmor));
            return wcscmp(itemA->mName, itemB->mName) < 0;
        }
        return a.mArmor->mUnk0C > b.mArmor->mUnk0C;
    }
};

struct WeaponValueLess00 {
    bool operator()(const CosEditBase::WeaponItem& a, const CosEditBase::WeaponItem& b) const {
        if (a.mItemId == b.mItemId) {
            if (a.mCharaId >= 0 && b.mCharaId >= 0) {
                if (a.mCharaId == b.mCharaId) {
                    return a.mSlot < b.mSlot;
                }
                return a.mCharaId < b.mCharaId;
            }
            if (a.mCharaId >= 0) {
                return true;
            }
            return false;
        }
        if (fabsf(a.mWeapon->mUnk00 - b.mWeapon->mUnk00) < FLT_EPSILON) {
            const db::Item* itemA = db::GetItem(fn_80206BE4(a.mWeapon));
            const db::Item* itemB = db::GetItem(fn_80206BE4(b.mWeapon));
            return wcscmp(itemA->mName, itemB->mName) < 0;
        }
        return a.mWeapon->mUnk00 > b.mWeapon->mUnk00;
    }
};

struct WeaponValueLess04 {
    bool operator()(const CosEditBase::WeaponItem& a, const CosEditBase::WeaponItem& b) const {
        if (a.mItemId == b.mItemId) {
            if (a.mCharaId >= 0 && b.mCharaId >= 0) {
                if (a.mCharaId == b.mCharaId) {
                    return a.mSlot < b.mSlot;
                }
                return a.mCharaId < b.mCharaId;
            }
            if (a.mCharaId >= 0) {
                return true;
            }
            return false;
        }
        if (fabsf(a.mWeapon->mUnk04 - b.mWeapon->mUnk04) < FLT_EPSILON) {
            const db::Item* itemA = db::GetItem(fn_80206BE4(a.mWeapon));
            const db::Item* itemB = db::GetItem(fn_80206BE4(b.mWeapon));
            return wcscmp(itemA->mName, itemB->mName) < 0;
        }
        return a.mWeapon->mUnk04 > b.mWeapon->mUnk04;
    }
};

// Name of an item without the "+1" of an upgraded one. The name is descriptive.
static void GetBaseName(wchar_t* name, const db::Item* item) {
    atn::swprintf(name, L"%s\0", item->mName);
    wchar_t* plus = wcschr(name, L'+');
    if (plus != 0) {
        *plus = 0;
    }
}

// Compare the names without the "+1" of an upgraded item, then the length of the whole names.
struct ArmorNameLess {
    bool operator()(const CosEditProtector::ArmorItem& a, const CosEditProtector::ArmorItem& b) const {
        if (a.mNumber == b.mNumber) {
            if (a.mCharaId >= 0 && b.mCharaId >= 0) {
                return a.mCharaId < b.mCharaId;
            }
            if (a.mCharaId >= 0) {
                return true;
            }
            return false;
        }
        const db::Item* itemA = db::GetItem(db::GetItemIdByArmor(a.mArmor));
        const db::Item* itemB = db::GetItem(db::GetItemIdByArmor(b.mArmor));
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

struct WeaponNameLess {
    bool operator()(const CosEditBase::WeaponItem& a, const CosEditBase::WeaponItem& b) const {
        if (a.mItemId == b.mItemId) {
            if (a.mCharaId >= 0 && b.mCharaId >= 0) {
                if (a.mCharaId == b.mCharaId) {
                    return a.mSlot < b.mSlot;
                }
                return a.mCharaId < b.mCharaId;
            }
            if (a.mCharaId >= 0) {
                return true;
            }
            return false;
        }
        const db::Item* itemA = db::GetItem(fn_80206BE4(a.mWeapon));
        const db::Item* itemB = db::GetItem(fn_80206BE4(b.mWeapon));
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

// Is the player wearing a dress, which covers the legs too. Inlined in both places; the name is descriptive. The weak
// functions of Inventory at 0x801D80A0 show a function at this place that the linker removed.
static int IsWearingDress(int playerType) {
    return db::IsArmorDress(db::GetEquipParam(0, Inventory::GetInstance()->GetEquipment(playerType).mArmor[0].mNumber));
}

// 0x801D80BC
void CosEditProtector::fn_801D80BC() {
    switch (mUnk1B98) {
        case 0:
        case 1: {
            int slot = mUnk1B98 == 0 ? 0 : 1;
            const ArmsParam* weapon = fn_801CFA5C(fn_801CF334()->GetPlayerType(), slot);
            fn_801E7D78(mUnkACC, weapon, 1);
            const db::Item* item = db::GetItem(fn_80206BE4(weapon));
            if (item != 0) {
                lbl_8087F580->fn_804A3C24(item->mHelp, 0);
            }
            break;
        }
        case 2:
        case 3: {
            int category = mUnk1B98 == 2 ? 0 : 1;
            const EquipParam* armor = fn_801CFAA8(fn_801CF334()->GetPlayerType(), category);
            fn_801E7EA8(mUnkACC, armor, 1);
            const db::Item* item = db::GetItem(db::GetItemIdByArmor(armor));
            if (item != 0) {
                lbl_8087F580->fn_804A3C24(item->mHelp, 0);
            }
            break;
        }
        default:
            fn_801E7EA8(mUnkACC, 0, 1);
            break;
    }

    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnk1B98 == 4) {
            if (!GameTask::instance_->GetGlobalFlag(0xC6)) {
                GameTask::instance_->SetGlobalFlag(0xC6, 1, 0);
            }
            fn_80117228(1);
            VFunc11(11);
        } else if (mUnk1B98 == 0 || mUnk1B98 == 1) {
            int slot = mUnk1B98 == 0 ? 0 : 1;
            int playerType = fn_801CF334()->GetPlayerType();
            const ArmsParam* weapon = fn_801CFA5C(playerType, slot);
            fn_801E07A4(playerType, slot);
            if (!mUnkB4C.empty()) {
                if (weapon == 0) {
                    fn_80117228(11);
                    if (GameTask::instance_ != 0) {
                        GameTask::instance_->fn_803750E4(0x159);
                    }
                } else {
                    fn_80117228(1);
                    fn_80117228(10);
                    mUnk1E4 = slot;
                    VFunc11(3);
                }
            } else if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0x395) &&
                       GameTask::instance_->GetGlobalFlag(0x396)) {
                fn_80117228(11);
                MenuCommonTask::GetInstance()->fn_804A4294(fn_80116FC0(1, 273));
            } else {
                fn_80117228(11);
                if (GameTask::instance_ != 0) {
                    GameTask::instance_->fn_803750E4(0x159);
                }
            }
        } else {
            CostumeEditChara* chara = fn_801CF334();
            Inventory::Equipment& equipment = Inventory::GetInstance()->GetEquipment(chara->GetPlayerType());
            if (mUnk1B98 == 3 && db::IsArmorDress(db::GetEquipParam(0, equipment.mArmor[0].mNumber))) {
                fn_80117228(11);
            } else {
                mUnk1E4 = mUnk1B98 == 2 ? 0 : 1;
                fn_80117228(1);
                fn_80117228(10);
                VFunc11(2);
            }
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc11(1);
        if (atn::SoundManager::instance_ != 0) {
            atn::SoundManager::instance_->fn_800CFBA0(1, 0, 32, 30);
            atn::SoundManager::instance_->fn_800CFBA0(2, 0, 32, 15);
        }
    } else {
        int old = mUnk80;
        fn_80510D68(1, 3);
        if (old != mUnk80) {
            mUnk1B98 = mUnk80;
        }
    }
}

// 0x801D8560
void CosEditProtector::fn_801D8560() {
    if (mUnkB34[mUnk1E4].size() != 0 && mUnk80 < (int)mUnkB34[mUnk1E4].size()) {
        ArmorItem* item = &mUnkB34[mUnk1E4][mUnk80];
        if (item != 0) {
            fn_801E7EA8(mUnkACC, item->mArmor, 1);
            const db::Item* param = db::GetItem(db::GetItemIdByArmor(item->mArmor));
            if (param != 0) {
                lbl_8087F580->fn_804A3C24(param->mHelp, 0);
            }
        }
    }

    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnkB34[mUnk1E4].size() != 0 && mUnk80 < (int)mUnkB34[mUnk1E4].size()) {
            CharaTask* chara = fn_801CF334()->GetChara();
            int playerType = fn_801CF334()->GetPlayerType();
            ArmorItem* item = 0;
            if (mUnkB34[mUnk1E4].size() != 0) {
                item = &mUnkB34[mUnk1E4][mUnk80];
            }
            if (item == 0) {
                fn_80117228(11);
                return;
            }
            Inventory::Equipment& equipment = Inventory::GetInstance()->GetEquipment(playerType);
            if (mUnk1E4 == 1 && db::IsArmorDress(db::GetEquipParam(0, equipment.mArmor[0].mNumber))) {
                MenuCommonTask::GetInstance()->fn_804A4294(lbl_8087F1E4->GetText(442));
                fn_80117228(11);
                return;
            }
            int changed;
            if (item->mCharaId >= 0) {
                const EquipParam* armor = fn_801CFAA8(playerType, mUnk1E4);
                if (!item->mCanEquip) {
                    fn_80117228(11);
                    const CharaIdTable* table = db::GetCharaIdTableFromCharaId(item->mCharaId);
                    const wchar_t* format = lbl_8087F1E4->GetText(274);
                    wchar_t text[256];
                    atn::swprintf(text, format, table->mName, db::GetItem(db::GetItemIdByArmor(armor))->mName);
                    MenuCommonTask::GetInstance()->fn_804A4300(text);
                    return;
                }
                int otherType = db::GetPlayerTypeFromCharaId(item->mCharaId);
                Inventory::Equipment& current = Inventory::GetInstance()->GetEquipment(playerType);
                CharaTask* other = mUnk48->fn_80530388(otherType).mChara;
                ArmorItem old;
                old.mArmor = armor;
                old.mCategory = mUnk1E4;
                old.mNumber = current.mArmor[mUnk1E4].mNumber;
                old.mCharaId = -1;
                old.mCanEquip = 1;
                if (db::IsArmorDress(armor)) {
                    fn_801DC42C(otherType, other, &old, 0, 0);
                    changed = fn_801DC42C(playerType, chara, item, 0, 0);
                } else {
                    changed = fn_801DC42C(playerType, chara, item, 0, 0);
                    fn_801DC42C(otherType, other, &old, 0, 0);
                }
            } else {
                if (!item->mCanEquip) {
                    fn_80117228(11);
                    MenuCommonTask::GetInstance()->fn_804A4294(lbl_8087F1E4->GetText(275));
                    return;
                }
                changed = fn_801DC42C(playerType, chara, item, 1, 1);
            }
            if (changed) {
                fn_801DD26C(playerType);
                fn_801E6EF0(fn_801CF334()->GetPlayerType(), mUnk1E4, mUnk80, mUnk88, 0);
                fn_801E6714();
            }
            fn_80117228(13);
        } else {
            fn_80117228(11);
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        fn_80117228(10);
        VFunc11(0);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_13) && mUnkB34[mUnk1E4].size() != 0) {
        fn_80117228(18);
        mUnkB7C = 1;
        ArmorItem item;
        if (mUnkB34[mUnk1E4].size() != 0) {
            item = mUnkB34[mUnk1E4][mUnk80];
        }
        fn_801DD26C(fn_801CF334()->GetPlayerType());
        SelectArmor(item, mUnk1E4, mUnk80, mUnk88);
        fn_801E6714();
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_12) && mUnkB34[mUnk1E4].size() != 0) {
        fn_80117228(18);
        mUnkB7C = 0;
        ArmorItem item;
        if (mUnkB34[mUnk1E4].size() != 0) {
            item = mUnkB34[mUnk1E4][mUnk80];
        }
        fn_801DD26C(fn_801CF334()->GetPlayerType());
        SelectArmor(item, mUnk1E4, mUnk80, mUnk88);
        fn_801E6714();
    } else {
        int old = mUnk80;
        fn_804A4494(&mUnk80, &mUnk88, mUnk84, mUnk8C, 1, 3);
        if (old != mUnk80) {
            fn_801E6714();
        }
    }
}

// 0x801D8CC4
void CosEditProtector::fn_801D8CC4() {
    if (mUnkB4C.size() != 0 && mUnk80 < (int)mUnkB4C.size()) {
        const WeaponItem& item = mUnkB4C[mUnk80];
        const ArmsParam* weapon = db::GetWeaponByItemId(item.mItemId);
        fn_801E7D78(mUnkACC, weapon, item.mLostIndex < 0);
        const db::Item* param = db::GetItem(fn_80206BE4(weapon));
        if (param != 0) {
            lbl_8087F580->fn_804A3C24(param->mHelp, 0);
        }
    }

    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (!fn_801D5420(fn_801CF334()->GetPlayerType(), mUnk1E4)) {
            fn_80117228(11);
            MenuCommonTask::GetInstance()->fn_804A4294(fn_80116FC0(1, 273));
            return;
        }
        if (mUnkB4C.size() != 0 && mUnk80 < (int)mUnkB4C.size()) {
            CharaTask* chara = fn_801CF334()->GetChara();
            int playerType = fn_801CF334()->GetPlayerType();
            const WeaponItem& item = mUnkB4C[mUnk80];
            int changed;
            if (item.mCharaId >= 0) {
                const ArmsParam* weapon = fn_801CFA5C(playerType, mUnk1E4);
                if (!item.mCanEquip) {
                    fn_80117228(11);
                    if (!fn_801D5420(db::GetPlayerTypeFromCharaId(item.mCharaId), item.mSlot)) {
                        MenuCommonTask::GetInstance()->fn_804A4294(lbl_8087F1E4->GetText(273));
                    } else {
                        const CharaIdTable* table = db::GetCharaIdTableFromCharaId(item.mCharaId);
                        const wchar_t* format = lbl_8087F1E4->GetText(274);
                        wchar_t text[256];
                        atn::swprintf(text, format, table->mName, db::GetItem(fn_80206BE4(weapon))->mName);
                        MenuCommonTask::GetInstance()->fn_804A4300(text);
                    }
                    return;
                }
                int otherType = db::GetPlayerTypeFromCharaId(item.mCharaId);
                CharaTask* other = mUnk48->fn_80530388(otherType).mChara;
                WeaponItem old;
                old.mWeapon = weapon;
                old.mItemId = fn_80206BE4(weapon);
                old.mLostIndex = -1;
                old.mCharaId = -1;
                old.mCanEquip = 1;
                old.mSlot = item.mSlot;
                fn_801CF3C0(otherType, other, &old, item.mSlot, 0, 0);
                changed = fn_801CF3C0(playerType, chara, &item, mUnk1E4, 0, 0);
            } else {
                changed = fn_801CF3C0(playerType, chara, &item, mUnk1E4, 1, 1);
            }
            if (changed) {
                fn_801E07A4(playerType, mUnk1E4);
                fn_801E6FC8(playerType, mUnk1E4, mUnk80, mUnk88, 0);
                fn_801E6B10();
            }
            fn_80117228(13);
        } else {
            fn_80117228(11);
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        fn_80117228(10);
        VFunc11(0);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_13) && mUnkB4C.size() != 0) {
        fn_80117228(18);
        mUnkB80 = 1;
        WeaponItem item;
        if (mUnkB4C.size() != 0) {
            item = mUnkB4C[mUnk80];
        }
        fn_801E07A4(fn_801CF334()->GetPlayerType(), mUnk1E4);
        fn_801E7098(item, mUnk1E4, mUnk80, mUnk88);
        fn_801E6B10();
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_12) && mUnkB4C.size() != 0) {
        fn_80117228(18);
        mUnkB80 = 0;
        WeaponItem item;
        if (mUnkB4C.size() != 0) {
            item = mUnkB4C[mUnk80];
        }
        fn_801E07A4(fn_801CF334()->GetPlayerType(), mUnk1E4);
        fn_801E7098(item, mUnk1E4, mUnk80, mUnk88);
        fn_801E6B10();
    } else {
        int old = mUnk80;
        fn_804A4494(&mUnk80, &mUnk88, mUnk84, mUnk8C, 1, 3);
        if (old != mUnk80) {
            fn_801E6B10();
        }
    }
}

// 0x801D924C
void CosEditProtector::fn_801D924C() {
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        switch (mUnk1BBC) {
            case 1:
                fn_80117228(18);
                VFunc11(12);
                break;
            case 0:
                fn_80117228(18);
                VFunc11(13);
                break;
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        VFunc11(0);
    } else {
        int old = mUnk80;
        fn_80510D68(1, 3);
        if (old != mUnk80) {
            mUnk1BBC = mUnk80;
        }
    }
}

// 0x801D9388
void CosEditProtector::fn_801D9388() {
    int playerType = fn_801CF334()->mUnk4C;
    CharaTask* chara = fn_801CF334()->mUnk48;
    fn_801DD26C(playerType);
    if (fn_801D5420(playerType, 0)) {
        fn_801DCF60(playerType, chara, 0, 1);
    }
    if (playerType == 3) {
        fn_801DCF60(playerType, chara, 1, 1);
    }
    fn_801DC42C(playerType, chara, fn_801DCE88(playerType, 0, 1), 1, 1);
    if (!IsWearingDress(playerType)) {
        fn_801DC42C(playerType, chara, fn_801DCE88(playerType, 1, 1), 1, 1);
    }
    VFunc11(0);
}

// 0x801D94D0
void CosEditProtector::fn_801D94D0() {
    if (mUnk1BC8 < 0) {
        // Everybody gives back everything.
        mUnk1C0C.clear();
        mUnk1C30.clear();
        mUnk1C54.clear();
        int memberNum = mUnk48->GetMemberNum();
        for (int i = 0; i < memberNum; i++) {
            const NewCampTask::Member& member = mUnk48->GetMember(i);
            Inventory::Equipment& equipment = Inventory::GetInstance()->GetEquipment(member.mPlayerType);
            for (int j = 0; j < 2; j++) {
                if (j == 1 && member.mPlayerType != 3) {
                    continue;
                }
                if (fn_801D5420(member.mPlayerType, j)) {
                    int id = fn_80206BE4(fn_801CFA5C(member.mPlayerType, j));
                    if (id > 0) {
                        Inventory::instance_->fn_804439FC(id, 1, 1, 0, 0, 0, 0);
                        equipment.mWeapon[j].mNumber = -1;
                    }
                }
            }
            for (int j = 0; j < 2; j++) {
                int id = db::GetItemIdByArmor(fn_801CFAA8(member.mPlayerType, j));
                if (id > 0) {
                    Inventory::instance_->fn_804439FC(id, 1, 1, 0, 0, 0, 0);
                    equipment.mArmor[j].mNumber = -1;
                    if (j == 0) {
                        equipment.mArmor[2].mNumber = -1;
                    } else if (j == 1) {
                        equipment.mArmor[3].mNumber = -1;
                    }
                }
            }
        }
        mUnk1BC8 = fn_801CF334()->mUnk4C;
        for (int i = 0; i < memberNum; i++) {
            const NewCampTask::Member* member = &mUnk48->GetMember(i);
            if (member != 0) {
                if (member->mPlayerType == mUnk1BC8) {
                    mUnk1C0C.insert(mUnk1C0C.begin(), member);
                } else {
                    mUnk1C0C.push_back(member);
                }
            }
        }
    } else if (mUnk1C0C.empty()) {
        for (unsigned int i = 0; i < mUnk1C30.size(); i++) {
            const NewCampTask::Member* member = mUnk1C30[i];
            int playerType = member->GetPlayerType();
            CharaTask* chara = member->GetChara();
            if (fn_801D5420(playerType, 0)) {
                fn_801DCF60(playerType, chara, 0, 0);
            }
            if (playerType == 3) {
                fn_801DCF60(playerType, chara, 1, 0);
            }
            if (member->mPlayerType == mUnk1BC8) {
                mUnk1C54.insert(mUnk1C54.begin(), member);
            } else {
                mUnk1C54.push_back(member);
            }
        }
        mUnk1C54.clear();
        mUnk1C30.clear();
        VFunc11(0);
    } else {
        if (mUnk1BCC == 0) {
            // Is there enough armor for everybody? The dresses are given away first if not.
            mUnk1C78.clear();
            mUnk1C84.clear();
            mUnk1C90.clear();
            mUnk1C9C.clear();
            for (int i = 0; i < db::GetItemNum(); i++) {
                const db::Item* item = db::GetItemByIndex(i);
                if (item == 0 || !db::IsArmorItemId(item->mId)) {
                    continue;
                }
                const EquipParam* armor = db::GetArmorByItemId(item->mId);
                if (armor == 0) {
                    continue;
                }
                int num = Inventory::instance_->GetItemNum(item->mId);
                if (num <= 0) {
                    continue;
                }
                std::vector<ArmorItem>* list = 0;
                if (armor->mCategory == 0) {
                    if (db::IsArmorDress(armor)) {
                        if (armor->mUnkA8 == 8) {
                            list = &mUnk1C9C;
                        } else {
                            list = &mUnk1C90;
                        }
                    } else {
                        list = &mUnk1C78;
                    }
                } else if (armor->mCategory == 1) {
                    list = &mUnk1C84;
                }
                if (list == 0) {
                    continue;
                }
                for (int j = 0; j < num; j++) {
                    ArmorItem entry;
                    entry.mCategory = armor->mCategory;
                    entry.mNumber = armor->mNumber;
                    entry.mCharaId = -1;
                    entry.mArmor = armor;
                    entry.mCanEquip = 1;
                    entry.mItemId = item->mId;
                    list->push_back(entry);
                }
            }
            if (mUnk1C78.size() >= mUnk1C0C.size() && mUnk1C84.size() >= mUnk1C0C.size()) {
                mUnk1BCC = 1;
            } else {
                int menNum = 0;
                int womenNum = 0;
                for (int i = mUnk1C0C.size() - 1; i >= 0; i--) {
                    int playerType = mUnk1C0C[i]->mPlayerType;
                    if (playerType == 1 || playerType == 3 || playerType == 5) {
                        womenNum++;
                    } else {
                        menNum++;
                    }
                }
                const NewCampTask::Member* found = 0;
                int index = -1;
                int current = -1;
                for (unsigned int i = 0; i < mUnk1C0C.size(); i++) {
                    if (mUnk1BC8 == mUnk1C0C[i]->mPlayerType) {
                        current = i;
                        break;
                    }
                }
                ArmorItem* item = 0;
                if (mUnk1C90.size() != 0) {
                    std::sort(mUnk1C90.begin(), mUnk1C90.end(), ArmorValueLess08());
                    item = &mUnk1C90[0];
                    for (int i = mUnk1C0C.size() - 1; i >= 0; i--) {
                        int playerType = mUnk1C0C[i]->mPlayerType;
                        if (playerType == 1 || playerType == 3 || playerType == 5) {
                            if (mUnk1BC8 != playerType || womenNum < 2) {
                                index = i;
                                break;
                            }
                        }
                    }
                    if (index >= 0 && current >= 0 && index != current) {
                        if (mUnk1BC8 == 1 || mUnk1BC8 == 3 || mUnk1BC8 == 5) {
                            fn_801DD26C(mUnk1BC8);
                            ArmorItem* best = fn_801DCE88(mUnk1BC8, 0, 0);
                            if (best != 0 && best->mNumber == item->mNumber) {
                                index = current;
                            }
                        }
                    }
                    if (index >= 0 && index < (int)mUnk1C0C.size()) {
                        found = mUnk1C0C[index];
                        mUnk1C0C.erase(mUnk1C0C.begin() + index);
                    }
                }
                if (found == 0 && mUnk1C9C.size() != 0) {
                    std::sort(mUnk1C9C.begin(), mUnk1C9C.end(), ArmorValueLess08());
                    item = &mUnk1C9C[0];
                    for (int i = mUnk1C0C.size() - 1; i >= 0; i--) {
                        int playerType = mUnk1C0C[i]->mPlayerType;
                        if (playerType == 0 || playerType == 2 || playerType == 4 || playerType == 6) {
                            if (mUnk1BC8 != playerType || menNum < 2) {
                                index = i;
                                break;
                            }
                        }
                    }
                    if (index >= 0 && current >= 0 && index != current) {
                        if (mUnk1BC8 == 0 || mUnk1BC8 == 2 || mUnk1BC8 == 4 || mUnk1BC8 == 6) {
                            fn_801DD26C(mUnk1BC8);
                            ArmorItem* best = fn_801DCE88(mUnk1BC8, 0, 0);
                            if (best != 0 && best->mNumber == item->mNumber) {
                                index = current;
                            }
                        }
                    }
                    if (index >= 0 && index < (int)mUnk1C0C.size()) {
                        found = mUnk1C0C[index];
                        mUnk1C0C.erase(mUnk1C0C.begin() + index);
                    }
                }
                if (found != 0) {
                    int playerType = found->mPlayerType;
                    if (playerType == mUnk1BC8) {
                        CharaTask* chara = found->GetChara();
                        if (fn_801D5420(playerType, 0)) {
                            fn_801DCF60(playerType, chara, 0, 0);
                        }
                        if (playerType == 3) {
                            fn_801DCF60(playerType, chara, 1, 0);
                        }
                        mUnk1C54.push_back(found);
                    } else {
                        mUnk1C30.push_back(found);
                    }
                    fn_801DC42C(found->mPlayerType, found->mChara, item, 0, 1);
                }
                return;
            }
        }
        const NewCampTask::Member* member = mUnk1C0C[0];
        fn_801DD26C(member->mPlayerType);
        int playerType = member->GetPlayerType();
        CharaTask* chara = member->GetChara();
        if (fn_801D5420(playerType, 0)) {
            fn_801DCF60(playerType, chara, 0, 0);
        }
        if (playerType == 3) {
            fn_801DCF60(playerType, chara, 1, 0);
        }
        fn_801DC42C(playerType, chara, fn_801DCE88(playerType, 0, 0), 0, 1);
        if (!IsWearingDress(playerType)) {
            fn_801DC42C(playerType, chara, fn_801DCE88(playerType, 1, 0), 0, 1);
        }
        mUnk1C54.push_back(member);
        mUnk1C0C.erase(mUnk1C0C.begin());
    }
}

// 0x801DC42C
int CosEditProtector::fn_801DC42C(int playerType, CharaTask* chara, const ArmorItem* item, int giveBack, int take) {
    if (item != 0 && item->mNumber >= 0) {
        Inventory::Equipment& equipment = Inventory::GetInstance()->GetEquipment(playerType);
        int slot = 0;
        if (item->mArmor->mCategory == 1 || item->mArmor->mCategory == 3) {
            slot = 1;
        }
        if (mUnk1E8 == 2 && item->mNumber == equipment.mArmor[slot].mNumber) {
            return 0;
        }
        int wasDress = slot == 0 && db::IsArmorDress(db::GetEquipParam(0, equipment.mArmor[0].mNumber));
        int isDress = slot == 0 && db::IsArmorDress(db::GetEquipParam(0, item->mNumber));
        fn_801DC8C8(playerType, slot, item->mNumber);
        if (slot == 0) {
            fn_801DC8C8(playerType, 2, item->mNumber);
        } else if (slot == 1) {
            fn_801DC8C8(playerType, 3, item->mNumber);
        }
        if (isDress) {
            fn_801DC8C8(playerType, 1, item->mNumber);
            fn_801DC8C8(playerType, 3, item->mNumber);
        }
        if (giveBack) {
            const EquipParam* armor = fn_801CFAA8(playerType, slot);
            Inventory::GetInstance()->fn_804439FC(db::GetItemIdByArmor(armor), 1, 1, 0, 0, 0, 0);
        }
        if (!wasDress && isDress) {
            const EquipParam* armor = fn_801CFAA8(playerType, 1);
            Inventory::GetInstance()->fn_804439FC(db::GetItemIdByArmor(armor), 1, 1, 0, 0, 0, 0);
        }
        Inventory::instance_->fn_8044D0DC(slot, item->mNumber, playerType * 4 + slot, playerType);
        if (slot == 0) {
            Inventory::instance_->fn_8044D0DC(2, item->mNumber, playerType * 4 + 2, playerType);
        } else if (slot == 1) {
            Inventory::instance_->fn_8044D0DC(3, item->mNumber, playerType * 4 + 3, playerType);
        }
        if (isDress) {
            Inventory::instance_->fn_8044D0DC(1, item->mNumber, playerType * 4 + 1, playerType);
            Inventory::instance_->fn_8044D0DC(3, item->mNumber, playerType * 4 + 3, playerType);
        }
        if (take) {
            const EquipParam* armor = db::GetEquipParam(slot, item->mNumber);
            Inventory::GetInstance()->fn_8044441C(db::GetItemIdByArmor(armor), 1);
        }
        CharaStatus& status = Inventory::instance_->mStatus[playerType];
        fn_801CEA98(playerType, chara, slot, item->mNumber, -1, 0, isDress ? 0 : status.fn_801347C8(slot), 14);
        if (slot == 0) {
            fn_801CEA98(playerType, chara, 2, item->mNumber, -1, 0, isDress ? 0 : status.fn_801347C8(2), 14);
        } else if (slot == 1) {
            fn_801CEA98(playerType, chara, 3, item->mNumber, -1, 0, isDress ? 0 : status.fn_801347C8(3), 14);
        }
        if (isDress) {
            fn_801CEA98(playerType, chara, 1, item->mNumber, -1, 0, 0, 14);
            fn_801CEA98(playerType, chara, 3, item->mNumber, -1, 0, isDress ? 0 : status.fn_801347C8(3), 14);
        }
        if (wasDress && !isDress) {
            fn_801DD26C(playerType);
            fn_801DC42C(playerType, chara, fn_801DCE88(playerType, 1, 0), 0, 1);
        }
        return 1;
    }
    return 0;
}

// 0x801DC8C8
void CosEditProtector::fn_801DC8C8(int playerType, int category, int number) {
    Inventory::Equipment& equipment = Inventory::GetInstance()->GetEquipment(playerType);
    int oldNumber = equipment.mArmor[category].mNumber;
    const EquipParam* oldArmor = db::GetEquipParam(category, oldNumber);
    const EquipParam* newArmor = db::GetEquipParam(category, number);
    int index = category + playerType * 4;
    if (oldArmor == 0) {
        CostumeEditParam* color = Inventory::instance_->GetProtectorEditParam(index);
        if (color != 0) {
            color->mOptions = -1;
        }
    } else if (oldArmor != 0 && newArmor != 0 && oldArmor->mUnkA8 != newArmor->mUnkA8) {
        CostumeEditParam* color = Inventory::instance_->GetProtectorEditParam(index);
        if (color != 0) {
            color->mOptions = -1;
        }
    }
}

// 0x801DC9A4
const EquipParam* CosEditProtector::fn_801DC9A4(const EquipPriority* priority, const EquipParam* a,
                                                const EquipParam* b) {
    if (priority == 0) {
        return a;
    }
    if (a != 0 && b == 0) {
        return a;
    }
    if (a == 0 && b != 0) {
        return b;
    }
    for (int i = 0; i < 30; i++) {
        const EquipPriority::Entry& entry = priority->mEntries[i];
        if (entry.mKind == 0) {
            break;
        }
        switch (entry.mKind) {
            case 1:
                if (a->mUnk00 > b->mUnk00) {
                    return a;
                }
                if (a->mUnk00 < b->mUnk00) {
                    return b;
                }
                break;
            case 2:
                if (a->mUnk08 > b->mUnk08) {
                    return a;
                }
                if (a->mUnk08 < b->mUnk08) {
                    return b;
                }
                break;
            case 3:
                if (a->mUnk04 > b->mUnk04) {
                    return a;
                }
                if (a->mUnk04 < b->mUnk04) {
                    return b;
                }
                break;
            case 4:
                if (a->mUnk0C > b->mUnk0C) {
                    return a;
                }
                if (a->mUnk0C < b->mUnk0C) {
                    return b;
                }
                break;
            case 6: {
                const db::wp::SP* skillA = 0;
                if (a->mUnkE4[0].mUnk00 == entry.mValue && a->mUnkE4[0].mUnk04 > 0) {
                    skillA = &a->mUnkE4[0];
                }
                if (a->mUnkE4[1].mUnk00 == entry.mValue && a->mUnkE4[1].mUnk04 > 0) {
                    skillA = &a->mUnkE4[1];
                }
                const db::wp::SP* skillB = 0;
                if (b->mUnkE4[0].mUnk00 == entry.mValue && b->mUnkE4[0].mUnk04 > 0) {
                    skillB = &b->mUnkE4[0];
                }
                if (b->mUnkE4[1].mUnk00 == entry.mValue && b->mUnkE4[1].mUnk04 > 0) {
                    skillB = &b->mUnkE4[1];
                }
                if (skillA != 0 && skillB != 0) {
                    if (skillA->mUnk04 > skillB->mUnk04) {
                        return a;
                    }
                    if (skillA->mUnk04 < skillB->mUnk04) {
                        return b;
                    }
                } else {
                    if (skillA != 0 && skillB == 0) {
                        return a;
                    }
                    if (skillA == 0 && skillB != 0) {
                        return b;
                    }
                }
                break;
            }
        }
    }
    return a;
}

// 0x801DCBA8
const ArmsParam* CosEditProtector::fn_801DCBA8(const EquipPriority* priority, const ArmsParam* a, const ArmsParam* b) {
    if (priority == 0) {
        return a;
    }
    if (a != 0 && b == 0) {
        return a;
    }
    if (a == 0 && b != 0) {
        return b;
    }
    for (int i = 0; i < 30; i++) {
        const EquipPriority::Entry& entry = priority->mEntries[i];
        if (entry.mKind == 0) {
            break;
        }
        switch (entry.mKind) {
            case 1:
                if (a->mUnk00 > b->mUnk00) {
                    return a;
                }
                if (a->mUnk00 < b->mUnk00) {
                    return b;
                }
                break;
            case 2:
                if (a->mUnk08 > b->mUnk08) {
                    return a;
                }
                if (a->mUnk08 < b->mUnk08) {
                    return b;
                }
                break;
            case 3:
                if (a->mUnk04 > b->mUnk04) {
                    return a;
                }
                if (a->mUnk04 < b->mUnk04) {
                    return b;
                }
                break;
            case 4:
                if (a->mUnk0C > b->mUnk0C) {
                    return a;
                }
                if (a->mUnk0C < b->mUnk0C) {
                    return b;
                }
                break;
            case 6: {
                const db::wp::SP* skillA = 0;
                if (a->mUnkC4[0].mUnk00 == entry.mValue && a->mUnkC4[0].mUnk04 > 0) {
                    skillA = &a->mUnkC4[0];
                }
                if (a->mUnkC4[1].mUnk00 == entry.mValue && a->mUnkC4[1].mUnk04 > 0) {
                    skillA = &a->mUnkC4[1];
                }
                const db::wp::SP* skillB = 0;
                if (b->mUnkC4[0].mUnk00 == entry.mValue && b->mUnkC4[0].mUnk04 > 0) {
                    skillB = &b->mUnkC4[0];
                }
                if (b->mUnkC4[1].mUnk00 == entry.mValue && b->mUnkC4[1].mUnk04 > 0) {
                    skillB = &b->mUnkC4[1];
                }
                if (skillA != 0 && skillB != 0) {
                    if (skillA->mUnk04 > skillB->mUnk04) {
                        return a;
                    }
                    if (skillA->mUnk04 < skillB->mUnk04) {
                        return b;
                    }
                } else {
                    if (skillA != 0 && skillB == 0) {
                        return a;
                    }
                    if (skillA == 0 && skillB != 0) {
                        return b;
                    }
                }
                break;
            }
        }
    }
    return a;
}

// 0x801DCDAC
CosEditBase::WeaponItem* CosEditProtector::fn_801DCDAC(int playerType, int slot, int useCurrent) {
    const EquipPriority* priority = fn_80218BC4(playerType);
    const ArmsParam* best = fn_801CFA5C(playerType, slot);
    WeaponItem* result = 0;
    if (!useCurrent) {
        best = 0;
    }
    fn_801E07A4(playerType, slot);
    unsigned int num = mUnkB4C.size();
    for (unsigned int i = 0; i < num; i++) {
        WeaponItem* item = &mUnkB4C[i];
        if (item->mCharaId < 0) {
            const ArmsParam* weapon = db::GetWeaponByItemId(item->mItemId);
            if (fn_801DCBA8(priority, best, weapon) == weapon) {
                best = weapon;
                result = item;
            }
        }
    }
    return result;
}

// 0x801DCE88
CosEditProtector::ArmorItem* CosEditProtector::fn_801DCE88(int playerType, int category, int useCurrent) {
    const EquipParam* armor;
    const EquipPriority* priority = fn_80218BB4(playerType);
    ArmorItem* result = 0;
    const EquipParam* best = fn_801CFAA8(playerType, category);
    if (!useCurrent) {
        best = 0;
    }
    unsigned int num = mUnkB34[category].size();
    for (unsigned int i = 0; i < num; i++) {
        ArmorItem* item = &mUnkB34[category][i];
        if (item->mCharaId < 0 && item->mCanEquip) {
            armor = item->mArmor;
            if (fn_801DC9A4(priority, best, armor) == armor) {
                best = armor;
                result = item;
            }
        }
    }
    return result;
}

// 0x801DCF60
void CosEditProtector::fn_801DCF60(int playerType, CharaTask* chara, int slot, int useCurrent) {
    WeaponItem* item = fn_801DCDAC(playerType, slot, useCurrent);
    if (item != 0) {
        fn_801CF3C0(playerType, chara, item, slot, useCurrent, 1);
    }
    if (Inventory::GetInstance()->GetEquipment(playerType).mWeapon[slot].mNumber < 0 && !mUnk1C54.empty()) {
        for (int i = mUnk1C54.size() - 1; i >= 0; i--) {
            const NewCampTask::Member* member = mUnk1C54[i];
            for (int j = 0; j < 2; j++) {
                if (j == 1 && member->mPlayerType != 3) {
                    continue;
                }
                const ArmsParam* weapon = fn_801CFA5C(member->mPlayerType, j);
                if (fn_80206D18(weapon, playerType, slot)) {
                    WeaponItem* other = fn_801DCDAC(member->mPlayerType, j, 0);
                    if (other == 0) {
                        other = fn_801DD12C(member, j);
                    }
                    if (other != 0 && fn_80206D18(weapon, playerType, slot)) {
                        WeaponItem entry;
                        entry.mWeapon = weapon;
                        entry.mItemId = fn_80206BE4(weapon);
                        entry.mLostIndex = -1;
                        entry.mCharaId = -1;
                        entry.mCanEquip = 1;
                        entry.mSlot = -1;
                        fn_801CF3C0(playerType, chara, &entry, slot, 0, 0);
                        fn_801CF3C0(member->mPlayerType, member->mChara, other, j, 0, 1);
                        return;
                    }
                }
            }
        }
    }
}

// 0x801DD12C
CosEditBase::WeaponItem* CosEditProtector::fn_801DD12C(const NewCampTask::Member* member, int slot) {
    for (int i = mUnk1C54.size() - 1; i >= 0; i--) {
        const NewCampTask::Member* other = mUnk1C54[i];
        if (member == other) {
            continue;
        }
        for (int j = 0; j < 2; j++) {
            if (j == 1 && other->mPlayerType != 3) {
                continue;
            }
            const ArmsParam* weapon = fn_801CFA5C(other->mPlayerType, j);
            if (fn_80206D18(weapon, member->mPlayerType, slot)) {
                WeaponItem* item = fn_801DCDAC(other->mPlayerType, j, 0);
                if (item != 0) {
                    mUnkB64.mWeapon = weapon;
                    mUnkB64.mItemId = fn_80206BE4(weapon);
                    mUnkB64.mLostIndex = -1;
                    mUnkB64.mCharaId = -1;
                    mUnkB64.mCanEquip = 1;
                    mUnkB64.mSlot = -1;
                    fn_801CF3C0(member->mPlayerType, member->mChara, &mUnkB64, slot, 0, 0);
                    fn_801CF3C0(other->mPlayerType, other->mChara, item, j, 0, 1);
                    return &mUnkB64;
                }
            }
        }
    }
    return 0;
}

// 0x801DD26C
void CosEditProtector::fn_801DD26C(int playerType) {
    std::vector<ArmorItem> equipped[2];
    for (int i = 0; i < 2; i++) {
        mUnkB34[i].clear();
    }
    Inventory::Equipment& equipment = Inventory::GetInstance()->GetEquipment(playerType);
    if (Inventory::GetInstance() != 0) {
        for (int category = 0; category < 2; category++) {
            const EquipParam* current = fn_801CFAA8(playerType, category);
            for (int i = 0; i < mUnk48->GetMemberNum(); i++) {
                const NewCampTask::Member& member = mUnk48->GetMember(i);
                Inventory::Equipment& other = Inventory::GetInstance()->GetEquipment(member.mPlayerType);
                int charaId = db::GetCharaIdFromPlayerType(member.mPlayerType);
                const EquipParam* armor = db::GetEquipParam(category, other.mArmor[category].mNumber);
                ArmorItem entry;
                entry.mCategory = category;
                entry.mNumber = other.mArmor[category].mNumber;
                entry.mCharaId = charaId;
                entry.mArmor = armor;
                entry.mCanEquip = 0;
                if (fn_8020F0AC(armor, playerType) && fn_8020F0AC(current, member.mPlayerType)) {
                    entry.mCanEquip = 1;
                }
                equipped[category].push_back(entry);
            }
            for (int i = 0; i < db::GetItemNum(); i++) {
                if (Inventory::GetInstance() == 0) {
                    continue;
                }
                const db::Item* item = db::GetItemByIndex(i);
                if (item == 0 || !db::IsArmorItemId(item->mId)) {
                    continue;
                }
                const EquipParam* armor = db::GetArmorByItemId(item->mId);
                if (armor == 0 || armor->mCategory != category) {
                    continue;
                }
                if (armor->mCategory == 1 && db::IsArmorDress(armor)) {
                    continue;
                }
                if (!fn_8020F0AC(armor, playerType)) {
                    continue;
                }
                int known = 0;
                for (unsigned int j = 0; j < mUnkB34[category].size(); j++) {
                    if (item->mId == mUnkB34[category][j].mItemId) {
                        known = 1;
                        break;
                    }
                }
                if (known) {
                    continue;
                }
                for (unsigned int j = 0; j < equipped[category].size(); j++) {
                    if (armor->mNumber == equipped[category][j].mNumber) {
                        mUnkB34[category].push_back(equipped[category][j]);
                    }
                }
                int num = Inventory::GetInstance()->GetItemNum(item->mId);
                for (int j = 0; j < num; j++) {
                    ArmorItem entry;
                    entry.mCategory = category;
                    entry.mNumber = armor->mNumber;
                    entry.mCharaId = -1;
                    entry.mArmor = armor;
                    entry.mCanEquip = 1;
                    entry.mItemId = item->mId;
                    mUnkB34[category].push_back(entry);
                }
            }
        }
        if (db::IsArmorDress(db::GetEquipParam(0, equipment.mArmor[0].mNumber))) {
            // Without a dress the player needs another armor for the legs.
            int found = 0;
            for (unsigned int i = 0; i < mUnkB34[1].size(); i++) {
                if (mUnkB34[1][i].mCharaId < 0) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                for (unsigned int i = 0; i < mUnkB34[0].size(); i++) {
                    if (mUnkB34[0][i].mCharaId < 0 &&
                        !db::IsArmorDress(db::GetEquipParam(0, mUnkB34[0][i].mNumber))) {
                        mUnkB34[0][i].mCanEquip = 0;
                    }
                }
            }
        }
        switch (mUnkB7C) {
            case 1:
                std::sort(mUnkB34[0].begin(), mUnkB34[0].end(), ArmorNameLess());
                std::sort(mUnkB34[1].begin(), mUnkB34[1].end(), ArmorNameLess());
                break;
            case 0:
                if (playerType == 0 || playerType == 2 || playerType == 3 || playerType == 6) {
                    std::sort(mUnkB34[0].begin(), mUnkB34[0].end(), ArmorValueLess08());
                    std::sort(mUnkB34[1].begin(), mUnkB34[1].end(), ArmorValueLess08());
                } else if (playerType == 1 || playerType == 4 || playerType == 5) {
                    std::sort(mUnkB34[0].begin(), mUnkB34[0].end(), ArmorValueLess0C());
                    std::sort(mUnkB34[1].begin(), mUnkB34[1].end(), ArmorValueLess0C());
                }
                break;
        }
    }
}

// 0x801E07A4
void CosEditProtector::fn_801E07A4(int playerType, int slot) {
    WeaponItem entry;
    mUnkB4C.clear();
    mUnkB58.clear();
    const ArmsParam* current = fn_801CFA5C(playerType, slot);
    for (int i = 0; i < mUnk48->GetMemberNum(); i++) {
        const NewCampTask::Member& member = mUnk48->GetMember(i);
        Inventory::GetInstance()->GetEquipment(member.mPlayerType);
        for (int j = 0; j < 4; j++) {
            const ArmsParam* weapon = fn_801CFA5C(member.mPlayerType, j);
            int id = fn_80206BE4(weapon);
            entry.mWeapon = weapon;
            entry.mItemId = id;
            entry.mLostIndex = -1;
            entry.mSlot = j;
            entry.mCharaId = db::GetCharaIdFromPlayerType(member.mPlayerType);
            entry.mCanEquip = 0;
            if (fn_80206D18(weapon, playerType, slot) && fn_80206D18(current, member.mPlayerType, j)) {
                entry.mCanEquip = 1;
                entry.mSlot = j;
            }
            mUnkB58.push_back(entry);
        }
    }
    for (int i = 0; i < db::GetItemNum(); i++) {
        if (Inventory::GetInstance() == 0) {
            continue;
        }
        const db::Item* item = db::GetItemByIndex(i);
        if (item == 0 || !db::IsWeaponItemId(item->mId)) {
            continue;
        }
        const ArmsParam* weapon = db::GetWeaponByItemId(item->mId);
        if (weapon == 0 || !fn_80206D18(weapon, playerType, slot)) {
            continue;
        }
        int known = 0;
        for (unsigned int j = 0; j < mUnkB4C.size(); j++) {
            if (item->mId == mUnkB4C[j].mItemId) {
                known = 1;
                break;
            }
        }
        if (known) {
            continue;
        }
        for (unsigned int j = 0; j < mUnkB58.size(); j++) {
            if (item->mId == mUnkB58[j].mItemId) {
                mUnkB4C.push_back(mUnkB58[j]);
            }
        }
        int num = Inventory::GetInstance()->fn_8044453C(i);
        for (int j = 0; j < num; j++) {
            entry.mWeapon = weapon;
            entry.mItemId = item->mId;
            entry.mLostIndex = -1;
            entry.mCharaId = -1;
            entry.mCanEquip = 1;
            entry.mSlot = -1;
            mUnkB4C.push_back(entry);
        }
    }
    switch (mUnkB80) {
        case 1:
            std::sort(mUnkB4C.begin(), mUnkB4C.end(), WeaponNameLess());
            break;
        case 0:
            if (playerType == 0 || playerType == 2 || playerType == 3 || playerType == 6) {
                std::sort(mUnkB4C.begin(), mUnkB4C.end(), WeaponValueLess00());
            } else if (playerType == 1 || playerType == 4 || playerType == 5) {
                std::sort(mUnkB4C.begin(), mUnkB4C.end(), WeaponValueLess04());
            }
            break;
    }
}

// 0x801E6714
void CosEditProtector::fn_801E6714() {
    mUnk84 = mUnkB34[mUnk1E4].size();
    mUnk8C = 10;
    if (mUnk80 >= mUnk84) {
        mUnk80 = mUnk84 - 1 < 0 ? 0 : mUnk84 - 1;
    }
    if (mUnk84 >= mUnk8C && mUnk84 - 1 <= mUnk88 + mUnk8C - 1) {
        mUnk88 = mUnk84 - mUnk8C;
    }
    int playerType = fn_801CF334()->mUnk4C;
    Inventory::Equipment& equipment = Inventory::GetInstance()->GetEquipment(playerType);
    if (mUnk108[0].mUnk34 != 0) {
        atn::D2A_Task* task = mUnk108[0].mUnk34->GetModel();
        fn_801D4E74(fn_801CF334()->mUnk4C, task, mUnk1B98);
    }
    for (int i = 0; i < mUnk8C; i++) {
        atn::D2A_TaskInstanceBase<32, 8>* task = mUnk108[0].mUnk00[i]->GetModel();
        int index = mUnk88 + i;
        if (index >= 0 && index < (int)mUnkB34[mUnk1E4].size()) {
            const ArmorItem& line = mUnkB34[mUnk1E4][index];
            int slot = 0;
            if (line.mArmor->mCategory == 1 || line.mArmor->mCategory == 3) {
                slot = 1;
            }
            int id = db::GetItemIdByArmor(line.mArmor);
            const db::Item* item = db::GetItem(id);
            int cell = Inventory::instance_->fn_80444B64(id);
            atn::Vector4 faceUv(1.0f, 1.0f, 1.0f, 1.0f);
            atn::Vector4 iconUv = Inventory::instance_->fn_80444C50(cell);
            if (item != 0) {
                task->SetVariableString("item01", item->mName);
            } else if (line.mArmor != 0) {
                task->SetVariableString("item01", line.mArmor->mName);
            }
            task->SetVariableUv("iconUv01", iconUv);
            if (line.mCharaId >= 0) {
                const CharaIdTable* table = db::GetCharaIdTableFromCharaId(line.mCharaId);
                int no = table != 0 ? table->mUnk2C : 0;
                if (no > 0) {
                    no--;
                    int column = no % 4;
                    int row = no / 4;
                    faceUv = atn::Vector4(column * 0.25f, row * 0.5f, (column + 1) * 0.25f, (row + 1) * 0.5f);
                }
            }
            task->SetVariableUv("uv0001", faceUv);
            task->SetVariableUv("mask_uv0001", faceUv);
            if (line.mNumber == equipment.mArmor[slot].mNumber && equipment.mArmor[slot].mUnk04 < 0) {
                task->SetTimer(2.0f);
            } else if (!line.mCanEquip) {
                task->SetTimer(3.0f);
            } else {
                task->SetTimer(1.0f);
            }
        } else {
            task->SetTimer(0.0f);
        }
    }
}

// 0x801E6B10
void CosEditProtector::fn_801E6B10() {
    mUnk84 = mUnkB4C.size();
    mUnk8C = 10;
    if (mUnk80 >= mUnk84) {
        mUnk80 = mUnk84 - 1 < 0 ? 0 : mUnk84 - 1;
    }
    if (mUnk84 >= mUnk8C && mUnk84 - 1 <= mUnk88 + mUnk8C - 1) {
        mUnk88 = mUnk84 - mUnk8C;
    }
    if (mUnk108[0].mUnk34 != 0) {
        atn::D2A_Task* task = mUnk108[0].mUnk34->GetModel();
        fn_801D4E74(fn_801CF334()->GetPlayerType(), task, mUnk1B98);
    }
    int playerType = fn_801CF334()->GetPlayerType();
    for (int i = 0; i < mUnk8C; i++) {
        atn::D2A_TaskInstanceBase<32, 8>* task = mUnk108[0].mUnk00[i]->GetModel();
        int index = mUnk88 + i;
        if (index >= 0 && index < (int)mUnkB4C.size()) {
            const WeaponItem& line = mUnkB4C[index];
            const db::Item* item = db::GetItem(line.mItemId);
            const ArmsParam* weapon = db::GetWeaponByItemId(line.mItemId);
            if (item != 0 && weapon != 0) {
                int cell;
                if (line.mLostIndex < 0) {
                    cell = Inventory::instance_->fn_80444BE8(item);
                    task->SetVariableString("item01", item->mName);
                } else {
                    cell = Inventory::instance_->fn_80444C48();
                    int text = weapon->mUnkB8 + 235;
                    task->SetVariableString("item01", lbl_8087F1E4->GetText(text));
                }
                atn::Vector4 iconUv = Inventory::instance_->fn_80444C50(cell);
                task->SetVariableUv("iconUv01", iconUv);
                atn::Vector4 faceUv(1.0f, 1.0f, 1.0f, 1.0f);
                if (line.mCharaId >= 0) {
                    const CharaIdTable* table = db::GetCharaIdTableFromCharaId(line.mCharaId);
                    int no = table != 0 ? table->mUnk2C : 0;
                    if (no > 0) {
                        no--;
                        int column = no % 4;
                        int row = no / 4;
                        faceUv = atn::Vector4(column * 0.25f, row * 0.5f, (column + 1) * 0.25f, (row + 1) * 0.5f);
                    }
                    if (line.mCharaId == playerType) {
                        task->SetTimer(2.0f);
                    }
                    if (line.mCanEquip) {
                        task->SetTimer(1.0f);
                    } else {
                        task->SetTimer(3.0f);
                    }
                } else {
                    task->SetTimer(1.0f);
                }
                task->SetVariableUv("uv0001", faceUv);
                task->SetVariableUv("mask_uv0001", faceUv);
            }
        } else {
            task->SetTimer(0.0f);
        }
    }
}

// 0x801E6EF0
void CosEditProtector::fn_801E6EF0(int playerType, int category, int& cursor, int& top, int reset) {
    int charaId = db::GetCharaIdFromPlayerType(playerType);
    for (int i = 0; i < (int)mUnkB34[category].size(); i++) {
        const ArmorItem& line = mUnkB34[category][i];
        if (line.mCharaId == charaId) {
            cursor = i;
            if (reset) {
                top = i;
            } else {
                if (top > i) {
                    top = i;
                }
                if (top < cursor - 9) {
                    top = cursor - 9;
                }
            }
            if (mUnkB34[category].size() < 10) {
                top = 0;
            }
            break;
        }
    }
}

// The armor version of fn_801E7098, inlined in both places. The name is descriptive. The order of the weak functions
// after 0x801D8560 shows that it is defined later in the file.
void CosEditProtector::SelectArmor(const ArmorItem& item, int category, int& cursor, int& top) {
    int row = cursor - top;
    for (int i = 0; i < (int)mUnkB34[category].size(); i++) {
        const ArmorItem& line = mUnkB34[category][i];
        if (line.mCharaId == item.mCharaId && line.mNumber == item.mNumber) {
            cursor = i;
            top = i - row > 0 ? i - row : 0;
            if (mUnkB34[category].size() < 10) {
                top = 0;
            }
            return;
        }
    }
}

// 0x801E6FC8
void CosEditProtector::fn_801E6FC8(int playerType, int slot, int& cursor, int& top, int reset) {
    int charaId = db::GetCharaIdFromPlayerType(playerType);
    for (int i = 0; i < (int)mUnkB4C.size(); i++) {
        const WeaponItem& line = mUnkB4C[i];
        if (line.mCharaId == charaId && line.mSlot == slot) {
            cursor = i;
            if (reset) {
                top = i;
            } else {
                if (top > i) {
                    top = i;
                }
                if (top < cursor - 9) {
                    top = cursor - 9;
                }
            }
            if (mUnkB4C.size() < 10) {
                top = 0;
            }
        }
    }
}

// 0x801E7098
void CosEditProtector::fn_801E7098(const WeaponItem& item, int slot, int& cursor, int& top) {
    int row = cursor - top;
    for (int i = 0; i < (int)mUnkB4C.size(); i++) {
        const WeaponItem& line = mUnkB4C[i];
        if (line.mItemId == item.mItemId) {
            if ((line.mCharaId < 0 && item.mCharaId < 0) ||
                (line.mCharaId == item.mCharaId && line.mSlot == item.mSlot)) {
                cursor = i;
                top = i - row > 0 ? i - row : 0;
                if (mUnkB4C.size() < 10) {
                    top = 0;
                }
                return;
            }
        }
    }
}

// 0x801E714C
void CosEditProtector::fn_801E714C(int playerType, atn::D2A_Task* task) {
    if (task != 0) {
        Inventory::Equipment& equipment = Inventory::GetInstance()->GetEquipment(playerType);
        int cell;
        atn::Vector4 uv(0.0f, 0.0f, 0.0f, 0.0f);
        const ArmsParam* weapon = fn_801CFA5C(playerType, 0);
        const db::Item* item = db::GetItem(fn_80206BE4(weapon));
        if (weapon != 0 && item != 0) {
            cell = Inventory::instance_->fn_80444BE8(item);
            task->GetVars().SetVariableString("main", item->mName);
            uv = Inventory::instance_->fn_80444C50(cell);
            task->SetVariableUv("mainIconUv", uv);
        } else {
            task->GetVars().SetVariableString("main", L"――――");
            uv = lbl_807C7040;
            task->SetVariableUv("mainIconUv", uv);
        }

        const ArmsParam* sub = fn_801CFA5C(playerType, 1);
        const db::Item* subItem = db::GetItem(fn_80206BE4(sub));
        if (sub != 0 && subItem != 0) {
            cell = Inventory::instance_->fn_80444BE8(subItem);
            task->GetVars().SetVariableString("sub", subItem->mName);
            uv = Inventory::instance_->fn_80444C50(cell);
            task->SetVariableUv("subIconUv", uv);
        } else {
            task->GetVars().SetVariableString("sub", L"――――");
            uv = lbl_807C7040;
            task->SetVariableUv("subIconUv", uv);
        }

        const EquipParam* armor = db::GetEquipParam(0, equipment.mArmor[0].mNumber);
        int id = db::GetItemIdByArmor(armor);
        const db::Item* upItem = db::GetItem(id);
        if (armor != 0 && upItem != 0) {
            task->GetVars().SetVariableString("protector01", upItem->mName);
            cell = Inventory::instance_->fn_80444B64(id);
            uv = Inventory::instance_->fn_80444C50(cell);
            task->SetVariableUv("upIconUv", uv);
        } else {
            task->GetVars().SetVariableString("protector01", L"――――");
            uv = lbl_807C7040;
            task->SetVariableUv("upIconUv", uv);
        }

        const EquipParam* lower = db::GetEquipParam(1, equipment.mArmor[1].mNumber);
        if (db::IsArmorDress(lower)) {
            lower = db::GetEquipParam(0, equipment.mArmor[0].mNumber);
        }
        id = db::GetItemIdByArmor(lower);
        const db::Item* lowItem = db::GetItem(id);
        if (lower != 0 && lowItem != 0) {
            task->GetVars().SetVariableString("protector02", lowItem->mName);
            cell = Inventory::instance_->fn_80444B64(id);
            uv = Inventory::instance_->fn_80444C50(cell);
            task->SetVariableUv("lowIconUv", uv);
        } else {
            task->GetVars().SetVariableString("protector02", L"――――");
            uv = lbl_807C7040;
            task->SetVariableUv("lowIconUv", uv);
        }
    }
}

// 0x801E75F8
void CosEditProtector::fn_801E75F8(int playerType, CharaStatus* status, int, LayoutPart* part) {
    if (part == 0 || part->mAnime == 0 || part->mAnime->GetModel() == 0) {
        return;
    }
    atn::D2A_Task* task = part->mAnime->GetModel();
    Inventory::Equipment& equipment = Inventory::GetInstance()->GetEquipment(playerType);
    CharaParamBase param = status->fn_80134800(playerType, 0, 0, 0, 0, 0, 0);
    int values[5];
    values[0] = (int)param.mUnk00;
    values[1] = (int)param.mUnk08;
    values[4] = (int)param.mUnk04;
    values[3] = (int)param.mUnk0C;
    values[2] = param.mUnk94;
    int diffs[5];
    memset(diffs, 0, sizeof(diffs));
    if (mUnk7C == 2) {
        const ArmorItem* item = 0;
        if (mUnkB34[mUnk1E4].size() != 0) {
            item = &mUnkB34[mUnk1E4][mUnk80];
        }
        if (item != 0) {
            // A dress is both, and without it something else is needed for the legs.
            int category = 0;
            int kind = 0;
            int number = 0;
            if (mUnk1E4 == 0) {
                if (db::IsArmorDress(item->mArmor)) {
                    kind = 2;
                    category = 1;
                    number = item->mNumber;
                } else if (db::IsArmorDress(db::GetEquipParam(mUnk1E4, equipment.mArmor[mUnk1E4].mNumber))) {
                    const ArmorItem* best = fn_801DCE88(playerType, 1, 0);
                    if (best != 0) {
                        kind = 2;
                        category = 1;
                        number = best->mNumber;
                    }
                }
            }
            CharaParamBase next = status->fn_80134800(playerType, 2, mUnk1E4, item->mNumber, kind, category, number);
            diffs[0] = (int)next.mUnk00 - (int)param.mUnk00;
            diffs[1] = (int)next.mUnk08 - (int)param.mUnk08;
            diffs[2] = 0;
            diffs[3] = (int)next.mUnk0C - (int)param.mUnk0C;
            diffs[4] = (int)next.mUnk04 - (int)param.mUnk04;
            for (int i = 0; i < 5; i++) {
                values[i] += diffs[i];
            }
        }
    } else if (mUnk7C == 3) {
        const ArmsParam* weapon = 0;
        if (mUnkB4C.size() != 0 && mUnk80 < (int)mUnkB4C.size()) {
            weapon = db::GetWeaponByItemId(mUnkB4C[mUnk80].mItemId);
        }
        if (weapon != 0) {
            CharaParamBase next = status->fn_80134800(playerType, 1, mUnk1E4, weapon->mNumber, 0, 0, 0);
            diffs[0] = (int)next.mUnk00 - (int)param.mUnk00;
            diffs[1] = (int)next.mUnk08 - (int)param.mUnk08;
            diffs[2] = 0;
            diffs[3] = (int)next.mUnk0C - (int)param.mUnk0C;
            diffs[4] = (int)next.mUnk04 - (int)param.mUnk04;
            for (int i = 0; i < 5; i++) {
                values[i] += diffs[i];
            }
        }
    }
    for (int i = 0; i < 5; i++) {
        char name[64];
        sprintf(name, "%sparam", fn_80117200(i));
        task->fn_801F4CB4(name, values[i], 0);
        char arrow[64];
        char subColor[64];
        sprintf(arrow, "%supdw_disp", fn_80117200(i));
        sprintf(name, "%scol", fn_80117200(i));
        sprintf(subColor, "%scolSub", fn_80117200(i));
        if (diffs[i] > 0) {
            task->SetVariableFloat(arrow, 1.0f);
            task->SetVColorRGB(name, lbl_807C7898.r, lbl_807C7898.g, lbl_807C7898.b);
            task->SetVColorRGB(subColor, lbl_807C7898.r, lbl_807C7898.g, lbl_807C7898.b);
        } else if (diffs[i] == 0) {
            task->SetVariableFloat(arrow, 0.0f);
            task->SetVColorRGB(name, lbl_807C78B8.r, lbl_807C78B8.g, lbl_807C78B8.b);
            task->SetVColorRGB(subColor, lbl_807C78B8.r, lbl_807C78B8.g, lbl_807C78B8.b);
        } else {
            task->SetVariableFloat(arrow, 1.0f);
            task->SetVColorRGB(name, lbl_807C78A8.r, lbl_807C78A8.g, lbl_807C78A8.b);
            task->SetVColorRGB(subColor, lbl_807C78A8.r, lbl_807C78A8.g, lbl_807C78A8.b);
        }
    }
    for (int i = 0; i < 5; i++) {
        if (mUnkAE4[i]->GetModel() == 0 || mUnkAF8[i]->GetModel() == 0) {
            continue;
        }
        mUnkAE4[i]->SetVisible(0);
        mUnkAF8[i]->SetVisible(0);
        char name[64];
        sprintf(name, "%supdw_pos", fn_80117200(i));
        atn::D2ARect rect = task->GetRect(name);
        atn::D3Anime* anime = 0;
        if (diffs[i] > 0) {
            anime = mUnkAE4[i];
        } else if (diffs[i] < 0) {
            anime = mUnkAF8[i];
        }
        if (anime != 0 && (mUnk7C == 2 || mUnk7C == 3)) {
            fn_8051125C(part, anime, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
            anime->SetVisible(1);
            anime->GetModel()->GetVars().SetVariablePos("basePos", rect.mField00, 0);
            anime->GetModel()->GetVars().SetVariablePos("basePos", rect.mField04, 1);
        }
    }
}

// 0x801E7D78
void CosEditProtector::fn_801E7D78(atn::D3Anime* anime, const ArmsParam* weapon, int known) {
    if (anime == 0 || anime->GetModel() == 0) {
        return;
    }
    wchar_t text[2][64];
    memset(text[0], 0, sizeof(text[0]));
    memset(text[1], 0, sizeof(text[1]));
    for (int i = 0; i < 2; i++) {
        if (weapon == 0) {
            wcscpy(text[i], L"-----");
        } else if (!known) {
            wcscpy(text[i], L"?????");
        } else {
            const db::wp::SP* skill = &weapon->mUnkC4[i];
            if (skill == 0 || !fn_8021C6A4(text[i], skill)) {
                wcscpy(text[i], L"-----");
            }
        }
        char name[64];
        sprintf(name, "skill_name%02d", i);
        anime->GetModel()->GetVars().SetVariableString(name, text[i]);
    }
}

// 0x801E7EA8
void CosEditProtector::fn_801E7EA8(atn::D3Anime* anime, const EquipParam* armor, int known) {
    if (anime == 0 || anime->GetModel() == 0) {
        return;
    }
    wchar_t text[2][64];
    memset(text[0], 0, sizeof(text[0]));
    memset(text[1], 0, sizeof(text[1]));
    for (int i = 0; i < 2; i++) {
        if (armor == 0) {
            wcscpy(text[i], L"-----");
        } else if (!known) {
            wcscpy(text[i], L"?????");
        } else {
            const db::wp::SP* skill = &armor->mUnkE4[i];
            if (skill == 0 || !fn_8021C6A4(text[i], skill)) {
                wcscpy(text[i], L"-----");
            }
        }
        char name[64];
        sprintf(name, "skill_name%02d", i);
        anime->GetModel()->GetVars().SetVariableString(name, text[i]);
    }
}
