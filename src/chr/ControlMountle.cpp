#include "chr/ControlMountle.h"

#include <math.h>
#include <stdlib.h>

#include <boost/bind.hpp>

#include "BattleTask.h"
#include "CharaTask.h"
#include "Config.h"
#include "GameVoice.h"
#include "MemoryTag.h"
#include "atn/ColliBase.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"

namespace chr {

ControlMountle::ControlMountle(CharaTask* owner, const atn::Vector3& direction, float moveSpeed)
    : ControlBase(owner) {
    mOwner->SetCtrlModeSub(3);
    atn::Model* model = mOwner->GetModel();
    mUnk08 = direction;
    mUnk20 = moveSpeed;
    mOwner->SetRotation(atn::GetRotationFromDirection(direction));
    mUnk14 = mOwner->GetPosition();
    if (mOwner->GetHide() != 0) {
        mOwner->EndHide();
    }
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x60, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0xE, 0, 1.0f, 10.0f);
    }
    mUnk24 = 9.0f;
    mUnk28 = 5.0f;
    mUnk2C = 38.0f;
}

int ControlMountle::VFunc01() {
    float move = 0.0f;
    atn::Model* model = mOwner->GetModel();
    int result = 0;
    if (model->GetMotionFrame(0) > mUnk28 && model->GetMotionFrame(0) <= mUnk2C) {
        move = 1.0f;
    }
    if (model->GetMotionFrame(0) <= mUnk24) {
        atn::ColliEntry entry;
        float radius = mOwner->mColliSphere.mRadius;
        atn::Vector3 start(mOwner->GetPosition());
        atn::Vector3 position(mOwner->GetPosition());
        position += mUnk08 * 1.0f * atn::RenderConfig::instance_->GetFrameStep();
        position.y += 9.0f / mUnk24 * atn::RenderConfig::instance_->GetFrameStep();
        mOwner->SetPosition(position);
        atn::Vector3 end(mOwner->GetPosition());
        end.y += 10.0f;
        start.y = end.y;
        end += mUnk08 * radius;
        unsigned int mask = mOwner->GetColliMask() | 0x80000000;
        if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, mask, 0, 0) != 0) {
            position = entry.mContact - mUnk08 * radius;
            position.y = mOwner->GetPosition().y;
            mOwner->SetPosition(position);
        }
        return 0;
    }
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 5.0f) {
        if (mOwner->mPrevCtrlMode == 2) {
            mOwner->fn_8015495C(0, 1, 1, 1);
        }
        result = 1;
    }
    VFunc22();
    mOwner->fn_8013CB68(move, atn::GetRotationFromDirection(mUnk08), mUnk20, 0);
    return result;
}

void ControlMountle::VFunc22() {}

atn::Vector3 ControlMountle::VFunc03() const {
    atn::Vector3 position(mOwner->GetPosition());
    float frame = mOwner->mModel.GetMotionFrame(0);
    if (frame <= 20.0f) {
        position.y = mUnk14.y;
    } else if (frame <= 30.0f) {
        position.y = atn::Lerp(mOwner->GetPosition().y, mUnk14.y, (30.0f - frame) / 10.0f);
    }
    return position;
}

ControlMountleQuadruped::ControlMountleQuadruped(CharaTask* owner, const atn::Vector3& direction, float moveSpeed)
    : ControlMountle(owner, direction, moveSpeed) {
    mUnk24 = 5.0f;
    mUnk28 = -1.0f;
    mUnk2C = 26.0f;
}

void ControlMountleQuadruped::VFunc22() {
    float frame = mOwner->mModel.GetMotionFrame(0);
    if (frame > 22.0f && frame <= 26.0f) {
        int hitId = BattleTask::instance_->GetHitId();
        BattleTask::instance_->Attack(0, 0, mOwner, mOwner->mSkill, hitId, 0.0f, 30, -1);
    }
}

ControlGuardMountle::ControlGuardMountle(CharaTask* owner, const atn::Vector3& position) : ControlBase(owner) {
    mOwner->SetCtrlModeSub(0x2D);
    atn::Model* model = mOwner->GetModel();
    mOwner->SetGuard(0);
    mOwner->SetUnk12A7_10(0);
    mOwner->fn_801446F0();
    mUnk08 = position;
    float dot = mOwner->GetFront().Dot(position);
    if (dot > atn::math::Cos((float)M_PI / 4.0f)) {
        model->SetMotion(0, 0x43, 0.0f, 0, 0, 0.1f, 1);
        mOwner->SetRotation(atn::GetRotationFromDirection(mUnk08));
    } else if (dot > atn::math::Cos((float)M_PI * 3.0f / 4.0f)) {
        float angle = atn::GetRotationFromDirection(position).y;
        if (atn::NormalizeAngle(angle - mOwner->GetDirection().y) > 0.0f) {
            model->SetMotion(0, 0x41, 0.0f, 0, 0, 0.1f, 1);
            mOwner->SetRotation(atn::GetRotationFromDirection(mUnk08.Cross(atn::Vector3(0.0f, 1.0f, 0.0f))));
        } else {
            model->SetMotion(0, 0x44, 0.0f, 0, 0, 0.1f, 1);
            mOwner->SetRotation(atn::GetRotationFromDirection(mUnk08.Cross(atn::Vector3(0.0f, -1.0f, 0.0f))));
        }
    } else {
        model->SetMotion(0, 0x42, 0.0f, 0, 0, 0.1f, 1);
        mOwner->SetRotation(atn::GetRotationFromDirection(-mUnk08));
    }
    mUnk20 = 40.0f / model->GetMotionEndFrame(0);
    mUnk14 = mOwner->GetPosition();
    mUnk24 = 0.0f;
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotionSpeed(0, 1.0f);
}

int ControlGuardMountle::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    if (model->mMotionSets[0].mLoop) {
        return 1;
    }
    if (model->GetMotionFrame(0) < model->GetMotionEndFrame(0)) {
        atn::ColliEntry entry;
        if (model->GetMotionFrame(0) < 19.0f) {
            float radius = mOwner->mColliSphere.mRadius;
            atn::Vector3 start(mOwner->GetPosition());
            atn::Vector3 position(mOwner->GetPosition());
            position += mUnk08 * mUnk20 * atn::RenderConfig::instance_->GetFrameStep() * model->GetMotionSpeed(0);
            position.y += 9.0f / 19.0f * atn::RenderConfig::instance_->GetFrameStep() * model->GetMotionSpeed(0);
            mOwner->SetPosition(position);
            atn::Vector3 end(mOwner->GetPosition());
            end.y += 10.0f;
            start.y = end.y;
            end += mUnk08 * radius;
            if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, mOwner->GetColliMask() | 0x80000000, 0, 0) != 0) {
                position = entry.mContact - mUnk08 * radius;
                position.y = mOwner->GetPosition().y;
                mOwner->SetPosition(position);
            }
            return 0;
        }
        atn::Vector3 move(mUnk08 * mUnk20 * atn::RenderConfig::instance_->GetFrameStep() * model->GetMotionSpeed(0));
        mUnk24 += Config::instance_->GetGravity() * atn::RenderConfig::instance_->GetFrameStep();
        move.y = mUnk24 - 1.0f;
        atn::Vector3 before(mOwner->GetPosition());
        atn::Sphere sphere = mOwner->GetColliSphere(mOwner->GetPosition());
        unsigned int mask = mOwner->GetColliMask();
        int isHit = atn::ColliList::GetInstance()->FindSphereHit(&entry, sphere.mCenter, move, sphere.mRadius, mask,
                                               mOwner->GetColliCapsule(), 0);
        atn::Vector3 position;
        position = entry.mPosition;
        position -= mOwner->GetColliOffset();
        position.y -= sphere.mRadius;
        mOwner->SetPosition(position);
        if (isHit != 0 && before.y - position.y < 0.95f * -move.y) {
            move.y = 0.0f;
            mUnk24 = 0.0f;
        }
        mOwner->SetVelocity(move);
        return 0;
    }
    if (mOwner->mPrevCtrlMode == 2) {
        mOwner->fn_8015495C(0, 1, 1, 1);
    }
    mOwner->fn_8013CB68(1.0f, mOwner->GetDirection(), mUnk20, 0);
    return 1;
}

atn::Vector3 ControlGuardMountle::VFunc03() const {
    atn::Vector3 position(mOwner->GetPosition());
    float frame = mOwner->mModel.GetMotionFrame(0);
    if (frame < 19.0f) {
        position.y = mUnk14.y;
    } else if (frame < 29.0f) {
        position.y = atn::Lerp(mUnk14.y, mOwner->GetPosition().y, (frame - 19.0f) / 10.0f);
    }
    return position;
}

ControlWallMountle::ControlWallMountle(CharaTask* owner, const atn::Vector3& direction, const atn::Vector3& position,
                                       int a)
    : ControlBase(owner) {
    mOwner->SetCtrlModeSub(0x2D);
    atn::Model* model = mOwner->GetModel();
    mOwner->SetGuard(0);
    mOwner->SetUnk12A7_10(0);
    mOwner->fn_801446F0();
    model->SetMotion(0, 0x213, 0.0f, 0, 0, 0.1f, 1);
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotionSpeed(0, 1.2f);
    if (a != 0) {
        model->SetMotionFrame(0, 10.0f);
    }
    mUnk38 = 0.0f;
    mUnk20 = position;
    mUnk14 = mOwner->GetPosition();
    mUnk20.y = mUnk14.y;
    atn::ColliEntry entry;
    atn::Vector3 start(mUnk14);
    atn::Vector3 end(position + direction);
    start.y = end.y;
    atn::Vector3 normal(-direction);
    if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, mOwner->GetColliMask() | 0x80000000, 0,
                                                      0) != 0) {
        normal = entry.mNormal;
    }
    normal.y = 0.0f;
    if (normal.GetSquareLength() > 0.001f) {
        normal.Normalize();
    } else {
        normal = -mOwner->GetFront();
    }
    mUnk08 = -normal;
    mUnk20 -= mUnk08 * 3.0f;
    if (a == 0) {
        mUnk20.y += 5.0f;
    }
    mUnk2C = mUnk20 + mUnk08 * 10.0f;
    start = mUnk2C;
    end = mUnk2C;
    start.y += 35.0f;
    if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, mOwner->GetColliMask() | 0x80000000, 0,
                                                      0) != 0) {
        mUnk2C = entry.mContact;
    } else {
        mUnk2C = mUnk20;
        mUnk2C.y += 20.0f;
    }
    if (a != 0) {
        mUnk20.y = mUnk2C.y - 25.0f;
    }
    mOwner->SetRotation(atn::GetRotationFromDirection(mUnk08));
}

int ControlWallMountle::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    mUnk38 += atn::RenderConfig::instance_->GetFrameStep() * model->GetMotionSpeed(0);
    float rate = MIN(1.0f, model->GetMotionFrame(0) / 40.0f);
    atn::Vector3 position(mOwner->GetPosition());
    if (mUnk38 < 8.0f) {
        position = atn::Lerp(mUnk14, mUnk20, mUnk38 / 8.0f);
        position.y = atn::Lerp(position.y, mUnk2C.y, mUnk38 / 8.0f * rate);
    } else {
        position.y = atn::Lerp(mUnk20.y, mUnk2C.y, rate);
        position.x = atn::Lerp(mUnk20.x, mUnk2C.x, MIN(1.0f, MAX(0.0f, (model->GetMotionFrame(0) - 30.0f) / 10.0f)));
        position.z = atn::Lerp(mUnk20.z, mUnk2C.z, MIN(1.0f, MAX(0.0f, (model->GetMotionFrame(0) - 30.0f) / 10.0f)));
    }
    mOwner->SetPosition(position);
    return model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 3.0f;
}

atn::Vector3 ControlWallMountle::VFunc03() const { return mOwner->GetPosition(); }

ControlJump::ControlJump(CharaTask* owner, const atn::Vector3& position, const atn::Vector3& direction)
    : ControlBase(owner), mUnk34(0.0f) {
    mOwner->SetCtrlModeSub(0x2D);
    atn::Model* model = mOwner->GetModel();
    mOwner->SetGuard(0);
    mOwner->SetUnk12A7_10(0);
    mOwner->fn_801446F0();
    model->SetMotion(0, 0x214, 0.0f, 0, 1, 0.1f, 1);
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotionSpeed(0, 1.0f);
    model->SetMotionFrame(0, 0.0f);
    mUnk08 = direction;
    mUnk14 = position;
    atn::Vector3 move(0.0f, 0.0f, 0.0f);
    mUnk2C = 1.3f;
    bool isWall = fn_801C2198(move, direction);
    if (!isWall) {
        isWall = fn_801C2198(move, direction * atn::RotMatrixY((float)M_PI / 180.0f * 5.0f));
    }
    if (!isWall) {
        isWall = fn_801C2198(move, direction * atn::RotMatrixY(-(float)M_PI / 180.0f * 5.0f));
    }
    mUnk30 = isWall;
    if (!mUnk30) {
        mOwner->SetInertia(mUnk2C);
        mOwner->SetPushVelocity(move);
    } else {
        mOwner->mInertia = 1.0f;
    }
    mOwner->SetRotation(atn::GetRotationFromDirection(mUnk08));
}

bool ControlJump::fn_801C2198(atn::Vector3& move, const atn::Vector3& direction) {
    atn::Model* model = mOwner->GetModel();
    atn::ColliEntry entry;
    float length = 65.0f;
    mUnk31 = false;
    bool result = false;
    atn::Vector3 start(mOwner->GetPosition());
    atn::Vector3 end;
    end = start + direction * length;
    start.y -= 3.0f;
    end.y -= 3.0f;
    if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, mOwner->GetColliMask() | 0x80000000, 0,
                                                      0) != 0 &&
        ((entry.mFlags & 0x400) == 0x400 || Config::instance_->mPlayer.mWallMountleTest != 0)) {
        end = entry.mContact - entry.mNormal * 5.0f;
        float distance = (end - start).GetLength();
        move.y = atn::Lerp(1.0f, 2.0f, MIN(1.0f, MAX(0.0f, (distance - 20.0f) / 40.0f)));
        mUnk2C = atn::Lerp(1.5f, 2.0f, MIN(1.0f, MAX(0.0f, (distance - 20.0f) / 40.0f)));
        mUnk20 = end;
        mUnk20.y = mOwner->GetPosition().y;
        mUnk08 = end - start;
        mUnk08.y = 0.0f;
        mUnk08.Normalize();
        mUnk38 = atn::Lerp(10.0f, 15.0f, MIN(1.0f, MAX(0.0f, (distance - 30.0f) / 40.0f)));
        model->SetMotionSpeed(0, 15.0f / mUnk38);
        mUnk38 = model->GetMotionEndFrame(0);
        result = true;
    }
    start = mOwner->GetPosition();
    end = start + direction * length;
    start.y += 3.0f;
    end.y += 3.0f;
    if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, mOwner->GetColliMask() | 0x80000000, 0,
                                                      0) != 0 &&
        ((entry.mFlags & 0x400) == 0x400 || Config::instance_->mPlayer.mWallMountleTest != 0)) {
        float distance = (entry.mContact - start).GetLength();
        move.y = atn::Lerp(1.0f, 2.0f, MIN(1.0f, MAX(0.0f, (distance - 20.0f) / 40.0f)));
        mUnk2C = atn::Lerp(1.5f, 2.0f, MIN(1.0f, MAX(0.0f, (distance - 20.0f) / 40.0f)));
        mUnk20 = entry.mContact;
        mUnk20.y = mOwner->GetPosition().y + 10.0f;
        mUnk08 = end - start;
        mUnk08.y = 0.0f;
        mUnk08.Normalize();
        mUnk38 = atn::Lerp(10.0f, 15.0f, MIN(1.0f, MAX(0.0f, (distance - 30.0f) / 50.0f)));
        model->SetMotionSpeed(0, 15.0f / mUnk38);
        mUnk38 = model->GetMotionEndFrame(0);
        result = true;
        mUnk31 = true;
    }
    return result;
}

int ControlJump::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    mUnk34 += atn::RenderConfig::instance_->GetFrameStep() * model->GetMotionSpeed(0);
    if (mUnk30) {
        float rate = 0.9f * MIN(1.0f, mUnk34 / 25.0f) + 0.1f * MIN(1.0f, MAX(0.0f, (mUnk34 - 25.0f) / 8.0f));
        mOwner->SetPosition(atn::Lerp(mUnk14, mUnk20, rate));
        if (mUnk31) {
            return rate >= 0.85f;
        }
        return model->GetMotionFrame(0) > model->GetMotionEndFrame(0) - 8.0f;
    }
    if (mUnk34 > 21.0f) {
        mUnk2C *= 0.7f;
    }
    mOwner->fn_8013CB68(1.0f, atn::GetRotationFromDirection(mUnk08), mUnk2C, 0);
    if (model->GetMotionFrame(0) > 25.0f) {
        model->SetMotionSpeed(0, 1.5f);
    } else if (model->GetMotionFrame(0) > 11.0f) {
        if (mOwner->mVelocity.y < -0.01f) {
            model->SetMotionSpeed(0, MAX(0.1f, model->GetMotionSpeed(0) - 0.1f));
        } else {
            model->SetMotionSpeed(0, 1.0f);
        }
    }
    return model->GetMotionFrame(0) > model->GetMotionEndFrame(0) - 8.0f;
}

atn::Vector3 ControlJump::VFunc03() const { return mOwner->GetPosition(); }

boost::function<void()> ControlJump::VFunc02() const {
    if (mUnk31) {
        if (mOwner->GetPosition().y >= 90.0f) {
            return boost::bind(&CharaTask::StartWallUp, mOwner, mOwner->GetFront());
        }
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlWallMountle(mOwner, mUnk08, mUnk20, 1));
    }
    return ControlBase::VFunc02();
}

}  // namespace chr
