#include "gmk/FragileObject.h"
#include "Config.h"
#include "MemoryTag.h"

namespace gmk {

FragileObject* FragileObject::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FragileObject(parent, id, no);
    }
    return 0;
}

FragileObject::~FragileObject() {}

void FragileObject::Draw() {
    if (mState != 7 && Config::instance_->mUnk018 != 0) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

atn::Model* FragileObject::GetCurrentModel() {
    if (mState == 7) {
        return 0;
    }
    if (IsBroken()) {
        return &mUnk65C;
    }
    return &mUnk28C;
}

int FragileObject::Slot21() {
    return mState < 4;
}

atn::Vector3 FragileObject::Slot19() {
    return mUnk214.GetCenter();
}

atn::ColliBase* FragileObject::Slot18() {
    return &mUnk214;
}

}  // namespace gmk
