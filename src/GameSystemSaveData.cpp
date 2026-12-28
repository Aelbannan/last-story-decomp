#include "GameSystemSaveData.h"

#include "Config.h"
#include "GameTask.h"

#include <string.h>

GameSystemSaveData::GameSystemSaveData() : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0A(0) {
    memset(mUnk0C, 0, sizeof(mUnk0C));
}

void GameSystemSaveData::fn_803CE408() {
    mUnk00 = GameTask::instance_->mSceneNo;
    if (Config::instance_ != 0) {
        mUnk08 = Config::instance_->mSaveSlot;
        if (Config::instance_->mSaveTutorialShown) {
            mUnk0A |= 1;
        }
    }
}

void GameSystemSaveData::fn_803CE448() {}

int GameSystemSaveData::fn_803CE44C() {
    if (0 > mUnk00 || 999999 < mUnk00) {
        return 1;
    }
    if (0 > mUnk04 || 999 < mUnk04) {
        return 1;
    }
    if (0 > mUnk08 || 17 <= mUnk08) {
        return 1;
    }
    return 0;
}
