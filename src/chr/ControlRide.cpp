#include "chr/ControlRide.h"

#include <boost/bind.hpp>

#include "MemoryTag.h"
#include "chr/ControlExtern.h"

namespace chr {

int ControlRide::VFunc01() {
    int result = 0;
    switch (mUnk0C) {
    case 0:
        mUnk0C = 1;
        break;
    case 2:
        result = 1;
        break;
    }
    if (mUnk08 != 0 && mUnk08->mType == 0 && mUnk08->mAIData.mUnkC0 == 0) {
        mOwner->fn_8017AC3C(0);
        mOwner->mAttachMatrix = 0;
        return 1;
    }
    return result;
}

void ControlRide::VFunc05() {
    mOwner->fn_8017AC3C(0);
    mOwner->mAttachMatrix = 0;
}

ControlRideBeast::ControlRideBeast(CharaTask* owner, CharaTask* beast)
    : ControlBase(owner), mUnk08(owner), mUnk0C(beast) {
    mOwner->mCtrlModeSub = 0x8A;
    mUnk08->mModel.mActiveSetNum = 1;
    mUnk08->mModel.mMotionSets[0].mWeight = 1.0f;
    mUnk08->mModel.SetMotionSpeed(0, 1.0f);
    mUnk08->mModel.SetMotion(0, 0x1F2, 0.0f, 0, 0, 0.1f, 1);
    mUnk10 = mUnk08->GetPosition();
    mUnk1C = mUnk0C->GetModel()->GetNodeMatrix("seatpoint")->GetTranslation();
    mUnk28 = mUnk08->GetDirection();
    mUnk34 = mUnk0C->GetDirection();
}

int ControlRideBeast::VFunc01() {
    if (mUnk08->mModel.GetMotionFrame(0) < mUnk08->mModel.GetMotionEndFrame(0)) {
        atn::Model& model = mUnk08->mModel;
        float rate;
        if (0.0f == model.GetMotionFrame(0)) {
            rate = 0.0f;
        } else {
            rate = model.GetMotionFrame(0) / model.GetMotionEndFrame(0);
        }
        atn::Vector3 diff = mUnk1C - mUnk10;
        float dist = diff.GetLength();
        dist *= rate;
        diff.Normalize();
        mUnk08->SetPosition(mUnk10 + diff * dist);
        atn::Vector3 rot = mUnk34 - mUnk28;
        rot *= rate;
        mUnk08->SetRotation(mUnk28 + rot);
        return 0;
    }
    return 1;
}

void ControlRideBeast::VFunc05() {
    mOwner->fn_8017AC3C(0);
    mOwner->mAttachMatrix = 0;
}

boost::function<void()> ControlRideBeast::VFunc02() const {
    if (mUnk0C != 0 && mUnk0C->mAIData.mUnkC0 == 0) {
        return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
    }
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlRide(mOwner, mUnk0C));
}

}  // namespace chr
