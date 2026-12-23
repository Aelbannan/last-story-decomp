#include "gmk/CharaPathMove.h"
#include "MemoryTag.h"

namespace gmk {

CharaPathMove* CharaPathMove::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) CharaPathMove(parent, id, no);
    }
    return 0;
}

CharaPathMove::CharaPathMove(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no), mUnkF4(0), mUnkFC(0), mUnk100(0), mUnk104(0.2f), mUnk120(0), mShowPath(0) {
    mState = 0;
}

bool CharaPathMove::Slot5() {
    return false;
}

int CharaPathMove::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState < 0 || mState > 1) {
        mState = 0;
    }
    return mState;
}

void CharaPathMove::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

bool CharaPathMove::Slot22() {
    return mState == 1;
}

}  // namespace gmk
