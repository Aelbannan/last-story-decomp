#include "GameLoadBackground.h"

#include "MemoryTag.h"
#include "atn/NandManager.h"

#include <string.h>

GameLoadBackground* GameLoadBackground::SetTask(atn::Task* parent) {
    if (parent) {
        return new (MEMORY_TAG_1, "", "", 0) GameLoadBackground(parent);
    }
    return 0;
}

void GameLoadBackground::LoopExecute() {
    int value;

    if (!mUnk154) {
        return;
    }

    if (atn::NandManager::instance_ != 0 && atn::NandManager::instance_->IsProcessing(value)) {
        return;
    }

    fn_803B8270();
}

void GameLoadBackground::Start(const char* name, signed char* buffer, unsigned int size, int a) {
    int value;

    mBuffer = buffer;
    mSize = size;
    strcpy(mName, name);
    fn_803B8200(0);
    atn::NandManager::instance_->LoadRequest(name, (char*)buffer, size, a, value);
}

GameLoadBackground::~GameLoadBackground() {}
