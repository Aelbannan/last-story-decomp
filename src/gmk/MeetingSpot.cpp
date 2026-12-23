#include "gmk/MeetingSpot.h"
#include "MemoryTag.h"

namespace gmk {

MeetingSpot* MeetingSpot::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MeetingSpot(parent, point);
    }
    return 0;
}

MeetingSpot::~MeetingSpot() {}

bool MeetingSpot::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        return true;
    }
    return false;
}

void MeetingSpot::Draw() {}

int MeetingSpot::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 1:
    case 2:
        mState = param->mState;
        break;
    }
    return mState;
}

bool MeetingSpot::Slot22() {
    return mState == 2 && mPoint->mUnk7C != 0;
}

}  // namespace gmk
