#include "GameSaveLoadCommon.h"

#include "Config.h"
#include "GameTask.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "atn/DrawHelper.h"
#include "atn/Loader.h"
#include "atn/NandManager.h"

#include <revolution/NAND.h>
#include <stdio.h>
#include <string.h>

extern int lbl_8087DCC8;  // 1 after a save to another slot
extern int lbl_8087DCCC;  // 1 after a save to slot 0
extern int lbl_8087F434;

// The save file: 32 bytes, the slots, then the data of the system. The names are descriptive.
enum {
    SLOT_MAX = 17,
    SLOT_SIZE = sizeof(GameSaveWriteBuffer),
    HEADER_SIZE = 0xC0,  // of a slot, as it is read
    SLOT_OFFSET = 0x20,
    SYSTEM_OFFSET = SLOT_OFFSET + SLOT_SIZE * SLOT_MAX,
    SYSTEM_SIZE = 0xA00,
    FILE_SIZE = SYSTEM_OFFSET + SYSTEM_SIZE
};

static const char* const sSaveFilename = "savedata.dat";
static const char* const sBannerFilename = "banner.bin";

GameSaveLoadCommon::GameSaveLoadCommon(atn::Task* parent)
    : atn::Task(parent), mUnk48(0), mUnkC84(0), mUnkC88(0), mUnkC8C(0), mUnkD60(0), mUnkD64(1) {}

GameSaveLoadCommon::~GameSaveLoadCommon() {}

void GameSaveLoadCommon::GetSaveFilename(char* name, int& offset, int slot) {
    if (Config::instance_->mUnk198 != 0) {
        name[0] = 0;
        return;
    }

    char home[64];
    switch (NANDGetHomeDir(home)) {
    case NAND_RESULT_OK:
        break;
    default:
        return;
    }
    sprintf(name, "%s/%s\0", home, sSaveFilename);
    if (slot >= 0) {
        offset = SLOT_OFFSET + slot * SLOT_SIZE;
    } else {
        offset = 0;
    }
}

// Removed by the linker. Reconstructed from the texts 0x8074FFBF and 0x8074FFD0 and the name in LastWorld_tools.rso: each
// slot was once a file of its own. The body is not proven.
void GameSaveLoadCommon::GetSaveFilenameOld(char* name, int slot) {
    if (Config::instance_->mUnk198 != 0) {
        name[0] = 0;
        return;
    }

    char home[64];
    switch (NANDGetHomeDir(home)) {
    case NAND_RESULT_OK:
        break;
    default:
        return;
    }
    if (slot >= 0) {
        sprintf(name, "%s/save%02d.dat\0", home, slot);
    } else {
        sprintf(name, "%s/save_sys.dat\0", home);
    }
}

void GameSaveLoadCommon::fn_803B8454(char* name, int& offset) {
    if (Config::instance_->mUnk198 != 0) {
        name[0] = 0;
        return;
    }

    char home[64];
    switch (NANDGetHomeDir(home)) {
    case NAND_RESULT_OK:
        break;
    default:
        return;
    }
    sprintf(name, "%s/%s\0", home, sSaveFilename);
    offset = SYSTEM_OFFSET;
}

void GameSaveLoadCommon::GetSaveBannerFilename(char* name) {
    if (Config::instance_->mUnk198 != 0) {
        name[0] = 0;
        return;
    }

    char home[64];
    switch (NANDGetHomeDir(home)) {
    case NAND_RESULT_OK:
        break;
    default:
        return;
    }
    sprintf(name, "%s/%s\0", home, sBannerFilename);
}

void GameSaveLoadCommon::GetWholeSaveFilename(char* name, int& size) {
    if (Config::instance_->mUnk198 != 0) {
        if (name != 0) {
            name[0] = 0;
        }
        size = 0;
        return;
    }

    if (name != 0) {
        char home[64];
        switch (NANDGetHomeDir(home)) {
        case NAND_RESULT_OK:
            break;
        default:
            return;
        }
        sprintf(name, "%s/%s\0", home, sSaveFilename);
    }
    size = FILE_SIZE;
}

// Removed by the linker. Reconstructed from the texts "%s/save%02d.dat" and "%s/save_sys.dat" at 0x8074FFBF, which stand
// between the paths above and the texts of 0x803B8B08: one file for each slot and one for the system, before all of it
// went into one file. Modelled on GetSaveFilename; the name and body are not proven.
void GameSaveLoadCommon::GetSlotSaveFilename(char* name, int slot) {
    if (Config::instance_->mUnk198 != 0) {
        name[0] = 0;
        return;
    }

    char home[64];
    switch (NANDGetHomeDir(home)) {
    case NAND_RESULT_OK:
        break;
    default:
        return;
    }
    if (slot >= 0) {
        sprintf(name, "%s/save%02d.dat\0", home, slot);
    } else {
        sprintf(name, "%s/save_sys.dat\0", home);
    }
}

void GameSaveLoadCommon::fn_803B85EC() {
    if (Config::instance_->mUnk198 != 0) {
        return;
    }

    unsigned char header[HEADER_SIZE] ALIGN(32);
    unsigned char safeBuffer[0x8000] ALIGN(32);
    NANDFileInfo info;
    char name[0x100];
    char home[64];
    switch (NANDGetHomeDir(home)) {
    case NAND_RESULT_OK:
        break;
    default:
        return;
    }

    for (int i = 0; i < SLOT_MAX; i++) {
        int offset;
        GetSaveFilename(name, offset, i);
        s32 result = NANDSimpleSafeOpen(name, &info, NAND_ACCESS_READ, safeBuffer, sizeof(safeBuffer));
        if (result == NAND_RESULT_OK) {
            result = NANDSeek(&info, offset, NAND_SEEK_BEG);
            if (result == offset) {
                result = NANDRead(&info, header, sizeof(header));
                if (result > 0) {
                    memcpy(&mUnk4C[i], header, sizeof(GameSaveDataHeader));
                }
                NANDSimpleSafeClose(&info);
            }
        }
    }
    mUnkD60 = 1;
}

void GameSaveLoadCommon::fn_803B8758(int slot) {
    if (Config::instance_->mUnk198 != 0) {
        return;
    }

    mUnkC84 = 1;
    if (slot >= 0) {
        mUnkC88 = slot;
        mUnkC8C = slot;
    } else {
        mUnkC8C = SLOT_MAX - 1;
        mUnkC88 = 0;
        lbl_8087DCCC = 0;
        lbl_8087DCC8 = 0;
    }
    mUnkD60 = 0;
}

int GameSaveLoadCommon::fn_803B87A8() {
    switch (mUnkC84) {
    case 0:
        return 0;
    case 1: {
        char name[0x100];
        int offset;
        int error;
        memset(mUnkCA0, 0, sizeof(mUnkCA0));
        GetSaveFilename(name, offset, -1);
        if (atn::NandManager::instance_ != 0) {
            atn::NandManager::instance_->fn_800A4BE4(name, error);
        }
        mUnkC84 = 2;
        break;
    }
    case 2: {
        int error = 0;
        if (atn::NandManager::instance_ == 0 || !atn::NandManager::instance_->IsProcessing(error)) {
            if (error == 0) {
                mUnkC84 = 3;
            } else {
                mUnkC84 = 7;
            }
        }
        break;
    }
    case 3: {
        char name[0x100];
        int offset;
        int error;
        GetSaveFilename(name, offset, mUnkC88);
        if (atn::NandManager::instance_ != 0) {
            atn::NandManager::instance_->fn_800A4D00(mUnkCA0, sizeof(mUnkCA0), offset, error);
        }
        mUnkC84 = 4;
        break;
    }
    case 4: {
        int error = 0;
        if (atn::NandManager::instance_ == 0 || !atn::NandManager::instance_->IsProcessing(error)) {
            if (error == 0) {
                memcpy(&mUnk4C[mUnkC88], mUnkCA0, sizeof(GameSaveDataHeader));
                if (mUnk4C[mUnkC88].IsEnable()) {
                    if (mUnkC88 == 0) {
                        if (lbl_8087F434 == 0) {
                            lbl_8087DCCC = 1;
                        }
                    } else {
                        lbl_8087DCC8 = 1;
                    }
                }
                mUnkC88++;
                if (mUnkC88 <= mUnkC8C) {
                    mUnkC84 = 3;
                } else {
                    mUnkC84 = 5;
                }
            } else {
                mUnkC84 = 7;
            }
        }
        break;
    }
    case 5: {
        int error;
        if (atn::NandManager::instance_ != 0) {
            atn::NandManager::instance_->fn_800A4E08(error);
        }
        mUnkC84 = 6;
        break;
    }
    case 6: {
        int error = 0;
        if (atn::NandManager::instance_ == 0 || !atn::NandManager::instance_->IsProcessing(error)) {
            if (error == 0) {
                mUnkC84 = 0;
                mUnkD60 = 1;
            } else {
                mUnkC84 = 7;
            }
        }
        break;
    }
    case 7:
        return 0;
    }

    if (mUnkC88 < mUnkC8C) {
        atn::Loader::sInstance->SetNowLoading(0);
    }
    return 1;
}

int GameSaveLoadCommon::fn_803B8AC4(const char* name) {
    if (Config::instance_->mUnk198 != 0) {
        return 0;
    }

    NANDStatus status;
    return NANDGetStatus(name, &status) == NAND_RESULT_OK;
}

void GameSaveLoadCommon::fn_803B8B08(const GameSaveDataHeader* headers) {
    for (int i = 0; i < SLOT_MAX; i++) {
        const GameSaveDataHeader& header = headers[i];
        char text[0x100];
        if (!header.IsEnable()) {
            sprintf(text, "%02d  セーブされていません", i);
        } else {
            char mapName[0x100];
            MapTask::GetMapNameFromId(mapName, header.mMapNo.mType, header.mMapNo.mId, header.mMapNo.mSubId);
            sprintf(text, "%02d  %d/%d/%d %d:%d:%d  Map %s", i, header.mTime.year, header.mTime.month + 1,
                    header.mTime.mday, header.mTime.hour, header.mTime.min, header.mTime.sec, mapName);
        }
        atn::DrawHelper::instance_->DrawFont(100.0f, 80.0f + 18.0f * i, 0.0f, 16.0f, 16.0f, text,
                                             i == mUnk48 ? 0xFFFFFF00 : 0xFFFFFFFF, true, 1, 0.0f, false);
    }
}
