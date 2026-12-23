#include "gmk/LemonBucket.h"
#include "MemoryTag.h"

namespace gmk {

LemonBucket* LemonBucket::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) LemonBucket(parent, point);
    }
    return 0;
}

LemonBucket::~LemonBucket() {}

bool LemonBucket::Slot5() {
    if (mModel.IsLoading() || mUnk4D4.IsLoading()) {
        return true;
    }
    return false;
}

void LemonBucket::Slot26(int state) {
    ScriptParam param(state);
    ScriptTrigger(&param);
}

bool LemonBucket::Slot22() {
    return mState == 1;
}

void LemonBucket::Slot17(atn::Task* chara) {
    if (mState == 1) {
        ScriptParam param(3);
        ScriptTrigger(&param);
    }
}

atn::Model* LemonBucket::GetCurrentModel() {
    if (mState == 1) {
        return &mModel;
    }
    return &mUnk4D4;
}

}  // namespace gmk
