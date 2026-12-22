#include "chr/ControlCaught.h"

#include "chr/ControlExtern.h"

namespace chr {

void ControlCaught::VFunc05() {}

ControlRelease::ControlRelease(CharaTask* owner, int motionNo) : ControlBase(owner), mUnk08(0) {
    mUnk08 = (mOwner->mStatus.mUnk0C >> 5) & 1;
    if (mUnk08 != 0) {
        if (motionNo < 0) {
            motionNo = 0x2E;
        }
        atn::Model& model = mOwner->mModel;
        model.mUnk34C = 1;
        model.mMotionSets[0].mUnk20 = 1.0f;
        fn_80097C08(&model, 0, motionNo, 0.0f, 0, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
    } else {
        if (motionNo < 0) {
            motionNo = 0x68;
        }
        atn::Model& model = mOwner->mModel;
        model.mUnk34C = 1;
        model.mMotionSets[0].mUnk20 = 1.0f;
        fn_80097C08(&model, 0, motionNo, 0.0f, 0, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
    }
    mOwner->mUnk560 = 0x13;
    mOwner->mUnkF1C = 0;
}

int ControlRelease::VFunc01() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    if (mUnk08 != 0) {
        if (model.mMotionSets[0].mMotionNo == 0x2E && mOwner->mUnk574.y > -0.01f) {
            fn_80097C08(&model, 0, 0x31, 0.0f, 1, 0, 0.1f, 1);
            result = 1;
        }
    } else if (model.mMotionSets[0].mMotionNo == 0x68) {
        if (mOwner->mUnk574.y > -0.01f) {
            fn_80097C08(&model, 0, 0x69, 0.0f, 0, 0, 0.1f, 1);
        }
    } else if (model.GetMotionFrame(0) >= fn_80097D7C(&model, 0)) {
        result = 1;
    }
    fn_8013CB68(mOwner, 0.0f, mOwner->mRotation, 1.0f, 0);
    return result;
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlCaught::~ControlCaught() {}

}  // namespace chr
