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

void ControlMoveCursor::fn_801C3458(const UnkParam* a, float b, float c, float d) {
    if (mUnk24) {
        fn_801C3944(a, b, c, d);
    } else {
        fn_801C346C(a, b, c, d);
    }
}

void ControlMoveCursor::fn_801C346C(const UnkParam* a, float b, float c, float d) {
    atn::Vector3 stick;
    stick.x = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    stick.y = 0.0f;
    stick.z = -atn::Pad::GetInstance()->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    float length = stick.fn_8000D3A4();
    atn::Vector3 rotation(mOwner->GetDirection());
    if (length >= 0.4f) {
        float cameraAngle = atn::RenderManager::GetInstance()->GetCamera().fn_80116E6C().y;
        rotation = atn::fn_80011034(stick);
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
        move.fn_80011410(atn::RotMatrixY(rotation.y));
        atn::Vector3 offset = mUnk08 + move;
        offset -= mUnk14;
        if (offset.fn_8000D3A4() > b) {
            mUnk08 += move;
        } else {
            move = mUnk08 + move - mUnk14;
            move.y = 0.0f;
            move.fn_800F7FF0();
            mUnk08 = move * (0.00001f + b) + mUnk14;
        }
        mUnk08.y = mUnk14.y;
        if (a != 0 && (a->mUnk00 - mUnk08).fn_801C3910() < a->mUnk0C) {
            mUnk08.y += a->mUnk10;
        }
        move = mUnk08 - mUnk14;
        if (c < move.fn_8000D3A4()) {
            move.fn_800F7FF0();
            mUnk08 = mUnk14 + move * c;
        }
        move = mUnk08 - mUnk14;
        float distance = move.fn_8000D3A4();
        if (distance > 0.0f) {
            move.fn_800F7FF0();
            atn::Vector3 direction = mOwner->fn_8014052C();
            if (d < 0.0f) {
                direction = -direction;
            }
            float dot = direction.fn_801A03E8(move);
            if (dot < atn::math::fn_801C1060(atn::fn_80013404(0.5f * d))) {
                float moveAngle = atn::fn_80011034(move).y;
                float angle = atn::fn_80011034(direction).y;
                float difference = atn::NormalizeAngle(moveAngle - angle);
                if (difference > 0.0f) {
                    angle += atn::fn_80013404(0.5f * d);
                    difference -= atn::fn_80013404(0.5f * d);
                } else {
                    angle -= atn::fn_80013404(0.5f * d);
                    difference += atn::fn_80013404(0.5f * d);
                }
                move.Set(0.0f, 0.0f, distance * atn::math::fn_801C1060(difference));
                move.fn_80011410(atn::RotMatrixY(angle));
                mUnk08 = mUnk14 + move;
            }
        }
        atn::Vector3 ownerRotation(mOwner->GetDirection());
        ownerRotation.y = atn::fn_80011034(move).y;
        mOwner->SetRotation(ownerRotation);
    } else {
        mUnk20 = 0.0f;
    }
}

void ControlMoveCursor::fn_801C3944(const UnkParam* a, float b, float c, float d) {
    GameCamera& camera = GameTask::instance_->GetCamera();
    if (camera.GetMode() != 4 || camera.GetMode() != camera.GetPrevMode()) {
        return;
    }
    const atn::Camera& view = camera.mUnk1F4;
    atn::Vector3 direction = view.GetDirection();
    atn::Vector3 position = mOwner->fn_8017C9AC();
    atn::ColliEntry entry;
    if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, position, position + direction * c, 4, mOwner->GetColliCapsule(), 0)) {
        mUnk08 = entry.mUnk04;
    } else {
        mUnk08 = position + direction * c;
    }
    atn::Vector3 forward = camera.GetCamera().GetDirection();
    forward.y = 0.0f;
    mOwner->SetRotation(atn::fn_80011034(forward));
}

bool ControlMoveCursor::fn_801C3D1C() const {
    atn::Vector3 start = mOwner->mPosition;
    atn::Vector3 end = mOwner->mPosition;
    start.y += 5.0f;
    end.y += 23.0f;
    return atn::ColliList::GetInstance()->fn_8004ED34(0, start, end, mOwner->fn_80179D44() | 0x80000000, 0, 0) == 0;
}

}  // namespace chr
