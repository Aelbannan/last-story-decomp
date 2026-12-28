#include "chr/ControlAppear.h"

#include <boost/bind.hpp>

#include "chr/ControlExtern.h"

namespace chr {

ControlAppear::ControlAppear(CharaTask* owner, const atn::Vector3& position, const atn::Vector3& offset)
    : ControlBase(owner), mUnk14(position), mUnk20(offset) {
    mOwner->mCtrlModeSub = 0x23;
    mOwner->mColliCapsule.ClearFlags(1);
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x2B, 1.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mOwner->mPosition = position;
    mUnk08 = mOwner->mColliCapsule.GetEnd();
}

int ControlAppear::VFunc01() {
    float a = 0.0f;
    float b = 1.0f;
    atn::Vector3 rotation(mOwner->mRotation);
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        mOwner->mColliCapsule.SetFlags(1);
        return 1;
    }
    atn::Vector3 start(mUnk08);
    atn::Vector3 end(mOwner->mColliCapsule.GetEnd());
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_8010A308(start, end, mOwner->mCollisionRadius);
    }
    mUnk08 = end;
    mOwner->ControlActionSub(a, rotation, b, 0);
    return 0;
}

void ControlAppear::VFunc14() {
    atn::Model& model = mOwner->mModel;
    float rate = model.GetMotionFrame(0) / model.GetMotionEndFrame(0);
    atn::MotionBuffer& buffer = model.GetMotionBuffers()[mOwner->GetReferenceNodeNo()];
    mOwner->mPosition = buffer.mTranslation + mUnk14 + mUnk20 * rate;
    buffer.mTranslation.Set(0.0f, 0.0f, 0.0f);
}

boost::function<void()> ControlAppear::VFunc02() const {
    atn::Vector3 start(mOwner->mPosition);
    atn::Vector3 end(start);
    start.y += 3.0f;
    end.y -= 9.0f;
    if (atn::ColliList::GetInstance()->FindSegmentHit(0, start, end, mOwner->GetColliMask() | 0x80000000, 0, 0) == 0) {
        return boost::bind(&CharaTask::StartDropDown, mOwner, atn::constant::VEC3_ZERO);
    } else {
        return boost::bind(&CharaTask::StartAppearEnd, mOwner, 0x2C, 0.0f);
    }
}

void ControlAppear::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

ControlAppearEnd::ControlAppearEnd(CharaTask* owner, int motionNo, float frame) : ControlBase(owner) {
    mOwner->mCtrlModeSub = 0x24;
    mOwner->mColliCapsule.SetFlags(1);
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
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
    mOwner->mCtrlModeSub = 0x23;
    mOwner->mColliCapsule.ClearFlags(1);
    mOwner->SetVisible(0);
    mOwner->mPosition = position;
    mOwner->mSkillPlace.mStart = position;
}

int ControlAppearSkelton::VFunc01() {
    if (mUnk08 == 0) {
        if (mUnk0C <= 0) {
            mOwner->SetVisible(1);
            atn::Model& model = mOwner->mModel;
            model.mActiveSetNum = 1;
            model.mMotionSets[0].mWeight = 1.0f;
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
        mOwner->SetVisible(1);
        mOwner->mColliCapsule.SetFlags(1);
    }
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

void ControlAppearSkelton::VFunc05() {
    if (mOwner != 0) {
        mOwner->SetVisible(1);
        mOwner->mColliCapsule.SetFlags(1);
    }
}

ControlAppearCoffin::ControlAppearCoffin(CharaTask* owner, const atn::Vector3& position)
    : ControlBase(owner), mUnk08(0x3C) {
    mOwner->mCtrlModeSub = 0x23;
    mOwner->mColliCapsule.ClearFlags(1);
    mOwner->SetVisible(0);
    mOwner->mPosition = position;
    mOwner->mSkillPlace.mStart = position;
}

int ControlAppearCoffin::VFunc01() {
    if (mUnk08 <= 0) {
        mOwner->mColliCapsule.SetFlags(1);
        mOwner->SetVisible(1);
        return 1;
    }
    mUnk08--;
    return 0;
}

}  // namespace chr
