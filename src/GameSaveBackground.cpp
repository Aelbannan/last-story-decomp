#include "GameSaveBackground.h"

#include "Config.h"
#include "GameSaveLoadCommon.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/Loader.h"
#include "atn/NandManager.h"

#include <string.h>

GameSaveBackground* GameSaveBackground::SetTask(atn::Task* parent) {
    if (parent) {
        return new (MEMORY_TAG_1, "", "", 0) GameSaveBackground(parent);
    }
    return 0;
}

bool GameSaveBackground::Query() {
    return IsChildTaskAllQueried() != 0;
}

void GameSaveBackground::LoopExecute() {
    int error;

    if (!mUnk154) {
        return;
    }

    if (atn::NandManager::instance_ != 0 && atn::NandManager::instance_->IsProcessing(error)) {
        return;
    }

    EndTransfer();

    if (atn::NandManager::instance_ != 0 && atn::NandManager::instance_->mLastError != 0) {
        mSlot = -1;
        return;
    }

    if (mWriteInfo) {
        char name[0x100];
        int offset;

        mWriteInfo = false;
        GameSaveLoadCommon::GetSaveFilename(name, offset, -1);
        Start(name, (const signed char*)&mInfo, sizeof(mInfo), offset, 0);
    }

    if (mSlot >= 0) {
        if (mSlot == 0) {
            lbl_8087DCCC = 1;
            lbl_8087F434 = 0;
        } else {
            lbl_8087DCC8 = 1;
        }
        mSlot = -1;
    }
}

void GameSaveBackground::Start(const GameSaveWriteBuffer& buffer, int slot, int a) {
    char name[0x100];
    int offset;

    if (Config::instance_->mNoSave != 0) {
        return;
    }

    GameSaveLoadCommon::GetSaveFilename(name, offset, slot);
    mWriteInfo = true;
    mSlot = slot;
    mInfo.fn_803CE408();
    mInfo.fn_803CE448();
    Start(name, (const signed char*)&buffer, sizeof(buffer), offset, a);
}

void GameSaveBackground::Start(const char* name, const signed char* buffer, unsigned int size, int offset, int a) {
    int error;

    if (a != 0 && atn::Loader::sInstance->mUnk3EF4 != 0) {
        if (atn::Loader::sInstance != 0) {
            atn::Loader::sInstance->HideLoading();
        }
    }

    mBuffer = buffer;
    mSize = size;
    strcpy(mName, name);
    StartTransfer(0);
    atn::NandManager::instance_->SaveRequest(name, (const char*)buffer, size, offset, error);
}

GameSaveBackground::~GameSaveBackground() {}
