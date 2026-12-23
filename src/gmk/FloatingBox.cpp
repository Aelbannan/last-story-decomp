#include "gmk/FloatingBox.h"
#include "Config.h"
#include "MemoryTag.h"

namespace gmk {

FloatingBox* FloatingBox::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FloatingBox(parent, id, no);
    }
    return 0;
}

FloatingBox::~FloatingBox() {}

void FloatingBox::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

bool FloatingBox::Slot5() {
    return mModel.IsLoading() != 0;
}

int FloatingBox::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState < 0 || mState > 2) {
        mState = 0;
    }
    return mState;
}

void FloatingBox::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

bool FloatingBox::Slot22() {
    return mState == 2;
}

atn::Model* FloatingBox::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
