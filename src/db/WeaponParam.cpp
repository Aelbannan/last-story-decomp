#include "db/EquipParam.h"

#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/Loader.h"

// Reads /boot/weapon_param.csv (0x80204E54) and its texts (0x8020689C). The file name is descriptive.

static const char* const sWeaponEffectFile = "/boot/weapon_effect.csv";

static ArmsParam* sWeapons;
static unsigned int sWeaponNum;
static WeaponEffect* sWeaponEffects;
static unsigned int sWeaponEffectNum;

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

// Splits a name like "ws001". The name of the function is descriptive.
static inline void ParseWeaponName(const char* name, int& category, int& number) {
    if (name != 0 && strlen(name) > 2) {
        if (strncmp(name, "ws", 2) == 0) {
            category = 0;
        } else if (strncmp(name, "wg", 2) == 0) {
            category = 1;
        } else {
            category = 2;
        }
        number = atoi(name + 2);
    }
}

void fn_80206F44() {
    if (sWeaponEffects != 0) {
        return;
    }
    int size = 0;
    char* text = atn::Loader::sInstance->ReadFile(sWeaponEffectFile, &size, 0x20);
    atn::Csv csv(text, size);
    int num = 0;
    while (csv.NextLine()) {
        if (*csv.GetNextCell() == 0) {
            csv.GetNextCell();
            csv.GetNextCell();
            if (atoi(csv.GetNextCell()) > 0 && *csv.GetNextCell() != 0) {
                num++;
            }
        }
    }
    sWeaponEffects = new (MEMORY_TAG_3, "", "", 0) WeaponEffect[num];
    sWeaponEffectNum = num;
    csv.SetData(text, size);
    int i = 0;
    while (csv.NextLine()) {
        if (*csv.GetNextCell() != 0) {
            continue;
        }
        WeaponEffect effect;
        ParseWeaponName(csv.GetNextCell(), effect.mCategory, effect.mNumber);
        csv.GetNextCell();
        effect.mUnk08 = atoi(csv.GetNextCell());
        if (effect.mUnk08 > 0) {
            effect.mName = csv.GetNextCell();
            if ((int)strlen(effect.mName.c_str()) != 0) {
                sWeaponEffects[i++] = effect;
            }
        }
    }
    atn::Loader::sInstance->FreeFile(text);
}

WeaponEffect* fn_802072AC(int category, int number) {
    number %= 1000;
    for (unsigned int i = 0; i < sWeaponEffectNum; i++) {
        WeaponEffect& effect = sWeaponEffects[i];
        if (effect.mCategory == category && effect.mNumber == number) {
            return &effect;
        }
    }
    return 0;
}
