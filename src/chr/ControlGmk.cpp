#include "chr/ControlGmk.h"

#include <cmath>
#include <float.h>

#include <boost/bind.hpp>

#include "GameVoice.h"
#include "GimmickCommon.h"
#include "Np131LivingArmor.h"
#include "atn/MatrixUtil.h"
#include "chr/ControlExtern.h"
#include "revolution/mtx.h"

namespace chr {

static float sUnk8087DA08 = -0.5f;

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

ControlGmkCoffinGetUp::ControlGmkCoffinGetUp(CharaTask* owner, const atn::Vector3& position,
                                             const atn::Vector3& rotation)
    : ControlBase(owner), mUnk08(60), mUnk0C(0) {
    mOwner->mActionMode = 0;
    mOwner->SetUnk560(0x5D);
    mOwner->mColliCapsule.ClearFlags(1);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    if (mOwner->mType == 2) {
        model.SetMotion(0, 0x230, 1.0f, 0, 0, 0.1f, 1);
    } else {
        model.SetMotion(0, 0x22F, 1.0f, 0, 0, 0.1f, 1);
    }
    model.SetMotionSpeed(0, 0.0f);
    mOwner->SetPosition(position);
    mOwner->SetRotation(rotation);
    mOwner->Update();
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0xE, 0, 1.0f, 10.0f);
    }
}

int ControlGmkCoffinGetUp::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (mUnk0C == 0) {
        mUnk08--;
        if (mUnk08 < 0) {
            if (mOwner->mType == 2) {
                model.SetMotionSpeed(0, 1.0f);
            } else {
                model.SetMotionSpeed(0, 0.7f);
            }
            mUnk0C = 1;
        }
    } else if (mUnk0C == 1) {
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            mOwner->mColliCapsule.SetFlags(1);
            mOwner->fn_8015495C(0, 1, 1, 1);
            atn::Model& model2 = mOwner->mModel;
            model2.mUnk34C = 1;
            model2.mMotionSets[0].mUnk20 = 1.0f;
            model2.SetMotion(0, 2, 1.0f, 0, 0, 0.1f, 1);
            model2.SetMotionSpeed(0, 1.0f);
            atn::Matrix3x4 matrix;
            atn::Vector3 offset(-16.0f, 0.0f, -18.0f);
            PSMTXRotRad(matrix.m, 'y', mOwner->mRotation.y);
            PSMTXMultVec(matrix.m, (const Vec*)&offset, (Vec*)&offset);
            atn::Vector3 position = mOwner->GetPosition() + offset;
            mOwner->SetPosition(position);
            mOwner->Update();
            return 1;
        } else if (model.GetMotionFrame(0) >= 3.0f) {
            atn::Vector3 position;
            position = mOwner->GetPosition();
            position.y = atn::Lerp(position.y, sUnk8087DA08, 0.25f);
            mOwner->SetPosition(position);
        }
    }
    return 0;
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

boost::function<void()> ControlGmkTrapBat::VFunc02() const {
    if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
        atn::Vector3 direction(0.0f, 0.0f, -0.01f);
        atn::Matrix3x4 matrix;
        PSMTXRotRad(matrix.m, 'y', mOwner->mRotation.y);
        PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
        return boost::bind(&CharaTask::fn_8015E7A0, mOwner, direction, -1, false);
    }
    return ControlBase::VFunc02();
}

ControlGmkBreakArmor::ControlGmkBreakArmor(CharaTask* owner, GimmickCommon* gimmick, Np131LivingArmor* armor)
    : ControlBase(owner), mGimmick(gimmick), mUnk0C(armor) {
    mOwner->mActionMode = 0;
    mOwner->SetUnk560(0x5F);
    if (mGimmick != 0) {
        atn::Vector3 direction = mGimmick->GetPosition() - mOwner->GetPosition();
        atn::Vector3 rotation;
        rotation = mOwner->GetDirection();
        rotation.y = atn::fn_80011034(direction).y;
        mOwner->SetRotation(rotation);
    }
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (mOwner->IsUnkM()) {
        mOwner->fn_80154344();
    }
    if (mOwner->mUnk12A7_40) {
        mOwner->fn_80155DAC(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0xB, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlGmkBreakArmor::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    if (fabsf(model.GetMotionFrame(0) - 18.0f) < FLT_EPSILON) {
        if (mUnk0C != 0) {
            mUnk0C->fn_8054770C(mGimmick);
        }
    } else if (fabsf(model.GetMotionFrame(0) - 20.0f) < FLT_EPSILON) {
        if (mGimmick != 0) {
            mGimmick->Slot26(1);
        }
    }
    return 0;
}

}  // namespace chr
