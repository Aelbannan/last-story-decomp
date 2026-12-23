#include "gmk/Cannon.h"
#include "MemoryTag.h"

namespace gmk {

Cannon* Cannon::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Cannon(parent, id, no);
    }
    return 0;
}

Cannon::Cannon(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(8, 0x20),
      mUnk4C4(8, 0x20),
      mShootWait(-1),
      mShootWaitRand(0),
      mUnk8B4(0),
      mUnk918(30),
      mUnk91C(0.5f),
      mUnk920(100.0f),
      mWindDirection(0.3f, 0.0f, 0.0f) {
    mState = 0;
}

Cannon::~Cannon() {}

bool Cannon::Query() {
    if (CheckCommonState() == 0) {
        fn_803EDB18(&mModel);
        fn_803EDB18(&mUnk4C4);
        return true;
    }
    return false;
}

void Cannon::Draw() {
    if (GetCurrentModel() != 0) {
        fn_803ED774(GetCurrentModel());
    }
}

bool Cannon::Slot5() {
    bool isLoading = false;
    if (mModel.IsLoading() || mUnk4C4.IsLoading()) {
        isLoading = true;
    }
    if (mUnk894.IsLoading() || mUnk8A0.IsLoading()) {
        isLoading = true;
    }
    return isLoading;
}

atn::Model* Cannon::GetCurrentModel() {
    if (mState < 6) {
        return &mModel;
    }
    return &mUnk4C4;
}

}  // namespace gmk
