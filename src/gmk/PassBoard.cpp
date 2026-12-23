#include "gmk/PassBoard.h"
#include "MemoryTag.h"

namespace gmk {

PassBoard* PassBoard::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) PassBoard(parent, id, no);
    }
    return 0;
}

PassBoard::~PassBoard() {}

void PassBoard::Slot8() {
    Slot9();

    ScriptParam param(1);
    ScriptTrigger(&param);
}

void PassBoard::Draw() {
    if (GetCurrentModel() != 0) {
        fn_803ED774(GetCurrentModel());
    }
}

bool PassBoard::Slot5() {
    return mModel.IsLoading() != 0;
}

int PassBoard::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState < 0 || mState > 1) {
        mState = 0;
    }
    return mState;
}

void PassBoard::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

bool PassBoard::Slot22() {
    return mState == 1;
}

void PassBoard::Slot25(atn::MindowsFolder* folder) {}

atn::Model* PassBoard::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
