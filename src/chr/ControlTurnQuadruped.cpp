#include "chr/ControlTurnQuadruped.h"

#include "Config.h"
#include "atn/ColliBase.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"

namespace chr {

ControlTurnQuadruped::ControlTurnQuadruped(CharaTask* owner, float angle) : ControlBase(owner) {
    mOwner->mCtrlModeSub = 0x56;
    mUnk08 = angle;
    if (mUnk08 < 0.0f) {
        mUnk0C = 1;
    } else {
        mUnk0C = 0;
    }
    mUnk10 = mOwner->mRotation;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    if (mUnk0C == 0) {
        model.SetMotion(0, 0x1EE, 0.0f, 0, 1, 0.1f, 1);
    } else {
        model.SetMotion(0, 0x1EF, 0.0f, 0, 1, 0.1f, 1);
    }
    model.SetMotionSpeed(0, 2.0f);
}

int ControlTurnQuadruped::VFunc01() {
    float frame = mOwner->mModel.GetMotionFrame(0);
    float endFrame = mOwner->mModel.GetMotionEndFrame(0);
    if (frame >= endFrame) {
        return 1;
    }

    float rate = 2.0f / endFrame;
    atn::Vector3 rotation;
    rotation = mOwner->mRotation;
    rotation.y += mUnk08 * rate;
    mOwner->mRotation = rotation;

    atn::Vector3 move;
    if (mUnk0C == 1) {
        move.x = -20.0f;
        move.y = 0.0f;
        move.z = 1.0f;
    } else {
        move.x = 20.0f;
        move.y = 0.0f;
        move.z = 1.0f;
    }
    move *= rate;
    move.Transform(atn::EulerMatrix(mUnk10));

    float gravity = -98.1f / (float)(Config::instance_->mFrameRate * Config::instance_->mFrameRate);
    float frameStep = atn::RenderConfig::instance_->mFrameSpeed;
    move.y += gravity;
    move *= frameStep;

    atn::ColliEntry entry;
    atn::Sphere sphere = mOwner->GetColliSphere(mOwner->mPosition);
    lbl_8087EE98->FindSphereHit(&entry, sphere.mCenter, move, sphere.mRadius, 0x80000080, mOwner->GetColliCapsule(), 0);
    CharaTask* owner = mOwner;
    entry.mPosition -= owner->mColliOffset;
    entry.mPosition.y -= sphere.mRadius;
    owner->SetPosition(entry.mPosition);
    return 0;
}

}  // namespace chr
