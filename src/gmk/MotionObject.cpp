#include "gmk/MotionObject.h"
#include "Config.h"
#include "MemoryTag.h"
#include "atn/ColliSphere.h"

namespace gmk {

MotionObject* MotionObject::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MotionObject(parent, id, no);
    }
    return 0;
}

MotionObject::~MotionObject() {}

atn::Model* MotionObject::GetCurrentModel() {
    if (mUnk1F7C[mState] != 0) {
        return &mModels[mState];
    }
    return 0;
}

void MotionObject::Draw() {
    if (Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

int MotionObject::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState < 0 || mState > 7) {
        mState = 0;
    }
    return mState;
}

bool MotionObject::Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg) {
    return false;
}

int MotionObject::Slot21() {
    return mUnk203C[mState].mColli != 0;
}

atn::ColliBase* MotionObject::Slot18() {
    if (Slot21()) {
        return mUnk203C[mState].mColli;
    }
    return 0;
}

}  // namespace gmk
