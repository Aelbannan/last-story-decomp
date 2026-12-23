#include "gmk/HealPoint.h"
#include "MemoryTag.h"

namespace gmk {

HealPoint* HealPoint::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) HealPoint(parent, id, no);
    }
    return 0;
}

HealPoint* HealPoint::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) HealPoint(parent, point);
    }
    return 0;
}

HealPoint::~HealPoint() {}

bool HealPoint::Query() {
    if (CheckCommonState() == 0) {
        fn_803EDB18(&mModel);
        return true;
    }
    return false;
}

void HealPoint::Draw() {
    if (GetCurrentModel() != 0) {
        fn_803ED774(GetCurrentModel());
    }
}

bool HealPoint::Slot5() {
    if (mModel.IsLoading()) {
        return true;
    }
    if (mColli.IsLoading()) {
        return true;
    }
    return mUnk54C.IsLoading() != 0;
}

bool HealPoint::Slot22() {
    return mState == 2 && !IsFreezeTask();
}

atn::Model* HealPoint::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
