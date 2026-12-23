#include "ArenaTask.h"

static const char* const sLayoutNames[4] = {
    "/data/d2anime/arena_ready_go_xx.d2a",
    "/data/d2anime/arena_draw_xx.d2a",
    "/data/d2anime/arena_win_xx.d2a",
    "/data/d2anime/arena_lose_xx.d2a",
};

ArenaTask* ArenaTask::instance_;

ArenaTask* ArenaTask::SetTask(atn::Task* parent) {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_12, "", "", 0) ArenaTask(parent);
    }
    return instance_;
}

int ArenaTask::IsArenaScene(int type, int sceneId, int subId) {
    if (type == 2 && sceneId == 9) {
        return 1;
    }
    return 0;
}

ArenaTask::ArenaTask(atn::Task* parent)
    : atn::Task(parent), mState(0), mUnk4C(0), mUnk50(0), mUnk54(0), mRule(0), mUnk5C(0), mUnk2A8(0), mUnk2AC(0),
      mFlashTimer(0), mResult(0), mStartLayout(1), mKillSe(1), mEnableMessage(1) {
    for (int i = 0; i < 4; i++) {
        if (sLayoutNames[i] != 0) {
            mLayouts[i] = atn::D2A_Task::SetTask(this, sLayoutNames[i], 0);
            mLayouts[i]->SetLoop(0);
        } else {
            mLayouts[i] = 0;
        }
    }
}

ArenaTask::~ArenaTask() {
    instance_ = 0;
}

bool ArenaTask::Query() {
    return IsChildTaskAllQueried();
}

void ArenaTask::Finish() {
    if (mState == 1) {
        mState = 2;
    }
}
