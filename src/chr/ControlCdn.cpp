#include "chr/ControlCdn.h"

#include <boost/bind.hpp>

#include "BattleTask.h"
#include "Config.h"
#include "GameTextList.h"
#include "MemoryTag.h"
#include "TownTask.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlDamage.h"
#include "chr/ControlExtern.h"
#include "db/CharaParam.h"
#include "revolution/mtx.h"

namespace chr {

// Durations of the dizzy state. Set from integers: the compiler then keeps them as variables, as the game does
// (0x80881F68). Names unknown.
static const float PIYO_TIME = 150;
static const float PIYO_TIME_LONG = 450;

ControlCdnStone::ControlCdnStone(CharaTask* owner, int a)
    : ControlBase(owner), mOffset(0.0f, 0.0f, 0.0f), mUnk24(a) {
    mOwner->mActionMode = 3;
    mOwner->mCtrlModeSub = 0x30;
    mOwner->mStatus.SetCondition(0x40, 0);
    mOwner->mStoneTime = 0;
    mOwner->mGuard = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    if (mOwner->HasHideSide()) {
        mOwner->fn_80154344();
    }
    if (mOwner->mCrouch) {
        mOwner->SetCrouch(0);
    }
    mOwner->EndAttractHate(1);
    atn::Matrix3x4 matrix = atn::RotMatrix('y', mOwner->mRotation.y - 1.5707964f);
    atn::Vector3 direction;
    direction = atn::Vector3(0.0f, 0.0f, 0.25f);
    direction.Transform(matrix);
    mShake = direction;
    mShake.y = 0.0f;
    mOwner->mModel.SetMotionSpeed(0, 0.0f);
    mTimer = 450;
    if (a == 0) {
        atn::SE::Play("SE_BTCOM_071", mOwner->mPosition, 1.0f, 0, -1);
    }
}

int ControlCdnStone::Execute() {
    atn::Model& model = mOwner->mModel;
    if (mOwner->mType == 0) {
        if (Config::instance_->mKeyInput.fn_8012476C(0x22)) {
            mTimer -= 14;
            if (mShake.y <= 0.0f) {
                atn::Matrix3x4 matrix = atn::RotMatrix('y', (float)M_PI);
                mShake.Transform(matrix);
                mShake.y = 6.0f;
                BattleTask::instance_->PlayStoneEfp(&model, &model);
            }
        }
        if (mShake.y > 0.0f) {
            mShake.y -= 1.0f;
            float rate;
            if (mShake.y > 3.0f) {
                rate = (3.0f - mShake.y) / 3.0f;
            } else {
                rate = mShake.y / 3.0f;
            }
            mOffset.x = mShake.x * rate;
            mOffset.y = 0.0f;
            mOffset.z = mShake.z * rate;
        } else {
            mOffset = atn::Vector3(0.0f, 0.0f, 0.0f);
        }
        mOwner->mStoneOffset = mOffset;
    }
    if (mOwner->mType != 2 || (mOwner->mUnk54C & 0x2000) != 0x2000) {
        mOwner->fn_8013CB68(0.0f, mOwner->mRotation, 1.0f, 0);
        if ((mOwner->mStatus.mCondition & 0x20) == 0x20) {
            return 1;
        }
    }
    if (mUnk24 == 0) {
        mTimer--;
    }
    if (mTimer <= 0) {
        return 1;
    }
    return 0;
}

boost::function<void()> ControlCdnStone::GetNextFunc() const {
    if (mOwner != 0 && (mOwner->mStatus.mCondition & 0x20) == 0x20) {
        mOwner->SetDead();
        atn::Vector3 direction(0.0f, 0.0f, -0.01f);
        atn::Matrix3x4 matrix = atn::RotMatrix('y', mOwner->mRotation.y);
        direction.Transform(matrix);
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlKnockdown(mOwner, direction, -1, 0));
    }
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlCdnRestoreStone(mOwner));
}

int ControlCdnRestoreStone::Execute() { return 1; }

inline ControlCdnRestoreStone::ControlCdnRestoreStone(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mCtrlModeSub = 0x31;
    mOwner->mStatus.ClearCondition(0x40);
    mOwner->mStoneTime = -1;
    mOwner->mModel.SetMotionSpeed(0, 0.0f);
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->PlayConditionEffect(mOwner->mPosition, mOwner->mRotation, 0x40, 0, mOwner);
    }
}

ControlCdnParalyzed::ControlCdnParalyzed(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 4;
    mOwner->mCtrlModeSub = 0x32;
    mOwner->mStatus.SetCondition(0x80, 0);
    mOwner->mGuard = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    if (mOwner->HasHideSide()) {
        mOwner->fn_80154344();
    }
    if (mOwner->mCrouch) {
        mOwner->SetCrouch(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x1DC, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    BattleTask::instance_->PlayParalyzedEfp(&model, &model);
}

int ControlCdnParalyzed::Execute() { return 0; }

void ControlCdnParalyzed::Cancel() {
    if (mOwner != 0 && BattleTask::instance_ != 0) {
        mOwner->mStatus.ClearCondition(0x80);
        BattleTask::instance_->StopParalyzedEfp(&mOwner->mModel, 1);
    }
}

boost::function<void()> ControlCdnParalyzed::GetNextFunc() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlCdnRestoreParalyzed(mOwner));
}

ControlCdnRestoreParalyzed::ControlCdnRestoreParalyzed(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mCtrlModeSub = 0x33;
    mOwner->mStatus.ClearCondition(0x80);
    BattleTask::instance_->StopParalyzedEfp(&mOwner->mModel, 1);
    atn::SE::Play("SE_BTCOM_074", mOwner->mPosition, 1.0f, 0, -1);
}

int ControlCdnRestoreParalyzed::Execute() { return 1; }

ControlCdnBetray::ControlCdnBetray(CharaTask* owner, int team, int b) : ControlBase(owner), mTeam(team), mUnk0C(b) {
    mOwner->mActionMode = 0;
    if (mUnk0C != 0) {
        mOwner->mCtrlModeSub = 0x35;
        if (mOwner->mType == 2 && TownTask::instance_ == 0) {
            mOwner->mStatus.SetConditionWithTime(0x10000, 450, 0);
        } else {
            mOwner->mStatus.SetCondition(0x10000, 0);
        }
    } else {
        mOwner->mCtrlModeSub = 0x34;
        mOwner->mStatus.SetCondition(0x100, 0);
    }
    mOwner->fn_8016DA4C();
    wchar_t buffer[64];
    atn::swprintf(buffer, gGameTextList->GetText(27), mOwner->GetIdTable()->mName);
    BattleTask::instance_->AddLogMessage(buffer);
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, mUnk0C != 0 ? 0x72 : 0x40, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (mUnk0C != 0) {
        BattleTask::instance_->fn_80107A78(&model, &model);
    } else {
        BattleTask::instance_->fn_801077A8(&model, &model);
    }
    atn::SE::Play("SE_BTCOM_075", mOwner->mPosition, 1.0f, 0, -1);
    BattleTask::instance_->SetHate(0, mOwner, 0);
}

int ControlCdnBetray::Execute() {
    atn::Model& model = mOwner->mModel;
    if (mUnk0C != 0) {
        if ((mOwner->mStatus.mCondition & 0x10000) != 0x10000) {
            return 1;
        }
    } else {
        if ((mOwner->mStatus.mCondition & 0x100) != 0x100) {
            BattleTask::instance_->fn_80107850(&model);
            return 1;
        }
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        if (mOwner->mCharaId == 1) {
            mOwner->SetAiParam(mOwner->mAiType, 0x238D);
        }
        mOwner->fn_8015495C(0, 1, 1, 1);
        mOwner->mAIData.mTarget = 0;
        if (mOwner->mType == 0) {
            mOwner->mBetrayTime = Config::instance_->mUnk068;
        }
        mOwner->SetTeam(mTeam);
        return 1;
    }
    return 0;
}

boost::function<void()> ControlCdnBetray::GetNextFunc() const {
    if (mOwner->mType == 0) {
        return boost::bind(&CharaTask::SetControlMode, mOwner, CharaTask::CONTROL_MODE_2);
    }
    return boost::bind(&CharaTask::SetControlMode, mOwner, mOwner->mPrevCtrlMode);
}

void ControlCdnBetray::Cancel() {
    if (mOwner != 0) {
        mOwner->fn_8015495C(0, 1, 1, 1);
        if (!mOwner->GetStatus()->CheckCondition(0x20) &&
            ((mUnk0C != 0 && mOwner->GetStatus()->CheckCondition(0x10000)) ||
             (mUnk0C == 0 && mOwner->GetStatus()->CheckCondition(0x100)))) {
            mOwner->mAIData.mTarget = 0;
            mOwner->SetTeam(mTeam);
        }
    }
}

ControlCdnSleep::ControlCdnSleep(CharaTask* owner) : ControlBase(owner), mUnk08(0), mUnk0C(0) {
    mOwner->mCtrlModeSub = 0x6A;
    mOwner->mStatus.SetCondition(0x10, 0);
    mOwner->mGuard = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    if (mOwner->HasHideSide()) {
        mOwner->fn_80154344();
    }
    if (mOwner->mCrouch) {
        mOwner->SetCrouch(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 7, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->PlaySleepEfp(&model, &model);
    }
}

ControlCdnSleep::~ControlCdnSleep() {
    mOwner->mStatus.ClearCondition(0x10);
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->StopSleepEfp(&mOwner->mModel);
    }
}

int ControlCdnSleep::Execute() { return 0; }

boost::function<void()> ControlCdnSleep::GetNextFunc() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlCdnRestoreSleep(mOwner));
}

ControlCdnRestoreSleep::ControlCdnRestoreSleep(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mCtrlModeSub = 0x6B;
    mOwner->mStatus.ClearCondition(0x10);
    atn::Model* model = mOwner->GetModel();
    model->mActiveSetNum = 1;
    model->mMotionSets[0].mWeight = 1.0f;
    model->SetMotion(0, 8, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    if (BattleTask::Order() != 0) {
        BattleTask::Order()->StopSleepEfp(model);
    }
}

int ControlCdnRestoreSleep::Execute() {
    atn::Model& model = mOwner->mModel;
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

boost::function<void()> ControlCdnRestoreSleep::GetNextFunc() const {
    if (mOwner->mPrevCtrlMode == 7) {
        return ControlBase::GetNextFunc();
    }
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

ControlCdnPiyo::ControlCdnPiyo(CharaTask* owner, const atn::Vector3& direction, int time, int b)
    : ControlBase(owner), mTimer(time), mLong(b) {
    mStep = 0;
    mOwner->mActionMode = 0;
    mOwner->mCtrlModeSub = 0x36;
    mOwner->mStatus.SetCondition(0x4000, 0);
    mOwner->mGuard = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    if (mOwner->mCrouch) {
        mOwner->SetCrouch(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, b != 0 ? 0x1E1 : 0x35, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mPushDirection = direction;
    if (!(atn::Abs(direction.GetSquareLength()) < FLT_EPSILON)) {
        mRotation = atn::GetRotationFromDirection(-direction);
        mPushDirection.Normalize();
    } else {
        mRotation = mOwner->mRotation;
        mPushDirection = -mOwner->GetFront();
    }
    if (mTimer <= 0.0f) {
        mTimer = mLong != 0 ? PIYO_TIME_LONG : PIYO_TIME;
    }
    mOwner->fn_801446F0();
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801079C0(&model, &model);
    }
}

ControlCdnPiyo::~ControlCdnPiyo() {
    mOwner->mStatus.ClearCondition(0x4000);
    BattleTask* effect = BattleTask::instance_;
    atn::Model* model = &mOwner->mModel;
    if (effect != 0) {
        effect->fn_80107A68(model);
    }
}

int ControlCdnPiyo::Execute() {
    int result = 0;
    mTimer -= atn::RenderConfig::instance_->GetFrameStep();
    atn::Model& model = mOwner->mModel;
    if (mOwner->mType == 0) {
        if (Config::instance_->mKeyInput.fn_8012476C(0x22)) {
            mTimer -= 14.0f * atn::RenderConfig::instance_->GetFrameStep();
        }
    }
    switch (mStep) {
    case 0:
        if (mLong != 0) {
            mOwner->mPushVelocity = mPushDirection * (13.0f / 45.0f);
        } else {
            mOwner->mPushVelocity = mPushDirection;
        }
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            mStep = 1;
            model.mActiveSetNum = 1;
            model.mMotionSets[0].mWeight = 1.0f;
            model.SetMotion(0, 0x1E2, 0.0f, 1, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
        }
        break;
    case 1:
        mOwner->mPushVelocity = atn::Vector3(0.0f, 0.0f, 0.0f);
        if (mTimer < 0.0f || (mOwner->mStatus.mCondition & 0x4000) != 0x4000) {
            result = 1;
        }
        break;
    }
    mOwner->ControlActionSub(0.0f, mRotation, 1.0f, 0);
    return result;
}

boost::function<void()> ControlCdnPiyo::GetNextFunc() const { return boost::bind(&CharaTask::StartRestorePiyo,
                                                                                 mOwner); }

ControlCdnRestorePiyo::ControlCdnRestorePiyo(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mCtrlModeSub = 0x37;
    mOwner->mStatus.ClearCondition(0x4000);
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x1E3, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlCdnRestorePiyo::Execute() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

boost::function<void()> ControlCdnRestorePiyo::GetNextFunc() const {
    if (mOwner->mPrevCtrlMode == 7) {
        return ControlBase::GetNextFunc();
    }
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

ControlCdnPsycho::ControlCdnPsycho(CharaTask* owner, int a)
    : ControlBase(owner), mStep(0), mTimer(210.0f), mUnk10(a) {
    mOwner->mCtrlModeSub = 0x38;
    mOwner->mStatus.SetCondition(0x20000, 0);
    mOwner->mGuard = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mHide) {
        mOwner->EndHide();
    }
    if (mOwner->mCrouch) {
        mOwner->SetCrouch(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    mStep = 1;
    model.SetMotion(0, 0x1E4, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mOwner->fn_801446F0();
}

ControlCdnPsycho::~ControlCdnPsycho() { mOwner->mStatus.ClearCondition(0x20000); }

int ControlCdnPsycho::Execute() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    mTimer -= atn::RenderConfig::instance_->GetFrameStep();
    if (mOwner->mType == 0) {
        if (Config::instance_->mKeyInput.fn_8012476C(0x22)) {
            mTimer -= 9.0f * atn::RenderConfig::instance_->GetFrameStep();
        }
    }
    switch (mStep) {
    case 0:
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            mStep = 1;
            model.mActiveSetNum = 1;
            model.mMotionSets[0].mWeight = 1.0f;
            model.SetMotion(0, 0x1E2, 0.0f, 1, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
        }
        break;
    case 1:
        mOwner->mPushVelocity = atn::Vector3(0.0f, 0.0f, 0.0f);
        if (mTimer < 0.0f) {
            result = 1;
        }
        break;
    }
    return result;
}

boost::function<void()> ControlCdnPsycho::GetNextFunc() const { return boost::bind(&CharaTask::StartRestorePsycho,
                                                                               mOwner); }

ControlCdnRestorePsycho::ControlCdnRestorePsycho(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mCtrlModeSub = 0x39;
    mOwner->mStatus.ClearCondition(0x20000);
}

int ControlCdnRestorePsycho::Execute() { return 1; }

boost::function<void()> ControlCdnRestorePsycho::GetNextFunc() const {
    if (mOwner->mPrevCtrlMode == 7) {
        return ControlBase::GetNextFunc();
    }
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

}  // namespace chr
