#include "gmk/Ocean.h"
#include "MemoryTag.h"

namespace gmk {

Ocean* Ocean::sInstance;

Ocean* Ocean::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Ocean(parent, id, no);
    }
    return 0;
}

Ocean::~Ocean() {
    sInstance = 0;
}

void Ocean::Draw() {
    if (GetCurrentModel() != 0) {
        fn_803ED774(GetCurrentModel());
    }
}

bool Ocean::Slot5() {
    bool isLoading = false;
    if (mModel.IsLoading()) {
        isLoading = true;
    }
    return isLoading;
}

void Ocean::Slot8() {
    ScriptParam param(1);
    ScriptTrigger(&param);
}

int Ocean::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    return mState;
}

atn::Model* Ocean::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
