#include "db/EquipParam.h"

#include <string.h>

// Reads /boot/equip_param.csv (0x8020DF88) and its texts (0x8020EB0C). The file name is descriptive.

static EquipParam* sArmors;
static unsigned int sArmorNum;

// Item ids are 200000 + 1000000 * (number / 1000) + 1000 * category + number % 1000.
enum { ARMOR_ITEM_ID = 200000 };

EquipParam::EquipParam() : mCategory(5), mNumber(0), mUnkBC(0), mUnkE0(0) {
    memset(mUnkAC, 0, sizeof(mUnkAC));
    mName = 0;
    mHelp = 0;
}

namespace db {

EquipParam* GetEquipParam(int category, int number) {
    if (number >= 1000) {
        if (category >= 2) {
            number %= 1000;
        } else if (category == 1) {
            if (number % 1000 >= 450 && number % 1000 <= 480) {
                number %= 1000;
            }
        }
    }
    for (unsigned int i = 0; i < sArmorNum; i++) {
        if (category == sArmors[i].mCategory && number == sArmors[i].mNumber) {
            return &sArmors[i];
        }
    }
    return 0;
}

int GetEquipParamNumber() { return sArmorNum; }

EquipParam* GetEquipParamByIndex(int index) {
    if (index < 0 || index >= (int)sArmorNum) {
        return 0;
    }
    return &sArmors[index];
}

int IsArmorItemId(int id) { return id / 100000 % 10 == 2; }

int IsArmorDress(const EquipParam* armor) {
    if (armor == 0) {
        return 0;
    }
    return armor->mUnkA8 >= 8 && armor->mUnkA8 <= 10;
}

int GetItemIdByArmor(const EquipParam* armor) {
    if (armor == 0) {
        return 0;
    }
    int id = ARMOR_ITEM_ID;
    id += armor->mCategory * 1000;
    id += armor->mNumber % 1000;
    id += armor->mNumber / 1000 * 1000000;
    return id;
}

EquipParam* GetArmorByItemId(int id) {
    id -= ARMOR_ITEM_ID;
    return GetEquipParam(id / 1000 % 10, id % 1000 + id / 1000000 * 1000);
}

}  // namespace db
