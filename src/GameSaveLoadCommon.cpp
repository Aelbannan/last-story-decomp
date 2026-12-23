#include "GameSaveLoadCommon.h"

#include "GameSaveLoadBackgroundCommon.h"
#include "MemoryTag.h"

#include <string.h>

GameSaveLoadBackgroundCommon::GameSaveLoadBackgroundCommon(atn::Task* parent)
    : atn::Task(parent), mUnk148(false), mSize(0), mUnk150(0), mUnk154(false) {}

void GameSaveLoadBackgroundCommon::fn_803B8200(int allocate) {
    mUnk154 = true;

    if (allocate) {
        mUnk150 = new ((MemoryTag)1, "", "", 0) unsigned char[0x13560];
        memset(mUnk150, 0, 0x13560);
    }
}

void GameSaveLoadBackgroundCommon::fn_803B8270() {
    mUnk154 = false;

    if (mUnk150) {
        delete[] mUnk150;
        mUnk150 = 0;
    }
}

GameSaveLoadCommon::GameSaveLoadCommon(atn::Task* parent)
    : atn::Task(parent), mUnk48(0), mUnkC84(0), mUnkC88(0), mUnkC8C(0), mUnkD60(0), mUnkD64(1) {}

GameSaveLoadCommon::~GameSaveLoadCommon() {}
