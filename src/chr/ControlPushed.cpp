#include "chr/ControlPushed.h"

#include <macros.h>

#include <boost/bind.hpp>
#include <cstring>

#include "ChaserNpc.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliUtil.h"
#include "atn/MatrixUtil.h"
#include "atn/SoundHandle.h"
#include "chr/ControlChase.h"
#include "chr/ControlExtern.h"
#include "db/CharaParam.h"

namespace chr {

static const char* const sSeNames[] = {"SE_BTCOM_041"};

// Factor of the direction for the step aside, falls from the first to the second in 8 frames.
static float sAvoidSpeedStart = 1.5f;
static float sAvoidSpeedEnd = 0.5f;

// 0x801C4738
atn::SoundHandle fn_801C4738(int no, const atn::Vector3& position, float volume) {
    return atn::SE::Play(sSeNames[no], position, volume, 0, -1);
}

// 0x801C4750: does the character get angry; the player characters and some models do not.
int fn_801C4750(const CharaTask* chara) {
    if (db::GetPlayerTypeFromCharaId(chara->mCharaId) >= 0) {
        return 0;
    }
    if (chara->mCharaId >= 100107 && chara->mCharaId <= 100108) {
        return 0;
    }
    if (strstr(chara->mModel.GetName(), "np201") != 0) {
        return 0;
    }
    if (strstr(chara->mModel.GetName(), "pc007") != 0) {
        return 0;
    }
    if (strstr(chara->mModel.GetName(), "np205") != 0) {
        return 0;
    }
    if (strstr(chara->mModel.GetName(), "np204") != 0) {
        return 0;
    }
    if (strstr(chara->mModel.GetName(), "np211") != 0) {
        return 0;
    }
    if (strstr(chara->mModel.GetName(), "np203") != 0) {
        return 0;
    }
    if (strstr(chara->mModel.GetName(), "np206") != 0) {
        return 0;
    }
    if (strstr(chara->mModel.GetName(), "np213") != 0) {
        return 0;
    }
    return 1;
}

ControlPushedDown::ControlPushedDown(CharaTask* owner, const atn::Vector3& direction, int a, int b, int c)
    : ControlBase(owner), mUnk2C(b), mUnk30(a), mUnk34(c) {
    mOwner->mUnk560 = 0x44;
    mOwner->fn_80155DAC(0);
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    mOwner->ClearUnk12BC();
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotionSpeed(0, 1.0f);
    atn::Vector3 front = mOwner->fn_8014052C();
    float dot = front.fn_801A03E8(direction);
    if (dot > 0.70710677f) {
        model.SetMotion(0, 0x90, 0.0f, 0, 1, 0.1f, 1);
        model.SetMotionFrame(0, 5.0f);
        model.SetMotionSpeed(0, 1.1f);
    } else if (dot < -0.70710677f) {
        model.SetMotion(0, 0x8F, 0.0f, 0, 1, 0.1f, 1);
        model.SetMotionFrame(0, 5.0f);
        model.SetMotionSpeed(0, 1.1f);
    } else {
        float angle = atn::fn_80011034(direction).y;
        if (atn::NormalizeAngle(angle - mOwner->mRotation.y) < 0.0f) {
            model.SetMotion(0, 0x91, 0.0f, 0, 1, 0.1f, 1);
            model.SetMotionFrame(0, 8.0f);
            model.SetMotionSpeed(0, 1.1f);
        } else {
            model.SetMotion(0, 0x92, 0.0f, 0, 1, 0.1f, 1);
            model.SetMotionFrame(0, 5.0f);
            model.SetMotionSpeed(0, 1.1f);
        }
    }
    atn::Vector3 velocity = direction * 1.6f;
    velocity.y *= 0.3f;
    mOwner->fn_80198514(velocity);
    mUnk08 = mOwner->mRotation;
    mUnk14 = mOwner->mPosition;
    mUnk20 = mOwner->mRotation;
    mUnk38 = 0;
    atn::SoundHandle handle = fn_801C4738(0, mOwner->mPosition, 0.5f);
    handle.SetPitch(0.2f * (rand() % 1001 / 1000.0f) + 1.0f - 0.1f, 0);
    if (mUnk34 != 0 && GameVoice::instance_ != 0 && rand() % 3 > 0) {
        if (ChaserNpc::GetInstance() == 0 || ChaserNpc::GetInstance()->GetState() == 0 ||
            ChaserNpc::GetInstance()->GetState() == 5) {
            CharaTask* speaker = GameVoice::instance_->fn_803EAC20();
            if (speaker == 0 || (speaker != mOwner && speaker->mUnk7C != mOwner->mUnk7C)) {
                int count = GameTask::instance_ != 0 ? GameTask::instance_->fn_803761DC() : 0;
                if (count == 1) {
                    GameVoice::instance_->fn_803EAA7C(mOwner, 1, 10.0f);
                } else if (count == 2) {
                    GameVoice::instance_->fn_803EAA7C(mOwner, 3, 10.0f);
                } else if (count >= 3) {
                    GameVoice::instance_->fn_803EAA7C(mOwner, 5, 10.0f);
                } else {
                    GameVoice::instance_->fn_803EAA7C(mOwner, 0, 10.0f);
                }
            }
        }
    }
    if (mOwner->IsUnkF() && GameTask::instance_ != 0) {
        int count = GameTask::instance_->GetGlobalFlag(0xAB);
        GameTask::instance_->SetGlobalFlag(0xAB, MIN(count + 1, 999), 0);
    }
}

int ControlPushedDown::VFunc01() {
    float a = 0.0f;
    float speed = 1.0f;
    atn::Model& model = *mOwner->GetModel();
    int result = 0;
    atn::Vector3 rotation(mUnk08);
    switch (mUnk38) {
    case 0:
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) ||
            (mUnk30 != 0 && model.GetMotionFrame(0) >= 30.0f)) {
            int count = GameTask::instance_ != 0 ? GameTask::instance_->fn_803761DC() : 0;
            if (!fn_801C4750(mOwner)) {
                count = 0;
            }
            if (PlayerManager::instance_ != 0) {
                PlayerTask* player = PlayerManager::instance_->fn_8000DCF4();
                if (player != 0 && (player->mPosition - mOwner->mPosition).GetSquareLength() >= 10000.0f) {
                    count = 0;
                }
            }
            if (mUnk34 != 0 && GameVoice::instance_ != 0) {
                if (GameVoice::instance_->fn_803EAC20() == mOwner) {
                    if (count == 1) {
                        GameVoice::instance_->fn_803EAA7C(mOwner, 2, 10.0f);
                    } else if (count == 2) {
                        GameVoice::instance_->fn_803EAA7C(mOwner, 4, 10.0f);
                    } else if (count >= 3) {
                        GameVoice::instance_->fn_803EAA7C(mOwner, 6, 10.0f);
                    }
                }
            }
            if (count > 1) {
                mUnk38 = 1;
            } else if (mUnk2C == 0) {
                result = 1;
            } else {
                mUnk38 = 3;
            }
        } else {
            mOwner->ControlActionSub(a, rotation, speed, 0);
            mOwner->ClearUnk580();
        }
        break;
    case 1: {
        model.SetMotion(0, 0x14, a, 1, 0, 0.1f, 1);
        model.mUnk34C = 1;
        model.SetMotionSpeed(0, 1.5f);
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->fn_8000DCF4() : 0;
        if (player != 0) {
            atn::Vector3 direction = player->GetPosition() - mOwner->GetPosition();
            if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                direction.fn_800F7FF0();
            }
            atn::DirectionToRotation(direction);
            float angle = atn::NormalizeAngle(direction.y - mOwner->mRotation.y);
            float limit = atn::math::DegreeToRadian(10.0f);
            if (angle > limit) {
                angle = limit;
            } else if (angle < -limit) {
                angle = -limit;
            }
            atn::Vector3 newRotation(mOwner->GetDirection());
            newRotation.y += angle;
            mOwner->SetRotation(newRotation);
            if (fabsf(angle) < limit) {
                mUnk08 = mOwner->mRotation;
                mUnk38 = 2;
                model.mUnk34C = 1;
                model.SetUnk20(0, 1.0f);
                model.SetMotionSpeed(0, 1.0f);
                model.SetMotion(0, 0x95, 0.0f, 0, 1, 0.1f, 1);
            }
        } else {
            mUnk38 = 3;
        }
        break;
    }
    case 2:
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            if (mUnk2C == 0) {
                result = 1;
            } else {
                mUnk38 = 3;
            }
        }
        mOwner->ControlActionSub(a, rotation, speed, 0);
        mOwner->ClearUnk580();
        break;
    case 3: {
        model.SetMotion(0, 0x14, a, 1, 0, 0.1f, 1);
        model.mUnk34C = 1;
        model.SetMotionSpeed(0, 1.2f);
        atn::Vector3 position(mOwner->GetPosition());
        atn::Vector3 direction = mUnk14 - position;
        float distance = direction.fn_8000D3A4();
        if (distance < 0.01f) {
            atn::Vector3 newRotation(mOwner->GetDirection());
            float angle = atn::NormalizeAngle(mUnk20.y - newRotation.y);
            if (angle > atn::math::DegreeToRadian(10.0f)) {
                angle = atn::math::DegreeToRadian(10.0f);
            } else if (angle < atn::math::DegreeToRadian(-10.0f)) {
                angle = atn::math::DegreeToRadian(-10.0f);
            }
            newRotation.y += angle;
            mOwner->SetRotation(newRotation);
            if (atn::fn_80011220(angle) < atn::math::DegreeToRadian(10.0f)) {
                result = 1;
            }
        } else {
            if (distance > 0.3f) {
                direction.fn_800F7FF0();
                position += direction * 0.3f;
            } else {
                position = mUnk14;
            }
            mOwner->SetPosition(position);
            atn::Vector3 newRotation(mOwner->GetDirection());
            float angle = atn::NormalizeAngle(atn::fn_80011034(direction).y - newRotation.y);
            if (angle > atn::math::DegreeToRadian(10.0f)) {
                angle = atn::math::DegreeToRadian(10.0f);
            } else if (angle < atn::math::DegreeToRadian(-10.0f)) {
                angle = atn::math::DegreeToRadian(-10.0f);
            }
            newRotation.y += angle;
            mOwner->SetRotation(newRotation);
        }
        break;
    }
    }
    return result;
}

int ControlPushedDown::fn_801C59D4() const {
    int result = 0;
    if (mUnk2C == 0 && mOwner->mModel.GetMotionFrame(0) > 20.0f) {
        result = 1;
    }
    return result;
}

ControlOttotto::ControlOttotto(CharaTask* owner, const atn::Vector3& direction, int time, int motionNo)
    : ControlBase(owner), mUnk08(direction), mUnk14(time) {
    mOwner->mUnk560 = 0x61;
    mOwner->fn_80155DAC(0);
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (mOwner->GetUnk12A7_20()) {
        mOwner->SetUnk12A7_20(0);
    }
    mOwner->ClearUnk12BC();
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotionSpeed(0, 1.0f);
    if (motionNo != -1) {
        model.SetMotion(0, motionNo, 0.0f, 0, 1, 0.1f, 1);
    } else if (mOwner->fn_8014052C().fn_801A03E8(mUnk08) > 0.0f) {
        model.SetMotion(0, 0x52, 0.0f, 0, 1, 0.1f, 1);
    } else {
        model.SetMotion(0, 0x53, 0.0f, 0, 1, 0.1f, 1);
        mUnk08 = -mUnk08;
    }
    mOwner->SetUnk570(0.0f);
    mOwner->mUnk574 = atn::Vector3(0.0f, 0.0f, 0.0f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0x13, 0, 1.0f, 10.0f);
    }
}

int ControlOttotto::VFunc01() {
    mUnk14--;
    atn::Model& model = mOwner->mModel;
    if (mOwner->IsPlayer()) {
        if (mUnk14 <= 0) {
            atn::Vector3 stick = mOwner->fn_80178018();
            atn::Vector3 direction = model.mMotionSets[0].mMotionNo == 0x52 ? -mUnk08 : mUnk08;
            float angle = atn::NormalizeAngle(stick.y - atn::fn_80011034(direction).y);
            if (mOwner->fn_80178078() > 0.4f && angle < (float)M_PI / 2.0f) {
                return 1;
            }
        }
    } else if (mUnk14 <= 0) {
        return 1;
    }
    if (model.mMotionSets[0].mMotionNo == 0x52 && model.GetMotionFrame(0) < 10.0f) {
        mOwner->SetPosition(mOwner->GetPosition() - mUnk08.GetNormalize() * 0.3f);
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    mOwner->ControlActionSub(0.0f, atn::fn_80011034(mUnk08), 1.0f, 0);
    mOwner->ClearUnk580();
    return 0;
}

ControlPushedAvoid::ControlPushedAvoid(CharaTask* owner, const atn::Vector3& direction, CharaTask* chara)
    : ControlBase(owner), mUnk30(0.0f), mUnk34(chara) {
    mUnk38 = owner->mUnk560 == 0x68;
    mOwner->mUnk560 = 0x45;
    mOwner->fn_80155DAC(0);
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    mOwner->ClearUnk12BC();
    atn::Model& model = mOwner->mModel;
    model.SetMotion(0, mOwner->mUnk484[1], 0.0f, 0, 0, 0.1f, 1);
    model.mUnk34C = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotionSpeed(0, -2.0f);
    model.SetMotionFrame(0, model.GetMotionEndFrame(0));
    atn::Vector3 side = chara->fn_8014052C().fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f));
    if (side.fn_801A03E8(direction) > 0.0f) {
        mUnk08 = (direction + side).GetNormalize();
    } else {
        mUnk08 = (direction - side).GetNormalize();
    }
    mUnk14 = mOwner->mPosition;
    mUnk20 = mOwner->mRotation;
    mOwner->mColliCapsule.ClearFlags(1);
    mUnk2C = 0;
}

int ControlPushedAvoid::VFunc01() {
    int result = 0;
    float step = atn::RenderConfig::instance_->mFrameStep;
    mUnk30 = mUnk30 + step;
    atn::Model& model = mOwner->mModel;
    switch (mUnk2C) {
    case 0:
        if (mUnk30 >= 0.6f * (model.GetMotionEndFrame(0) / fabsf(model.GetMotionSpeed(0)))) {
            model.SetMotion(0, mOwner->mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
            model.mUnk34C = 1;
            model.SetMotionSpeed(0, 1.0f);
            mUnk2C = 1;
        } else {
            mOwner->ClearUnk580();
            float rate = MIN(1.0f, mUnk30 / 8.0f);
            float speed = rate * (sAvoidSpeedEnd - sAvoidSpeedStart) + sAvoidSpeedStart;
            atn::Vector3 position = mOwner->GetPosition() + mUnk08 * speed;
            mOwner->SetPosition(position);
            atn::Vector3 rotation(mOwner->GetDirection());
            float angle = atn::NormalizeAngle(atn::fn_80011034(-mUnk08).y - rotation.y);
            if (angle > atn::math::DegreeToRadian(10.0f)) {
                angle = atn::math::DegreeToRadian(10.0f);
            } else if (angle < atn::math::DegreeToRadian(-10.0f)) {
                angle = atn::math::DegreeToRadian(-10.0f);
            }
            rotation.y += angle;
            mOwner->SetRotation(rotation);
            break;
        }
    case 1: {
        atn::Vector3 direction = mUnk14 - mUnk34->mPosition;
        if (direction.fn_8000D3A4() > 5.0f) {
            atn::ColliSegment segment;
            segment.mStart = mOwner->mPosition;
            segment.mEnd = mUnk14;
            segment.mStart.y += 5.0f;
            segment.mEnd.y += 5.0f;
            if (!atn::fn_80053BD0(0, segment, mUnk34->mColliCapsule.mShape)) {
                model.SetMotion(0, mOwner->mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
                model.mUnk34C = 1;
                model.SetMotionSpeed(0, 2.0f);
                mUnk2C = 2;
            }
        }
        break;
    }
    case 2: {
        atn::Vector3 position(mOwner->GetPosition());
        atn::Vector3 direction = mUnk14 - position;
        float distance = direction.fn_8000D3A4();
        if (distance < 0.01f) {
            result = 1;
            mOwner->mColliCapsule.SetFlags(1);
        } else {
            if (distance > 0.8f) {
                direction.fn_800F7FF0();
                position += direction * 0.8f;
            } else {
                position = mUnk14;
            }
            mOwner->SetPosition(position);
            atn::Vector3 rotation(mOwner->GetDirection());
            float angle = atn::NormalizeAngle(atn::fn_80011034(direction).y - rotation.y);
            if (angle > atn::math::DegreeToRadian(10.0f)) {
                angle = atn::math::DegreeToRadian(10.0f);
            } else if (angle < atn::math::DegreeToRadian(-10.0f)) {
                angle = atn::math::DegreeToRadian(-10.0f);
            }
            rotation.y += angle;
            mOwner->SetRotation(rotation);
        }
        break;
    }
    }
    return result;
}

void ControlPushedAvoid::VFunc05() { mOwner->mColliCapsule.SetFlags(1); }

boost::function<void()> ControlPushedAvoid::VFunc02() const {
    if (mUnk38 != 0) {
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlChaseFollow(mOwner));
    }
    return ControlBase::VFunc02();
}

}  // namespace chr
