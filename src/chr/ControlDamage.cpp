#include "chr/ControlDamage.h"

#include <boost/bind.hpp>

#include "MP/Manager2.h"
#include "atn/RenderConfig.h"
#include "chr/ControlExtern.h"

namespace chr {

int ControlDamage::VFunc01() {
    float step = atn::RenderConfig::instance_->mFrameStep;
    mUnk14 = mUnk14 - step;
    atn::Model& model = mOwner->mModel;
    int result = 0;
    if ((model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) && mOwner->mUnk574.y > -0.01f) || mUnk14 <= 0.0f) {
        result = 1;
    }
    fn_8013CB68(mOwner, 0.0f, mUnk08, mOwner->mMoveSpeed, 0);
    return result;
}

int ControlGuard::VFunc01() {
    float step = atn::RenderConfig::instance_->mFrameStep;
    mUnk18 = mUnk18 - step;
    atn::Model& model = mOwner->mModel;
    int result = 0;
    if ((model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) && mOwner->mUnk574.y > -0.01f) || mUnk18 <= 0.0f) {
        result = 1;
    }
    fn_8013CB68(mOwner, 0.0f, mUnk08, mOwner->mMoveSpeed, 0);
    return result;
}

int ControlAvoid::VFunc01() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0) && mOwner->mUnk574.y > -0.01f) {
        result = 1;
    }
    fn_8013CB68(mOwner, 0.0f, mUnk08, mOwner->mMoveSpeed, 0);
    return result;
}

int ControlKnockdown::fn_801AE41C() {
    if (mUnk14 > 0x5A) {
        return 1;
    }
    atn::Model& model = mOwner->mModel;
    switch (mUnk18) {
    case 0: {
        int result = 0;
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) && mOwner->mUnk574.y > -0.01f) {
            result = 1;
        }
        return result;
    }
    case 3:
        return mUnk14 > 0xF;
    }
    return 0;
}

boost::function<void()> ControlKnockdown::VFunc02() {
    if (mUnk24) {
        return mUnk24;
    }
    return boost::bind(&CharaTask::fn_8015ECC4, mOwner);
}

void ControlKnockdown::VFunc05() {
    if (mOwner->IsUnkD()) {
        mOwner->mColliCapsule.SetFlags(1);
    }
    fn_80176DFC(mOwner, 0, 0, 0);
}

int ControlGetUp::VFunc01() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0)) {
        result = 1;
        if (mOwner->mType == 0 && lbl_8087F610 != 0 && lbl_8087F610->mMode540 != 2) {
            fn_804DA694(lbl_8087F610);
        }
    }
    fn_8013CB68(mOwner, 0.0f, mOwner->mRotation, mOwner->mMoveSpeed, 0);
    return result;
}

ControlRevival::ControlRevival(CharaTask* owner, int time) : ControlBase(owner), mUnk08(time) {
    mOwner->mUnk560 = 0x1C;
    mOwner->mModel.SetMotionSpeed(0, 0.0f);
}

int ControlRevival::VFunc01() {
    int result = 0;
    if (--mUnk08 < 0) {
        mOwner->mColliCapsule.SetFlags(1);
        fn_8015495C(mOwner, 0, 1, 1, 1);
        result = 1;
    }
    return result;
}

void ControlRevival::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

void ControlRevival::VFunc14() {
    mOwner->mModel.mMotionBuffers[mOwner->mUnk524].mTranslation.Set(0.0f, 0.0f, 0.0f);
}

int ControlRevivalSkelton::VFunc01() {
    int result = 0;
    if (mOwner->mModel.GetMotionFrame(0) <= 0.0f) {
        mOwner->mColliCapsule.SetFlags(1);
        fn_8015495C(mOwner, 0, 1, 1, 1);
        result = 1;
    }
    return result;
}

boost::function<void()> ControlRevivalSkelton::VFunc02() {
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

void ControlRevivalSkelton::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

int ControlFallDead::fn_801AF81C() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (mUnk08 == 2 && model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

int ControlDamageLastOne::fn_801B0260() {
    atn::Model& model = mOwner->mModel;
    switch (mUnk20) {
    case 10:
    case 12: {
        int result = 0;
        if (model.mMotionSets[0].mMotionNo == 0x30 && model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            result = 1;
        }
        return result;
    }
    }
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlKnockdown::~ControlKnockdown() {}

ControlFallDead::~ControlFallDead() {}

ControlGuarded::~ControlGuarded() {}

ControlDamageLastOne::~ControlDamageLastOne() {}

}  // namespace chr
