#include "gmk/FallingTower.h"
#include "MemoryTag.h"

namespace gmk {

FallingTower* FallingTower::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FallingTower(parent, id, no);
    }
    return 0;
}

FallingTower::FallingTower(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(8, 0x20),
      mUnk558(0),
      mUnk55C(0),
      mUnk560(0),
      mUnk564(0),
      mUnk588(1.0f),
      mUnk5CC(0.0f),
      mUnk5D0(0.0f),
      mUnk5D4(0.0f),
      mUnk5D8(mUnk594),
      mUnk5DC(mUnk594) {
    mState = 0;
}

FallingTower::~FallingTower() {}

bool FallingTower::Query() {
    if (CheckCommonState() == 0) {
        fn_803EDB18(&mModel);
        return true;
    }
    return false;
}

void FallingTower::Draw() {
    if (GetCurrentModel() != 0) {
        fn_803ED774(GetCurrentModel());
    }
}

bool FallingTower::Slot5() {
    bool isLoading = false;
    if (mModel.IsLoading() || mColli.IsLoading() || mUnk54C.IsLoading()) {
        isLoading = true;
    }
    return isLoading;
}

atn::Model* FallingTower::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
