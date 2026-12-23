#include "chr/ControlStickByQuark.h"

#include <boost/bind.hpp>

#include "MemoryTag.h"
#include "atn/EffectManager.h"
#include "GameTask.h"
#include "GameUI.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "chr/ControlDamage.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlExtern.h"
#include "db/Database.h"

extern "C" void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float speed, float a);

namespace chr {

static const float PI = 3.1415927f;

// Point between a (rate 0) and b (rate 1). atn::Lerp in MatrixUtil.h takes the rate by value, which gives other
// registers in 0x801953B8 and 0x80196548.
static inline atn::Vector3 LerpVector(const atn::Vector3& a, const atn::Vector3& b, const float& rate) {
    return (b - a) * rate + a;
}

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

static inline atn::Matrix3x4 TransMatrix(const atn::Vector3& v) {
    atn::Matrix3x4 result;
    PSMTXTrans(result.m, v.x, v.y, v.z);
    return result;
}

}  // namespace chr

// Current symbols of the atn::EffectManager singleton at 0x8087F3C0 and of 0x80239DAC, one of its
// group methods, like GroupClear and GroupClrFlag in LastWorld_tools.rso. Those take the group as
// an untyped address; a control passes itself.

namespace chr {

void ControlStickByQuark::VFunc05() { mOwner->mUnkF1C = 0; }

inline void ControlThrustForQuarkStand::Hit(const db::Skill* skill, const atn::Vector3& position,
                                            const atn::Vector3& rotation) {
    BattleTask* battle = BattleTask::instance_;
    battle->Explode(mOwner, skill, battle->GetHitId(), position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
}

int ControlThrustForQuarkStand::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float frame = model.GetMotionFrame(0);
    if (frame <= 20.0001f) {
        if (mUnk0C != 2) {
            atn::Vector3 position(LerpVector(mUnk1C, mUnk10, frame / 20.0f));
            mOwner->SetPosition(position);
        } else {
            atn::Vector3 position(mUnk10);
            mOwner->SetPosition(position);
        }
        atn::RenderConfig::instance_->mUnk240 = 1;
    } else if (mUnk0C == 2) {
        atn::RenderConfig::instance_->mUnk240 = !(frame >= 180.0f);
        if (model.GetMotionFrame(0) >= 120.0f && model.GetMotionFrame(0) < 165.0f) {
            float speed = atn::RenderConfig::instance_->mFrameStep - 0.05f;
            atn::RenderConfig::instance_->mFrameStep = 0.3f > speed ? 0.3f : speed;
            if (mUnk28 == 0 && model.GetMotionFrame(0) >= 130.0f) {
                mUnk28 = 1;
            }
        } else {
            atn::RenderConfig::instance_->mFrameStep = 1.0f;
        }
    } else if (frame <= 26.0001f) {
    } else if (frame <= 60.0001f) {
        atn::RenderConfig::instance_->mUnk240 = 0;
        atn::RenderConfig::instance_->mFrameStep = 1.0f;
        if (mUnk28 == 0 && model.GetMotionFrame(0) > 55.0f) {
            mUnk28 = 1;
            mOwner->fn_8016DA4C();
            const db::Skill* skill = mOwner->GetSkill();
            atn::Vector3 position(model.GetNodeMatrix("rightwepoint")->GetTranslation());
            Hit(skill, position, mOwner->mRotation);
        }
    } else if (frame > 90.0001f) {
        atn::Vector3 position(mOwner->mPosition);
        position += mUnk2C * (55.0f / 30.0f);
        mOwner->SetPosition(position);
        atn::Vector3 rotation(mOwner->mRotation);
        rotation.y = atn::NormalizeAngle(rotation.y + PI / (model.GetMotionEndFrame(0) - 90.0f));
        mOwner->SetRotation(rotation);
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        mOwner->mUnk570 = 0.0f;
        mOwner->mUnk574 = lbl_807C7030;
        return 1;
    }
    return 0;
}

void ControlThrustForQuarkStand::VFunc05() {
    atn::RenderConfig::instance_->mFrameStep = 1.0f;
    atn::RenderConfig::instance_->mUnk240 = 0;
}

atn::Vector3 ControlThrustForGhoul::VFunc03() const { return mUnk10; }

void ControlThrustForGhoul::VFunc14() {}

void ControlThrustForGhoul::VFunc05() {
    atn::RenderConfig::instance_->mFrameStep = 1.0f;
    atn::RenderConfig::instance_->mUnk240 = 0;
}

inline void ControlThrustForCocoon::Hit(const atn::Vector3& position, const atn::Vector3& rotation) {
    BattleTask* battle = BattleTask::instance_;
    battle->Explode(mOwner, db::GetSkill(mUnk28), battle->GetHitId(), position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
}

int ControlThrustForCocoon::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float frame = model.GetMotionFrame(0);
    atn::Vector3 position(mOwner->mPosition);
    atn::Vector3 rotation(mOwner->mRotation);
    if (frame < 25.0f) {
        position = LerpVector(mUnk14, mUnk08, frame / 30.0f);
        rotation.y += 0.1f * atn::NormalizeAngle(mUnk20 - rotation.y);
    } else if (frame > 175.0f) {
        float rate = (frame - 175.0f) / 50.0f;
        rate = 1.0f < rate ? 1.0f : rate;
        position = LerpVector(mUnk08, mUnk14, rate);
    } else {
        position = mUnk08;
        rotation.y = mUnk20;
        GameTask::instance_->mCamera.mUnk958 = 1.0f;
        if (!mUnk2C && model.GetMotionFrame(0) > 140.0f) {
            mUnk2C = true;
            Hit(model.GetNodeMatrix("rightwepoint")->GetTranslation(), mOwner->mRotation);
        }
    }
    rotation.x = atn::NormalizeAngle(rotation.x);
    rotation.y = atn::NormalizeAngle(rotation.y);
    rotation.z = atn::NormalizeAngle(rotation.z);
    mOwner->SetPosition(position);
    mOwner->SetRotation(rotation);
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    if ((mUnk24->mStatus.mUnk0C & 0x20) != 0x20 && model.GetMotionFrame(0) >= 240.0f) {
        return 1;
    }
    return 0;
}

ControlAbsorbed::ControlAbsorbed(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x41;
    mOwner->fn_8016DA4C();
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x20C, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlAbsorbed::VFunc01() { return 0; }

int ControlStickSword::VFunc01() {
    if (mUnk08->mModel.GetMotionFrame(0) >= mUnk08->mModel.GetMotionEndFrame(0)) {
        mUnk08->SetDead();
        return 1;
    }
    return 0;
}

int ControlStickSwordSp::fn_80196C68() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (mUnk18 == 1 && model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

int ControlMatHoldGuard::VFunc01() {
    if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
        mOwner->SetDead();
        return 1;
    }
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        atn::RenderConfig::instance_->mFrameStep = 1.0f;
        return 1;
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 8.0f) {
        float speed = model.GetMotionSpeed(0) - 0.1f;
        model.SetMotionSpeed(0, 0.05f > speed ? 0.05f : speed);
    }
    if (mOwner->mType == 0) {
        GameUI::instance_->mUnk738 = 1;
        if (mUnk0C > 0 && fn_801231D0(&Config::instance_->mUnk48C, 0) != 0) {
            mUnk0C--;
        }
    }
    atn::Matrix3x4 matrix(*mUnk08);
    matrix = matrix * TransMatrix(atn::Vector3(-5.0f, 0.0f, -9.0f));
    atn::Vector3 target(atn::GetTranslation(matrix));
    atn::Vector3 direction;
    CharaTask* owner = mOwner;
    atn::Vector3 position(atn::Lerp(owner->mPosition, target, 0.2f));
    owner->SetPosition(position);
    matrix.m[0][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[2][3] = 0.0f;
    const atn::Vector3 forward(0.0f, 0.0f, 1.0f);
    direction = forward;
    PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
    atn::Vector3 rotation(GetRotation(direction));
    mOwner->SetRotation(rotation);
    if (mUnk0C <= 0) {
        atn::RenderConfig::instance_->mFrameStep = 1.0f;
        return 1;
    }
    return 0;
}

void ControlMatHoldGuard::VFunc05() { atn::RenderConfig::instance_->mFrameStep = 1.0f; }

atn::Vector3 ControlThrown::VFunc03() const { return mUnk08; }

ControlThrownAway::ControlThrownAway(CharaTask* owner, const atn::Matrix3x4* a, int b)
    : ControlBase(owner), mUnk08(a), mUnk0C(b) {
    mOwner->mUnk560 = 0x72;
    mOwner->mUnkF1C = mUnk08;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x224, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

ControlThrownAway::~ControlThrownAway() {
    if (mOwner != 0) {
        mOwner->SetUnkF1C(0);
    }
}

atn::Vector3 ControlThrownAway::VFunc03() const {
    atn::Vector3 position(mOwner->mPosition);
    position.y -= 10.0f;
    return position;
}

int ControlThrownAvoid::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    if (model.GetMotionFrame(0) >= 8.0f) {
        mOwner->mUnkF1C = 0;
        float speed = PSVECMag((const Vec*)&mUnk0C);
        atn::Vector3 rotation(GetRotation(mUnk0C));
        fn_801426A4(mOwner, rotation, speed, 1.5f);
    } else if (mOwner->mUnkF1C != 0) {
        atn::Matrix3x4 matrix(*mOwner->mUnkF1C);
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
        atn::Vector3 rotation;
        rotation = atn::Vector3(0.0f, 0.0f, 1.0f);
        PSMTXMultVec(matrix.m, (const Vec*)&rotation, (Vec*)&rotation);
        atn::DirectionToRotation(rotation);
        rotation.x = rotation.z = 0.0f;
        mOwner->SetRotation(rotation);
        CharaTask* owner = mOwner;
        owner->SetPosition(atn::GetTranslation(*owner->mUnkF1C));
    }
    return 0;
}

boost::function<void()> ControlThrownAvoid::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlDropDown(mOwner, mUnk0C));
}

boost::function<void()> ControlThrownSkelton::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlThrownBreakSkelton(mOwner));
}

ControlThrownBreakSkelton::ControlThrownBreakSkelton(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x71;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
}

int ControlThrownBreakSkelton::VFunc01() {
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0)) {
        return 1;
    }
    mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 0);
    return 0;
}

boost::function<void()> ControlThrownBreakSkelton::VFunc02() const {
    return boost::bind(&CharaTask::fn_8015EFAC, mOwner, 1);
}

ControlThreadCatch::~ControlThreadCatch() { mUnk20.Stop(3, 0); }

void ControlThreadCatch::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

boost::function<void()> ControlThreadCatch::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlThreadRelease(mOwner));
}

int ControlThreadDead::VFunc01() {
    if (mOwner->mModel.GetMotionFrame(0) >= mOwner->mModel.GetMotionEndFrame(0)) {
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
        model.SetMotion(0, 0x32, 0.0f, 1, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
        mUnk08 = 1;
    } else {
        mOwner->mUnk560 = 0x77;
        model.mUnk34C = 1;
        model.mMotionSets[0].mUnk20 = 1.0f;
        model.SetMotion(0, 0x3C, 0.0f, 0, 0, 0.1f, 1);
        model.SetMotionSpeed(0, 1.0f);
        mUnk08 = 0;
    }
}

int ControlThreadRelease::VFunc01() {
    if (mUnk08 != 0) {
        return 1;
    }
    atn::Model& model = mOwner->mModel;
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

int ControlCaughtSkelton::VFunc01() {
    mOwner->SetPosition(mUnk0C->GetTranslation());
    mOwner->mRotation = mUnk08->mRotation;
    return 0;
}

int ControlThrownSimple::VFunc01() {
    CharaTask* owner = mOwner;
    owner->mPosition = owner->mPosition + mUnk14;
    int rate = Config::instance_->mUnk030;
    float step = atn::RenderConfig::instance_->mFrameStep;
    float gravity = 0.5f * (-98.1f / (float)(rate * rate));
    mUnk14.y += step * gravity;
    mUnk20--;
    return 0;
}

atn::Vector3 ControlThrownSimple::VFunc03() const { return mUnk08; }

boost::function<void()> ControlAbsorbedHP::VFunc02() const {
    if (mUnk14 > 0) {
        atn::Vector3 direction(0.0f, 0.0f, -1.0f);
        atn::Matrix3x4 matrix;
        PSMTXRotRad(matrix.m, 'y', mOwner->mRotation.y);
        PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlKnockdown(mOwner, direction, -1, 0));
    }
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlAbsorbedHPReleased(mOwner));
}

inline ControlAbsorbedHPReleased::ControlAbsorbedHPReleased(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x83;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x229, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlAbsorbedHPReleased::VFunc01() {
    atn::Model& model = mOwner->mModel;
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

atn::Vector3 ControlCliffhangZanGurg::VFunc03() const {
    atn::Model& model = mOwner->mModel;
    int node = model.GetNodeNoByName("hips", 0);
    const atn::Matrix3x4* matrix = node < 0 ? 0 : &model.mUnk008.mNodeMtx[node];
    atn::Vector3 position(matrix->GetTranslation());
    position.y -= 15.0f;
    return position;
}

atn::Vector3 ControlStickZanGurgStand::VFunc03() const {
    atn::Model& model = mOwner->mModel;
    int node = model.GetNodeNoByName("hips", 0);
    const atn::Matrix3x4* matrix = node < 0 ? 0 : &model.mUnk008.mNodeMtx[node];
    atn::Vector3 position(matrix->GetTranslation());
    position.y -= 15.0f;
    return position;
}

boost::function<void()> ControlStickZanGurgStand::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlGetUp(mOwner));
}

ControlStickZanGurgCliff::ControlStickZanGurgCliff(CharaTask* owner, const atn::Vector3& a, const atn::Vector3& b)
    : ControlBase(owner), mUnk08(a), mUnk14(b) {
    mOwner->mUnk560 = 0x88;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x22E, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

atn::Vector3 ControlStickZanGurgCliff::VFunc03() const {
    atn::Model& model = mOwner->mModel;
    int node = model.GetNodeNoByName("hips", 0);
    const atn::Matrix3x4* matrix = node < 0 ? 0 : &model.mUnk008.mNodeMtx[node];
    atn::Vector3 position(matrix->GetTranslation());
    position.y -= 15.0f;
    return position;
}

boost::function<void()> ControlStickZanGurgCliff::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlGetUp(mOwner));
}

ControlReflectLaser::~ControlReflectLaser() {
    if (atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->GroupClear(this, -2, 0);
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
