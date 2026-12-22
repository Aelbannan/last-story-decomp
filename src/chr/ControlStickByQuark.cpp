#include "chr/ControlStickByQuark.h"

#include <boost/bind.hpp>

#include "MemoryTag.h"
#include "chr/ControlDamage.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlExtern.h"

namespace atn {
class EffectManager;
}

namespace chr {
class ControlBase;
}

// Current symbols of the atn::EffectManager singleton at 0x8087F3C0 and of 0x80239DAC, one of its
// group methods, like GroupClear and GroupClrFlag in LastWorld_tools.rso. Those take the group as
// an untyped address; a control passes itself.
extern "C" atn::EffectManager* gPlayEffectGlobal__3gmk;
extern "C" void BeginPlayEffect__3gmkFPQ23gmk16PlayEffectGlobalP13GimmickCommonii(atn::EffectManager* manager,
                                                                                  const chr::ControlBase* group, int id,
                                                                                  unsigned int flags);

namespace chr {

void ControlStickByQuark::VFunc05() { mOwner->mUnkF1C = 0; }

void ControlThrustForQuarkStand::VFunc05() {
    lbl_8087EFA8->mUnk3A4 = 1.0f;
    lbl_8087EFA8->mUnk240 = 0;
}

atn::Vector3 ControlThrustForGhoul::VFunc03() { return mUnk10; }

void ControlThrustForGhoul::VFunc14() {}

void ControlThrustForGhoul::VFunc05() {
    lbl_8087EFA8->mUnk3A4 = 1.0f;
    lbl_8087EFA8->mUnk240 = 0;
}

ControlAbsorbed::ControlAbsorbed(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x41;
    fn_8016DA4C(mOwner);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    fn_80097C08(&model, 0, 0x20C, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlAbsorbed::VFunc01() { return 0; }

int ControlStickSword::VFunc01() {
    if (mUnk08->mModel.GetMotionFrame(0) >= fn_80097D7C(&mUnk08->mModel, 0)) {
        mUnk08->SetDead();
        return 1;
    }
    return 0;
}

int ControlStickSwordSp::fn_80196C68() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (mUnk18 == 1 && model.GetMotionFrame(0) >= fn_80097D7C(&model, 0)) {
        result = 1;
    }
    return result;
}

void ControlMatHoldGuard::VFunc05() { lbl_8087EFA8->mUnk3A4 = 1.0f; }

atn::Vector3 ControlThrown::VFunc03() { return mUnk08; }

ControlThrownAway::ControlThrownAway(CharaTask* owner, CharaTask::UnkF1C* a, int b)
    : ControlBase(owner), mUnk08(a), mUnk0C(b) {
    mOwner->mUnk560 = 0x72;
    mOwner->mUnkF1C = mUnk08;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    fn_80097C08(&model, 0, 0x224, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

ControlThrownAway::~ControlThrownAway() {
    if (mOwner != 0) {
        mOwner->SetUnkF1C(0);
    }
}

atn::Vector3 ControlThrownAway::VFunc03() {
    atn::Vector3 position(mOwner->mPosition);
    position.y -= 10.0f;
    return position;
}

boost::function<void()> ControlThrownAvoid::VFunc02() {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlDropDown(mOwner, mUnk0C));
}

boost::function<void()> ControlThrownSkelton::VFunc02() {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlThrownBreakSkelton(mOwner));
}

ControlThrownBreakSkelton::ControlThrownBreakSkelton(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x71;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    fn_80097C08(&model, 0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
}

int ControlThrownBreakSkelton::VFunc01() {
    if (mOwner->mModel.GetMotionFrame(0) >= fn_80097D7C(&mOwner->mModel, 0)) {
        return 1;
    }
    mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 0);
    return 0;
}

boost::function<void()> ControlThrownBreakSkelton::VFunc02() {
    return boost::bind(&CharaTask::fn_8015EFAC, mOwner, 1);
}

ControlThreadCatch::~ControlThreadCatch() { Reset__Q23gmk13PlayEffectSubFii(&mUnk20, 3, 0); }

void ControlThreadCatch::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

boost::function<void()> ControlThreadCatch::VFunc02() {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlThreadRelease(mOwner));
}

int ControlThreadDead::VFunc01() {
    if (mOwner->mModel.GetMotionFrame(0) >= fn_80097D7C(&mOwner->mModel, 0)) {
        mOwner->mColliCapsule.SetFlags(1);
        return 1;
    }
    return 0;
}

void ControlThreadDead::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

ControlThreadRelease::ControlThreadRelease(CharaTask* owner) : ControlBase(owner) {
    atn::Model& model = mOwner->mModel;
    if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
        model.mUnk34C = 1;
        model.mMotionSets[0].mUnk20 = 1.0f;
        fn_80097C08(&model, 0, 0x32, 0.0f, 1, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
        mUnk08 = 1;
    } else {
        mOwner->mUnk560 = 0x77;
        model.mUnk34C = 1;
        model.mMotionSets[0].mUnk20 = 1.0f;
        fn_80097C08(&model, 0, 0x3C, 0.0f, 0, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
        mUnk08 = 0;
    }
}

int ControlThreadRelease::VFunc01() {
    if (mUnk08 != 0) {
        return 1;
    }
    atn::Model& model = mOwner->mModel;
    return model.GetMotionFrame(0) >= fn_80097D7C(&model, 0);
}

int ControlCaughtSkelton::VFunc01() {
    mOwner->SetPosition(mUnk0C->GetTranslation());
    mOwner->mRotation = mUnk08->mRotation;
    return 0;
}

int ControlThrownSimple::VFunc01() {
    CharaTask* owner = mOwner;
    owner->mPosition = owner->mPosition + mUnk14;
    int rate = gPlayEffectDrawGlobal__3gmk->mUnk030;
    float step = lbl_8087EFA8->mUnk3A4;
    float gravity = 0.5f * (-98.1f / (float)(rate * rate));
    mUnk14.y += step * gravity;
    mUnk20--;
    return 0;
}

atn::Vector3 ControlThrownSimple::VFunc03() { return mUnk08; }

ControlAbsorbedHPReleased::ControlAbsorbedHPReleased(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x83;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    fn_80097C08(&model, 0, 0x229, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlAbsorbedHPReleased::VFunc01() {
    atn::Model& model = mOwner->mModel;
    return model.GetMotionFrame(0) >= fn_80097D7C(&model, 0);
}

atn::Vector3 ControlCliffhangZanGurg::VFunc03() {
    atn::Model& model = mOwner->mModel;
    int node = fn_80092814(&model, "hips", 0);
    const atn::Matrix3x4* matrix = node < 0 ? 0 : &model.mUnk008.mNodeMtx[node];
    atn::Vector3 position(matrix->GetTranslation());
    position.y -= 15.0f;
    return position;
}

atn::Vector3 ControlStickZanGurgStand::VFunc03() {
    atn::Model& model = mOwner->mModel;
    int node = fn_80092814(&model, "hips", 0);
    const atn::Matrix3x4* matrix = node < 0 ? 0 : &model.mUnk008.mNodeMtx[node];
    atn::Vector3 position(matrix->GetTranslation());
    position.y -= 15.0f;
    return position;
}

boost::function<void()> ControlStickZanGurgStand::VFunc02() {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlGetUp(mOwner));
}

ControlStickZanGurgCliff::ControlStickZanGurgCliff(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b)
    : ControlBase(owner), mUnk08(a), mUnk14(b) {
    mOwner->mUnk560 = 0x88;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    fn_80097C08(&model, 0, 0x22E, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

atn::Vector3 ControlStickZanGurgCliff::VFunc03() {
    atn::Model& model = mOwner->mModel;
    int node = fn_80092814(&model, "hips", 0);
    const atn::Matrix3x4* matrix = node < 0 ? 0 : &model.mUnk008.mNodeMtx[node];
    atn::Vector3 position(matrix->GetTranslation());
    position.y -= 15.0f;
    return position;
}

boost::function<void()> ControlStickZanGurgCliff::VFunc02() {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlGetUp(mOwner));
}

ControlReflectLaser::~ControlReflectLaser() {
    if (gPlayEffectGlobal__3gmk != 0) {
        BeginPlayEffect__3gmkFPQ23gmk16PlayEffectGlobalP13GimmickCommonii(gPlayEffectGlobal__3gmk, this, -2, 0);
    }
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlStickByQuark::~ControlStickByQuark() {}

ControlThrust::~ControlThrust() {}

ControlThrustForCrab::~ControlThrustForCrab() {}

ControlThrustForKraken::~ControlThrustForKraken() {}

ControlThrustForQuarkStand::~ControlThrustForQuarkStand() {}

ControlThrustForGhoul::~ControlThrustForGhoul() {}

ControlThrustForCocoon::~ControlThrustForCocoon() {}

ControlStickSwordSp::~ControlStickSwordSp() {}

ControlMatHoldGuard::~ControlMatHoldGuard() {}

ControlMatHoldPre::~ControlMatHoldPre() {}

ControlMatHold::~ControlMatHold() {}

ControlMatHoldRelease::~ControlMatHoldRelease() {}

ControlMatHoldDamage::~ControlMatHoldDamage() {}

ControlThrown::~ControlThrown() {}

ControlThrownAvoid::~ControlThrownAvoid() {}

ControlThrownSkelton::~ControlThrownSkelton() {}

ControlBoundShade::~ControlBoundShade() {}

ControlAbsorbedHP::~ControlAbsorbedHP() {}

ControlCliffhangZanGurg::~ControlCliffhangZanGurg() {}

ControlEndCliffhangZanGurg::~ControlEndCliffhangZanGurg() {}

ControlStickZanGurgStand::~ControlStickZanGurgStand() {}

ControlStickZanGurgCliff::~ControlStickZanGurgCliff() {}

}  // namespace chr
