#include "gmk/Coffin.h"
#include "MemoryTag.h"

namespace gmk {

Coffin* Coffin::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Coffin(parent, point);
    }
    return 0;
}

Coffin::Coffin(atn::Task* parent, const gs::GimmickPoint* point)
    : GimmickCommon(parent, point->mGimmickId, point->mNo),
      mModel(8, 0x20),
      mPoint(point),
      mUnk688(0),
      mUnk68C(0),
      mUnk690(0),
      mUnk694(0),
      mUnk698(0) {
    mState = 0;
}

Coffin::~Coffin() {}

bool Coffin::Query() {
    if (CheckCommonState() == 0) {
        fn_803EDB18(&mModel);
        return true;
    }
    return false;
}

void Coffin::Draw() {
    mModel.DrawRegister();
}

atn::Model* Coffin::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
