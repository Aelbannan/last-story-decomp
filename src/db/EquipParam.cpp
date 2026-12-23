#include "db/EquipParam.h"

#include <boost/tokenizer.hpp>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/File.h"
#include "atn/Loader.h"
#include "atn/StringUtil.h"

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

// Reads /boot/equip_param.csv (0x8020DF88) and its texts (0x8020EB0C). The file name is descriptive.

static const char* const sArmorNames[] = {"qu", "ql", "qg", "qw", "qs"};
static const char* const sArmorSlots[] = {"up", "lo", "ga", "wa", "qs"};
static const char sArmorTypes[] = "ABDFGJLMWXY";
static const char* const sFileName = "/boot/equip_param.csv";
static const char* const sTextFileName = "/boot/equip_param_text_xx.u16";

static EquipParam* sArmors;
static wchar_t* sArmorText;
static unsigned int sArmorNum;

enum {
    // Item ids are 200000 + 1000000 * (number / 1000) + 1000 * category + number % 1000.
    ARMOR_ITEM_ID = 200000,
    // The last entries of the table are kept free for armor made while the game runs.
    NUM_FREE_ARMORS = 0x80
};

void fn_8020DF88() {
    int size = 0;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    atn::Csv csv(data, size);
    int num = 0;
    while (csv.NextLine()) {
        if (strcmp(csv.GetNextCell(), "") == 0) {
            num++;
        }
    }
    num += NUM_FREE_ARMORS;
    sArmors = new (MEMORY_TAG_3, "", "", 0) EquipParam[num];
    sArmorNum = num;

    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        if (strcmp(csv.GetNextCell(), "") != 0) {
            continue;
        }
        EquipParam& armor = sArmors[index];
        armor.mCategory = -1;
        armor.mNumber = 0;
        const char* name = csv.GetNextCell();
        for (int i = 0; i < 5; i++) {
            if (strncmp(name, sArmorNames[i], 2) == 0) {
                armor.mCategory = i;
                armor.mNumber = atoi(name + 2);
                break;
            }
        }
        csv.GetNextCell();
        csv.GetNextCell();
        armor.mUnk88 = csv.GetNextCell();
        armor.mUnk00 = atn::atof(csv.GetNextCell());
        armor.mUnk04 = atn::atof(csv.GetNextCell());
        armor.mUnk08 = atn::atof(csv.GetNextCell());
        armor.mUnk0C = atn::atof(csv.GetNextCell());
        armor.mUnk10 = atn::atof(csv.GetNextCell());
        armor.mUnk14 = atn::atof(csv.GetNextCell());
        armor.mUnk28 = atn::atof(csv.GetNextCell());
        armor.mUnk2C = atn::atof(csv.GetNextCell());
        armor.mUnk18 = atn::atof(csv.GetNextCell());
        armor.mUnk1C = atn::atof(csv.GetNextCell());
        armor.mUnk30 = atoi(csv.GetNextCell());
        armor.mUnk34 = atoi(csv.GetNextCell());

        std::string text(csv.GetNextCell());
        Tokenizer tokens(text, boost::char_separator<char>(":"));
        int count = 0;
        for (Tokenizer::iterator it = tokens.begin(); it != tokens.end() && count < 7; it++) {
            armor.mUnk38[count] = atn::atof(it->c_str());
            count++;
        }

        csv.GetNextCell();
        csv.GetNextCell();
        csv.GetNextCell();
        csv.GetNextCell();
        for (int i = 0; i < 4; i++) {
            armor.mUnkAC[i] = atoi(csv.GetNextCell());
        }
        armor.mUnkBC = atoi(csv.GetNextCell());
        armor.mUnkC0 = csv.GetNextCell();
        armor.mUnkD0 = csv.GetNextCell();
        armor.mUnkE0 = atoi(csv.GetNextCell());
        for (int i = 0; i < 2; i++) {
            armor.mUnkE4[i].mUnk00 = atoi(csv.GetNextCell());
            armor.mUnkE4[i].mUnk04 = atoi(csv.GetNextCell());
            armor.mUnkE4[i].mUnk08 = atoi(csv.GetNextCell());
            armor.mUnkE4[i].mUnk0C = atoi(csv.GetNextCell());
            armor.mUnkE4[i].mUnk10 = atoi(csv.GetNextCell());
        }
        csv.GetNextCell();
        for (int i = 0; i < 4; i++) {
            csv.GetNextCell();
            csv.GetNextCell();
        }
        csv.GetNextCell();
        csv.GetNextCell();
        csv.GetNextCell();

        armor.mUnkA8 = -1;
        if (armor.mUnk88.c_str()[0] == 'p' && armor.mUnk88.c_str()[1] == 'c') {
            switch (armor.mUnk88.c_str()[9]) {
            case 'a':
                armor.mUnkA8 = 0;
                break;
            case 'b':
                armor.mUnkA8 = 1;
                break;
            case 'd':
                armor.mUnkA8 = 2;
                break;
            case 'f':
                armor.mUnkA8 = 3;
                break;
            case 'g':
                armor.mUnkA8 = 4;
                break;
            case 'j':
                armor.mUnkA8 = 5;
                break;
            case 'l':
                armor.mUnkA8 = 6;
                break;
            case 'm':
                armor.mUnkA8 = 7;
                break;
            case 'w':
                armor.mUnkA8 = 8;
                break;
            case 'x':
                armor.mUnkA8 = 9;
                break;
            case 'y':
                armor.mUnkA8 = 10;
                break;
            default:
                armor.mUnkA8 = -1;
                break;
            }
        }
        index++;
    }
    for (; index < (int)sArmorNum; index++) {
        sArmors[index].mNumber = -1;
    }
    atn::Loader::sInstance->FreeFile(data);
    fn_8020EB0C();
}

void fn_8020EB0C() {
    if (sArmors == 0) {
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
    sArmorText = new (MEMORY_TAG_3, "", "", 0) wchar_t[length];

    int position = 0;
    csv.Reset();
    int index = 0;
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (*cell != 0 && *cell != L'#') {
            EquipParam& armor = sArmors[index];
            wcscpy(sArmorText + position, csv.GetNextCell());
            armor.mName = sArmorText + position;
            position += wcslen(sArmorText + position) + 1;
            csv.GetNextCell();
            wcscpy(sArmorText + position, csv.GetNextCell());
            armor.mHelp = sArmorText + position;
            position += wcslen(sArmorText + position) + 1;
            index++;
        }
    }
    atn::FileFreeBuffer(data, false);
}

namespace db {

EquipParam* GetEquipParam(int category, int number) {
    if (number >= 1000) {
        if (category >= 2) {
            number %= 1000;
        } else if (category == 1) {
            if (450 <= number % 1000 && number % 1000 <= 480) {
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

}  // namespace db

int fn_8020EE8C(const char* name) {
    for (int i = 0; i < 5; i++) {
        if (strncmp(sArmorSlots[i], name, 2) == 0) {
            return i;
        }
    }
    return -1;
}

namespace db {

int IsArmorItemId(int id) { return id / 100000 % 10 == 2; }

int IsArmorDress(const EquipParam* armor) {
    if (armor == 0) {
        return 0;
    }
    return armor->mUnkA8 == 8 || armor->mUnkA8 == 9 || armor->mUnkA8 == 10;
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

int fn_8020F064(const char* name) {
    for (int i = 0; i < 11; i++) {
        if (sArmorTypes[i] == name[0]) {
            return i;
        }
    }
    return -1;
}

int fn_8020F0AC(const EquipParam* armor, int player) {
    if (armor == 0) {
        return 0;
    }
    int result = 0;
    switch (player) {
    case 0:
    case 2:
    case 6:
    case 4:
        if (armor->mUnkA8 != 9 && armor->mUnkA8 != 10) {
            result = 1;
        }
        break;
    case 3:
    case 1:
    case 5:
        if (armor->mUnkA8 != 8) {
            result = 1;
        }
        break;
    }
    return result;
}
