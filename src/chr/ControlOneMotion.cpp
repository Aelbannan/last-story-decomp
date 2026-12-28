#include "chr/ControlOneMotion.h"

#include <macros.h>

#include "atn/MatrixUtil.h"

namespace chr {

ControlOneMotion::ControlOneMotion(CharaTask* owner, int motionNo, int loop, int time, float startFrame, float endFrame)
    : ControlBase(owner), mUnk0C(loop), mUnk10(0), mUnk14(0) {
    mOwner->mCtrlModeSub = 0x27;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (startFrame >= 0.0f) {
        model.SetMotionFrame(0, startFrame);
    }
    model.ClearMotion(3, 0.0f);
    mUnk08 = endFrame >= 0.0f ? endFrame : model.GetMotionEndFrame(0);
    if (loop != 0 && time > 0) {
        mUnk10 = time;
    }
    mOwner->ClearTwist();
    mOwner->ClearUpperRandomMotion();
    mOwner->SetInertia(0.0f);
    mOwner->SetVelocity(atn::constant::VEC3_ZERO);
}

int ControlOneMotion::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (mUnk0C == 0) {
        if (model.GetMotionFrame(0) >= mUnk08) {
            return 1;
        }
    } else if (mUnk10 > 0) {
        if (mUnk10 <= ++mUnk14) {
            return 1;
        }
    }
    return 0;
}

ControlOneMotionTarget::ControlOneMotionTarget(CharaTask* owner, int motionNo, const atn::Matrix3x4* target, int loop)
    : ControlBase(owner), mUnk08(target) {
    mOwner->mCtrlModeSub = 0x27;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    model.ClearMotion(3, 0.0f);
    mOwner->ClearTwist();
    mOwner->ClearUpperRandomMotion();
    mOwner->SetInertia(0.0f);
    mOwner->SetVelocity(atn::constant::VEC3_ZERO);
}

int ControlOneMotionTarget::VFunc01() {
    atn::Model& model = mOwner->mModel;
    atn::Vector3 pos(mOwner->GetPosition());
    atn::Vector3 targetPos = atn::GetTranslation(*mUnk08);
    atn::Vector3 dir = targetPos - pos;
    dir.y = 0.0f;
    dir.Normalize();
    atn::Vector3 rot(mOwner->GetDirection());
    atn::Vector3 targetRot = atn::GetRotationFromDirection(dir);
    float angle = atn::NormalizeAngle(targetRot.y - rot.y);
    if (fabsf(angle) > (float)M_PI / 10.0f) {
        angle = (angle > 0.0f ? 1.0f : -1.0f) * fabsf(angle);
    }
    rot.y += angle;
    mOwner->SetRotation(rot);
    if (!model.mMotionSets[0].mLoop && model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    return 0;
}

ControlOneMotionTransition::ControlOneMotionTransition(CharaTask* owner, int motionNo, const atn::Vector3& offset)
    : ControlBase(owner), mUnk14(offset) {
    mOwner->mCtrlModeSub = 0x27;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, motionNo, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    model.ClearMotion(3, 0.0f);
    mOwner->ClearTwist();
    mOwner->ClearUpperRandomMotion();
    mOwner->SetInertia(0.0f);
    mOwner->SetVelocity(atn::constant::VEC3_ZERO);
    mUnk08 = mOwner->mPosition;
}

int ControlOneMotionTransition::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float rate = MIN(MAX(0.0f, model.GetMotionFrame(0) / model.GetMotionEndFrame(0)), 1.0f);
    mOwner->mPosition = atn::Lerp(mUnk08, mUnk08 + mUnk14, rate);
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    return 0;
}

}  // namespace chr
