#include "chr/ControlChase.h"

#include <boost/bind.hpp>
#include <math.h>

#include "ChaseManager.h"
#include "Config.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GameUIInline.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/MatrixUtil.h"
#include "GameCamera.h"

namespace chr {

ControlChaseCaught::ControlChaseCaught(CharaTask* owner, CharaTask* chaser, int releaseSwingCount, int time)
    : ControlBase(owner), mUnk08(chaser), mUnk0C(releaseSwingCount), mUnk10(time) {
    mOwner->SetCtrlModeSub(0x64);
    if (mOwner->GetCrouch() != 0) {
        mOwner->SetCrouch(0);
    }
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x84, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
}

int ControlChaseCaught::VFunc01() {
    int result = 0;
    atn::Model* model = mOwner->GetModel();
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        result = 1;
    }
    atn::Vector3 position(mUnk08->GetPosition() + mUnk08->GetFront() * 5.0f);
    mOwner->SetPosition(atn::Lerp(mOwner->GetPosition(), position, 0.2f));
    atn::Vector3 rotation(0.0f, atn::NormalizeAngle(mUnk08->GetDirection().y - mOwner->GetDirection().y), 0.0f);
    mOwner->SetRotation(mOwner->GetDirection() + rotation * 0.2f);
    return result;
}

boost::function<void()> ControlChaseCaught::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlChaseHeld(mOwner, mUnk08, mUnk0C, mUnk10));
}

ControlChaseHeld::ControlChaseHeld(CharaTask* owner, CharaTask* chaser, int releaseSwingCount, int time)
    : ControlBase(owner), mUnk08(chaser), mUnk0C(releaseSwingCount), mUnk10(time), mUnk14(0) {
    mOwner->mActionMode = 0;
    mOwner->SetCtrlModeSub(0x65);
    mOwner->fn_8016DA4C();
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x85, 0.0f, 1, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    mUnk18 = 30;
    mUnk1C = 90;
}

int ControlChaseHeld::VFunc01() {
    mOwner->SetPosition(mUnk08->GetPosition() + mUnk08->GetFront() * 5.0f);
    mOwner->SetRotation(mUnk08->GetDirection());
    if (mOwner->IsPlayer() || mOwner->IsUnkL()) {
        if (mUnk0C > 0) {
            GameUI::Order()->mIsLeverShown = 1;
            if (Config::Order()->GetKeyInput().fn_8012476C(0x22)) {
                mUnk14++;
            }
            if (mUnk14 >= mUnk0C) {
                return 1;
            }
        }
    }
    if (--mUnk10 <= 0) {
        return 1;
    }
    int interval = GameTask::Order()->GetGlobalFlag(0xD4) ? 18 : 12;
    if (mUnk10 % interval == 0 && !mOwner->IsUnkG()) {
        CharaStatus* status = mOwner->GetStatus();
        status->ApplyDamage(status->mBaseParam.mMaxHP * Config::Order()->mChase.mCatchDamage, 0, 0);
    }
    return 0;
}

boost::function<void()> ControlChaseHeld::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlChaseRelease(mOwner));
}

int ControlChaseRelease::VFunc01() {
    int result = 0;
    atn::Model* model = mOwner->GetModel();
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 8.0f) {
        result = 1;
    }
    mOwner->fn_8013CB68(0.0f, mOwner->GetDirection(), 1.0f, 0);
    return result;
}

boost::function<void()> ControlChaseRelease::VFunc02() const {
    if (!mOwner->IsPlayer()) {
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlChaseFollow(mOwner));
    }
    return ControlBase::VFunc02();
}

ControlChaseAssist::ControlChaseAssist(CharaTask* owner) : ControlBase(owner), mUnk08(false), mUnk0C(0) {
    mOwner->SetCtrlModeSub(0x67);
    if (mOwner->GetCrouch() != 0) {
        mOwner->SetCrouch(0);
    }
    mOwner->SetAttachMatrix(0);
}

int ControlChaseAssist::VFunc01() {
    PlayerTask* player = ChaseManager::GetInstance()->GetFoundPlayer();
    if (ChaseManager::GetInstance()->GetState() != ChaseManager::STATE_2 || player == 0) {
        return 1;
    }
    if (!mUnk08) {
        atn::Vector3 position(player->GetPosition() +
                              player->GetFront().Cross(atn::Vector3(0.0f, 1.0f, 0.0f)) * 8.0f);
        atn::Vector3 direction(position - mOwner->GetPosition());
        float squareLength = direction.GetSquareLength();
        mUnk0C++;
        atn::Model* model = mOwner->GetModel();
        if (squareLength <= 25.0f || mUnk0C > 30) {
            mUnk08 = true;
            model->SetUnk34C(1);
            model->SetUnk20(0, 1.0f);
            model->SetMotion(0, 0x8A, 0.0f, 1, 0, 0.1f, 1);
            model->SetMotionSpeed(0, 1.0f);
            direction = player->GetPosition() - mOwner->GetPosition();
            direction.y = 0.0f;
            mOwner->SetRotation(atn::GetRotationFromDirection(direction));
        } else {
            atn::Vector3 rotation(atn::GetRotationFromDirection(direction));
            model->SetUnk34C(1);
            model->SetUnk20(0, 1.0f);
            model->SetMotion(0, mOwner->GetBaseMotions(3), 0.0f, 1, 0, 0.1f, 1);
            model->SetMotionSpeed(0, 1.0f);
            mOwner->ControlActionSub(1.0f, rotation, 1.5f, 1);
        }
    }
    return 0;
}

boost::function<void()> ControlChaseAssist::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlChaseRelease(mOwner));
}

ControlChaseFollow::ControlChaseFollow(CharaTask* owner) : ControlBase(owner) {
    mOwner->SetCtrlModeSub(0x68);
    mOwner->SetAttachMatrix(0);
}

int ControlChaseFollow::VFunc01() {
    if (ChaseManager::GetInstance()->GetState() == ChaseManager::STATE_0) {
        return 1;
    }
    PlayerTask* player = PlayerManager::Order()->GetCharaTop();
    atn::Vector3 position(player->GetPosition());
    atn::Vector3 target(position);
    // Point behind the player; the result is not used.
    float angle = -(float)M_PI * 0.75f + player->GetDirection().y;
    atn::Vector3 back(atn::Vector3(0.0f, 0.0f, 1.0f) * atn::RotMatrix('y', angle));
    atn::Vector3 direction(target - mOwner->GetPosition());
    float squareLength = direction.GetSquareLength();
    float stopLength = 121.0f;
    float walkLength = 196.0f;
    float runLength = 450.0f;
    CharaTask* owner = mOwner;
    if (squareLength <= stopLength) {
        mOwner->fn_80198514(-direction.GetNormalize() * 0.2f);
        atn::Vector3 rotation(atn::GetRotationFromDirection(direction));
        mOwner->ControlActionSub(0.0f, rotation, 0.0f, 0);
    } else if (squareLength <= walkLength) {
        owner->SetInertia(player->GetInertia());
        atn::Vector3 rotation(atn::GetRotationFromDirection(direction));
        mOwner->ControlActionSub(0.0f, rotation, 0.0f, 0);
    } else if (squareLength >= runLength) {
        float speed = 1.0f + ((float)sqrt(squareLength) - 14.0f) / 50.0f;
        speed = MIN(speed, 2.0f);
        atn::Vector3 rotation(atn::GetRotationFromDirection(direction));
        mOwner->ControlActionSub(1.0f, rotation, speed, 0);
    } else {
        runLength = sqrt(runLength);
        float rate = (float)sqrt(squareLength) / runLength;
        mOwner->SetInertia(MAX(rate, player->GetInertia()));
        atn::Vector3 rotation(atn::GetRotationFromDirection(direction));
        mOwner->ControlActionSub(0.0f, rotation, 1.0f, 0);
    }
    return 0;
}

ControlChaseCatch::ControlChaseCatch(CharaTask* owner, CharaTask* a) : ControlBase(owner), mUnk08(a) {
    mOwner->SetCtrlModeSub(0x69);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x87, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    mOwner->SetPosition(owner->GetPosition() + atn::Vector3(0.0f, -0.5f, 0.0f));
}

int ControlChaseCatch::VFunc01() {
    int result = 0;
    atn::Model* model = mOwner->GetModel();
    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
    direction.Transform(atn::RotMatrix('y', mOwner->GetDirection().y));
    atn::Matrix3x4 matrix(atn::ScaleMatrix(mUnk08->GetScale()));
    matrix.PreMultiply(atn::EulerMatrix(mOwner->GetDirection()));
    matrix.SetTranslation(mOwner->GetPosition() + direction * 5.0f + atn::Vector3(0.0f, 0.5f, 0.0f));
    if (mUnk08->GetAttachMatrix() != 0) {
        // The matrix that carries the caught character is moved here, although the owner of it is not known.
        *mUnk08->GetAttachMatrix() = matrix;
    }
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

boost::function<void()> ControlChaseCatch::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlChaseHold(mOwner, mUnk08));
}

int ControlChaseHold::VFunc01() {
    int result = 0;
    if (mUnk08->mCtrlModeSub != 0x65 && mUnk08->mCtrlModeSub != 0x64) {
        result = 1;
    } else {
        atn::Vector3 direction(0.0f, 0.0f, 1.0f);
        direction.Transform(atn::RotMatrix('y', mOwner->GetDirection().y));
        atn::Matrix3x4 matrix(atn::ScaleMatrix(mUnk08->GetScale()));
        matrix.PreMultiply(atn::EulerMatrix(mOwner->GetDirection()));
        matrix.SetTranslation(mOwner->GetPosition() + direction * 5.0f + atn::Vector3(0.0f, 0.5f, 0.0f));
        if (mUnk08->GetAttachMatrix() != 0) {
            // The matrix that carries the caught character is moved here, although the owner of it is not known.
            *mUnk08->GetAttachMatrix() = matrix;
        }
    }
    return result;
}

boost::function<void()> ControlChaseHold::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlChaseReleased(mOwner, mUnk08));
}

int ControlChaseReleased::VFunc01() {
    int result = 0;
    atn::Model* model = mOwner->GetModel();
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

boost::function<void()> ControlChaseReleased::VFunc02() const {
    mOwner->SetCtrlModeSub(0);
    return ControlBase::VFunc02();
}

}  // namespace chr
