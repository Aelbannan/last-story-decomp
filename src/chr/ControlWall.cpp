#include "chr/ControlWall.h"
#include "chr/ControlCharge.h"

#include <boost/bind.hpp>
#include <math.h>
#include <stdlib.h>

#include "Arms.h"
#include "BattleTask.h"
#include "Config.h"
#include "GameCamera.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "MP/Manager2.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "db/Skill.h"

namespace chr {

ControlWallUp::ControlWallUp(CharaTask* owner, const atn::Vector3& position, const atn::Vector3& direction)
    : ControlMoveCursor(owner), mUnk40(15.0f), mUnk44(300.0f), mUnk4C(false), mUnk4D(false), mUnk4E(false), mUnk50(0) {
    mOwner->SetCtrlModeSub(0xF);
    atn::Model* model = mOwner->GetModel();
    mUnk34 = direction;
    mUnk34.y = 0.0f;
    if (mUnk34.GetSquareLength() < 0.00001f) {
        mUnk34 = mOwner->GetFront();
    } else {
        mUnk34.Normalize();
    }
    mUnk28 = position - mUnk34 * 5.0f;
    mUnk08 = mOwner->GetPosition() - mUnk34 * 30.0f;
    if (GameTask::Order()->GetGlobalFlag(0x65) && mUnk08.y > 55.0f) {
        mUnk08.y = 55.0f;
    }
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x16B, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.3f);
    mOwner->SetSkill(db::GetSkill(205));
    mOwner->mSkillPlace.mTarget = mUnk08;
    mOwner->mSkillPlace.mRadius = mOwner->mSkill->mEffect.mRadius;
    mUnk48 = mUnk14.y;
}

int ControlWallUp::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    int result = 0;
    mOwner->SetPosition(atn::Lerp(mUnk28, mUnk14, mUnk40 / 15.0f));
    mOwner->SetRotation(atn::GetRotationFromDirection(mUnk34));
    mOwner->SetSkill(db::GetSkill(205));
    if (mUnk40 > 0.0f) {
        mUnk40 -= atn::RenderConfig::instance_->GetFrameStep() * model->GetMotionSpeed(0);
    } else {
        mUnk44 -= atn::RenderConfig::instance_->GetFrameStep() * model->GetMotionSpeed(0);
    }
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 7.0f) {
        model->SetMotionSpeed(0, 0.1f);
    }
    if (mUnk44 <= 0.0f) {
        result = 1;
    }
    if (mOwner->IsPlayer()) {
        float length = 90.0f;
        float angle = -(float)M_PI * 0.8f;
        if (GameTask::Order()->GetGlobalFlag(0x68)) {
            length *= 3.0f;
            angle = -(float)M_PI * 0.9f;
        }
        if (mUnk40 <= 0.0f) {
            if (GameTask::Order()->GetGlobalFlag(0x65) && mUnk14.y > 55.0f) {
                mUnk14.y = 55.0f;
            }
            fn_801C3458(0, 5.0f, length, angle);
        }
        mOwner->SetRotation(atn::GetRotationFromDirection(mUnk34));
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 5.0f) {
            if (Config::Order()->GetKeyInput().On(0)) {
                mUnk4C = true;
                result = 1;
            }
            if (Config::Order()->GetKeyInput().Press(1)) {
                result = 1;
            }
        }
        mOwner->mSkillPlace.mTarget = mUnk08;
        mOwner->mSkillPlace.mRadius = mOwner->mSkill->mEffect.mRadius;
        atn::Vector3 start(mOwner->GetPosition());
        start.y = 10.0f + mUnk14.y;
        atn::Vector3 end(mUnk08);
        end.y += 10.0f;
        atn::ColliEntry entry;
        if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, 0x80000020, 0, 0) != 0) {
            BattleTask::Order()->mAimEffColor = atn::Color(0.6f, 0.6f, 0.6f, 1.0f);
        } else {
            BattleTask::Order()->mAimEffColor = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
        }
    } else {
        const CharaAIData& data = mOwner->mAIData;
        mUnk08 = data.GetTargetPosition(mOwner->mMainArms->mCategory);
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 4.0f) {
            mUnk4C = true;
            result = 1;
        }
        if (mUnk4D) {
            if (Config::Order()->GetKeyInput().On(9)) {
                mUnk4D = false;
            }
        }
    }
    if (result != 0 && mUnk4C && mUnk50 == 0) {
        if (lbl_8087F610 == 0 && GameTask::Order()->GetCurrentMap()->GetMapId() == 40 &&
            GameTask::Order()->GetCurrentMap()->GetMapSubId() == 8) {
            mUnk14.y = mUnk08.y = mUnk48;
        }
        atn::Vector3 start(mUnk14);
        start.y = mUnk14.y;
        fn_801A4E08(mOwner, start, mUnk08);
        if (lbl_8087F610 == 0 && GameTask::Order()->GetCurrentMap()->GetMapId() == 40 &&
            GameTask::Order()->GetCurrentMap()->GetMapSubId() == 8) {
            atn::ColliEntry entry;
            atn::Vector3 top(mUnk08);
            atn::Vector3 bottom(mUnk08);
            top.y += 3.0f;
            bottom.y -= 100.0f;
            unsigned int mask = mOwner->GetColliMask() | 0x80000000;
            if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, top, bottom, mask, 0, 0) != 0) {
                mUnk08.y = entry.mContact.y;
            }
        }
    }
    if (mUnk4E) {
        mUnk4C = false;
        result = 1;
    }
    if (result != 0 && !mUnk4C && GameTask::Order()->GetGlobalFlag(0x65)) {
        mUnk14.y = mUnk08.y = mUnk48;
    }
    return result;
}

boost::function<void()> ControlWallUp::VFunc02() const {
    if (mUnk4C) {
        if (mUnk50 != 0) {
            return mUnk50->GetSpecialWallSlashFunc(mOwner);
        }
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlWallSlash(mOwner, mUnk08, 0));
    }
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlWallDown(mOwner, mUnk14));
}

void ControlWallUp::VFunc14() {
    float rate = 1.0f - mUnk40 / 15.0f;
    atn::Vector3 offset(0.0f, 0.0f, 5.0f * rate);
    mOwner->GetModel()->mMotionBuffers[mOwner->mReferenceNodeNo].mTranslation += offset;
}

void ControlWallUp::VFunc05() {
    mOwner->SetPosition(mUnk14);
}

int ControlWallDown::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    int result = 0;
    float rate = MIN(1.0f, model->GetMotionFrame(0) / model->GetMotionEndFrame(0));
    mOwner->SetPosition(atn::Lerp(mUnk08, mUnk14, rate));
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        if (mOwner->mPrevCtrlMode == 2) {
            mOwner->fn_8015495C(0, 1, 1, 1);
        }
        result = 1;
    }
    return result;
}

void ControlWallDown::VFunc05() {
    mOwner->SetPosition(mUnk14);
}

ControlWallSlash::ControlWallSlash(CharaTask* owner, const atn::Vector3& target, const atn::Vector3* goal)
    : ControlBase(owner), mUnk2C(26.0f), mUnk30(0), mUnk34(goal != 0) {
    mOwner->SetCtrlModeSub(0xB);
    atn::Model* model = mOwner->GetModel();
    mUnk20 = mOwner->GetPosition();
    mUnk14 = target;
    if (goal != 0) {
        mUnk38 = *goal;
    }
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x16C, 1.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    atn::Vector3 direction(mUnk14.x - mUnk20.x, 0.0f, mUnk14.z - mUnk20.z);
    mOwner->SetRotation(atn::GetRotationFromDirection(direction));
    mUnk08 = mUnk20;
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

// Hits everything around the position with a skill.
inline void ControlWallSlash::Hit(const db::Skill* skill, const atn::Vector3& position, const atn::Vector3& rotation) {
    BattleTask* task = BattleTask::Order();
    task->Explode(mOwner, skill, task->GetHitId(), position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
}

int ControlWallSlash::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    if (mOwner->IsPlayer()) {
        mUnk2C -= atn::RenderConfig::instance_->GetFrameStep() * model->GetMotionSpeed(0);
        float rate = MAX(0.0f, mUnk2C / 26.0f);
        atn::Vector3 position(atn::Lerp(mUnk14, mUnk20, rate));
        mUnk08 = position;
        float height = MAX(0.0f, MIN(1.0f, (5.0f * 0.16f - 5.0f * (rate - 0.4f) * (rate - 0.4f)) / 0.64f));
        position.y += 30.0f * height;
        mUnk08.y += 15.0f * height;
        mOwner->SetPosition(position);
        if (mUnk30 == 0 && mUnk2C <= 0.0f) {
            mUnk30 = 1;
            mOwner->fn_8016DA4C();
            Hit(mOwner->mSkill, mOwner->GetPosition(), mOwner->GetDirection());
            if (mOwner->mStatus.HasTensionTime()) {
                const db::Skill* bonusSkill = db::GetSkill(5013);
                BattleTask* bonusTask = BattleTask::Order();
                bonusTask->fn_800FB4B0(mOwner, bonusSkill, bonusTask->GetHitId(), mOwner->GetPosition(), 0, 30, -1, 1);
                if (mOwner->HasBufferedSkill(5013, 0)) {
                    mOwner->RemoveBufferedSkill(bonusSkill, mOwner);
                }
            }
            if (mOwner->mMainArms != 0 && mOwner->mMainArms->mUnk28C != 0) {
                mOwner->mMainArms->mUnk288 = MAX(mOwner->mMainArms->mUnk288 - 1, 0);
            }
        }
        if (lbl_8087F610 == 0) {
            if (mUnk2C > 7.0f) {
                atn::RenderConfig::instance_->mFrameSpeed = 0.5f;
            } else {
                atn::RenderConfig::instance_->mFrameSpeed = 1.0f;
            }
        }
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            return 1;
        }
    }
    return 0;
}

atn::Vector3 ControlWallSlash::VFunc04() const {
    return mUnk14;
}

int ControlWallSlash::VFunc08() const {
    return mUnk2C < 10.0f;
}

atn::Vector3 ControlWallSlash::VFunc03() const {
    return mUnk08;
}

void ControlWallSlash::VFunc05() {
    atn::RenderConfig::instance_->mFrameSpeed = 1.0f;
    if (mUnk34 != 0) {
        mOwner->SetPosition(mUnk38);
    } else {
        mOwner->SetPosition(mUnk14);
    }
}

boost::function<void()> ControlWallSlash::VFunc02() const {
    if (mUnk34 != 0) {
        return boost::bind(&CharaTask::StartBackStep, mOwner, mUnk38, false);
    }
    return ControlBase::VFunc02();
}

int ControlWallSlash::VFunc19() {
    return mUnk30;
}

}  // namespace chr
