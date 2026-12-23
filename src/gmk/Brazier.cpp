#include "gmk/Brazier.h"
#include "MemoryTag.h"

namespace gmk {

Brazier* Brazier::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Brazier(parent, id, no);
    }
    return 0;
}

Brazier* Brazier::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        Brazier* gimmick = new (MEMORY_TAG_12, "", "", 0) Brazier(parent, point->mGimmickId, point->mNo);
        if (gimmick != 0) {
            gimmick->mPosition = point->mPosition;
            gimmick->mRotation = atn::Vector3(0.0f, point->mRotationY, 0.0f);
            gimmick->mScale = atn::Vector3(1.0f, 1.0f, 1.0f);
            gimmick->mPoint = point;
        }
        return gimmick;
    }
    return 0;
}

Brazier::Brazier(atn::Task* parent, int id, int no)
    : GimmickCommon(parent, id, no),
      mModel(8, 0x20),
      mUnk4C4(8, 0x20),
      mUnk944(0.0f, 0.0f, 0.0f),
      mUnk950(0.0f),
      mUnk954(3.0f),
      mUnk958(0),
      mUnk95C(0),
      mUnk960(-1),
      mPoint(0),
      mUnk968(1) {
    mState = 0;
    mColli.SetFlags(8);
    mColli.SetOwner(this);
    mUnkE8 = 6;
    mUnkEC = 0;
}

Brazier::~Brazier() {}

bool Brazier::Query() {
    return CheckCommonState() == 0;
}

bool Brazier::Slot22() {
    bool result = false;
    bool active = true;
    if (mPoint != 0 && mPoint->mUnk7C == 0) {
        active = false;
    }
    if (active && mState == 1) {
        result = true;
    }
    return result;
}

atn::Model* Brazier::GetCurrentModel() {
    if (mState != 5) {
        return &mModel;
    }
    return &mUnk4C4;
}

}  // namespace gmk
