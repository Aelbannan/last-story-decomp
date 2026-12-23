#include "db/CharaParam.h"

#include <boost/tokenizer.hpp>
#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Crc.h"
#include "atn/Csv.h"
#include "atn/Loader.h"
#include "atn/StringUtil.h"

// Reads /boot/chara_param.csv (0x80209960). The file name is descriptive.

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

// Words of four columns; the parser stores their index.
static const char* const sWords120[] = {"aN", "aI", "aF", "aW", "aE", "aH", "aD", "aS"};
static const char* const sWords121[] = {"SP", "HM", "GG", "LZ", "UD", "GI", "BS", "RN", "MN", "DM"};
static const char* const sWords122[] = {"cX", "cF", "cM", "cH", "cA"};
static const char* const sWords123[] = {"sN", "sM", "sW", "sR"};

static const char* const sFileName = "/boot/chara_param.csv";

static CharaParam* sCharaParams;
static int sCharaParamNum;

// Index of the text in the list, 0 if it is not there.
extern "C" int fn_802098E0(const char* text, const char* const* words, int num) {
    for (int i = 0; i < num; i++) {
        if (strcmp(text, words[i]) == 0) {
            return i;
        }
    }
    return 0;
}

extern "C" void fn_80209960() {
    int size = 0;
    atn::Csv csv;
    if (sCharaParams != 0) {
        return;
    }
    char* data = atn::Loader::GetInstance()->ReadFile(sFileName, &size, 0x20);
    csv.SetData(data, size);
    while (csv.NextLine()) {
        if ((int)strlen(csv.GetNextCell()) != 0) {
            sCharaParamNum++;
        }
    }
    sCharaParams = new (MEMORY_TAG_3, "", "", 0) CharaParam[sCharaParamNum];

    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        const char* name = csv.GetNextCell();
        if ((int)strlen(name) == 0) {
            continue;
        }
        memset(&sCharaParams[index], 0, sizeof(CharaParam));
        sCharaParams[index].mNameCrc = atn::crc32(name);
        csv.GetNextCell();
        sCharaParams[index].mUnk78 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk7C = atoi(csv.GetNextCell());
        sCharaParams[index].mUnkC8 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnkCC = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk80 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk98 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk84 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk88 = atoi(csv.GetNextCell());
        if (sCharaParams[index].mUnk88 <= 0) {
            sCharaParams[index].mUnk88 = 100;
        }
        sCharaParams[index].mUnk00 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk04 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk08 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk0C = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk10 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk14 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk94 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk28 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk2C = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk20 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk24 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk18 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk1C = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk30 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk34 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk134 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk8C = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk90 = atn::atof(csv.GetNextCell());
        if (sCharaParams[index].mUnk90 <= 0.0f) {
            sCharaParams[index].mUnk90 = 5.0f;
        }

        std::string cell(csv.GetNextCell());
        Tokenizer tokens(cell, boost::char_separator<char>(":"));
        int count = 0;
        for (Tokenizer::iterator it = tokens.begin(); it != tokens.end() && count < 7; it++) {
            sCharaParams[index].mUnk38[count] = atn::atof(it->c_str());
            count++;
        }
        cell = csv.GetNextCell();
        tokens.assign(cell, boost::char_separator<char>(":"));
        count = 0;
        for (Tokenizer::iterator it = tokens.begin(); it != tokens.end() && count < 7; it++) {
            sCharaParams[index].mUnk54[count] = atn::atof(it->c_str());
            count++;
        }

        sCharaParams[index].mUnk124 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk128 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk12C = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk130 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnkD0 = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk11C = atoi(csv.GetNextCell());
        for (int i = 0; i < 4; i++) {
            if (strcmp(csv.GetNextCell(), "") == 0) {
                sCharaParams[index].mUnkD4[i] = 3;
                sCharaParams[index].mUnkD8[i] = 0;
            } else {
                if (strncmp(csv.GetCell(), "ws", 2) == 0) {
                    sCharaParams[index].mUnkD4[i] = 0;
                } else if (strncmp(csv.GetCell(), "wg", 2) == 0) {
                    sCharaParams[index].mUnkD4[i] = 1;
                } else {
                    sCharaParams[index].mUnkD4[i] = 2;
                }
                sCharaParams[index].mUnkD8[i] = atoi(csv.GetCell() + 2);
            }
        }
        for (int i = 0; i < 4; i++) {
            SkillPack pack;  // the two numbers are written like an array
            int skillCount = 0;
            std::string skills(csv.GetNextCell());
            Tokenizer skillTokens(skills, boost::char_separator<char>(":"));
            for (Tokenizer::iterator it = skillTokens.begin(); it != skillTokens.end() && skillCount < 2; ++it) {
                pack.mUnk00[skillCount] = atoi(it->c_str());
                skillCount++;
            }
            sCharaParams[index].mUnkE8[i] = pack;
        }
        for (int i = 0; i < 5; i++) {
            sCharaParams[index].mUnk108[i] = atoi(csv.GetNextCell() + 2);
        }
        sCharaParams[index].mUnk9C = atoi(csv.GetNextCell());
        sCharaParams[index].mUnk138 = atn::atof(csv.GetNextCell());
        sCharaParams[index].mUnk120 = fn_802098E0(csv.GetNextCell(), sWords120, 8);
        sCharaParams[index].mUnk121 = fn_802098E0(csv.GetNextCell(), sWords121, 10);
        sCharaParams[index].mUnk122 = fn_802098E0(csv.GetNextCell(), sWords122, 5);
        sCharaParams[index].mUnk123 = fn_802098E0(csv.GetNextCell(), sWords123, 4);
        sCharaParams[index].mUnkC4 = atoi(csv.GetNextCell());
        index++;
    }
    atn::Loader::GetInstance()->FreeFile(data);
}

namespace db {

const CharaParam* GetCharaParam(const char* name) {
    if (name != 0) {
        unsigned int crc = atn::crc32(name);
        for (int i = 0; i < sCharaParamNum; i++) {
            if (crc == sCharaParams[i].mNameCrc) {
                return &sCharaParams[i];
            }
        }
    }
    return sCharaParams;
}

}  // namespace db

const CharaParam* fn_8020A888(int playerType) {
    const CharaIdTable* chara = fn_802091E8(playerType);
    if (chara != 0) {
        return db::GetCharaParam(chara->mParamName);
    }
    return 0;
}
