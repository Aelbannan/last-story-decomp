#include "chr/ControlLadder.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>

#include "CharaTask.h"
#include "GameVoice.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/Sphere.h"

namespace chr {

ControlLadder::ControlLadder(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlBase(owner), mUnk08(start), mUnk14(end), mUnk4C(0.0f) {
    mOwner->SetCtrlModeSub(0x54);
    atn::Model* model = mOwner->GetModel();
    if (mOwner->GetHide() != 0) {
        mOwner->EndHide();
    }
    if (mOwner->GetCrouch() != 0) {
        mOwner->SetCrouch(0);
    }
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotionSpeed(0, 1.0f);
    model->SetMotion(0, mUnk08.y < mUnk14.y ? 0x56 : 0x55, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 direction(mUnk14 - mUnk08);
    float length = direction.GetLength();
    direction.Normalize();
    mUnk20 = direction;
    mUnk2C = 0;
    direction.y = 0.0f;
    direction.Normalize();
    mOwner->SetPosition(mUnk08);
    mOwner->SetRotation(atn::GetRotationFromDirection(direction));
    mOwner->fn_801446F0();
    mOwner->fn_80176DFC(1, 0, 0);
    mUnk48 = mUnk20.y > 0.0f;
}

int ControlLadder::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    int result = 0;
    switch (mUnk2C) {
        case 0:
            if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 1.0f) {
                if (model->GetMotionNo(0) == 0x55) {
                    atn::Vector3 rotation(mOwner->GetDirection());
                    rotation.y = atn::NormalizeAngle((float)M_PI + rotation.y);
                    mOwner->SetRotation(rotation);
                }
                model->SetMotion(0, 0x58, 1.0f, 1, 0, 0.1f, 1);
                mOwner->fn_80176DFC(0, 0, 0);
                mUnk2C = 1;
            } else {
                atn::Vector3 position(mOwner->GetPosition());
                if (model->GetMotionNo(0) == 0x56) {
                    atn::Vector3 goal(mUnk14);
                    if (goal.y - position.y < 1.0f) {
                        mUnk2C = 2;
                        model->SetMotion(0, 0x59, 0.0f, 0, 0, 0.1f, 1);
                        model->SetMotionSpeed(0, 1.0f);
                        model->SetMotionFrame(0, 24.0f);
                        mUnk30 = position;
                        mUnk30.y -= 16.0f;
                        position = goal;
                        mOwner->fn_80176DFC(0, 0, 0);
                        if (GameVoice::instance_ != 0 && (mOwner->GetType() == 0 || rand() % 2 == 0)) {
                            GameVoice::instance_->PlayBattleVoice(mOwner, 0xF, 0, 1.0f, 10.0f);
                        }
                    }
                } else {
                    atn::Vector3 goal(mUnk14);
                    if (goal.y - position.y > -18.0f) {
                        mUnk2C = 2;
                        model->SetMotion(0, 0x5A, 1.0f, 0, 0, 0.1f, 1);
                        model->SetMotionSpeed(0, 1.0f);
                        mUnk30 = position;
                        mUnk3C = goal;
                        atn::Vector3 rotation(mOwner->GetDirection());
                        rotation.y = atn::NormalizeAngle((float)M_PI + rotation.y);
                        mOwner->SetRotation(rotation);
                        mOwner->fn_80176DFC(0, 0, 0);
                        if (GameVoice::instance_ != 0 && (mOwner->GetType() == 0 || rand() % 2 == 0)) {
                            GameVoice::instance_->PlayBattleVoice(mOwner, 0xF, 0, 1.0f, 10.0f);
                        }
                    }
                }
                mOwner->SetPosition(position);
            }
            break;
        case 1: {
            bool isUp = mUnk20.y > 0.0f;
            float move = 0.0f;
            if (mOwner->GetType() == 0 && !mOwner->mUnk12A7_01) {
                float stick = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
                if (fabsf(stick) > 0.4f) {
                    if (stick > 0.0f) {
                        move = 0.3f;
                    } else {
                        move = -0.3f;
                    }
                    move *= (fabsf(stick) - 0.4f) / 0.6f;
                    mUnk48 = stick > 0.0f;
                }
            } else {
                move = isUp ? 0.3f : -0.3f;
                mUnk48 = isUp;
            }
            model->SetMotionSpeed(0, move / 0.3f);
            atn::Vector3 position(mOwner->GetPosition());
            atn::Vector3 rotation(mOwner->GetDirection());
            int isClimbing = 1;
            position += mUnk20 * (isUp ? move : -move);
            if (move > 0.0f) {
                atn::Vector3 goal(isUp ? mUnk14 : mUnk08);
                if (goal.y - position.y < 1.0f) {
                    mUnk2C = 2;
                    model->SetMotion(0, 0x59, 0.0f, 0, 0, 0.1f, 1);
                    model->SetMotionSpeed(0, 1.0f);
                    model->SetMotionFrame(0, 24.0f);
                    mUnk30 = position;
                    mUnk30.y -= 16.0f;
                    position = goal;
                    isClimbing = 0;
                    if (GameVoice::instance_ != 0 && (mOwner->GetType() == 0 || rand() % 2 == 0)) {
                        GameVoice::instance_->PlayBattleVoice(mOwner, 0xF, 0, 1.0f, 10.0f);
                    }
                }
            } else if (move < 0.0f) {
                atn::Vector3 goal(!isUp ? mUnk14 : mUnk08);
                if (goal.y - position.y > -18.0f) {
                    mUnk2C = 2;
                    model->SetMotion(0, 0x5A, 0.0f, 0, 0, 0.1f, 1);
                    model->SetMotionSpeed(0, 1.0f);
                    mUnk30 = position;
                    mUnk3C = goal;
                    isClimbing = 0;
                    if (GameVoice::instance_ != 0 && (mOwner->GetType() == 0 || rand() % 2 == 0)) {
                        GameVoice::instance_->PlayBattleVoice(mOwner, 0xF, 0, 1.0f, 10.0f);
                    }
                }
            }
            atn::ColliEntry entry;
            if (isClimbing) {
                atn::Vector3 start(position - mOwner->GetFront() * 8.0f);
                atn::Vector3 end(position + mOwner->GetFront() * 8.0f);
                start.y -= 5.0f;
                end.y -= 5.0f;
                if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, 0x80000000, 0, 0) != 0) {
                    position.x = entry.mContact.x;
                    position.z = entry.mContact.z;
                    rotation = atn::GetRotationFromDirection(-entry.mNormal);
                }
            }
            mOwner->SetPosition(position);
            mOwner->SetRotation(rotation);
            int isHit = 0;
            atn::Sphere sphere;
            atn::Sphere other;
            sphere.mCenter = model->GetNodeMatrix("spine") != 0 ? atn::GetTranslation(*model->GetNodeMatrix("spine"))
                                                                : position;
            sphere.mRadius = 9.0f;
            other.mRadius = 9.0f;
            for (PlayerTask* player = PlayerManager::Order()->GetCharaTop(); player != 0; player = player->GetNext()) {
                if (player == mOwner) {
                    continue;
                }
                if (player->IsUnkD() && player->IsQueriedTask() && player->mCtrlMode == 6 && player->mCtrlModeSub == 0x54) {
                    other.mCenter = player->GetModel()->GetNodeMatrix("spine") != 0
                                        ? atn::GetTranslation(*player->GetModel()->GetNodeMatrix("spine"))
                                        : player->GetPosition();
                    if (atn::IsOverlap(sphere, other)) {
                        isHit = 1;
                        break;
                    }
                }
            }
            if (isHit) {
                mUnk4C = MIN(0.5f + mUnk4C, 3.0f);
            } else {
                mUnk4C = MAX(mUnk4C - 0.5f, 0.0f);
            }
            break;
        }
        case 2:
            if (model->GetMotionNo(0) == 0x5A) {
                float rate = MIN(1.0f, 1.1f * (model->GetMotionFrame(0) / model->GetMotionEndFrame(0)));
                atn::Vector3 position(atn::Lerp(mUnk30, mUnk3C, rate));
                mOwner->SetPosition(position);
            }
            if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
                mOwner->fn_80176DFC(0, 0, 0);
                result = 1;
            }
            break;
    }
    return result;
}

atn::Vector3 ControlLadder::VFunc03() const {
    atn::Model* model = mOwner->GetModel();
    if (model->GetMotionNo(0) == 0x59) {
        float end = model->GetMotionEndFrame(0) - 24.0f;
        float frame = model->GetMotionFrame(0) - 24.0f;
        return atn::Lerp(mUnk30, mOwner->GetPosition(), MIN(1.0f, MAX(0.0f, frame / end)));
    } else if (model->GetMotionNo(0) == 0x56) {
        atn::Vector3 position(mOwner->GetPosition());
        position.y -= 16.0f;
        return atn::Lerp(mOwner->GetPosition(), position,
                         MIN(1.0f, MAX(0.0f, model->GetMotionFrame(0) / model->GetMotionEndFrame(0))));
    } else if (model->GetMotionNo(0) == 0x55) {
        atn::Vector3 position(mOwner->GetPosition());
        position.y -= 16.0f;
        return atn::Lerp(mOwner->GetPosition(), position,
                         MIN(1.0f, MAX(0.0f, model->GetMotionFrame(0) / model->GetMotionEndFrame(0))));
    } else if (model->GetMotionNo(0) == 0x58) {
        atn::Vector3 position(mOwner->GetPosition());
        position.y -= 16.0f;
        return position;
    } else if (model->GetMotionNo(0) == 0x5A) {
        atn::Vector3 position(mOwner->GetPosition());
        position.y -= 16.0f * MAX(0.0f, 1.0f - (1.0f + model->GetMotionFrame(0)) / model->GetMotionEndFrame(0));
        return position;
    }
    return mOwner->GetPosition();
}

void ControlLadder::VFunc14() {
    if (mUnk2C == 1) {
        atn::Model* model = mOwner->GetModel();
        atn::MotionBuffer* buffers = &model->mMotionBuffers[0];
        atn::MotionBuffer& hips = buffers[model->GetNodeNoByName("hips", 0)];
        hips.mTranslation.x += mOwner->GetType() == 0 ? mUnk4C : -mUnk4C;
    }
}

ControlAlleyWay::ControlAlleyWay(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlBase(owner), mUnk08(start), mUnk14(end) {
    mOwner->SetCtrlModeSub(0x28);
    if (mOwner->GetCrouch() != 0) {
        mOwner->SetCrouch(0);
    }
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x4B, 0.0f, 1, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    mOwner->SetPosition(start);
    atn::Vector3 direction(end - start);
    float length = direction.GetLength();
    direction.Normalize();
    mUnk20 = direction;
    mUnk2C = 3.0f + length / 0.3f;
    mOwner->SetRotation(atn::GetRotationFromDirection(mUnk20));
    mOwner->fn_801446F0();
}

int ControlAlleyWay::VFunc01() {
    int result = 0;
    atn::Model* model = mOwner->GetModel();
    if (mOwner->GetType() == 0 && !mOwner->mUnk12A7_01) {
        atn::Vector3 rotation = mOwner->GetStickRotation();
        float move;
        if (model->GetMotionNo(0) == 0x4D || model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 1.0f) {
            move = 0.3f;
            if (fabsf(atn::NormalizeAngle(rotation.y - mOwner->GetDirection().y)) > (float)M_PI / 2.0f) {
                move = -move;
            }
            if (mOwner->GetStickLength() < 0.4f) {
                move = 0.0f;
            }
            if (fabsf(move) < FLT_EPSILON) {
                model->SetMotion(0, 0x4D, 0.0f, 1, 0, 0.1f, 1);
            } else if (move > 0.0f) {
                model->SetMotion(0, 0x4B, 0.0f, 1, 0, 0.1f, 1);
            } else {
                model->SetMotion(0, 0x4C, 0.0f, 1, 0, 0.1f, 1);
            }
        } else if (model->GetMotionNo(0) == 0x4B) {
            move = 0.3f;
        } else if (model->GetMotionNo(0) == 0x4C) {
            move = -0.3f;
        } else {
            move = 0.0f;
        }
        atn::Vector3 position(mOwner->GetPosition());
        position += mUnk20 * move;
        atn::Vector3 way(mUnk14 - position);
        if (way.GetSquareLength() < 1.0f && model->GetMotionNo(0) == 0x4B) {
            result = 1;
        }
        way = mUnk08 - position;
        if (way.GetSquareLength() < 1.0f && model->GetMotionNo(0) == 0x4C) {
            result = 1;
        }
        mOwner->SetPosition(position);
    } else {
        atn::Vector3 position(mOwner->GetPosition());
        position += mUnk20 * 0.3f;
        atn::Vector3 way(mUnk14 - position);
        if (way.GetSquareLength() < 1.0f) {
            result = 1;
        }
        mOwner->SetPosition(position);
    }
    return result;
}

ControlClimbDeck::ControlClimbDeck(CharaTask* owner, const atn::Vector3& rotation) : ControlBase(owner), mUnk08(0) {
    mOwner->SetCtrlModeSub(0x6C);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x59, 1.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    model->SetMotionFrame(0, 30.0f);
    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
    direction.Transform(atn::RotMatrixY(rotation.y));
    atn::Vector3 start(mOwner->GetPosition());
    atn::Vector3 end(start);
    start.y += 40.0f;
    start += direction * 15.0f;
    end += direction * 15.0f;
    atn::ColliEntry entry;
    mUnk18 = mOwner->GetPosition() + direction * 10.0f;
    if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, 0x80000000, 0, 0) != 0) {
        start = mOwner->GetPosition();
        start.y = entry.mContact.y - 2.0f;
        end = start;
        end += direction * 15.0f;
        if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, 0x80000000, 0, 0) != 0) {
            mUnk18 = entry.mContact;
            mUnk18.y += 2.0f;
            mUnk18 += direction * 4.0f;
        }
    }
    mOwner->SetPosition(mUnk18);
    mOwner->SetRotation(rotation);
}

int ControlClimbDeck::VFunc01() {
    mUnk08++;
    float frame = mOwner->mModel.GetMotionFrame(0);
    int result = 0;
    if (frame >= mOwner->mModel.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

ControlCrawling::ControlCrawling(CharaTask* owner, const atn::Vector3& start, const atn::Vector3& end)
    : ControlBase(owner), mUnk08(start), mUnk14(end), mUnk30(0) {
    mOwner->SetCtrlModeSub(0x78);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x207, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.25f);
    mOwner->SetPosition(start);
    atn::Vector3 direction(end - start);
    float length = direction.GetLength();
    direction.Normalize();
    mUnk20 = direction;
    mUnk2C = 3.0f + length / 0.6f;
    mOwner->SetRotation(atn::GetRotationFromDirection(mUnk20));
    mOwner->fn_801446F0();
}

int ControlCrawling::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    int result = 0;
    if (mUnk30 == 0) {
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            model->SetMotion(0, 0x208, 0.0f, 1, 0, 0.1f, 1);
            mUnk30 = 1;
        }
    } else if (mUnk30 == 1) {
        atn::Vector3 position(mOwner->GetPosition());
        float speed = 0.6f;
        float length = (mUnk14 - position).GetLength();
        if (length < speed) {
            speed = length;
        }
        position += mUnk20 * speed;
        atn::Vector3 way(mUnk14 - position);
        if (way.GetSquareLength() < 1.0f) {
            model->SetMotion(0, 0x209, 0.0f, 0, 0, 0.1f, 1);
            mUnk30 = 2;
        } else {
            mOwner->SetPosition(position);
        }
    } else if (mUnk30 == 2) {
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            result = 1;
        }
    }
    return result;
}

}  // namespace chr
