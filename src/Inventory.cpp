#include "Inventory.h"

#include <algorithm>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "Config.h"
#include "GameTask.h"
#include "MP/Manager2.h"
#include "GameTextList.h"
#include "MapTask.h"
#include "MarketTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/MapTable.h"
#include "db/TreasureTable.h"

struct SkillOption;

// The start items and the numbers for 0x80445130; 0x80210AC4 returns the only one. The names are descriptive.
struct InventoryParam {
    struct StartItem {
        int mId;   // +0x00
        int mNum;  // +0x04
    };

    StartItem mStartItems[32];  // +0x000
    int mKindRate[10];          // +0x100, by db::Item::mUnkBC
    float mWeaponRate;          // +0x128, in percent, like the next two
    float mItemRate;            // +0x12C
    float mItemRate2;           // +0x130
};

extern "C" {
const InventoryParam* fn_80210AC4();
const int* fn_8020C000(int no);  // eight numbers for a member of the party
int fn_80213B78(int id, int mapType, int mapNo, int subNo);
int fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                unsigned int flags, const SkillOption* option, int, int);
extern const SkillOption lbl_807C6B90;  // default options
int fn_8013354C(CharaStatus* status, int exp, CharaStatusBase::Unk1A8* growth);
int fn_803752F4(GameTask* game, const char* mapName);
int fn_803754F0(GameTask* game);
int fn_80375B78(GameTask* game, int a);
int fn_80375D0C(GameTask* game);  // a level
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
enum { ITEM_MONEY = 10004, ITEM_MONEY_2 = 10009, REWARD_MAX = 99999, MONEY_MAX = 999999 };
// Number of items in a treasure box. There is a loop over it: 0x80444020 loads its constants before the only turn.
enum { TREASURE_ITEM_NUM = 1 };

// Chance in percent to get a weapon, by ArmsParam::mUnk118.
static const int sWeaponRate[5] = {0, 0, 100, 100, 100};
// The same for an ItemStruct with flag 1.
static const int sWeaponRateFlag1[5] = {0, 100, 100, 100, 100};
// Numbers of the armor (two) and of the weapons (two) at the start.
static const int sStartEquipment[Inventory::PARTY_MAX][4] = {
    {0, 0, 301, 581},  {0, 0, 511, -1}, {20, 20, 301, -1},   {20, 20, 308, 308},
    {0, 0, 511, -1},   {0, 0, 511, -1}, {100, 100, 511, -1},
};
// The same with Config::mUnk194.
static const int sStartEquipmentDebug[Inventory::PARTY_MAX][4] = {
    {0, 0, 658, 581},  {0, 0, 511, -1}, {21, 21, 301, -1},   {20, 20, 308, 406},
    {0, 0, 511, -1},   {0, 0, 511, -1}, {100, 100, 511, -1},
};
// Money by chapter.
static const float sMoneyRate[7] = {1.0f, 1.0f, 1.1f, 1.5f, 2.0f, 3.0f, 3.0f};

void Inventory::fn_80442F10() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_3, "", "", 0) Inventory;
    }
}

void Inventory::fn_80442F68() {
    if (instance_ != 0) {
        delete instance_;
        instance_ = 0;
    }
}

Inventory::Inventory()
    : mUnkDB08(1), mUnkDB0C(1), mUnkDB10(1), mUnkDB14(0), mMapType(-1), mMapNo(-1), mUnkDB20(-1), mUnkDB24(0),
      mUnkDB28(0), mUnkDFC0(0) {
    mMoney = 1000;
    memset(mUnk6004, 0, sizeof(mUnk6004));
    memset(mUnk600C, 0, sizeof(mUnk600C));
    mUnk601C.clear();
    mUnk6014 = 0;
    mUnk6018 = 0;
    for (int i = 0; i < 19; i++) {
        mUnk64A0[i] = i;
    }
    for (int i = 0; i < ITEM_MAX; i++) {
        const db::Item* item = db::GetItemByIndex(i);
        if (item != 0) {
            mItems[i].mId = item->mId;
            mItems[i].mNum = 0;
            mItems[i].mOrder = i;
        } else {
            mItems[i].mId = -1;
            mItems[i].mNum = 0;
            mItems[i].mOrder = 0;
        }
    }

    const InventoryParam* param = fn_80210AC4();
    if (param != 0) {
        for (int i = 0; i < 32; i++) {
            if (param->mStartItems[i].mId > 0) {
                fn_804439FC(param->mStartItems[i].mId, param->mStartItems[i].mNum, 1, 0, 0, 1, 1);
            }
        }
        if (Config::instance_->mUnk194 != 0) {
            fn_804439FC(100313, 1, 1, 0, 0, 1, 1);
            fn_804439FC(100320, 1, 1, 0, 0, 1, 1);
            fn_804439FC(100665, 1, 1, 0, 0, 1, 1);
            fn_804439FC(200061, 1, 1, 0, 0, 1, 1);
            fn_804439FC(201061, 1, 1, 0, 0, 1, 1);
            fn_804439FC(450, 1, 1, 0, 0, 1, 1);
            fn_804439FC(451, 1, 1, 0, 0, 1, 1);
        }
    }

    const int(*equipment)[4] = Config::instance_->mUnk194 != 0 ? sStartEquipmentDebug : sStartEquipment;
    for (int i = 0; i < PARTY_MAX; i++) {
        for (int j = 0; j < 4; j++) {
            mEquipment[i].mArmor[j].mNumber = equipment[i][j % 2];
            mEquipment[i].mArmor[j].mUnk04 = i * 4 + j;
            if (j < 2) {
                mEquipment[i].mWeapon[j].mNumber = equipment[i][j + 2];
                mEquipment[i].mWeapon[j].mUnk04 = -1;
            } else {
                mEquipment[i].mWeapon[j].mNumber = -1;
                mEquipment[i].mWeapon[j].mUnk04 = -1;
            }
        }
    }

    for (int i = 0; i < PARTY_MAX; i++) {
        const int* numbers = fn_8020C000(i);
        if (numbers != 0) {
            for (int j = 0; j < 8; j++) {
                mUnkD940[i].mUnk00[j] = numbers[j];
            }
        }
    }
    for (int i = 0; i < PARTY_MAX; i++) {
        const int* numbers = fn_8020C000(i);
        if (numbers != 0) {
            for (int j = 0; j < 8; j++) {
                mUnkD380[i].mUnk00[j] = numbers[j];
                int index = fn_8021150C(fn_80444828(numbers[j]));
                if (0 <= index && index < ITEM_MAX) {
                    mItems[index].mNum = 1;
                }
            }
        }
    }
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

int Inventory::fn_80444020(int treasureId, int showMessage, int index, const PlayerTask* player, int force,
                           int* itemId, int* num, int* success) {
    const TreasureTable* table = db::GetTreasureTable(treasureId);
    if (table == 0) {
        return 0;
    }
    int no = index < 0 ? fn_8021E5A4(table, instance_ != 0 ? instance_->fn_8044909C() : 0) : index;
    if (no >= 0) {
        for (int i = 0; i < TREASURE_ITEM_NUM; i++) {
            const TreasureItem& treasure = table->mItems[no];
            const db::Item* item = db::GetItem(treasure.mItemId);
            if (item == 0) {
                fn_804439FC(1, 1, 1, 0, 0, 1, 1);
            } else {
                int id = treasure.mItemId;
                int itemNum = treasure.mUnk04;
                if (item->mUnkC0 == 3 || (item->mUnkAC & 0x100) == 0x100) {
                    // A trap: its skill hits the first player.
                    PlayerTask* target = PlayerManager::instance_->GetHead();
                    const db::Skill* skill = item->mUnkC4 > 0 ? db::GetSkill(item->mUnkC4) : 0;
                    if (target != 0 && skill != 0) {
                        DamageResult result;
                        fn_8003EA3C(&result, skill, target, target, 0, &lbl_807C6B90, 0, 0);
                        BattleTask* battle = BattleTask::instance_;
                        if (battle != 0 && (skill->mUnkAC & 0x80000) != 0x80000 &&
                            (lbl_8087F610 == 0 || (skill->mId != 6004 && skill->mId != 20428))) {
                            battle->fn_80108C10(result, target->vfunc41(), target, target, 0, 0);
                        }
                    }
                    if (itemId != 0) {
                        *itemId = id;
                    }
                    if (num != 0) {
                        *num = itemNum;
                    }
                    if (success != 0) {
                        *success = 1;
                    }
                } else {
                    fn_80445130(id, itemNum, 0);
                    if (id != ITEM_MONEY && id != ITEM_MONEY_2) {
                        int added = 1;
                        instance_->fn_804439FC(id, itemNum, force, 1, &added, 1, 1);
                        if (showMessage) {
                            if (db::IsWeaponItemId(id) && !added) {
                                BattleTask::instance_->fn_801092C8(2, 0, id, itemNum);
                            } else if (item->mUnkBC != 6) {
                                BattleTask::instance_->fn_801092C8(1, 0, id, itemNum);
                            }
                        }
                        if (itemId != 0) {
                            *itemId = id;
                        }
                        if (num != 0) {
                            *num = itemNum;
                        }
                        if (success != 0) {
                            *success = added;
                        }
                    } else {
                        int money = itemNum;
                        if (id == ITEM_MONEY) {
                            money = fn_80444EFC(player);
                        }
                        instance_->fn_8044D678(money);
                        if (showMessage) {
                            BattleTask::instance_->fn_801092C8(3, 0, money, 0);
                        }
                        if (itemId != 0) {
                            *itemId = id;
                        }
                        if (num != 0) {
                            *num = money;
                        }
                        if (success != 0) {
                            *success = 1;
                        }
                    }
                }
            }
        }
        return 1;
    }
    return 0;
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
    float size = 1.0f / 16;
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

// Calls 0x80213B78 with the map that is loaded, or without a GameTask with the one that is set in the Inventory.
// The name is descriptive.
static inline int IsUnkItem(int id) {
    int mapType = -1;
    int mapNo = -1;
    int subNo = -1;
    if (GameTask::instance_ != 0) {
        if (GameTask::instance_->GetCurrentMap() != 0) {
            MapTask* map = GameTask::instance_->GetCurrentMap();
            mapType = map->GetMapType();
            mapNo = map->GetMapId();
            subNo = map->GetMapSubId();
        }
    } else if (Inventory::instance_ != 0 && Inventory::instance_->mUnkDB14 != 0) {
        mapType = Inventory::instance_->mMapType;
        mapNo = Inventory::instance_->mMapNo;
        subNo = Inventory::instance_->mUnkDB20;
    }
    return fn_80213B78(id, mapType, mapNo, subNo);
}

// 0 to 100. The name is descriptive.
static inline float RandomPercent() {
    return 100.0f * (rand() % 1001 / 1000.0f);
}

int Inventory::fn_80445130(int& id, int& num, int a) {
    CandidateList list;
    int sum = 0;
    const InventoryParam* param = fn_80210AC4();
    int isUnk = 0;
    int unkNum = 0;
    int found = 1;
    switch (id) {
        case 10001:
        case 10005:
        case 10008:
        case 10010: {
            if (!fn_80445F44(list, id, num, a)) {
                break;
            }
            for (unsigned int i = 0; i < list.size(); i++) {
                if (IsUnkItem(list[i].mId)) {
                    unkNum++;
                }
            }
            float rate = param->mWeaponRate;
            if (id == 10010) {
                rate *= 5.0f;
            }
            if (rate > RandomPercent()) {
                isUnk = 1;
            }
            if (isUnk) {
                if (unkNum > 0) {
                    for (Candidate* it = list.begin(); it != list.end();) {
                        if (!IsUnkItem(it->mId)) {
                            list.erase(it);
                        } else {
                            ++it;
                        }
                    }
                }
            } else {
                for (Candidate* it = list.begin(); it != list.end();) {
                    if (IsUnkItem(it->mId)) {
                        list.erase(it);
                    } else {
                        ++it;
                    }
                }
            }
            for (unsigned int i = 0; i < list.size(); i++) {
                sum += list[i].mRate;
            }
            break;
        }
        case 10002:
        case 10006:
            if (fn_80445F44(list, id, num, a)) {
                for (unsigned int i = 0; i < list.size(); i++) {
                    sum += list[i].mRate;
                }
            }
            break;
        case 10003:
        case 10007: {
            if (!fn_80445F44(list, id, num, a)) {
                break;
            }
            for (unsigned int i = 0; i < list.size(); i++) {
                if (IsUnkItem(list[i].mId)) {
                    unkNum++;
                }
            }
            float rate = param->mItemRate;
            if (id == 10007) {
                rate = param->mItemRate2;
            }
            if (rate > RandomPercent()) {
                isUnk = 1;
            }
            if (isUnk) {
                if (unkNum > 0) {
                    for (Candidate* it = list.begin(); it != list.end();) {
                        if (!IsUnkItem(it->mId)) {
                            list.erase(it);
                        } else {
                            ++it;
                        }
                    }
                }
            } else {
                for (Candidate* it = list.begin(); it != list.end();) {
                    if (IsUnkItem(it->mId)) {
                        list.erase(it);
                    } else {
                        ++it;
                    }
                }
            }

            // The items of one kind share the rate of the kind.
            int kindNum[10];
            memset(kindNum, 0, sizeof(kindNum));
            for (unsigned int i = 0; i < list.size(); i++) {
                const db::Item* item = static_cast<const db::Item*>(list[i].mParam);
                bool isUnkItem = IsUnkItem(item->mId);
                kindNum[item->mUnkBC]++;
            }
            int kindRate[10];
            if (id == 10003) {
                memset(kindRate, 0, sizeof(kindRate));
                for (int i = 0; i < 10; i++) {
                    if (kindNum[i] > 0) {
                        kindRate[i] = param->mKindRate[i] * 100 / kindNum[i];
                    }
                }
            } else {
                for (int i = 0; i < 10; i++) {
                    kindRate[i] = 10;
                }
            }
            for (unsigned int i = 0; i < list.size(); i++) {
                Candidate& candidate = list[i];
                candidate.mRate = kindRate[db::GetItem(candidate.mId)->mUnkBC];
                sum += candidate.mRate;
            }
            break;
        }
        case ITEM_MONEY:
            if (fn_80445F44(list, id, num, a)) {
                for (unsigned int i = 0; i < list.size(); i++) {
                    sum += list[i].mRate;
                }
            }
            break;
        default:
            found = 0;
            break;
    }

    if (found) {
        if (sum > 0) {
            int value = rand() % sum;
            for (unsigned int i = 0; i < list.size(); i++) {
                const Candidate& candidate = list[i];
                if (value < candidate.mRate) {
                    id = candidate.mId;
                    num = candidate.mNum;
                    break;
                }
                value -= candidate.mRate;
            }
        } else {
            id = ITEM_MONEY;
            num = fn_80444EFC(0);
        }
    }
    if (mUnkDB0C != 0 &&
        ((GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(283) > 0) ||
         (mUnkDB14 != 0 && mUnkDB28 > 0)) &&
        (id == 311 || id == 312)) {
        id = 313;
    }
    return found;
}

// The names are descriptive.
static inline void AddCandidate(Inventory::CandidateList& list, int id, short num, const void* param) {
    if (!list.full()) {
        list.push_back(Inventory::Candidate(id, num, 10, param));
    }
}

static inline void AddItemCandidate(Inventory::CandidateList& list, int id, short num) {
    AddCandidate(list, id, num, db::GetItem(id));
}

static inline void AddItemCandidate(Inventory::CandidateList& list, const db::Item* item) {
    int id = item->mId;
    short num = 1;
    if (item->mUnkC3 > 0) {
        num = item->mUnkC3;
    }
    AddCandidate(list, id, num, item);
}

// Is it armor for the upper or the lower part of the body? The name is descriptive.
static inline int IsBodyArmor(const EquipParam* armor) {
    if (armor == 0) {
        return 0;
    }
    if (armor->mCategory != 0 && armor->mCategory != 1) {
        return 0;
    }
    return 1;
}

// Orders of the candidates, the best one first. The names are descriptive.
struct CompareWeapon {
    bool operator()(const Inventory::Candidate& a, const Inventory::Candidate& b) const {
        const ArmsParam* weaponA = static_cast<const ArmsParam*>(a.mParam);
        const ArmsParam* weaponB = static_cast<const ArmsParam*>(b.mParam);
        if (weaponA->mUnkEC != weaponB->mUnkEC) {
            return weaponA->mUnkEC > weaponB->mUnkEC;
        }
        if (weaponA->mNumber != weaponB->mNumber) {
            return weaponA->mNumber < weaponB->mNumber;
        }
        return weaponA < weaponB;
    }
};

struct CompareArmor {
    bool operator()(const Inventory::Candidate& a, const Inventory::Candidate& b) const {
        const EquipParam* armorA = static_cast<const EquipParam*>(a.mParam);
        const EquipParam* armorB = static_cast<const EquipParam*>(b.mParam);
        if (armorA->mUnkBC != armorB->mUnkBC) {
            return armorA->mUnkBC > armorB->mUnkBC;
        }
        if (armorA->mNumber != armorB->mNumber) {
            return armorA->mNumber < armorB->mNumber;
        }
        return armorA < armorB;
    }
};

int Inventory::fn_80445F44(CandidateList& list, int id, int num, int a) {
    switch (id) {
        case 10001:
        case 10005:
        case 10008:
        case 10010: {
            int weaponNum = db::GetArmsParamNumber();
            for (int i = 0; i < weaponNum; i++) {
                const ArmsParam* weapon = db::GetArmsParamByIndex(i);
                if (!fn_80448B80(weapon->mUnkF4.c_str(), weapon->mUnk104.c_str())) {
                    continue;
                }
                if (IsUnkItem(fn_80206BE4(weapon)) &&
                    !(weapon->mCategory == 0 && 617 <= weapon->mNumber && weapon->mNumber <= 620)) {
                    int ownedNum = fn_80444564(fn_80206BE4(weapon));
                    int limit = 2;
                    if (weapon->mCategory == 0 && 434 <= weapon->mNumber && weapon->mNumber <= 461) {
                        limit = 1;
                    }
                    if (ownedNum >= limit && GameTask::instance_ != 0 && GameTask::instance_->mUnk5694 == 0 &&
                        GameTask::instance_->GetGlobalFlag(283) <= 0) {
                        continue;
                    }
                }
                AddCandidate(list, fn_80206BE4(weapon), 1, weapon);
            }
            if (id == 10008) {
                int upgradeNum = 0;
                for (unsigned int i = 0; i < list.size(); i++) {
                    if (static_cast<const ArmsParam*>(list[i].mParam)->mUnk128 > 0) {
                        upgradeNum++;
                    }
                }
                if (upgradeNum > 0) {
                    for (Candidate* it = list.begin(); it != list.end();) {
                        if (static_cast<const ArmsParam*>(it->mParam)->mUnk128 <= 0) {
                            list.erase(it);
                        } else {
                            ++it;
                        }
                    }
                }
            }
            if (id == 10005) {
                // Only the better half.
                std::sort(list.begin(), list.end(), CompareWeapon());
                unsigned int removeNum = list.size() / 2;
                for (unsigned int i = 0; i < removeNum; i++) {
                    list.pop_back();
                }
            }
            if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(213) > 0) {
                // Only the other half.
                std::sort(list.begin(), list.end(), CompareWeapon());
                unsigned int removeNum = list.size() / 2;
                for (unsigned int i = 0; i < removeNum; i++) {
                    list.erase(list.begin());
                }
            }
            break;
        }
        case 10002:
        case 10006: {
            int armorNum = db::GetEquipParamNumber();
            for (int i = 0; i < armorNum; i++) {
                const EquipParam* armor = db::GetEquipParamByIndex(i);
                if (IsBodyArmor(armor) && fn_80448B80(armor->mUnkC0.c_str(), armor->mUnkD0.c_str())) {
                    AddCandidate(list, db::GetItemIdByArmor(armor), 1, armor);
                }
            }
            if (id == 10006) {
                std::sort(list.begin(), list.end(), CompareArmor());
                unsigned int removeNum = list.size() / 2;
                for (unsigned int i = 0; i < removeNum; i++) {
                    list.pop_back();
                }
            }
            if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(213) > 0) {
                std::sort(list.begin(), list.end(), CompareArmor());
                unsigned int removeNum = list.size() / 2;
                for (unsigned int i = 0; i < removeNum; i++) {
                    list.erase(list.begin());
                }
            }
            break;
        }
        case 10003:
        case 10007: {
            int itemNum = db::GetItemNum();
            for (int i = 0; i < itemNum; i++) {
                const db::Item* item = db::GetItemByIndex(i);
                if (id == 10003) {
                    if (item->mUnkBC == 6 || item->mUnkBC == 9) {
                        continue;
                    }
                } else if (mUnkDB10 == 0 || item->mUnkBC != 6 || item->mUnkB4 > 7) {
                    continue;
                }
                if (fn_80448B80(item->mUnkCC.c_str(), item->mUnkDC.c_str())) {
                    AddItemCandidate(list, item);
                }
            }
            break;
        }
        case ITEM_MONEY:
            if (db::GetItem(id) != 0) {
                for (int i = 0; i < 5; i++) {
                    AddItemCandidate(list, id, fn_80444EFC(0));
                }
            } else {
                return 0;
            }
            break;
        default:
            if (db::GetItem(id) != 0) {
                AddItemCandidate(list, id, num);
            } else {
                return 0;
            }
            break;
    }

    if ((id >= 10001 && id <= 10008) || id == 10010) {
        if ((GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(283) > 0) ||
           (mUnkDB14 != 0 && mUnkDB28 > 0)) {
            if (a != 0 || id == 10003 || id == 10007) {
                const db::Item* item = db::GetItem(323);
                if (item != 0) {
                    AddItemCandidate(list, item);
                }
            }
        }
    }
    return 1;
}

int Inventory::fn_80448B80(const char* from, const char* to) {
    if (from == 0 || *from == 0) {
        return 0;
    }
    if (to == 0 || *to == 0) {
        return 0;
    }

    MapTask* map = GameTask::instance_ != 0 ? GameTask::instance_->GetCurrentMap() : 0;
    int mapType = map != 0 ? map->GetMapType() : -1;
    int mapNo = map != 0 ? map->GetMapId() : 0;
    int subNo = map != 0 ? map->GetMapSubId() : 0;
    if (mapType == 2 && mapNo == 9) {
        if (subNo == 12) {
            subNo = 2;
        }
        if (subNo == 15) {
            subNo = 5;
        }
        if (subNo == 16) {
            subNo = 6;
        }
    }
    if (mapType != 2 || mapNo == 999) {
        if (mUnkDB14 == 0) {
            return 1;
        }
        mapType = mMapType;
        mapNo = mMapNo;
        subNo = mUnkDB20;
    }

    int result = 0;
    if (strcmp(from, "any") == 0) {
        result = 1;
    } else if (strncmp(from, "dg", 2) == 0) {
        int fromNo = atoi(from + 2);
        if (fromNo == mapNo) {
            if (strlen(from) >= 6) {
                int fromSubNo = atoi(from + 6);
                if (fromSubNo == subNo) {
                    result = 1;
                } else {
                    result = 0;
                }
            } else {
                result = 1;
            }
        }
    }
    if (!result) {
        if (strcmp(to, "any") == 0) {
            if (GameTask::instance_ != 0 && fn_803752F4(GameTask::instance_, from)) {
                result = 1;
            } else if (mUnkDB14 != 0 && strncmp(from, "dg", 2) == 0 && mMapType == 2) {
                const ChapterTable* fromTable = db::GetChapterTable(2, atoi(from + 2));
                const ChapterTable* table = db::GetChapterTable(2, mMapNo);
                result = fromTable <= table;
            }
        } else if (strncmp(from, "dg", 2) == 0 && strncmp(to, "to_dg", 5) == 0) {
            int fromNo = atoi(from + 2);
            int fromSubNo = 0;
            if (strlen(from) >= 6) {
                fromSubNo = atoi(from + 6);
            }
            int toNo = atoi(to + 5);
            int toSubNo = 0;
            if (strlen(to) >= 9) {
                toSubNo = atoi(to + 9);
            }
            int isInside = 0;
            for (int i = 0; i < db::GetChapterTableSize(); i++) {
                const ChapterTable* table = db::GetChapterTableByIndex(i);
                if (table->mMapType == 2 && table->mMapNo == fromNo && (fromSubNo <= 0 || table->mSubNo == fromSubNo)) {
                    isInside = 1;
                    continue;
                }
                if (isInside && table->mMapType == mapType && table->mMapNo == mapNo &&
                    (table->mSubNo <= 0 || table->mSubNo == subNo)) {
                    result = 1;
                    break;
                }
                if (table->mMapType == 2 && table->mMapNo == toNo && (toSubNo <= 0 || table->mSubNo == toSubNo)) {
                    break;
                }
            }
        } else if (strncmp(to, "dg", 2) == 0) {
            int toNo = atoi(to + 2);
            if (toNo == mapNo) {
                if (strlen(to) >= 6) {
                    int toSubNo = atoi(to + 6);
                    if (toSubNo == subNo) {
                        result = 1;
                    } else {
                        result = 0;
                    }
                } else {
                    result = 1;
                }
            }
        }
    }
    return result;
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

void Inventory::fn_804491F4(int& first, int& second, int level, int num, int base, float rate) {
    if (GameTask::instance_ != 0 && !fn_803754F0(GameTask::instance_)) {
        level -= fn_80375B78(GameTask::instance_, 0);
        level = MAX(1, level);
    }
    if (1.0f < rate && rate <= 3.5f && GameTask::instance_ != 0) {
        int gameLevel = fn_80375D0C(GameTask::instance_);
        if (level > gameLevel) {
            rate = MAX(1.1f, rate + (gameLevel - level));
        }
    }
    first = 60.0f * (float)pow((float)MIN(69, MAX(1, level - 1)), 1.8f) / 10.0f;
    first += base;
    second = 0.25f * (first * num);
    first *= rate;
    second *= rate;
    first = MIN(first, REWARD_MAX);
    second = MIN(second, REWARD_MAX);
}

void Inventory::fn_80449448(int& first, int& second, int playerLevel, int level) {
    if (Config::instance_->mPlayer.mUnk40 == 0) {
        return;
    }
    if (playerLevel <= level) {
        if (Config::instance_->mCurrentLevel == 3) {
            first *= MAX(1.0f, MIN(3.0f, 0.1f * (level - playerLevel)));
            second *= MAX(1.0f, MIN(3.0f, 0.1f * (level - playerLevel)));
        } else {
            first *= MAX(0.1f, MIN(100.0f, 0.75f * (level - playerLevel) + 1.0f));
            second *= MAX(0.1f, MIN(100.0f, 0.75f * (level - playerLevel) + 1.0f));
        }
    } else {
        int isUnk = GameTask::instance_ != 0 ? GameTask::instance_->GetGlobalFlag(291) == 0 : 1;
        if (isUnk || playerLevel - level > 10) {
            first *= MAX(0.05f, MIN(100.0f, 0.18f * (level - playerLevel) + 1.0f));
            second *= MAX(0.05f, MIN(100.0f, 0.18f * (level - playerLevel) + 1.0f));
        }
    }
    first = MAX(1, MIN(first, REWARD_MAX));
    second = MAX(0, MIN(second, REWARD_MAX - first));
}

void Inventory::fn_80449A18(const CharaTask* attacker, int level, int num, int base, float rate) {
    if (lbl_8087F610 == 0) {
        int first = 0;
        int second = 0;
        fn_804491F4(first, second, level, num, base, rate);
        mUnk6014 += first;
        mUnk6018 += second;
        if (Config::instance_->mPlayer.mAddExpImmediately != 0) {
            fn_80449ABC(attacker, level);
        }
    }
}

// Orders the members by the number of the player character, all others at the end. The name is descriptive.
struct CompareMember {
    bool operator()(const Inventory::Unk6020& a, const Inventory::Unk6020& b) const {
        int typeA = db::GetPlayerTypeFromCharaId(a.mPlayer->mCharaId);
        int typeB = db::GetPlayerTypeFromCharaId(b.mPlayer->mCharaId);
        if (typeA < 0 && typeB >= 0) {
            return false;
        }
        if (typeA >= 0 && typeB < 0) {
            return true;
        }
        if (typeA < 0 && typeB < 0) {
            return a.mPlayer->mCharaId < b.mPlayer->mCharaId;
        }
        return typeA < typeB;
    }
};

void Inventory::fn_80449ABC(const CharaTask* attacker, int level) {
    atn::static_vector<Unk6020, 8> members;
    members.clear();
    Unk6020 member;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (player->IsUnkA() && !player->IsUnkJ() && player->mUnkC54 != 0 && player->fn_8016E484() &&
            !members.full()) {
            member.mPlayer = player;
            members.push_back(member);
        }
    }

    int first = mUnk6014;
    int second = mUnk6018;
    if (!members.empty()) {
        for (unsigned int i = 0; i < members.size(); i++) {
            members[i].mUnk80 = first;
            members[i].mUnk84 = second;
            if (Config::instance_->mPlayer.mExpKillBounus != 0 && members[i].mPlayer == attacker) {
                members[i].mUnk80 = 1.2f * members[i].mUnk80;
                members[i].mUnk84 = 1.2f * members[i].mUnk84;
            }
        }
    }

    int gameLevel = fn_80375D0C(GameTask::instance_);
    if (level > gameLevel && Config::instance_->mCurrentLevel == 3) {
        gameLevel = level;
    }
    for (unsigned int i = 0; i < members.size(); i++) {
        fn_80449448(members[i].mUnk80, members[i].mUnk84, members[i].mPlayer->mStatus.mUnk28.mUnk78, gameLevel);
        members[i].mUnk88 = members[i].mUnk80 + members[i].mUnk84;
        members[i].mUnk8C = fn_8013354C(&members[i].mPlayer->mStatus, members[i].mUnk88, &members[i].mGrowth);
    }

    unsigned int memberNum = mUnk601C.size();
    for (unsigned int i = 0; i < members.size(); i++) {
        Unk6020* total = 0;
        for (unsigned int j = 0; j < mUnk601C.size(); j++) {
            if (mUnk601C[j].mPlayer == members[i].mPlayer) {
                total = &mUnk601C[j];
                break;
            }
        }
        if (total == 0 && !mUnk601C.full()) {
            Unk6020 newMember;
            newMember.mPlayer = members[i].mPlayer;
            mUnk601C.push_back(newMember);
            total = &mUnk601C[mUnk601C.size() - 1];
        }
        if (total != 0) {
            total->mUnk80 += members[i].mUnk80;
            total->mUnk84 += members[i].mUnk84;
            total->mUnk88 += members[i].mUnk88;
            total->mUnk8C += members[i].mUnk8C;
            total->mGrowth += members[i].mGrowth;
        }
    }
    if (memberNum != mUnk601C.size()) {
        std::sort(mUnk601C.begin(), mUnk601C.end(), CompareMember());
    }
    mUnk600C[0] += mUnk6014;
    mUnk600C[1] += mUnk6018;
    mUnk6014 = 0;
    mUnk6018 = 0;
}

void Inventory::fn_8044D028() {
    mUnk601C.clear();
}

Inventory::Unk8450::Unk00C* Inventory::fn_8044D034(int index) {
    if (index < 0 || 28 <= index) {
        return 0;
    }
    return &mUnk8450[index].mUnk00C;
}

void Inventory::fn_8044D060(int slot, int number, int a, int charaId) {
    int no = db::GetPlayerTypeFromCharaId(charaId);
    if (0 <= no && no < PARTY_MAX) {
        mEquipment[no].mArmor[slot].mNumber = number;
        mEquipment[no].mArmor[slot].mUnk04 = no * 4 + slot;
    }
}

void Inventory::fn_8044D0DC(int slot, int number, int a, int no) {
    mEquipment[no].mArmor[slot].mNumber = number;
    mEquipment[no].mArmor[slot].mUnk04 = no * 4 + slot;
}

void Inventory::fn_8044D104(int slot, int number, int color, int charaId) {
    int no = db::GetPlayerTypeFromCharaId(charaId);
    if (0 <= no && no < PARTY_MAX) {
        mEquipment[no].mWeapon[slot].mNumber = number;
        mEquipment[no].mWeapon[slot].mUnk04 = color;
    }
}

void Inventory::fn_8044D184(int slot, int number, int color, int no) {
    mEquipment[no].mWeapon[slot].mNumber = number;
    mEquipment[no].mWeapon[slot].mUnk04 = color;
}

int Inventory::fn_8044D1A4(int slot, int charaId) const {
    int no = db::GetPlayerTypeFromCharaId(charaId);
    if (no < 0 || no > PARTY_MAX - 1) {
        return -1;
    }
    return mEquipment[no].mArmor[slot].mUnk04;
}

int Inventory::fn_8044D208(int slot, int charaId) {
    int no = db::GetPlayerTypeFromCharaId(charaId);
    if (no < 0 || no > PARTY_MAX - 1) {
        return -1;
    }
    if (Config::instance_->mUnk160 != 0) {
        switch (no) {
            case 0:
                return 0;
            case 2:
                return 20;
            case 3:
                return 40;
            case 4:
                return 60;
            case 5:
                return 80;
            case 6:
                return 100;
            case 1:
                return 120;
        }
    } else if (Config::instance_->mUnk18C != 0 && slot == 2) {
        // Random armor.
        int upper = rand() % 8 * 20 + rand() % 10;
        int lower = rand() % 8 * 20 + rand() % 10;
        mEquipment[no].mArmor[0].mNumber = upper;
        mEquipment[no].mArmor[1].mNumber = lower;
        mEquipment[no].mArmor[2].mNumber = upper;
        mEquipment[no].mArmor[3].mNumber = upper;
    }
    return mEquipment[no].mArmor[slot].mNumber;
}

int Inventory::fn_8044D3A0(int slot, int charaId) const {
    int no = db::GetPlayerTypeFromCharaId(charaId);
    if (no < 0 || no > PARTY_MAX - 1) {
        return -1;
    }
    return mEquipment[no].mWeapon[slot].mNumber;
}

void Inventory::fn_8044D404(const int& id) {
    const db::Item* item = db::GetItem(id);
    if (item != 0 && item->mUnkBC == 2 && !mUnkDB2C.full()) {
        mUnkDB2C.push_back(id);
    }
}

void Inventory::fn_8044D490(int index) {
    if (index < 0 || index >= (int)mUnkDB2C.size()) {
        return;
    }
    mUnkDB2C.erase(mUnkDB2C.begin() + index);
}

void Inventory::fn_8044D4F0() {
    mUnkDB2C.clear();
}

int Inventory::fn_8044D500(int index) const {
    if (index < 0 || index >= (int)mUnkDB2C.size()) {
        return -1;
    }
    return mUnkDB2C[index];
}

int Inventory::fn_8044D530(int index) const {
    if (index < 0 || index >= (int)mUnkDB2C.size()) {
        return -1;
    }
    return mUnkDB2C[index];
}

int Inventory::fn_8044D560() const {
    return mUnkDB2C.size();
}

void Inventory::fn_8044D56C(int index) {
    if (index < 0 || index >= (int)mUnkDB2C.size()) {
        return;
    }
    int itemIndex = fn_8021150C(mUnkDB2C[index]);
    if (itemIndex < 0 || ITEM_MAX <= itemIndex) {
        return;
    }
    fn_804439FC(mUnkDB2C[index], 1, 1, 0, 0, 1, 1);
    itemIndex = fn_8021150C(mUnkDB2C[index]);
    if (0 <= itemIndex && itemIndex < ITEM_MAX) {
        mItems[itemIndex].mFlags = 1;
    }
    mUnkDB2C.erase(mUnkDB2C.begin() + index);
}

void Inventory::fn_8044D678(int money) {
    mMoney += money;
    if (mMoney < 0) {
        mMoney = 0;
    } else if (mMoney > MONEY_MAX) {
        mMoney = MONEY_MAX;
    }
}

void Inventory::fn_8044D6AC(int money) {
    mMoney -= money;
    if (mMoney < 0) {
        mMoney = 0;
    } else if (mMoney > MONEY_MAX) {
        mMoney = MONEY_MAX;
    }
}

void Inventory::fn_8044D6E0(int money) {
    mMoney = money;
    if (mMoney < 0) {
        mMoney = 0;
    } else if (mMoney > MONEY_MAX) {
        mMoney = MONEY_MAX;
    }
}
