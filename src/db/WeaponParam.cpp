#include "db/EquipParam.h"

#include <string.h>

// Reads /boot/weapon_param.csv (0x80204E54) and its texts (0x8020689C). The file name is descriptive.

static ArmsParam* sWeapons;
static unsigned int sWeaponNum;

// Item ids are 100000 + 1000000 * (number / 1000) + 1000 * category + number % 1000.
enum { WEAPON_ITEM_ID = 100000 };

ArmsParam::ArmsParam()
    : mCategory(3), mNumber(0), mUnkBC(0), mUnkC0(0), mUnkEC(0), mUnkF0(0), mUnk114(0), mUnk118(0), mUnk11C(0),
      mUnk120(0), mUnk124(0), mUnk128(0), mUnk12C(0) {
    mUnk20 = 1;
    memset(mUnkAC, 0, sizeof(mUnkAC));
    mName = 0;
    mHelp = 0;
}

ArmsParam* fn_80206B14(int category, int number) {
    for (unsigned int i = 0; i < sWeaponNum; i++) {
        if (category == sWeapons[i].mCategory && number == sWeapons[i].mNumber) {
            return &sWeapons[i];
        }
    }
    return 0;
}

namespace db {

int GetArmsParamNumber() { return sWeaponNum; }

ArmsParam* GetArmsParamByIndex(int index) {
    if (index < 0 || index >= (int)sWeaponNum) {
        return 0;
    }
    return &sWeapons[index];
}

int IsWeaponItemId(int id) { return id / 100000 % 10 == 1; }

}  // namespace db

int fn_80206BE4(const ArmsParam* weapon) {
    if (weapon == 0) {
        return 0;
    }
    int id = WEAPON_ITEM_ID;
    id += weapon->mCategory * 1000;
    id += weapon->mNumber % 1000;
    id += weapon->mNumber / 1000 * 1000000;
    return id;
}

namespace db {

ArmsParam* GetWeaponByItemId(int id) {
    id -= WEAPON_ITEM_ID;
    return fn_80206B14(id / 1000 % 10, id % 1000 + id / 1000000 * 1000);
}

}  // namespace db
