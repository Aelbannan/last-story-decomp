#include "db/MapEnvSe.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/AudioDevice.h"
#include "atn/Csv.h"
#include "atn/Loader.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

// Reads the ambient sounds of the maps and those that play while a map loads. The file name is descriptive.

static const char* const sMapFileName = "/boot/map_envse_table.csv";
static const char* const sLoadingFileName = "/boot/loading_envse_table.csv";

static db::MapEnvSe* sMapTable;
static int sMapTableNum;
static db::LoadingEnvSe* sLoadingTable;
static int sLoadingTableNum;

extern "C" {

void fn_802144A8() {
    if (atn::AudioDevice::GetInstance() == 0 || !atn::AudioDevice::GetInstance()->IsOpen()) {
        return;
    }
    const char* name;
    atn::Csv csv;
    int size;
    {
        char* data = atn::Loader::GetInstance()->ReadFile(sMapFileName, &size, 0x20);
        int num = 0;
        csv.SetData(data, size);
        while (csv.NextLine()) {
            if (csv.GetNextCell()[0] == 0) {
                num++;
            }
        }
        sMapTable = new (MEMORY_TAG_1, "", "", 0) db::MapEnvSe[num];
        sMapTableNum = num;

        csv.SetData(data, size);
        int index = 0;
        while (csv.NextLine()) {
            if (csv.GetNextCell()[0] == 0) {
                const char* mapName = csv.GetNextCell();
                db::MapEnvSe* se = &sMapTable[index];
                db::GetMapIdFromName(mapName, se->mMapType, se->mMapNo, se->mSubNo);
                while (true) {
                    const char* cell = csv.GetNextCell();
                    if (cell[0] == 0) {
                        break;
                    }
                    db::MapEnvSe::Sound sound;
                    sound.mNo = atoi(cell);
                    sound.mSoundId = atn::AudioDevice::GetInstance()->fn_80049B74(csv.GetNextCell());
                    se->mSounds.push_back(sound);
                }
                index++;
            }
        }
        atn::Loader::GetInstance()->FreeFile(data);
    }
    {
        char* data = atn::Loader::GetInstance()->ReadFile(sLoadingFileName, &size, 0x20);
        int num = 0;
        csv.SetData(data, size);
        while (csv.NextLine()) {
            if (csv.GetNextCell()[0] == 0) {
                if (atn::AudioDevice::GetInstance()->fn_80049B74(csv.GetNextCell()) != 0) {
                    num++;
                }
            }
        }
        sLoadingTable = new (MEMORY_TAG_1, "", "", 0) db::LoadingEnvSe[num];
        sLoadingTableNum = num;

        csv.SetData(data, size);
        int index = 0;
        while (csv.NextLine()) {
            if (csv.GetNextCell()[0] == 0) {
                unsigned int soundId = atn::AudioDevice::GetInstance()->fn_80049B74(csv.GetNextCell());
                if (soundId != 0) {
                    db::LoadingEnvSe* se = &sLoadingTable[index];
                    se->mSoundId = soundId;
                    name = csv.GetNextCell();
                    if (strlen(name) > 9) {
                        se->mName = name + 9;
                    }
                    index++;
                }
            }
        }
        atn::Loader::GetInstance()->FreeFile(data);
    }
}

const db::LoadingEnvSe* fn_80214ED4(int mapType, int mapNo, int subNo, int no) {
    return fn_80214F38(fn_80214F80(mapType, mapNo, subNo, no));
}

const db::LoadingEnvSe* fn_80214F38(unsigned int soundId) {
    if (soundId == 0) {
        return 0;
    }
    const db::LoadingEnvSe* se = sLoadingTable;
    for (int i = 0; i < sLoadingTableNum; i++, se++) {
        if (se->mSoundId == soundId) {
            return se;
        }
    }
    return 0;
}

unsigned int fn_80214F80(int mapType, int mapNo, int subNo, int no) {
    for (int i = 0; i < sMapTableNum; i++) {
        const db::MapEnvSe* se = &sMapTable[i];
        if (se->mMapType == mapType && se->mMapNo == mapNo && se->mSubNo == subNo) {
            for (unsigned int j = 0; j < se->mSounds.size(); j++) {
                const db::MapEnvSe::Sound& sound = se->mSounds[j];
                if (sound.mNo == no) {
                    return sound.mSoundId;
                }
            }
            if (!se->mSounds.empty()) {
                return se->mSounds[0].mSoundId;
            }
        }
    }
    return 0;
}

int fn_80215018(const db::LoadingEnvSe* se, char* dest) {
    if ((int)strlen(se->mName.c_str()) != 0) {
        sprintf(dest, "GROUP_VRC%s\0", se->mName.c_str());
        return 1;
    }
    return 0;
}

int fn_80215084(const db::LoadingEnvSe* se, char* dest) {
    if ((int)strlen(se->mName.c_str()) != 0) {
        sprintf(dest, "SE_VRCOM_%s", se->mName.c_str());
        return 1;
    }
    return 0;
}

}  // extern "C"
