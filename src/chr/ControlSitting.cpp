#include "chr/ControlSitting.h"

#include "atn/MatrixUtil.h"

namespace chr {

ControlSitting::ControlSitting(CharaTask* owner, const atn::Vector3& position, const atn::Vector3& seat,
                               const atn::Vector3& rotation)
    : ControlBase(owner) {
    mOwner->mCtrlModeSub = 0x3D;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x78, 0.0f, 0, 0, 0.1f, 1);

    mUnk08 = position;
    mUnk20 = mOwner->mRotation;
    mUnk14 = seat;
    mUnk2C = rotation;
    mUnk14.y = position.y;
    mUnk38 = 8;

    mOwner->mPosition = position;
    mOwner->mVelocity = atn::Vector3(0.0f, 0.0f, 0.0f);
    mOwner->SetInertia(0.0f);
    mOwner->ClearTwist();
}

// Removed by the linker. Reconstructed from the order of the constants from 0x80882904 on, after the test in VFunc01; the name and body are not proven.
bool ControlSitting::IsStickFront() const {
    float limit = (float)M_PI / 2.0f;
    float angle = atn::NormalizeAngle(mOwner->GetStickRotation().y - mOwner->GetDirection().y);
    return fabsf(angle) < limit && mOwner->GetStickLength() > 0.4f;
}

int ControlSitting::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    if (mUnk38 > 0) {
        mUnk38--;
        float rate = (float)mUnk38 / 8.0f;
        mOwner->SetPosition(atn::Lerp(mUnk14, mUnk08, rate));

        atn::Vector3 rotation(mOwner->GetDirection());
        rotation.y += atn::NormalizeAngle(mUnk2C.y - mUnk20.y) / 8.0f;
        mOwner->SetRotation(rotation);
    }

    if (model->GetMotionNo(0) == 0x78) {
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            model->SetMotion(0, 0x79, 0.0f, 1, 0, 0.1f, 1);
            mOwner->SetRotation(mUnk2C);
        }
    } else if (model->GetMotionNo(0) == 0x79) {
        if (mOwner->IsPlayer() && mOwner->GetStickLength() > 0.4f) {
            if (fabsf(atn::NormalizeAngle(mOwner->GetStickRotation().y - mOwner->GetDirection().y)) < (float)M_PI / 2.0f) {
                model->SetMotion(0, 0x7A, 0.0f, 0, 0, 0.1f, 1);
            }
        }
    } else if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        return 1;
    }

    return 0;
}

}  // namespace chr
