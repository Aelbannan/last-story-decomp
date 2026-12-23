#include "db/CharaParam.h"

#include <stdlib.h>
#include <string.h>
#include <std/basic_string.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/File.h"
#include "atn/Loader.h"
#include "atn/StringUtil.h"

// Reads /boot/ai_table.csv (0x80204958). The file name is descriptive.
static const char* const sFileName = "/boot/ai_table.csv";

static AiParam* sAiParams;
static unsigned int sAiParamNum;

// Value of AiParam::mCategory, inlined in 0x80204958. The name is descriptive.
int GetCategory(const char* name) {
    if (strncmp(name, "np", 2) == 0) {
        return 1;
    }
    if (strncmp(name, "em", 2) == 0) {
        return 2;
    }
    if (strncmp(name, "fr", 2) == 0) {
        return 3;
    }
    if (strncmp(name, "pc", 2) == 0) {
        return 3;
    }
    return strncmp(name, "gn", 2) == 0 ? 5 : -1;
}

// Value of AiParam::mNumber: all digits without the "_". Inlined in 0x80204958. The name is descriptive.
int GetNumber(const char* name) {
    std::string text(name + 2);
    while (true) {
        std::string::size_type position = text.find("_");
        if (position == std::string::npos) {
            break;
        }
        text.replace(position, 1, 0, 0);  // stands for erase(position, 1), which std/basic_string.h does not have
    }
    return atoi(text.c_str());
}

extern "C" void fn_80204958() {
    int size = 0;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    atn::Csv csv(data, size);
    int num = 0;
    while (csv.NextLine()) {
        if (strcmp(csv.GetNextCell(), "") == 0 && strcmp(csv.GetNextCell(), "") != 0) {
            num++;
        }
    }
    sAiParams = new (MEMORY_TAG_3, "", "", 0) AiParam[num];
    sAiParamNum = num;

    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        if (strcmp(csv.GetNextCell(), "") != 0) {
            continue;
        }
        const char* name = csv.GetNextCell();
        if (strlen(name) < 3) {
            continue;
        }
        AiParam& param = sAiParams[index];
        param.mCategory = GetCategory(name);
        if (param.mCategory >= 0) {
            param.mNumber = GetNumber(name);
            strncpy(param.mName, csv.GetNextCell(), sizeof(param.mName));
            csv.GetNextCell();
            param.mUnk28 = atn::atof(csv.GetNextCell());
            param.mUnk2C = atn::atof(csv.GetNextCell());
            param.mUnk30 = atn::atof(csv.GetNextCell());
            param.mUnk34 = atn::atof(csv.GetNextCell());
            param.mUnk38 = atn::atof(csv.GetNextCell());
            param.mUnk3C = atoi(csv.GetNextCell());
            param.mUnk40 = atoi(csv.GetNextCell());
            param.mUnk44 = atoi(csv.GetNextCell());
            param.mUnk48 = atoi(csv.GetNextCell());
            param.mUnk4C = atn::atof(csv.GetNextCell());
            param.mUnk50 = atn::atof(csv.GetNextCell());
            param.mUnk54 = atn::atof(csv.GetNextCell());
            param.mUnk58 = atn::atof(csv.GetNextCell());
            param.mUnk5C = atn::atof(csv.GetNextCell());
            param.mUnk60 = atn::atof(csv.GetNextCell());
            for (int i = 0; i < 9; i++) {
                param.mUnk64[i] = atn::atof(csv.GetNextCell());
            }
            param.mUnk88 = atoi(csv.GetNextCell());
            param.mUnk8C = atoi(csv.GetNextCell());
        } else {
            strncpy(param.mName, name, sizeof(param.mName));
        }
        index++;
    }
    atn::Loader::sInstance->FreeFile(data);
}

const AiParam* fn_80204E04(int category, int number) {
    if (category == 0) {
        category = 3;
    }
    for (unsigned int i = 0; i < sAiParamNum; i++) {
        const AiParam* param = &sAiParams[i];
        if (param->mCategory == category && param->mNumber == number) {
            return param;
        }
    }
    return 0;
}
