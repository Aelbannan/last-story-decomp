#include "db/ReverbPresetParam.h"

#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/AudioDevice.h"
#include "atn/Csv.h"
#include "atn/Loader.h"
#include "atn/StringUtil.h"

// Reads the reverb presets. The file name is descriptive.

extern "C" {
void fn_80049E54(atn::AudioDevice* device, const db::ReverbPresetParam* param);  // adds a preset
void fn_8004A03C(atn::AudioDevice* device);                                      // removes all presets
}

static const char* const sFileName = "/boot/reverb_preset_param.csv";
static const char* const sEarlyModes[] = {"normal", "metal", "smallroom", "largeroom", "hall", "cave", 0};

static db::ReverbPresetParam* sPresets;
static int sPresetNum;

// The name is descriptive.
static inline int GetEarlyMode(const char* name) {
    for (int i = 0; sEarlyModes[i] != 0; i++) {
        if (strncmp(name, sEarlyModes[i], strlen(sEarlyModes[i])) == 0) {
            return i;
        }
    }
    return -1;
}

extern "C" void fn_802196D0() {
    atn::Csv csv;
    if (sPresets != 0) {
        return;
    }
    if (atn::AudioDevice::GetInstance() == 0) {
        return;
    }
    int size;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    csv.SetData(data, size);
    while (csv.NextLine()) {
        const char* cell = csv.GetNextCell();
        if (cell[0] != ';' && cell[0] != '#' && (int)strlen(cell) != 0) {
            sPresetNum++;
        }
    }
    sPresets = new (MEMORY_TAG_12, "", "", 0) db::ReverbPresetParam[sPresetNum];
    fn_8004A03C(atn::AudioDevice::GetInstance());

    csv.SetData(data, size);
    int index = 0;
    while (csv.NextLine()) {
        const char* cell = csv.GetNextCell();
        if (cell[0] != ';' && cell[0] != '#' && (int)strlen(cell) != 0) {
            db::ReverbPresetParam* param = &sPresets[index];
            param->mId = atoi(csv.GetCell());
            param->mEarlyMode = GetEarlyMode(csv.GetNextCell());
            param->mPreDelayMax = atn::atof(csv.GetNextCell());
            param->mUnk0C = atn::atof(csv.GetNextCell());
            param->mFusedTime = atn::atof(csv.GetNextCell());
            param->mUnk14 = atn::atof(csv.GetNextCell());
            param->mUnk18 = atn::atof(csv.GetNextCell());
            param->mUnk1C = atn::atof(csv.GetNextCell());
            param->mUnk20 = atn::atof(csv.GetNextCell());
            fn_80049E54(atn::AudioDevice::GetInstance(), param);
            index++;
        }
    }
    atn::Loader::sInstance->FreeFile(data);
}
