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
    if (mUnk48 == 1) {
        if (mUnk54) {
            mUnk4C = mUnk4C - 1 > mUnk50 ? mUnk4C - 1 : mUnk50;
        } else {
            mUnk4C = mUnk4C + 1 < mUnk50 ? mUnk4C + 1 : mUnk50;
        }
    }

    if (GameTask::instance_) {
        GameTask::instance_->fn_803761E4(mUnk48 != 0);
        GameTask::instance_->fn_803761F4(mUnk4C);
    }
}

void GameTimer::Draw() {}

void GameTimer::fn_803CE688(int time, int countDown) {
    mUnk54 = countDown;
    if (countDown) {
        mUnk4C = time;
        mUnk50 = 0;
    } else {
        mUnk4C = 0;
        mUnk50 = time;
    }
    mUnk48 = 1;
}

void GameTimer::fn_803CE6BC(int pause) {
    if (pause && mUnk48 == 1) {
        mUnk48 = 2;
    } else if (!pause && mUnk48 == 2) {
        mUnk48 = 1;
    }
}

void GameTimer::fn_803CE6FC() {
    mUnk48 = 0;
}

void GameTimer::fn_803CE708(int time) {
    mUnk4C += time;
    if (!mUnk54) {
        mUnk4C = mUnk4C < mUnk50 ? mUnk4C : mUnk50;
    }
}

void GameTimer::fn_803CE738(int time) {
    mUnk4C -= time;
    if (mUnk54) {
        mUnk4C = mUnk4C > mUnk50 ? mUnk4C : mUnk50;
    }
}

void GameTimer::fn_803CE768() {
    if (GameTask::instance_) {
        mUnk4C = GameTask::instance_->fn_803761EC();
        mUnk50 = GameTask::instance_->GetGlobalFlag(0x385);
        unsigned int state = GameTask::instance_->GetGlobalFlag(0x386);
        mUnk48 = state >> 16;
        mUnk54 = (state & 0xFFFF) != 0;
    }
}

void GameTimer::fn_803CE7E0() {
    if (GameTask::instance_) {
        GameTask::instance_->fn_803761F4(mUnk4C);
        GameTask::instance_->SetGlobalFlag(0x385, mUnk50, 0);
        GameTask::instance_->SetGlobalFlag(0x386, (mUnk48 << 16) | (mUnk54 & 0xFFFF), 0);
    }
}
