#include "GameSystemSaveData.h"

#include "Config.h"
#include "GameTask.h"

#include <string.h>

GameSystemSaveData::GameSystemSaveData() : mSceneNo(0), mUnk04(0), mSaveSlot(0), mFlags(0) {
    memset(mUnk0C, 0, sizeof(mUnk0C));
}

void GameSystemSaveData::Save() {
    mSceneNo = GameTask::instance_->GetSceneNo();
    if (Config::instance_ != 0) {
        mSaveSlot = Config::instance_->mSaveSlot;
        if (Config::instance_->mSaveTutorialShown) {
            mFlags |= FLAG_TUTORIAL_SHOWN;
        }
    }
}

void GameSystemSaveData::fn_803CE448() {}

int GameSystemSaveData::IsBroken() {
    if (0 > mSceneNo || 999999 < mSceneNo) {
        return 1;
    }
    if (0 > mUnk04 || 999 < mUnk04) {
        return 1;
    }
    if (0 > mSaveSlot || 17 <= mSaveSlot) {
        return 1;
    }
    return 0;
}
