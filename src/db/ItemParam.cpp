#include "db/Item.h"

#include "GameTask.h"
#include "db/EquipParam.h"

#include <string.h>

// Reads /boot/item_param.csv (0x80210ACC) and its texts (0x80211244). The file name is descriptive.

// The last entries of the table are kept free for items made while the game runs (0x80212790).
enum { NUM_FREE_ITEMS = 0x100 };

extern "C" int fn_8021150C(int id);

namespace db {

static Item* sItems;
static int sItemNum;

const Item* GetItem(int id) {
    int index = fn_8021150C(id);
    if (index >= 0) {
        return &sItems[index];
    }
    return 0;
}

int GetItemNum() { return sItemNum; }

const Item* GetItemByIndex(int index) {
    if (index < 0 || sItemNum <= index) {
        return 0;
    }
    return &sItems[index];
}

}  // namespace db

extern "C" int fn_8021150C(int id) {
    for (int i = 0; i < db::sItemNum; i++) {
        if (id == db::sItems[i].mId) {
            return i;
        }
    }
    return -1;
}

namespace db {

Item::Item()
    : mUnkBC(1), mUnkBE(0), mUnkC0(0), mUnkC1(0), mUnkC2(0), mUnkC3(1), mUnkC4(0), mUnkC8(0) {
    mUnk130 = 0;
    mUnk134 = 0;
    mKind = 1;
    mType = 2;
    mUnk64 = 0;
    memset(mUnk11C, 0, sizeof(mUnk11C));
    memset(mUnk12C, 0, sizeof(mUnk12C));
}

}  // namespace db

extern "C" {

int fn_80211648(const db::Item* item) {
    if (item->mUnkBC == 0 || item->mUnkBC == 8) {
        return 0;
    }
    if (item->mId == 101) {
        return 0;
    }
    if (db::IsWeaponItemId(item->mId)) {
        if ((db::GetWeaponByItemId(item->mId)->mUnk12C & 2) == 2) {
            return 0;
        }
        if (item->mId == 100621 && GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(283) == 0) {
            return 0;
        }
    }
    if (db::IsArmorItemId(item->mId)) {
        int type = db::GetArmorByItemId(item->mId)->mUnkA8;
        if (type >= 8 && type <= 10) {
            return 0;
        }
    }
    return 1;
}

int fn_80211734(const db::Item* item) {
    if (item->mUnkBC == 0) {
        return 1;
    }
    return item->mId == 101;
}

int fn_8021175C(const db::Item* item) { return item->mId == 101; }

// Gives the entry of an item made while the game runs back.
void fn_80212714(db::Item* item) {
    if (item != 0) {
        if (db::IsWeaponItemId(item->mId)) {
            ArmsParam* weapon = db::GetWeaponByItemId(item->mId);
            weapon->mNumber = -1;
        } else if (db::IsArmorItemId(item->mId)) {
            EquipParam* armor = db::GetArmorByItemId(item->mId);
            armor->mNumber = -1;
        }
        item->mId = -1;
    }
}

// Gives all of them back.
void fn_80212790() {
    for (unsigned int i = 0; i < NUM_FREE_ITEMS; i++) {
        db::Item* item = &db::sItems[db::sItemNum - NUM_FREE_ITEMS + i];
        if (item->mId > 0) {
            fn_80212714(item);
        }
    }
}
}
