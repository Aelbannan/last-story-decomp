#include "GameSaveLoadBackgroundCommon.h"

#include "GameSaveLoadCommon.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/NandManager.h"

#include <string.h>

GameSaveLoadBackgroundCommon::GameSaveLoadBackgroundCommon(atn::Task* parent)
    : atn::Task(parent), mUnk148(false), mSize(0), mUnk150(0), mUnk154(false) {}

int GameSaveLoadBackgroundCommon::GetLastError() const {
    if (atn::NandManager::instance_ != 0) {
        return atn::NandManager::instance_->mLastError;
    }
    return 0;
}

void GameSaveLoadBackgroundCommon::fn_803B8160(int slot) {
    char name[0x100];
    int offset;

    GameSaveLoadCommon::GetSaveFilename(name, offset, slot);
    if (atn::NandManager::instance_ != 0) {
        int error;
        fn_803B8200(1);
        atn::NandManager::instance_->SaveRequest(name, (const signed char*)mUnk150, sizeof(GameSaveWriteBuffer), offset, error);
    }
}

void GameSaveLoadBackgroundCommon::fn_803B8200(int allocate) {
    mUnk154 = true;

    if (allocate) {
        mUnk150 = new (MEMORY_TAG_1, "", "", 0) unsigned char[sizeof(GameSaveWriteBuffer)];
        memset(mUnk150, 0, sizeof(GameSaveWriteBuffer));
    }
}

void GameSaveLoadBackgroundCommon::fn_803B8270() {
    mUnk154 = false;

    if (mUnk150) {
        delete[] mUnk150;
        mUnk150 = 0;
    }
}
