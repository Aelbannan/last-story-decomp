#include "gmk/OpenBoard.h"
#include "Config.h"
#include "MemoryTag.h"

namespace gmk {

OpenBoard* OpenBoard::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) OpenBoard(parent, id, no);
    }
    return 0;
}

OpenBoard::~OpenBoard() {}

bool OpenBoard::Query() {
    if (CheckCommonState() == 0) {
        fn_803EDB18(&mModel);
        mColli.SetOwner(this);
        return true;
    }
    return false;
}

void OpenBoard::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

bool OpenBoard::Slot5() {
    if (mModel.IsLoading()) {
        return true;
    }
    if (mColli.IsLoading()) {
        return true;
    }
    return mUnk54C.IsLoading() != 0;
}

int OpenBoard::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState < 0 || mState > 2) {
        mState = 0;
    }
    return mState;
}

void OpenBoard::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

bool OpenBoard::Slot22() {
    return mState == 1;
}

void OpenBoard::Slot25(atn::MindowsFolder* folder) {}

atn::Model* OpenBoard::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
