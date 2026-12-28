#include "GameTimer.h"

#include "GameTask.h"
#include "MemoryTag.h"

GameTimer* GameTimer::instance_;

GameTimer* GameTimer::SetTask(atn::Task* parent) {
    if (parent && !instance_) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) GameTimer(parent);
    }
    return instance_;
}

GameTimer::~GameTimer() {
    instance_ = 0;
}

bool GameTimer::Query() {
    return IsChildTaskAllQueried() != 0;
}

void GameTimer::LoopExecute() {
    if (mState == 1) {
        if (mCountDown) {
            mTime = mTime - 1 > mEndTime ? mTime - 1 : mEndTime;
        } else {
            mTime = mTime + 1 < mEndTime ? mTime + 1 : mEndTime;
        }
    }

    if (GameTask::instance_) {
        GameTask::instance_->fn_803761E4(mState != 0);
        GameTask::instance_->fn_803761F4(mTime);
    }
}

void GameTimer::Draw() {}

void GameTimer::fn_803CE688(int time, int countDown) {
    mCountDown = countDown;
    if (countDown) {
        mTime = time;
        mEndTime = 0;
    } else {
        mTime = 0;
        mEndTime = time;
    }
    mState = 1;
}

void GameTimer::fn_803CE6BC(int pause) {
    if (pause && mState == 1) {
        mState = 2;
    } else if (!pause && mState == 2) {
        mState = 1;
    }
}

void GameTimer::fn_803CE6FC() {
    mState = 0;
}

void GameTimer::fn_803CE708(int time) {
    mTime += time;
    if (!mCountDown) {
        mTime = mTime < mEndTime ? mTime : mEndTime;
    }
}

void GameTimer::fn_803CE738(int time) {
    mTime -= time;
    if (mCountDown) {
        mTime = mTime > mEndTime ? mTime : mEndTime;
    }
}

void GameTimer::fn_803CE768() {
    if (GameTask::instance_) {
        mTime = GameTask::instance_->fn_803761EC();
        mEndTime = GameTask::instance_->GetGlobalFlag(0x385);
        unsigned int state = GameTask::instance_->GetGlobalFlag(0x386);
        mState = state >> 16;
        mCountDown = (state & 0xFFFF) != 0;
    }
}

void GameTimer::fn_803CE7E0() {
    if (GameTask::instance_) {
        GameTask::instance_->fn_803761F4(mTime);
        GameTask::instance_->SetGlobalFlag(0x385, mEndTime, 0);
        GameTask::instance_->SetGlobalFlag(0x386, (mState << 16) | (mCountDown & 0xFFFF), 0);
    }
}
