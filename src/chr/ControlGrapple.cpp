#include "chr/ControlGrapple.h"

#include <boost/bind.hpp>
#include <math.h>
#include <stdlib.h>

#include "Config.h"
#include "GameUI.h"
#include "GameUIInline.h"
#include "MemoryTag.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/MatrixUtil.h"
#include "atn/Sphere.h"

namespace chr {

ControlJumpAt::ControlJumpAt(CharaTask* owner, const atn::Vector3& position, CharaTask* target)
    : ControlBase(owner), mUnk08(position), mUnk14(target) {
    mOwner->SetCtrlModeSub(0x7B);
    mOwner->mColliCapsule.ClearFlags(1);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x146, 1.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    mOwner->SetPosition(position);
}

int ControlJumpAt::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    float rate = model->GetMotionFrame(0) / model->GetMotionEndFrame(0);
    atn::Vector3 position(atn::Lerp(mUnk08, mUnk14->GetPosition(), rate));
    mOwner->SetPosition(position);
    atn::Vector3 rotation(mUnk14->GetDirection());
    rotation.y += (float)M_PI;
    mOwner->SetRotation(rotation);
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        mUnk14->SetProgramControl(new (MEMORY_TAG_0, "", "", 0) ControlGrappled(mUnk14, mOwner));
        return 1;
    }
    return 0;
}

boost::function<void()> ControlJumpAt::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlGrapple(mOwner, mUnk14));
}

int ControlGrapple::VFunc01() {
    atn::Vector3 position(mUnk08->GetPosition());
    atn::Vector3 offset(0.0f, 0.0f, 0.5f);
    offset.Transform(atn::RotMatrix('y', mUnk08->GetDirection().y));
    position += offset;
    mOwner->SetPosition(position);
    atn::Vector3 rotation(mUnk08->GetDirection());
    rotation.y += (float)M_PI;
    mOwner->SetRotation(rotation);
    if (mOwner->IsUnkI()) {
        mOwner->SetDead();
        atn::Vector3 direction(0.0f, 0.0f, -2.0f);
        direction.Transform(atn::RotMatrix('y', mUnk08->GetDirection().y));
        mUnk08->StartDamageReaction(direction, -1);
        return 1;
    }
    if (mUnk08->mCtrlMode != 6 || mUnk08->mCtrlModeSub != 0x7D) {
        return 1;
    }
    return 0;
}

boost::function<void()> ControlGrapple::VFunc02() const {
    atn::Vector3 direction(0.0f, 0.0f, 2.0f);
    direction.Transform(atn::RotMatrixY(mUnk08->GetDirection().y));
    return boost::bind(&CharaTask::StartKnockdown, mOwner, direction, -1, false);
}

ControlGrappled::ControlGrappled(CharaTask* owner, CharaTask* a) : ControlBase(owner), mUnk08(a), mUnk0C(60) {
    mOwner->SetCtrlModeSub(0x7D);
    mOwner->fn_8016DA4C();
    if (mOwner->GetCrouch() != 0) {
        mOwner->SetCrouch(0);
    }
    if (mOwner->GetHide() != 0) {
        mOwner->fn_801539E0();
    }
    if (mOwner->GetGuard() != 0) {
        mOwner->SetGuard(0);
    }
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x1DA, 0.0f, 1, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
}

int ControlGrappled::VFunc01() {
    if (mOwner->IsPlayer()) {
        GameUI::Order()->mIsLeverShown = 1;
        if (mUnk0C > 0 && Config::Order()->GetKeyInput().fn_8012476C(0x22)) {
            mUnk0C--;
        }
    } else if (rand() % 3 == 0) {
        mUnk0C--;
    }
    if (mUnk0C <= 0) {
        mUnk08->SetProgramControl(new (MEMORY_TAG_0, "", "", 0) ControlGrappleThrown(mUnk08, mOwner));
        return 1;
    }
    mOwner->mStatus.mBaseParam.mHPRecovery -= 0.1f;
    if (mOwner->mStatus.mHP <= 1.0f) {
        mOwner->SetDead();
        atn::Vector3 direction(0.0f, 0.0f, 2.0f);
        direction.Transform(atn::RotMatrix('y', mOwner->GetDirection().y));
        mUnk08->StartDamageReaction(direction, -1);
        return 1;
    }
    if (mUnk08->mCtrlMode != 6 || mUnk08->mCtrlModeSub != 0x7C) {
        return 1;
    }
    return 0;
}

boost::function<void()> ControlGrappled::VFunc02() const {
    if (mOwner->GetStatus()->GetCondition_20()) {
        atn::Vector3 direction(0.0f, 0.0f, -2.0f);
        direction.Transform(atn::RotMatrixY(mOwner->GetDirection().y));
        return boost::bind(&CharaTask::StartKnockdown, mOwner, direction, -1, false);
    }
    if (mUnk0C > 0) {
        atn::Vector3 direction(0.0f, 0.0f, -2.0f);
        direction.Transform(atn::RotMatrixY(mOwner->GetDirection().y));
        return boost::bind(&CharaTask::StartDamageReaction, mOwner, direction, -1);
    }
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlGrappledThrow(mOwner, mUnk08));
}

int ControlGrappleThrown::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    if (model->GetMotionFrame(0) < 112.0f) {
        atn::Vector3 rotation(mOwner->GetDirection());
        rotation.y += (float)M_PI / 112.0f;
        mOwner->SetRotation(rotation);
        atn::Vector3 move(0.0f, -98.1f / (float)(Config::Order()->mFrameRate * Config::Order()->mFrameRate),
                          0.125f);
        move.Transform(atn::EulerMatrix(mOwner->GetDirection()));
        atn::ColliEntry entry;
        atn::Sphere sphere = mOwner->fn_80176548(mOwner->GetPosition());
        atn::ColliList::GetInstance()->FindSphereHit(&entry, sphere.mCenter, move, sphere.mRadius, 0x80000000,
                                   mOwner->GetColliCapsule(), 0);
        atn::Vector3 position;
        position = entry.mPosition;
        position -= mOwner->GetColliOffset();
        position.y -= sphere.mRadius;
        mOwner->SetPosition(position);
    }
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        return 1;
    }
    return 0;
}

ControlGrappledThrow::ControlGrappledThrow(CharaTask* owner, CharaTask* a) : ControlBase(owner), mUnk08(a) {
    mOwner->SetCtrlModeSub(0x7F);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x1DB, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
}

int ControlGrappledThrow::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    if (model->GetMotionFrame(0) < 112.0f) {
        atn::Vector3 rotation(mOwner->GetDirection());
        rotation.y += (float)M_PI / 112.0f;
        mOwner->SetRotation(rotation);
    }
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        return 1;
    }
    return 0;
}

}  // namespace chr
