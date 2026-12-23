#include "gmk/FlamingArrow.h"
#include "MemoryTag.h"

namespace gmk {

FlamingArrow* FlamingArrow::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FlamingArrow(parent, point);
    }
    return 0;
}

FlamingArrow::~FlamingArrow() {}

bool FlamingArrow::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        return true;
    }
    return false;
}

void FlamingArrow::Slot8() {}

void FlamingArrow::Draw() {
    if (Slot22()) {
        for (unsigned int i = 0; i < 8; i++) {
            if (mArrows[i].mUnk3D0 != 0) {
                mArrows[i].mModel.DrawRegister();
            }
        }
    }
}

int FlamingArrow::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    return mState;
}

bool FlamingArrow::Slot22() {
    return mState == 2 && mPoint->mUnk7C != 0;
}

}  // namespace gmk
