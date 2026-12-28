#include "db/CharaParam.h"

#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/Loader.h"
#include "atn/StringUtil.h"

// Reads /boot/hate_param.csv (0x8020FDEC). The file name is descriptive.
static const char* const sFileName = "/boot/hate_param.csv";

static HateParam* sHateParams;
static int sHateParamNum;

void LoadHateParam() {
    atn::Csv csv;
    if (sHateParams != 0) {
        return;
    }
    int size;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    csv.SetData(data, size);
    while (csv.NextLine()) {
        if ((int)strlen(csv.GetNextCell()) != 0) {
            sHateParamNum++;
        }
    }
    sHateParams = new (MEMORY_TAG_3, "", "", 0) HateParam[sHateParamNum];

    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        if ((int)strlen(csv.GetNextCell()) == 0) {
            continue;
        }
        memset(&sHateParams[index], 0, sizeof(HateParam));
        csv.GetNextCell();
        sHateParams[index].mUnk00 = atoi(csv.GetNextCell());
        sHateParams[index].mUnk04 = atoi(csv.GetNextCell());
        sHateParams[index].mUnk08 = atoi(csv.GetNextCell());
        sHateParams[index].mUnk0C = atoi(csv.GetNextCell());
        sHateParams[index].mUnk10 = atn::atof(csv.GetNextCell());
        sHateParams[index].mUnk14 = atn::atof(csv.GetNextCell());
        sHateParams[index].mUnk18 = atoi(csv.GetNextCell());
        sHateParams[index].mCanAttractHate = atoi(csv.GetNextCell());
        sHateParams[index].mUnk20 = atoi(csv.GetNextCell());
        sHateParams[index].mUnk24 = atn::atof(csv.GetNextCell());
        sHateParams[index].mHate = atoi(csv.GetNextCell());
        sHateParams[index].mMinHate = atoi(csv.GetNextCell());
        sHateParams[index].mUnk30 = atn::atof(csv.GetNextCell());
        sHateParams[index].mMaxDistance = atn::atof(csv.GetNextCell());
        sHateParams[index].mUnk38 = atn::atof(csv.GetNextCell());
        sHateParams[index].mUnk3C = atn::atof(csv.GetNextCell());
        sHateParams[index].mUnk40 = atoi(csv.GetNextCell());
        sHateParams[index].mUnk44 = atoi(csv.GetNextCell());
        sHateParams[index].mAttractWaitTime = atoi(csv.GetNextCell());
        sHateParams[index].mAttractTime = atoi(csv.GetNextCell());
        sHateParams[index].mUnk50 = atoi(csv.GetNextCell());
        sHateParams[index].mUnk54 = atn::atof(csv.GetNextCell());
        sHateParams[index].mUnk58 = atn::atof(csv.GetNextCell());
        sHateParams[index].mUnk5C = atoi(csv.GetNextCell());
        sHateParams[index].mUnk60 = atn::atof(csv.GetNextCell());
        sHateParams[index].mUnk64 = atn::atof(csv.GetNextCell());
        sHateParams[index].mUnk68 = atn::atof(csv.GetNextCell());
        index++;
    }
    atn::Loader::sInstance->FreeFile(data);
}

HateParam::HateParam() {}

const HateParam* GetHateParam(int number) {
    if (number < sHateParamNum) {
        return &sHateParams[number];
    }
    return sHateParams;
}
