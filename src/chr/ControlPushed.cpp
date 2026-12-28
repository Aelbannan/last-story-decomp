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

ControlPushedDown::ControlPushedDown(CharaTask* owner, const atn::Vector3& direction, int a, int heavy, int playVoice)
    : ControlBase(owner), mUnk2C(heavy), mUnk30(a), mUnk34(playVoice) {
    mOwner->mCtrlModeSub = 0x44;
    mOwner->SetCrouch(0);
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    mOwner->ClearUpperRandomMotion();
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotionSpeed(0, 1.0f);
    atn::Vector3 front = mOwner->GetFront();
    float dot = front.Dot(direction);
    if (dot > 0.70710677f) {
        model.SetMotion(0, 0x90, 0.0f, 0, 1, 0.1f, 1);
        model.SetMotionFrame(0, 5.0f);
        model.SetMotionSpeed(0, 1.1f);
    } else if (dot < -0.70710677f) {
        model.SetMotion(0, 0x8F, 0.0f, 0, 1, 0.1f, 1);
        model.SetMotionFrame(0, 5.0f);
        model.SetMotionSpeed(0, 1.1f);
    } else {
        float angle = atn::GetRotationFromDirection(direction).y;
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
            if (speaker == 0 || (speaker != mOwner && speaker->mVoiceTable != mOwner->mVoiceTable)) {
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
                PlayerTask* player = PlayerManager::instance_->GetLeader();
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
            mOwner->ClearTwist();
        }
        break;
    case 1: {
        model.SetMotion(0, 0x14, a, 1, 0, 0.1f, 1);
        model.mActiveSetNum = 1;
        model.SetMotionSpeed(0, 1.5f);
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetLeader() : 0;
        if (player != 0) {
            atn::Vector3 direction = player->GetPosition() - mOwner->GetPosition();
            if (!(atn::Abs(direction.GetSquareLength()) < FLT_EPSILON)) {
                direction.Normalize();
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
                model.mActiveSetNum = 1;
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
        mOwner->ClearTwist();
        break;
    case 3: {
        model.SetMotion(0, 0x14, a, 1, 0, 0.1f, 1);
        model.mActiveSetNum = 1;
        model.SetMotionSpeed(0, 1.2f);
        atn::Vector3 position(mOwner->GetPosition());
        atn::Vector3 direction = mUnk14 - position;
        float distance = direction.GetLength();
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
            if (atn::Abs(angle) < atn::math::DegreeToRadian(10.0f)) {
                result = 1;
            }
        } else {
            if (distance > 0.3f) {
                direction.Normalize();
                position += direction * 0.3f;
            } else {
                position = mUnk14;
            }
            mOwner->SetPosition(position);
            atn::Vector3 newRotation(mOwner->GetDirection());
            float angle = atn::NormalizeAngle(atn::GetRotationFromDirection(direction).y - newRotation.y);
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
    mOwner->mCtrlModeSub = 0x61;
    mOwner->SetCrouch(0);
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    if (mOwner->GetGuard()) {
        mOwner->SetGuard(0);
    }
    mOwner->ClearUpperRandomMotion();
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotionSpeed(0, 1.0f);
    if (motionNo != -1) {
        model.SetMotion(0, motionNo, 0.0f, 0, 1, 0.1f, 1);
    } else if (mOwner->GetFront().Dot(mUnk08) > 0.0f) {
        model.SetMotion(0, 0x52, 0.0f, 0, 1, 0.1f, 1);
    } else {
        model.SetMotion(0, 0x53, 0.0f, 0, 1, 0.1f, 1);
        mUnk08 = -mUnk08;
    }
    mOwner->SetInertia(0.0f);
    mOwner->mVelocity = atn::Vector3(0.0f, 0.0f, 0.0f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x13, 0, 1.0f, 10.0f);
    }
}

int ControlOttotto::VFunc01() {
    mUnk14--;
    atn::Model& model = mOwner->mModel;
    if (mOwner->IsPlayer()) {
        if (mUnk14 <= 0) {
            atn::Vector3 stick = mOwner->GetStickRotation();
            atn::Vector3 direction = model.mMotionSets[0].mMotionNo == 0x52 ? -mUnk08 : mUnk08;
            float angle = atn::NormalizeAngle(stick.y - atn::GetRotationFromDirection(direction).y);
            if (mOwner->GetStickLength() > 0.4f && angle < (float)M_PI / 2.0f) {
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
    mOwner->ControlActionSub(0.0f, atn::GetRotationFromDirection(mUnk08), 1.0f, 0);
    mOwner->ClearTwist();
    return 0;
}

ControlPushedAvoid::ControlPushedAvoid(CharaTask* owner, const atn::Vector3& direction, CharaTask* chara)
    : ControlBase(owner), mUnk30(0.0f), mUnk34(chara) {
    mUnk38 = owner->mCtrlModeSub == 0x68;
    mOwner->mCtrlModeSub = 0x45;
    mOwner->SetCrouch(0);
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    mOwner->ClearUpperRandomMotion();
    atn::Model& model = mOwner->mModel;
    model.SetMotion(0, mOwner->mBaseMotions[1], 0.0f, 0, 0, 0.1f, 1);
    model.mActiveSetNum = 1;
    model.SetUnk20(0, 1.0f);
    model.SetMotionSpeed(0, -2.0f);
    model.SetMotionFrame(0, model.GetMotionEndFrame(0));
    atn::Vector3 side = chara->GetFront().Cross(atn::Vector3(0.0f, 1.0f, 0.0f));
    if (side.Dot(direction) > 0.0f) {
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
    float step = atn::RenderConfig::instance_->mFrameSpeed;
    mUnk30 = mUnk30 + step;
    atn::Model& model = mOwner->mModel;
    switch (mUnk2C) {
    case 0:
        if (mUnk30 >= 0.6f * (model.GetMotionEndFrame(0) / fabsf(model.GetMotionSpeed(0)))) {
            model.SetMotion(0, mOwner->mBaseMotions[0], 0.0f, 1, 0, 0.1f, 1);
            model.mActiveSetNum = 1;
            model.SetMotionSpeed(0, 1.0f);
            mUnk2C = 1;
        } else {
            mOwner->ClearTwist();
            float rate = MIN(1.0f, mUnk30 / 8.0f);
            float speed = atn::Lerp(1.5f, 0.5f, rate);
            atn::Vector3 position = mOwner->GetPosition() + mUnk08 * speed;
            mOwner->SetPosition(position);
            atn::Vector3 rotation(mOwner->GetDirection());
            float angle = atn::NormalizeAngle(atn::GetRotationFromDirection(-mUnk08).y - rotation.y);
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
        if (direction.GetLength() > 5.0f) {
            atn::ColliSegment segment;
            segment.mStart = mOwner->mPosition;
            segment.mEnd = mUnk14;
            segment.mStart.y += 5.0f;
            segment.mEnd.y += 5.0f;
            if (!atn::HitSegmentCapsule(0, segment, mUnk34->mColliCapsule.mShape)) {
                model.SetMotion(0, mOwner->mBaseMotions[1], 0.0f, 1, 0, 0.1f, 1);
                model.mActiveSetNum = 1;
                model.SetMotionSpeed(0, 2.0f);
                mUnk2C = 2;
            }
        }
        break;
    }
    case 2: {
        atn::Vector3 position(mOwner->GetPosition());
        atn::Vector3 direction = mUnk14 - position;
        float distance = direction.GetLength();
        if (distance < 0.01f) {
            result = 1;
            mOwner->mColliCapsule.SetFlags(1);
        } else {
            if (distance > 0.8f) {
                direction.Normalize();
                position += direction * 0.8f;
            } else {
                position = mUnk14;
            }
            mOwner->SetPosition(position);
            atn::Vector3 rotation(mOwner->GetDirection());
            float angle = atn::NormalizeAngle(atn::GetRotationFromDirection(direction).y - rotation.y);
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
