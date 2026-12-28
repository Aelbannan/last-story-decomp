#include "chr/ControlMoveCursor.h"

#include <macros.h>

#include "CharaTask.h"
#include "GameTask.h"
#include "atn/ColliBase.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"

namespace chr {

ControlMoveCursor::ControlMoveCursor(CharaTask* owner)
    : ControlBase(owner), mUnk08(owner->mPosition), mUnk14(owner->mPosition), mUnk20(0.0f), mUnk24(false) {}

void ControlMoveCursor::fn_801C3458(const RaisedArea* a, float minLength, float maxLength, float sectorAngle) {
    if (mUnk24) {
        fn_801C3944(a, minLength, maxLength, sectorAngle);
    } else {
        fn_801C346C(a, minLength, maxLength, sectorAngle);
    }
}

void ControlMoveCursor::fn_801C346C(const RaisedArea* a, float minLength, float maxLength, float sectorAngle) {
    atn::Vector3 stick;
    stick.x = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    stick.y = 0.0f;
    stick.z = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    float length = stick.GetLength();
    atn::Vector3 rotation(mOwner->GetDirection());
    if (length >= 0.4f) {
        float cameraAngle = atn::RenderManager::Order()->GetCamera().fn_80116E6C().y;
        rotation = atn::GetRotationFromDirection(stick);
        rotation.y = cameraAngle - rotation.y;
        float rate = (length - 0.4f) / 0.6f;
        rate = MIN(1.0f, rate * rate);
        if (mUnk20 < 4.0f) {
            mUnk20 += 0.4f;
            if (mUnk20 > 4.0f) {
                mUnk20 = 4.0f;
            }
        }
        float speed = rate * mUnk20;
        atn::Vector3 move(0.0f, 0.0f, speed);
        move.Transform(atn::RotMatrixY(rotation.y));
        atn::Vector3 offset = mUnk08 + move;
        offset -= mUnk14;
        if (offset.GetLength() > minLength) {
            mUnk08 += move;
        } else {
            move = mUnk08 + move - mUnk14;
            move.y = 0.0f;
            move.Normalize();
            mUnk08 = move * (0.00001f + minLength) + mUnk14;
        }
        mUnk08.y = mUnk14.y;
        if (a != 0 && (a->mUnk00 - mUnk08).GetLengthXZ() < a->mUnk0C) {
            mUnk08.y += a->mUnk10;
        }
        move = mUnk08 - mUnk14;
        if (maxLength < move.GetLength()) {
            move.Normalize();
            mUnk08 = mUnk14 + move * maxLength;
        }
        move = mUnk08 - mUnk14;
        float distance = move.GetLength();
        if (distance > 0.0f) {
            move.Normalize();
            atn::Vector3 direction = mOwner->GetFront();
            if (sectorAngle < 0.0f) {
                direction = -direction;
            }
            float dot = direction.Dot(move);
            if (dot < atn::math::Cos(atn::Fabs(0.5f * sectorAngle))) {
                float moveAngle = atn::GetRotationFromDirection(move).y;
                float angle = atn::GetRotationFromDirection(direction).y;
                float difference = atn::NormalizeAngle(moveAngle - angle);
                if (difference > 0.0f) {
                    angle += atn::Fabs(0.5f * sectorAngle);
                    difference -= atn::Fabs(0.5f * sectorAngle);
                } else {
                    angle -= atn::Fabs(0.5f * sectorAngle);
                    difference += atn::Fabs(0.5f * sectorAngle);
                }
                move.Set(0.0f, 0.0f, distance * atn::math::Cos(difference));
                move.Transform(atn::RotMatrixY(angle));
                mUnk08 = mUnk14 + move;
            }
        }
        atn::Vector3 ownerRotation(mOwner->GetDirection());
        ownerRotation.y = atn::GetRotationFromDirection(move).y;
        mOwner->SetRotation(ownerRotation);
    } else {
        mUnk20 = 0.0f;
    }
}

void ControlMoveCursor::fn_801C3944(const RaisedArea* a, float minLength, float maxLength, float sectorAngle) {
    GameCamera& camera = GameTask::instance_->GetCamera();
    if (camera.GetMode() != 4 || camera.GetMode() != camera.GetPrevMode()) {
        return;
    }
    const atn::Camera& view = camera.mDrawCamera;
    atn::Vector3 direction = view.GetDirection();
    atn::Vector3 position = mOwner->GetNearestViewRayPoint();
    atn::ColliEntry entry;
    if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, position, position + direction * maxLength, 4, mOwner->GetColliCapsule(), 0)) {
        mUnk08 = entry.mContact;
    } else {
        mUnk08 = position + direction * maxLength;
    }
    atn::Vector3 forward = camera.GetCamera().GetDirection();
    forward.y = 0.0f;
    mOwner->SetRotation(atn::GetRotationFromDirection(forward));
}

bool ControlMoveCursor::fn_801C3D1C() const {
    atn::Vector3 start = mOwner->mPosition;
    atn::Vector3 end = mOwner->mPosition;
    start.y += 5.0f;
    end.y += 23.0f;
    return atn::ColliList::GetInstance()->FindSegmentHit(0, start, end, mOwner->GetColliMask() | 0x80000000, 0, 0) == 0;
}

}  // namespace chr
