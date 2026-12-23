#include "gmk/Augur.h"
#include "MemoryTag.h"

namespace gmk {

Augur* Augur::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Augur(parent, point);
    }
    return 0;
}

Augur::Augur(atn::Task* parent, const gs::GimmickPoint* point)
    : GimmickCommon(parent, point->mGimmickId, point->mNo),
      mPoint(point),
      mUnkFC(0),
      mUnk11C(0),
      mUnk120(0),
      mUnk124(0),
      mUnk128(0),
      mUnk148(0) {
    mState = 0;
    mLoadState = 1;
}

Augur::~Augur() {}

bool Augur::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        mUnkF8 = 2;
        return true;
    }
    return false;
}

bool Augur::Slot22() {
    return mState != 1 && mPoint->mUnk7C != 0;
}

}  // namespace gmk
