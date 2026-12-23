#include "Inventory.h"

#include <algorithm>
#include <stdlib.h>
#include <string.h>

#include "Config.h"
#include "GameTask.h"
#include "MP/Manager2.h"
#include "GameTextList.h"
#include "MarketTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"
#include "db/TreasureTable.h"

extern "C" {
const char* fn_8020BD3C(int no);
const char* fn_8020BD78(int no);
const char* fn_8020BDAC(int no);
int fn_804A24C4(const MarketTask* market, int id);  // is the item in the market
void fn_804A28F8(MarketTask* market, int id);
void CalcBaseParam(CharaStatus* status);
void ResetHpMp(CharaStatus* status);
extern MarketTask* lbl_8087F578;
}

// Item ids with their own rules. The names are descriptive.
enum { ITEM_MONEY = 10004, ITEM_MONEY_2 = 10009 };

// Chance in percent to get a weapon, by ArmsParam::mUnk118.
static const int sWeaponRate[5] = {0, 0, 100, 100, 100};
// The same for an ItemStruct with flag 1.
static const int sWeaponRateFlag1[5] = {0, 100, 100, 100, 100};
// Money by chapter.
static const float sMoneyRate[7] = {1.0f, 1.0f, 1.1f, 1.5f, 2.0f, 3.0f, 3.0f};

void Inventory::fn_80442F10() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_3, "", "", 0) Inventory;
    }
}

void Inventory::fn_80442F68() {
    delete instance_;
    instance_ = 0;
}

int Inventory::fn_8044386C() {
    if (mUnkDB08) {
        return 0;
    }
    if (!mFile.IsLoading()) {
        mUnkDB08 = 1;
        mFile.Release();
        return 0;
    }
    return 1;
}

void Inventory::fn_804438E0(int id) {
    ItemStruct& item = mItems[fn_8021150C(id)];
    if (item.mOrder != 0) {
        for (int i = 0; i < ITEM_MAX; i++) {
            mItems[i].mOrder++;
        }
        item.mOrder = 0;
    }
}

int Inventory::fn_804439FC(int id, int num, int force, int upgrade, int* success, int limit, int newest) {
    fn_80445130(id, num, 0);
    int index = fn_8021150C(id);
    if (index < 0 || ITEM_MAX <= index) {
        return 0;
    }
    const db::Item* item = db::GetItem(id);
    if (item == 0) {
        return 0;
    }
    int added = 1;
    if (db::IsWeaponItemId(id)) {
        int rate;
        if (upgrade) {
            rate = force ? 100 : fn_80448F9C(id);
        } else {
            rate = force ? 100 : 0;
        }
        if (rate <= rand() % 100) {
            added = 0;
        }
    }
    if (db::IsWeaponItemId(id) || db::IsArmorItemId(id)) {
        if (limit && added) {
            if (num + fn_80444564(id) > 10) {
                num = 10 - fn_80444564(id);
            }
        }
    } else if (item->mUnkBC == 6) {
        if (item->mUnk64 == 2) {
            for (int i = 0; i < PARTY_MAX; i++) {
                fn_804490E0(item, i);
            }
        } else {
            fn_804490E0(item, 0);
        }
        num = 0;
    } else if (num + mItems[index].mNum > 99) {
        num = 99 - mItems[index].mNum;
    }
    if (added) {
        mItems[index].mId = id;
        mItems[index].mNum += num;
        if (newest) {
            fn_804438E0(id);
        }
    } else {
        for (int i = 0; i < num; i++) {
            AddLostItem(id);
        }
        if (GameTask::instance_ != 0) {
            GameTask::instance_->fn_803750E4(161);
        }
    }
    if (success != 0) {
        *success = added;
    }
    if (GameTask::instance_ != 0) {
        if (id == 116) {
            GameTask::instance_->fn_803750E4(145);
        }
        if (id == 323) {
            GameTask::instance_->fn_803750E4(440);
        }
        if ((db::IsWeaponItemId(id) || db::IsArmorItemId(id)) && GameTask::instance_->mSceneNo >= 108000) {
            GameTask::instance_->fn_803750E4(328);
        }
        if (item->mUnkBC == 6 && item->mUnkB4 == 5) {
            GameTask::instance_->fn_803750E4(326);
        }
        if (db::IsWeaponItemId(id) && db::GetWeaponByItemId(id)->mUnkF0 != 0 &&
            GameTask::instance_->mSceneNo >= 108000) {
            GameTask::instance_->fn_803750E4(337);
        }
        if (db::IsArmorItemId(id)) {
            if ((db::GetArmorByItemId(id)->mCategory == 0 && db::GetArmorByItemId(id)->mUnkE0 >= 6) ||
                (db::GetArmorByItemId(id)->mCategory == 1 && db::GetArmorByItemId(id)->mUnkE0 >= 7)) {
                GameTask::instance_->fn_803750E4(431);
            }
        }
        if (db::IsWeaponItemId(id)) {
            const ArmsParam* weapon = db::GetWeaponByItemId(id);
            if ((weapon->mUnkC4[0].mUnk00 == 63 && weapon->mUnkC4[0].mUnk04 == 7) ||
                (weapon->mUnkC4[1].mUnk00 == 63 && weapon->mUnkC4[1].mUnk04 == 7) ||
                (weapon->mCategory == 0 && 399 <= weapon->mNumber && weapon->mNumber <= 405)) {
                GameTask::instance_->fn_803750E4(436);
            }
        }
    }
    return num;
}

int Inventory::fn_8044441C(int id, int num) {
    int index = fn_8021150C(id);
    if (index < 0 || ITEM_MAX <= index) {
        return 0;
    }
    ItemStruct& item = mItems[index];
    int result = item.mNum;
    if (result < num) {
        item.mNum = 0;
    } else {
        item.mNum = result - num;
        result = num;
    }
    if (lbl_8087F578 != 0 && fn_804A24C4(lbl_8087F578, id) && item.mNum <= 0) {
        fn_804A28F8(lbl_8087F578, id);
    }
    return result;
}

int Inventory::GetItemNum(int id) const {
    int index = fn_8021150C(id);
    if (index < 0 || ITEM_MAX <= index) {
        return -1;
    }
    return mItems[index].mNum;
}

int Inventory::fn_8044453C(int index) const {
    if (index < 0 || ITEM_MAX <= index) {
        return -1;
    }
    return mItems[index].mNum;
}

int Inventory::fn_80444564(int id) const {
    int num = GetItemNum(id);
    if (db::IsWeaponItemId(id)) {
        for (unsigned int i = 0; i < PARTY_MAX; i++) {
            const Equipment& equipment = instance_->mEquipment[i];
            for (int j = 0; j < 2; j++) {
                const ArmsParam* weapon = fn_80206B14(0, equipment.mWeapon[j].mNumber);
                if (i == 0 && j == 1) {
                    weapon = fn_80206B14(1, equipment.mWeapon[j].mNumber);
                }
                if (weapon != 0 && id == fn_80206BE4(weapon)) {
                    num++;
                }
            }
        }
    }
    if (db::IsArmorItemId(id)) {
        for (unsigned int i = 0; i < PARTY_MAX; i++) {
            const Equipment& equipment = instance_->mEquipment[i];
            for (int j = 0; j < 2; j++) {
                const EquipParam* armor = db::GetEquipParam(j, equipment.mArmor[j].mNumber);
                if (armor != 0 && id == db::GetItemIdByArmor(armor)) {
                    num++;
                }
            }
        }
    }
    return num;
}

int Inventory::fn_804446BC(int kind, int value) const {
    for (int i = 0; i < db::GetItemNum(); i++) {
        const db::Item* item = db::GetItemByIndex(i);
        if (item != 0 && item->mUnkBC == kind && item->mUnkC4 == value) {
            return item->mId;
        }
    }
    return 0;
}

Inventory::ItemStruct* Inventory::fn_80444744(int id) {
    ItemStruct* item = mItems;
    for (int i = 0; i < ITEM_MAX; item++, i++) {
        if (item->mId < 0) {
            break;
        }
        if (item->mId == id) {
            return item;
        }
    }
    return 0;
}

Inventory::ItemStruct* Inventory::GetItemStructForIndex(int index) {
    if (0 <= index && index < ITEM_MAX) {
        return &mItems[index];
    }
    return 0;
}

int Inventory::fn_80444828(int no) const {
    atn::static_string<8, char> name(fn_8020BD3C(no));
    for (int i = 0; i < db::GetItemNum(); i++) {
        const db::Item* item = db::GetItemByIndex(i);
        if (item != 0 && item->mUnk114 == name) {
            return item->mId;
        }
    }
    return 0;
}

int Inventory::fn_8044493C(int no) const {
    atn::static_string<8, char> name(fn_8020BD78(no));
    for (int i = 0; i < db::GetItemNum(); i++) {
        const db::Item* item = db::GetItemByIndex(i);
        if (item != 0 && item->mUnk114 == name) {
            return item->mId;
        }
    }
    return 0;
}

int Inventory::fn_80444A50(int no) const {
    atn::static_string<8, char> name(fn_8020BDAC(no));
    for (int i = 0; i < db::GetItemNum(); i++) {
        const db::Item* item = db::GetItemByIndex(i);
        if (item != 0 && item->mUnk114 == name) {
            return item->mId;
        }
    }
    return 0;
}

int Inventory::fn_80444B64(int id) const {
    return fn_80444BE8(db::GetItem(id));
}

// The number in the last column of item_param.csv is 100 times the row and the column, both from 1.
int Inventory::fn_80444BE8(const db::Item* item) const {
    int cell = 0;
    if (item == 0) {
        return 0;
    }
    if (item->mUnkBE > 0) {
        cell = (item->mUnkBE / 100 - 1) * 16 + (item->mUnkBE % 100 - 1);
    }
    return cell;
}

int Inventory::fn_80444C48() const {
    return 88;
}

atn::Vector4 Inventory::fn_80444C50(int cell) const {
    int x = cell % 16;
    int y = cell / 16;
    const float size = 1.0f / 16.0f;
    return atn::Vector4(x * size, y * size, (x + 1) * size, (y + 1) * size);
}

int Inventory::fn_80444CF8(wchar_t* text, int id, int num, int showName) {
    const db::Item* item = db::GetItem(id);
    if (item == 0 || text == 0 || lbl_8087F1E4 == 0 || item->mName == 0) {
        return 0;
    }
    if (db::IsWeaponItemId(item->mId)) {
        if (showName) {
            atn::swprintf(text, lbl_8087F1E4->GetText(321), item->mName);
        } else {
            const ArmsParam* weapon = db::GetWeaponByItemId(item->mId);
            if (weapon != 0) {
                const wchar_t* category = lbl_8087F1E4->GetText(weapon->mUnkB8 + 235);
                atn::swprintf(text, lbl_8087F1E4->GetText(234), category);
            }
        }
    } else if (db::IsArmorItemId(item->mId)) {
        atn::swprintf(text, lbl_8087F1E4->GetText(321), item->mName);
    } else if (item->mId == ITEM_MONEY || item->mId == ITEM_MONEY_2) {
        atn::swprintf(text, lbl_8087F1E4->GetText(323), num);
    } else if (num == 1) {
        atn::swprintf(text, lbl_8087F1E4->GetText(321), item->mName);
    } else {
        atn::swprintf(text, lbl_8087F1E4->GetText(322), item->mName, num);
    }
    return 1;
}

int Inventory::fn_80444EFC(const PlayerTask* player) {
    int level = 0;
    int chapter = 0;
    if (player == 0) {
        player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    }
    if (player != 0) {
        level = player->mStatus.mUnk28.mUnk78;
    } else if (GameTask::instance_ != 0 && GameTask::instance_->mChapter != 0) {
        level = GameTask::instance_->mChapter->mUnk58;
    } else if (instance_ != 0 && instance_->mUnkDB14 != 0 && instance_->mMapType == 2) {
        const ChapterTable* table = db::GetChapterTable(2, instance_->mMapNo);
        level = table != 0 ? table->mUnk58 : 0;
    }
    float rate = 1.0f;
    if (GameTask::instance_ != 0) {
        chapter = MIN(MAX(GameTask::instance_->mSceneNo, 0), 600000);
    } else if (instance_->mUnkDB14 != 0 && instance_->mMapType == 2) {
        const ChapterTable* table = db::GetChapterTable(2, instance_->mMapNo);
        if (table != 0) {
            chapter = MIN(MAX(table->mChapter, 0), 600000);
        }
    }
    if (chapter > 0) {
        rate *= sMoneyRate[chapter / 100000];
    }
    return rate * ((level * 3) * (8.0f + 8.0f * (rand() % 1001 / 1000.0f)));
}

int Inventory::fn_80448F9C(int id) const {
    int rate = 100;
    if (db::IsWeaponItemId(id)) {
        const ArmsParam* weapon = db::GetWeaponByItemId(id);
        if (GetItemFlag(id) == 1) {
            rate = sWeaponRateFlag1[weapon->mUnk118];
        } else {
            rate = sWeaponRate[weapon->mUnk118];
        }
        if (GameTask::instance_ != 0) {
            if (GameTask::instance_->GetGlobalFlag(138) == 1) {
                rate = 0;
            } else if (GameTask::instance_->GetGlobalFlag(138) >= 2) {
                rate = 100;
            }
        }
    }
    return rate;
}

unsigned int Inventory::fn_8044909C() const {
    unsigned int flags = 0;
    if ((GameTask::instance_ != 0 && GameTask::instance_->mUnk5694 != 0) || (mUnkDB14 != 0 && mUnkDB24 != 0)) {
        flags |= 6;
    }
    return flags;
}

// The name is descriptive.
static inline bool IsSummonType(int type) {
    return 8 <= type && type <= 10;
}

void Inventory::fn_804490E0(const db::Item* item, int no) {
    if (PlayerManager::instance_ == 0) {
        return;
    }
    int type = item->mUnkB4;
    int isSummon = IsSummonType(type);
    int kind = -1;
    if (type == 11) {
        kind = type;
    } else if (!isSummon) {
        kind = type;
    } else {
        switch (type) {
            case 9:
                kind = 10;
                break;
            case 8:
                kind = 28;
                break;
        }
    }
    PlayerTask* player = PlayerManager::instance_->fn_8054A340(no);
    CharaStatus* status = player != 0 ? &player->mStatus : &mStatus[no];
    status->fn_801342D0(item, kind);
    CalcBaseParam(status);
    if (GameTask::instance_ == 0 || !GameTask::instance_->fn_80375184()) {
        ResetHpMp(status);
    }
}

void Inventory::fn_80449A18(int a, int b, int c, int d, float e) {
    if (lbl_8087F610 == 0) {
        int first = 0;
        int second = 0;
        fn_804491F4(first, second, b, c, d, e);
        mUnk6014 += first;
        mUnk6018 += second;
        if (Config::instance_->mPlayer.mAddExpImmediately != 0) {
            fn_80449ABC(a, b);
        }
    }
}
