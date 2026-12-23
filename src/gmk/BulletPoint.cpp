#include "gmk/BulletPoint.h"
#include "MemoryTag.h"

namespace gmk {

BulletPoint* BulletPoint::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) BulletPoint(parent, point);
    }
    return 0;
}

BulletPoint::~BulletPoint() {}

bool BulletPoint::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        return true;
    }
    return false;
}

void BulletPoint::Slot8() {}

void BulletPoint::Draw() {}

int BulletPoint::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    return mState;
}

bool BulletPoint::Slot22() {
    return mState == 2 && mPoint->mUnk7C != 0;
}

}  // namespace gmk
