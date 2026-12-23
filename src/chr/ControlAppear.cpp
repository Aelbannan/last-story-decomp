#include "chr/ControlAppear.h"

#include <boost/bind.hpp>

#include "chr/ControlExtern.h"

namespace chr {

void ControlAppear::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

ControlAppearEnd::ControlAppearEnd(CharaTask* owner, int motionNo, float frame) : ControlBase(owner) {
    mOwner->mUnk560 = 0x24;
    mOwner->mColliCapsule.SetFlags(1);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, motionNo, frame, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlAppearEnd::VFunc01() {
    float a = 0.0f;
    float b = 1.0f;
    atn::Vector3 rotation(mOwner->mRotation);
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    mOwner->ControlActionSub(a, rotation, b, 0);
    return 0;
}

boost::function<void()> ControlAppearEnd::VFunc02() const {
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

ControlAppearSkelton::ControlAppearSkelton(CharaTask* owner, const atn::Vector3& position)
    : ControlBase(owner), mUnk08(0), mUnk0C(0x37) {
    mOwner->mUnk560 = 0x23;
    mOwner->mColliCapsule.ClearFlags(1);
    mOwner->fn_8016E4C4(0);
    mOwner->mPosition = position;
    mOwner->mUnkF60.mUnk00 = position;
}

int ControlAppearSkelton::VFunc01() {
    if (mUnk08 == 0) {
        if (mUnk0C <= 0) {
            mOwner->fn_8016E4C4(1);
            atn::Model& model = mOwner->mModel;
            model.mUnk34C = 1;
            model.mMotionSets[0].mUnk20 = 1.0f;
            model.SetMotion(0, 0x2E, 1.0f, 0, 0, 0.1f, 1);
            model.SetMotionSpeed(0, -1.0f);
            model.SetMotionFrame(0, model.GetMotionEndFrame(0));
            mUnk08++;
        } else {
            mUnk0C--;
        }
    } else if (mOwner->mModel.GetMotionFrame(0) <= 0.0f) {
        mOwner->mColliCapsule.SetFlags(1);
        return 1;
    }
    return 0;
}

boost::function<void()> ControlAppearSkelton::VFunc02() const {
    if (mOwner != 0) {
        mOwner->fn_8016E4C4(1);
        mOwner->mColliCapsule.SetFlags(1);
    }
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

void ControlAppearSkelton::VFunc05() {
    if (mOwner != 0) {
        mOwner->fn_8016E4C4(1);
        mOwner->mColliCapsule.SetFlags(1);
    }
}

ControlAppearCoffin::ControlAppearCoffin(CharaTask* owner, const atn::Vector3& position)
    : ControlBase(owner), mUnk08(0x3C) {
    mOwner->mUnk560 = 0x23;
    mOwner->mColliCapsule.ClearFlags(1);
    mOwner->fn_8016E4C4(0);
    mOwner->mPosition = position;
    mOwner->mUnkF60.mUnk00 = position;
}

int ControlAppearCoffin::VFunc01() {
    if (mUnk08 <= 0) {
        mOwner->mColliCapsule.SetFlags(1);
        mOwner->fn_8016E4C4(1);
        return 1;
    }
    mUnk08--;
    return 0;
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlAppear::~ControlAppear() {}

}  // namespace chr
