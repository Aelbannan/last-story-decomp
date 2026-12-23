#include "db/Item.h"

#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/File.h"
#include "atn/MemoryManager.h"
#include "atn/StringUtil.h"
#include "db/EquipParam.h"

// Reads /boot/item_param.csv (0x80210ACC) and its texts (0x80211244).

enum {
    // The last entries of the table are kept free for items made while the game runs (0x80212790).
    NUM_FREE_ITEMS = 0x100,
    // The same for weapons and armor.
    NUM_FREE_WEAPONS = 0x80,
    NUM_FREE_ARMORS = 0x80,
    // An upgrade adds this to the id of an item.
    UPGRADE_ITEM_ID = 1000000
};

static const char* const sItemMenus[] = {"menu", "batt", "bowg", "inst", "scri", "trap"};
static const char* const sItemUsers[] = {"all", "elza"};
static const char* const sTextFileName = "/boot/item_param_text_xx.u16";

extern "C" int fn_8021150C(int id);

namespace db {

static Item* sItems;
static int sItemNum;
static char* sItemBuffer;
static wchar_t* sItemText;

}  // namespace db

static wchar_t (*sUpgradeNames)[32];

// The names of the following two functions are descriptive.
static inline int FindItemMenu(const char* name) {
    for (int i = 0; i < 6; i++) {
        if (strcmp(name, sItemMenus[i]) == 0) {
            return i;
        }
    }
    return 0;
}

static inline int FindItemUser(const char* name) {
    for (int i = 0; i < 2; i++) {
        if (strcmp(name, sItemUsers[i]) == 0) {
            return i;
        }
    }
    return 0;
}

extern "C" void fn_80210ACC() {
    unsigned int size = 0;
    char* data = atn::FileReadBuffer("/boot/item_param.csv", size, false);
    atn::Csv csv(data, size);
    int version = 0;
    if (strcmp(csv.GetNextCell(), "Version") == 0) {
        version = atoi(csv.GetNextCell());
    }
    csv.NextLine();

    db::sItemNum = 0;
    int bufferSize = 0;
    int textSize = 0;
    while (csv.NextLine()) {
        if (strcmp(csv.GetNextCell(), "") != 0) {
            db::sItemNum++;
        }
    }
    db::sItemNum += NUM_FREE_ITEMS;
    db::sItems = (db::Item*)atn::MemoryManager::Instance()->AllocFromMem2(db::sItemNum * sizeof(db::Item), 0x20, MEMORY_TAG_1,
                                                                         "", "", 0, 0);
    db::sItemBuffer = new (MEMORY_TAG_1, "", "", 0) char[bufferSize];

    csv.SetData(data, size);
    int index = 0;
    csv.NextLine();
    bufferSize = 0;
    textSize = 0;
    while (csv.NextLine()) {
        db::Item& item = db::sItems[index];
        item.mKind = 1;
        item.fn_80219F84(csv, version, db::sItemBuffer, db::sItemText, bufferSize, textSize);
        item.mUnk03 = 100;
        item.mUnkBC = atoi(csv.GetNextCell());
        csv.GetNextCell();
        csv.GetNextCell();
        item.mUnkC4 = atoi(csv.GetNextCell());
        item.mUnkC8 = atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        atoi(csv.GetNextCell());
        item.mUnkC0 = FindItemMenu(csv.GetNextCell());
        item.mUnkC1 = FindItemUser(csv.GetNextCell());
        item.mUnkC2 = atoi(csv.GetNextCell());
        item.mUnkC3 = atoi(csv.GetNextCell());
        item.mUnkCC = csv.GetNextCell();
        if (item.mUnkCC == "0" || item.mUnkCC == "-1") {
            item.mUnkCC.clear();
        }
        item.mUnkDC = csv.GetNextCell();
        if (item.mUnkDC == "0" || item.mUnkDC == "-1") {
            item.mUnkDC.clear();
        }
        for (int i = 0; i < 2; i++) {
            item.mUnkEC[i].mUnk00 = atoi(csv.GetNextCell());
            item.mUnkEC[i].mUnk04 = atoi(csv.GetNextCell());
            item.mUnkEC[i].mUnk08 = atoi(csv.GetNextCell());
            item.mUnkEC[i].mUnk0C = atoi(csv.GetNextCell());
            item.mUnkEC[i].mUnk10 = atoi(csv.GetNextCell());
        }
        item.mDoping.mUnk00 = atoi(csv.GetNextCell());
        item.mDoping.mUnk04 = atn::atof(csv.GetNextCell());
        item.mUnk114 = csv.GetNextCell();
        item.mUnk130 = atoi(csv.GetNextCell());
        for (int i = 0; i < 4; i++) {
            item.mUnk11C[i] = atoi(csv.GetNextCell());
            item.mUnk12C[i] = atoi(csv.GetNextCell());
        }
        item.mUnk134 = atoi(csv.GetNextCell());
        item.mUnkBE = atoi(csv.GetNextCell());
        index++;
    }
    for (; index < db::sItemNum; index++) {
        db::Item& item = db::sItems[index];
        item.mKind = 1;
        item.mId = -1;
        item.mUnkBC = 10;
        item.mUnkCC.clear();
        item.mUnkDC.clear();
    }
    atn::FileFreeBuffer(data, false);
    fn_80211244();
}

extern "C" void fn_80211244() {
    if (db::sItems == 0) {
        return;
    }
    if (db::sItemText != 0) {
        delete[] db::sItemText;
        db::sItemText = 0;
    }
    unsigned int size = 0;
    char* data = atn::FileReadBuffer(sTextFileName, size, false);
    atn::CsvU csv((wchar_t*)data, size / 2);
    csv.NextLine();
    int bufferSize = 0;
    int textSize = 0;
    while (csv.NextLine()) {
        if (wcscmp(csv.GetNextCell(), L"") != 0) {
            db::SkillBase::fn_80219F1C(csv, bufferSize, textSize);
        }
    }
    db::sItemText = new (MEMORY_TAG_1, "", "", 0) wchar_t[textSize];

    csv.SetData((wchar_t*)data, size / 2);
    csv.NextLine();
    bufferSize = 0;
    textSize = 0;
    int index = 0;
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (*cell != 0 && *cell != L'#') {
            db::sItems[index].fn_8021A5F8(csv, 0, db::sItemBuffer, db::sItemText, bufferSize, textSize);
            index++;
        }
    }
    atn::FileFreeBuffer(data, false);
}

namespace db {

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
    mEffect.mUnk50 = 0;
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

const wchar_t* fn_80211770(int id, int index) {
    wchar_t* name;
    int plus;
    const db::Item* item = db::GetItem(id % UPGRADE_ITEM_ID);
    if (item == 0) {
        return 0;
    }
    int upgrade = id / UPGRADE_ITEM_ID;
    if (index < 0) {
        index = NUM_FREE_ITEMS;
    }
    if (sUpgradeNames == 0) {
        sUpgradeNames = new (MEMORY_TAG_1, "", "", 0) wchar_t[NUM_FREE_ITEMS + 1][32];
    }
    name = sUpgradeNames[index];
    wcscpy(name, item->mName);
    plus = 0;
    wchar_t* sign = wcschr(name, L'+');
    if (sign != 0) {
        plus = sign[1] - L'0';
        if (sign[2] >= L'0' && sign[2] <= L'9') {
            plus = plus * 10 + sign[2] - L'0';
        }
        *sign = 0;
    }
    wchar_t text[32];
    if (plus != 0) {
        atn::swprintf(text, L"%s+%d", name, plus + upgrade);
    } else {
        atn::swprintf(text, L"%s +%d", name, plus + upgrade);
    }
    wcscpy(name, text);
    return name;
}

int fn_80211940(const db::Item* item, int num) {
    for (unsigned int i = 0; i < NUM_FREE_ITEMS; i++) {
        const db::Item* result = db::GetItemByIndex(db::sItemNum - NUM_FREE_ITEMS + i);
        if (result->mId == item->mId + num * UPGRADE_ITEM_ID) {
            return result->mId;
        }
    }
    for (unsigned int i = 0; i < NUM_FREE_ITEMS; i++) {
        db::Item* result = (db::Item*)db::GetItemByIndex(db::sItemNum - NUM_FREE_ITEMS + i);
        if (result->mId < 0) {
            *result = *item;
            result->mId += num * UPGRADE_ITEM_ID;
            result->mName = fn_80211770(result->mId, i);
            result->mUnkC8 += num * 5000;
            if (db::IsWeaponItemId(result->mId)) {
                for (unsigned int j = 0; j < NUM_FREE_WEAPONS; j++) {
                    ArmsParam* weapon = db::GetArmsParamByIndex(db::GetArmsParamNumber() - NUM_FREE_WEAPONS + j);
                    const ArmsParam* source = db::GetWeaponByItemId(item->mId);
                    if (weapon->mNumber < 0 && source != 0) {
                        fn_80212840(weapon, source, num);
                        return result->mId;
                    }
                }
            } else if (db::IsArmorItemId(result->mId)) {
                for (unsigned int j = 0; j < NUM_FREE_ARMORS; j++) {
                    EquipParam* armor = db::GetEquipParamByIndex(db::GetEquipParamNumber() - NUM_FREE_ARMORS + j);
                    const EquipParam* source = db::GetArmorByItemId(item->mId);
                    if (armor->mNumber < 0 && source != 0) {
                        fn_80212C34(armor, source, num);
                        return result->mId;
                    }
                }
            }
            result->mId = -1;
            break;
        }
    }
    return 0;
}

int fn_802124B4(const db::Item* item, int num) {
    for (unsigned int i = 0; i < NUM_FREE_ITEMS; i++) {
        const db::Item* result = db::GetItemByIndex(db::sItemNum - NUM_FREE_ITEMS + i);
        if (result->mId == item->mId + num * UPGRADE_ITEM_ID) {
            return 1;
        }
    }
    for (unsigned int i = 0; i < NUM_FREE_ITEMS; i++) {
        const db::Item* result = db::GetItemByIndex(db::sItemNum - NUM_FREE_ITEMS + i);
        if (result->mId < 0) {
            if (db::IsWeaponItemId(item->mId)) {
                for (unsigned int j = 0; j < NUM_FREE_WEAPONS; j++) {
                    const ArmsParam* weapon = db::GetArmsParamByIndex(db::GetArmsParamNumber() - NUM_FREE_WEAPONS + j);
                    const ArmsParam* source = db::GetWeaponByItemId(item->mId);
                    if (weapon->mNumber < 0 && source != 0) {
                        return 1;
                    }
                }
            } else if (db::IsArmorItemId(item->mId)) {
                for (unsigned int j = 0; j < NUM_FREE_ARMORS; j++) {
                    const EquipParam* armor =
                        db::GetEquipParamByIndex(db::GetEquipParamNumber() - NUM_FREE_ARMORS + j);
                    const EquipParam* source = db::GetArmorByItemId(item->mId);
                    if (armor->mNumber < 0 && source != 0) {
                        return 1;
                    }
                }
            }
            return 0;
        }
    }
    return 0;
}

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
    db::Item* item;
    for (unsigned int i = 0; i < NUM_FREE_ITEMS; i++) {
        item = &db::sItems[db::sItemNum - NUM_FREE_ITEMS + i];
        if (item->mId > 0) {
            fn_80212714(item);
        }
    }
}

void fn_80212840(ArmsParam* result, const ArmsParam* weapon, int num) {
    const ArmsParam* source = fn_80206B14(weapon->mCategory, weapon->mNumber % 1000);
    num += weapon->mNumber / 1000;
    *result = *source;
    result->mNumber = source->mNumber + num * 1000;
    // The first upgrades give the most.
    int points = MIN(num, 15) * 200 + MIN(MAX(0, num - 15), 15) * 100 +
                 MIN(MAX(0, num - 30), 20) * 50 + MAX(0, num - 50) * 20;
    float sum = source->mUnk00 + source->mUnk04;
    if (sum > 0.001f) {
        float rate = source->mUnk00 / sum;
        result->mUnk00 += points * rate;
        result->mUnk04 += points * (1.0f - rate);
    }
}

void fn_80212C34(EquipParam* result, const EquipParam* armor, int num) {
    const EquipParam* source = db::GetEquipParam(armor->mCategory, armor->mNumber % 1000);
    num += armor->mNumber / 1000;
    *result = *source;
    result->mNumber = source->mNumber + num * 1000;
    int points = num * 30;
    if (db::IsArmorDress(source)) {
        points += num * 30;
    }
    float sum = source->mUnk08 + source->mUnk0C;
    if (sum > 0.001f) {
        float rate = source->mUnk08 / sum;
        result->mUnk08 += points * rate;
        result->mUnk0C += points * (1.0f - rate);
    }
}
}
