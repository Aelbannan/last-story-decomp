#include "db/EquipParam.h"

#include <boost/tokenizer.hpp>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "GameTask.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/File.h"
#include "atn/Loader.h"
#include "atn/StringUtil.h"

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

// Reads /boot/weapon_param.csv (0x80204E54) and its texts (0x8020689C). The file name is descriptive.

static const char* const sWeaponRanks[] = {"\x81\x7c", "S", "A", "B", "C"};
static const char* const sFileName = "/boot/weapon_param.csv";
static const char* const sTextFileName = "/boot/weapon_param_text_xx.u16";
static const char* const sWeaponKinds[] = {
    "", "DAGGER", "SWORD", "S.SWORD", "G.SWORD", "AXE", "HAMMER", "X-BOLT",
};

static ArmsParam* sWeapons;
static wchar_t* sWeaponText;
static unsigned int sWeaponNum;
static WeaponEffect* sWeaponEffects;
static unsigned int sWeaponEffectNum;

enum {
    // Item ids are 100000 + 1000000 * (number / 1000) + 1000 * category + number % 1000.
    WEAPON_ITEM_ID = 100000,
    // The last entries of the table are kept free for weapons made while the game runs.
    NUM_FREE_WEAPONS = 0x80
};

// The names of the following three functions are descriptive.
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

static inline int FindWeaponKind(const char* name) {
    for (int i = 0; i < 8; i++) {
        if (strcmp(name, sWeaponKinds[i]) == 0) {
            return i;
        }
    }
    return 0;
}

static inline int FindWeaponRank(const char* name) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(name, sWeaponRanks[i]) == 0) {
            return i;
        }
    }
    return 0;
}

void fn_80204E54() {
    int size = 0;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    atn::Csv csv(data, size);
    int num = 0;
    while (csv.NextLine()) {
        if (strcmp(csv.GetNextCell(), "") == 0) {
            num++;
        }
    }
    num += NUM_FREE_WEAPONS;
    sWeapons = new (MEMORY_TAG_3, "", "", 0) ArmsParam[num];
    sWeaponNum = num;

    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        if (strcmp(csv.GetNextCell(), "") != 0) {
            continue;
        }
        ArmsParam& weapon = sWeapons[index];
        ParseWeaponName(csv.GetNextCell(), weapon.mCategory, weapon.mNumber);
        csv.GetNextCell();
        csv.GetNextCell();
        weapon.mUnk8C = csv.GetNextCell();
        weapon.mUnk7C = atoi(csv.GetNextCell());
        weapon.mUnk00 = atn::atof(csv.GetNextCell());
        weapon.mUnk04 = atn::atof(csv.GetNextCell());
        weapon.mUnk08 = atn::atof(csv.GetNextCell());
        weapon.mUnk0C = atn::atof(csv.GetNextCell());
        weapon.mUnk10 = atn::atof(csv.GetNextCell());
        weapon.mUnk14 = atn::atof(csv.GetNextCell());
        weapon.mUnk28 = atn::atof(csv.GetNextCell());
        weapon.mUnk2C = atn::atof(csv.GetNextCell());
        weapon.mUnk20 = atoi(csv.GetNextCell());
        weapon.mUnk24 = atoi(csv.GetNextCell());
        weapon.mUnk18 = atn::atof(csv.GetNextCell());
        weapon.mUnk1C = atn::atof(csv.GetNextCell());
        weapon.mUnk30 = atoi(csv.GetNextCell());
        weapon.mUnk34 = atoi(csv.GetNextCell());

        std::string text(csv.GetNextCell());
        Tokenizer tokens(text, boost::char_separator<char>(":"));
        int count = 0;
        for (Tokenizer::iterator it = tokens.begin(); it != tokens.end() && count < 7; it++) {
            weapon.mUnk38[count] = atn::atof(it->c_str());
            count++;
        }

        csv.GetNextCell();
        csv.GetNextCell();
        csv.GetNextCell();
        csv.GetNextCell();
        weapon.mUnkAC[0] = atoi(csv.GetNextCell());
        weapon.mUnkAC[1] = atoi(csv.GetNextCell());
        weapon.mUnkAC[2] = atoi(csv.GetNextCell());
        weapon.mUnkB8 = FindWeaponKind(csv.GetNextCell());

        const char* user = csv.GetNextCell();
        if (*user == 0) {
            weapon.mUnkBC = 0x1F;
        }
        if (strcmp(user, "elza") == 0) {
            weapon.mUnkBC = 0x8000;
        } else if (strcmp(user, "yuris") == 0) {
            weapon.mUnkBC = 0x10000;
        } else if (strcmp(user, "kanan") == 0) {
            weapon.mUnkBC = 0x20000;
        } else if (strcmp(user, "quark") == 0) {
            weapon.mUnkBC = 0x40000;
        } else if (strcmp(user, "seiren") == 0) {
            weapon.mUnkBC = 0x80000;
        } else if (strcmp(user, "manamia") == 0) {
            weapon.mUnkBC = 0x100000;
        } else if (strcmp(user, "jackal") == 0) {
            weapon.mUnkBC = 0x200000;
        } else {
            for (int i = 0; i < strlen(user); i++) {
                if (user[i] != '-') {
                    weapon.mUnkBC |= 1 << i;
                }
            }
        }

        weapon.mUnkC0 = atoi(csv.GetNextCell());
        for (int i = 0; i < 2; i++) {
            weapon.mUnkC4[i].mUnk00 = atoi(csv.GetNextCell());
            weapon.mUnkC4[i].mUnk04 = atoi(csv.GetNextCell());
            weapon.mUnkC4[i].mUnk08 = atoi(csv.GetNextCell());
            weapon.mUnkC4[i].mUnk0C = atoi(csv.GetNextCell());
            weapon.mUnkC4[i].mUnk10 = atoi(csv.GetNextCell());
        }
        weapon.mUnkEC = atoi(csv.GetNextCell());
        weapon.mUnkF0 = atoi(csv.GetNextCell());
        weapon.mUnkF4 = csv.GetNextCell();
        weapon.mUnk104 = csv.GetNextCell();
        weapon.mUnk114 = atoi(csv.GetNextCell());
        weapon.mUnk118 = FindWeaponRank(csv.GetNextCell());

        const char* name = csv.GetNextCell();
        if (*name != 0) {
            weapon.mUnk120 = atoi(name + 2);
            if (strncmp(name, "ws", 2) == 0) {
                weapon.mUnk11C = 0;
            } else if (strncmp(name, "wg", 2) == 0) {
                weapon.mUnk11C = 1;
            } else {
                weapon.mUnk11C = 2;
            }
        }

        csv.GetNextCell();
        for (int i = 0; i < 4; i++) {
            csv.GetNextCell();
            csv.GetNextCell();
        }
        csv.GetNextCell();
        csv.GetNextCell();
        weapon.mUnk124 = atoi(csv.GetNextCell());
        weapon.mUnk128 = atoi(csv.GetNextCell());
        csv.GetNextCell();
        weapon.mUnk12C = atn::atoi(csv.GetNextCell());
        index++;
    }
    for (; index < (int)sWeaponNum; index++) {
        sWeapons[index].mNumber = -1;
    }
    atn::Loader::sInstance->FreeFile(data);
    fn_8020689C();
}

void fn_8020689C() {
    if (sWeapons == 0) {
        return;
    }
    unsigned int size = 0;
    char* data = atn::FileReadBuffer(sTextFileName, size, false);
    atn::CsvU csv((wchar_t*)data, size / 2);
    int length = 0;
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (*cell != 0 && *cell != L'#') {
            length += wcslen(csv.GetNextCell()) + 1;
            csv.GetNextCell();
            length += wcslen(csv.GetNextCell()) + 1;
        }
    }
    sWeaponText = new (MEMORY_TAG_3, "", "", 0) wchar_t[length];

    int position = 0;
    csv.Reset();
    int index = 0;
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (*cell != 0 && *cell != L'#') {
            ArmsParam& weapon = sWeapons[index];
            wcscpy(sWeaponText + position, csv.GetNextCell());
            weapon.mName = sWeaponText + position;
            position += wcslen(sWeaponText + position) + 1;
            csv.GetNextCell();
            wcscpy(sWeaponText + position, csv.GetNextCell());
            weapon.mHelp = sWeaponText + position;
            position += wcslen(sWeaponText + position) + 1;
            index++;
        }
    }
    atn::FileFreeBuffer(data, false);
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
    int category = id / 1000 % 10;
    int number = id % 1000 + id / 1000000 * 1000;
    return fn_80206B14(category, number);
}

}  // namespace db

// Tells whether a character (order of CharaParam) can use a weapon in the hand or as the second weapon.
int fn_80206D18(const ArmsParam* weapon, int player, int slot) {
    if (weapon == 0) {
        return 0;
    }
    int result = 0;
    switch (player) {
    case 0:
        if (weapon->mUnkBC & 0x8001) {
            if (slot == 0) {
                if (weapon->mCategory != 1) {
                    result = 1;
                }
                fn_80206B14(0, Inventory::instance_->mEquipment[0].mWeapon[slot].mNumber);
                if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(917) &&
                    GameTask::instance_->GetGlobalFlag(918)) {
                    result = 0;
                }
            } else if (weapon->mCategory == 1) {
                result = 1;
            }
        }
        break;
    case 3:
        if ((weapon->mUnkBC & 0x80010) && weapon->mCategory != 1) {
            result = 1;
        }
        break;
    case 2:
        if ((weapon->mUnkBC & 0x40001) && slot == 0 && weapon->mCategory != 1) {
            result = 1;
        }
        break;
    case 6:
        if ((weapon->mUnkBC & 0x200008) && slot == 0 && weapon->mCategory != 1) {
            result = 1;
        }
        break;
    case 1:
        if ((weapon->mUnkBC & 0x20002) && slot == 0 && weapon->mCategory != 1) {
            result = 1;
        }
        break;
    case 5:
        if ((weapon->mUnkBC & 0x100004) && slot == 0 && weapon->mCategory != 1) {
            result = 1;
        }
        break;
    case 4:
        if ((weapon->mUnkBC & 0x10002) && slot == 0 && weapon->mCategory != 1) {
            result = 1;
        }
        break;
    }
    return result;
}

static const char* const sWeaponEffectFile = "/boot/weapon_effect.csv";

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
                sWeaponEffects[i] = effect;
                i++;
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
