#include "gmk/Cannonball.h"
#include "MemoryTag.h"

namespace gmk {

Cannonball* Cannonball::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Cannonball(parent, point);
    }
    return 0;
}

Cannonball::~Cannonball() {}

bool Cannonball::Slot5() {
    return mModel.IsLoading() != 0;
}

void Cannonball::Slot8() {
    ScriptParam param(1);
    ScriptTrigger(&param);
}

bool Cannonball::Slot22() {
    return mPoint->mUnk7C != 0 && mUnk4C8 == 0 && mVisible != 0;
}

void Cannonball::Slot26(int state) {
    ScriptParam param(state);
    if (state != 1 && state != 8) {
        param.mState = 1;
    }
    ScriptTrigger(&param);
}

atn::Model* Cannonball::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
