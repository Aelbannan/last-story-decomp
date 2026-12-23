#include "gmk/ReinforcePoint.h"
#include "MemoryTag.h"

namespace gmk {

ReinforcePoint* ReinforcePoint::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) ReinforcePoint(parent, point);
    }
    return 0;
}

ReinforcePoint::~ReinforcePoint() {}

bool ReinforcePoint::Query() {
    if (CheckCommonState() == 0) {
        int state = 1;
        if ((mPoint->mIntParams[2] & 1) == 1) {
            state = 2;
        }
        ScriptParam param(state);
        ScriptTrigger(&param);
        return true;
    }
    return false;
}

bool ReinforcePoint::Slot22() {
    return mState >= 2 && mPoint->mUnk7C != 0;
}

}  // namespace gmk
