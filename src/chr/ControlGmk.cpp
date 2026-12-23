#include "chr/ControlGmk.h"

#include <cmath>
#include <float.h>

#include <boost/bind.hpp>

#include "GimmickCommon.h"
#include "Np131LivingArmor.h"
#include "chr/ControlExtern.h"

namespace chr {

ControlGmkCoffinOpening::ControlGmkCoffinOpening(CharaTask* owner, const atn::Vector3& position, float angle)
    : ControlBase(owner), mUnk08(0) {
    mOwner->mActionMode = 0;
    mOwner->SetUnk560(0x5B);
    mOwner->SetPosition(position);
    mOwner->SetRotation(atn::Vector3(0.0f, angle, 0.0f));
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x231, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlGmkCoffinOpening::VFunc01() {
    if (mUnk08 == 0) {
        atn::Model& model = mOwner->mModel;
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            model.mUnk34C = 1;
            model.mMotionSets[0].mUnk20 = 1.0f;
            model.SetMotion(0, 0x232, 0.0f, 1, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
            mUnk08 = 1;
        }
    }
    return 0;
}

ControlGmkCoffinOpen::ControlGmkCoffinOpen(CharaTask* owner, const atn::Vector3& position, float angle, int a)
    : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->SetUnk560(0x5C);
    mOwner->SetPosition(position);
    mOwner->SetRotation(atn::Vector3(0.0f, angle, 0.0f));
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    if (a != 0) {
        model.SetMotion(0, 0x234, 0.0f, 0, 0, 0.1f, 1);
    } else {
        model.SetMotion(0, 0x233, 0.0f, 0, 0, 0.1f, 1);
    }
    model.SetMotionSpeed(0, 1.0f);
}

int ControlGmkCoffinOpen::VFunc01() {
    atn::Model& model = mOwner->mModel;
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

ControlGmkTrapBat::ControlGmkTrapBat(CharaTask* owner, float damage) : ControlBase(owner), mUnk08(damage) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x5E;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x236, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlGmkTrapBat::VFunc01() {
    mOwner->mStatus.mUnkE8.mUnk8C -= mUnk08;
    if (mOwner->mStatus.mHP <= 2.0f) {
        mOwner->SetDead();
        return 1;
    }
    return 0;
}

int ControlGmkBreakArmor::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    if ((float)__fabs(model.GetMotionFrame(0) - 18.0f) < FLT_EPSILON) {
        if (mUnk0C != 0) {
            mUnk0C->fn_8054770C(mGimmick);
        }
    } else if ((float)__fabs(model.GetMotionFrame(0) - 20.0f) < FLT_EPSILON) {
        if (mGimmick != 0) {
            mGimmick->Slot26(1);
        }
    }
    return 0;
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlGmkCoffinGetUp::~ControlGmkCoffinGetUp() {}

}  // namespace chr
