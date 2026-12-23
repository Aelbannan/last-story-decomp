#include "chr/ControlDropDown.h"

#include "chr/ControlExtern.h"

namespace chr {

ControlDropDownQuadruped::ControlDropDownQuadruped(CharaTask* owner, const atn::Vector3& a)
    : ControlDropDown(owner, a) {}

int ControlDropDownQuadruped::VFunc01() {
    float a = 0.0f;
    float b = 1.6f;
    atn::Model& model = mOwner->mModel;
    if (mOwner->mModel.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        CharaTask* owner = mOwner;
        if (owner->mType == 2 || owner->mType == 3) {
            owner->mPrevSkill = owner->mSkill;
            owner->mSkill = 0;
            mOwner->fn_8015495C(0, 1, 1, 1);
        }
        return 1;
    }
    if (model.GetMotionFrame(0) <= 14.0f) {
        CharaTask* owner = mOwner;
        atn::Vector3 v(owner->mUnk574);
        v.x += mUnk0C.x;
        v.y += mUnk0C.y;
        v.z += mUnk0C.z;
        owner->mUnk574 = v;
        a = 1.0f;
    }
    atn::Vector3 position(mOwner->mPosition);  // the original makes this copy and does not use it
    mOwner->ControlActionSub(a, mOwner->mRotation, b, 0);
    return 0;
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlDropDown::~ControlDropDown() {}

}  // namespace chr
