#include "chr/ControlCharge.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <boost/bind.hpp>

#include "AIManager.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "MP/Manager2.h"
#include "MapTask.h"
#include "SetConfig.h"
#include "TacView.h"
#include "atn/ColliBase.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "chr/ControlDive.h"
#include "db/Skill.h"
#include "db/VoiceTable.h"

namespace chr {

// Square of the length without y.
static inline float GetSquareLengthXZ(const atn::Vector3& v) {
    return v.x * v.x + v.z * v.z;
}

static inline bool IsMpMode0Or1(const MP::Manager2* manager) {
    return manager->mMode540 == 0 || manager->mMode540 == 1;
}

static inline bool IsMpBattle() {
    return lbl_8087F610 != 0 && IsMpMode0Or1(lbl_8087F610);
}

static inline bool IsTacViewWindMode() {
    return MP::Manager2::Instance() == 0 && Config::instance_->mPlayer.mTacViewWind != 0;
}

inline bool ControlCharge::IsTacViewWind() const {
    return IsTacViewWindMode() && mOwner->mCharaId == 1;
}

ControlCharge::ControlCharge(CharaTask* owner, int a, const atn::Vector3* position, int c)
    : ControlMoveCursor(owner), mUnk2C(0.0f), mUnk30(0), mUnk34(0), mUnk3C(c) {
    mOwner->SetCtrlModeSub(0xD);
    atn::Model& model = *mOwner->GetModel();
    if (mOwner->GetHide() != 0) {
        mOwner->EndHide();
    }
    if (BattleTask::instance_ != 0 && mOwner->mMainArms != 0) {
        BattleTask::instance_->PlayChargeEfp(mOwner, &mOwner->mModel);
    }
    mUnk40 = mOwner->mSkill;
    const db::Skill* skill;
    if (mOwner->mType == 0) {
        skill = mUnk40->mBaseSkillId > 0 ? db::GetSkill(mUnk40->mBaseSkillId) : mUnk40;
    } else {
        skill = mUnk40;
    }
    mOwner->SetSkill(skill);
    mUnk28 = skill->mEffect.mRadius;
    mUnk14 = mOwner->GetPosition();
    if (position != 0) {
        mUnk08 = *position;
        atn::Vector3 direction(mUnk08 - mUnk14);
        direction.y = 0.0f;
        direction.Normalize();
        mOwner->SetRotation(atn::GetRotationFromDirection(direction));
        mUnk38 = 1;
    } else {
        if (!IsTacViewWind()) {
            mUnk08 = mUnk14 + mOwner->GetFront() * (10.0f + mUnk28);
        } else {
            mUnk08 = mUnk14 + mOwner->GetFront() * 20.0f;
        }
        mUnk38 = 0;
    }
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x173, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    atn::ColliEntry entry;
    atn::Vector3 start(mUnk14);
    atn::Vector3 end(mUnk14);
    start.y += 5.0f;
    end.y -= 60.0f;
    if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, 0x80000000, 0, 0) != 0) {
        mUnk14 = entry.mContact;
    }
    if (a != 0) {
        mUnk2C = mUnk40->mCastTime;
    }
    owner = mOwner;
    if (owner->mType != 0) {
        CharaTask* target = owner->mAIData.mTarget;
        if (target != 0) {
            atn::Vector3 direction(target->GetTargetPosition(1) - owner->GetPosition());
            direction.y = 0.0f;
            mOwner->SetRotation(atn::GetRotationFromDirection(direction));
        }
    }
}

int ControlCharge::VFunc01() {
    atn::Model& model = *mOwner->GetModel();
    int result = 0;
    float rate = 1.0f;
    float bonus = 0.0f;
    bonus += rate * mOwner->mStatus.CalcBuffSPTotal(0x2B, -1) / 100.0f;
    rate += bonus;
    if ((mOwner->GetStatus()->mSkillFlags & 0x2000) == 0x2000) {
        rate *= BattleTask::instance_->fn_8010CA24();
    }
    mUnk2C += rate * atn::RenderConfig::instance_->mFrameSpeed;
    if (mOwner->mType == 0) {
        if (!IsTacViewWind()) {
            fn_801C3458(0, 0.0f, 250.0f, 2.0f * (float)M_PI);
        }
        const db::Skill* skill = mUnk40->mBaseSkillId > 0 ? db::GetSkill(mUnk40->mBaseSkillId) : mUnk40;
        const db::Skill* fullSkill = mUnk40;
        mOwner->SetSkill(mUnk2C >= fullSkill->mCastTime ? fullSkill : skill);
        mUnk28 = mOwner->mSkill->mEffect.mRadius;
        if (model.GetMotionFrame(0) > model.GetMotionEndFrame(0)) {
            model.SetMotion(0, 0x174, 0.0f, 1, 0, 0.1f, 1);
        }
        if (mUnk34 == 0 && mUnk2C >= fullSkill->mCastTime) {
            mUnk34 = 1;
            if (BattleTask::instance_ != 0) {
                BattleTask::instance_->fn_801059F8(mOwner);
                BattleTask::instance_->fn_80105A08(mOwner, &mOwner->mModel);
            }
        }
        atn::Vector3 position(mOwner->GetPosition());
        if (position.y - mUnk14.y < 4.0f && fn_801C3D1C() && mUnk40->mType == 1) {
            position.y += 4.0f * rate / fullSkill->mCastTime;
        }
        mOwner->SetPosition(position);
        int isReleased = 0;
        if (mUnk3C != 0) {
            isReleased = !atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_0);
        } else {
            switch (SetConfig::instance_->mWindKey) {
                case 0:
                    isReleased = !Config::instance_->GetKeyInput().On(9);
                    break;
                case 1:
                    isReleased = !Config::instance_->GetKeyInput().On(9);
                    break;
                case 2:
                    isReleased = Config::instance_->GetKeyInput().On(0);
                    break;
            }
        }
        if (isReleased) {
            if (mUnk3C == 0 && !IsTacViewWind()) {
                if (mUnk2C >= skill->mCastTime) {
                    if (mUnk2C < fullSkill->mCastTime) {
                        BattleTask::instance_->fn_801059F8(mOwner);
                    }
                    mUnk30 = 1;
                } else {
                    mOwner->fn_8016DA4C();
                    mUnk2C = 0.0f;
                }
            } else {
                mOwner->fn_8016DA4C();
                mUnk2C = 0.0f;
            }
            result = 1;
        } else if (IsTacViewWind() && mUnk2C >= 20.0f) {
            if (mUnk3C == 0 && mOwner->mCharaId == 1) {
                TacView::Unk15D8 wind;
                wind.mUnk00 = 1;
                wind.mUnk04 = mOwner->GetPosition() + mOwner->GetFront() * 5.0f;
                wind.mUnk10 = 100.0f;
                wind.mUnk14 = false;
                TacView::GetInstance()->mUnk15D8 = wind;
            }
            GameTask::instance_->fn_80373FC4();
            result = 1;
        }
        mOwner->mSkillPlace.mTarget = mUnk08;
        mOwner->mSkillPlace.mRadius = mUnk28;
        mOwner->mChantFrame = mUnk2C;
    } else {
        CharaTask* target = mOwner->mAIData.mTarget;
        const db::Skill* skill = mOwner->mSkill;
        if (skill == 0 || (target == 0 && mUnk38 == 0)) {
            mOwner->fn_8016DA4C();
            mUnk2C = 0.0f;
            result = 1;
        } else {
            mUnk28 = skill->mEffect.mRadius;
            if (mUnk38 == 0) {
                if (skill->mId == 6024 || skill->mId == 6033) {
                    AiTarget* aiTarget = lbl_8087EE68->FindTarget(mOwner, skill);
                    if (aiTarget != 0 && aiTarget->mType == 0 && aiTarget->mChara != 0 && aiTarget->mChara->IsUnkD()) {
                        target = aiTarget->mChara;
                    }
                    mUnk08 = target->GetKagenuiTargetPosition(mOwner);
                } else {
                    mUnk08 = target->GetTargetPosition(1);
                    mUnk08 -= (target->GetPosition() - mOwner->GetPosition()).GetNormalize() * 15.0f;
                }
            }
            if (mUnk2C >= skill->mCastTime) {
                BattleTask::instance_->fn_801059F8(mOwner);
                mUnk30 = 1;
                result = 1;
            }
        }
        mOwner->mChantFrame = mUnk2C;
    }
    if (result != 0 && mUnk30 != 0) {
        const db::Skill* skill = mOwner->mSkill;
        if ((skill->mId == 6024 || skill->mId == 6033) && (skill->mFlags & 0x40000) == 0x40000 &&
            !GameTask::instance_->fn_8036DAA8(mOwner)) {
            result = 0;
        }
    }
    return result;
}

boost::function<void()> ControlCharge::VFunc02() const {
    if (mUnk30 != 0) {
        const db::Skill* skill = mOwner->mSkill;
        if (skill->mType == 1) {
            return boost::bind(&CharaTask::SetProgramControl, mOwner,
                               new (MEMORY_TAG_0, "", "", 0) ControlChargeAttack(mOwner, mUnk08, mUnk38 == 0));
        }
        if ((skill->mId == 6024 || skill->mId == 6033) && (skill->mFlags & 0x40000) == 0x40000) {
            return boost::bind(&CharaTask::SetProgramControl, mOwner,
                               new (MEMORY_TAG_0, "", "", 0)
                                   ControlQuarkSeirenAttack(mOwner, mUnk08, mUnk38 == 0, 150.0f));
        }
        if (mOwner->mCharaId == 700001 || mOwner->mCharaId == 700002 || mOwner->mCharaId == 700013 ||
            mOwner->mCharaId == 700014) {
            return boost::bind(&CharaTask::SetProgramControl, mOwner,
                               new (MEMORY_TAG_0, "", "", 0)
                                   ControlHighJumpAttack(mOwner, mUnk08, mUnk38 == 0, 10.0f));
        }
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0)
                               ControlHighJumpAttack(mOwner, mUnk08, mUnk38 == 0, 150.0f));
    }
    return ControlBase::VFunc02();
}

ControlChargeAttackBase::ControlChargeAttackBase(CharaTask* owner, const atn::Vector3& position, float time, int a)
    : ControlBase(owner), mUnk20(time), mUnk24(time), mUnk28(0) {
    if (mOwner->GetHide() != 0) {
        mOwner->EndHide();
    }
    mUnk14 = mOwner->GetPosition();
    mUnk08 = position;
    if (a != 0) {
        fn_801A4E08(mOwner, mUnk14, mUnk08);
    }
    atn::Vector3 direction(mUnk08.x - mUnk14.x, 0.0f, mUnk08.z - mUnk14.z);
    mOwner->SetRotation(atn::GetRotationFromDirection(direction));
}

atn::Vector3 ControlChargeAttackBase::VFunc04() const { return mUnk08; }

int ControlChargeAttackBase::VFunc08() const { return mUnk20 < 10.0f; }

int ControlChargeAttackBase::VFunc07() { return mUnk28 != 0 && mUnk20 > -6.0f; }

void fn_801A4E08(CharaTask* owner, const atn::Vector3& start, atn::Vector3& goal) {
    atn::Vector3 direction(goal - start);
    if (GetSquareLengthXZ(direction) < 0.00001f) {
        goal += owner->GetFront() * 0.01f;
        return;
    }
    direction.Normalize();
    atn::ColliEntry entry;
    unsigned int mask = owner->GetColliMask() | 0x80000000;
    atn::Vector3 from(start);
    atn::Vector3 to(goal);
    atn::Vector3 offset;
    from.y += 3.0f;
    to.y += 3.0f;
    bool isRetry = true;
    int count = 0;
    while (isRetry) {
        isRetry = false;
        if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, from, to, mask, 0, 0) != 0) {
            if (GameTask::instance_->mScene->IsNearLowWall(entry.mContact, direction, 6.0f, 0.25881904f) != 0) {
                from = entry.mContact + direction * 0.1f;
                isRetry = (from - to).GetSquareLength() > 1.0f;
            } else if (entry.mNormal.Dot(atn::Vector3(0.0f, 1.0f, 0.0f)) > 0.70710677f) {
                from.y += 3.0f;
                to.y += 3.0f;
                isRetry = count < 2;
                count++;
            } else {
                atn::Vector3 way(entry.mContact - from);
                goal = start + direction * (way.GetLength() - owner->mColliSphere.mRadius);
                break;
            }
        }
    }
    float length = 1e16f;
    bool isHit = false;
    for (int i = 0; i < 4; i++) {
        if (i == 0) {
            offset.Set(0.0f, 0.0f, 0.0f);
        } else {
            offset = direction.Cross(atn::Vector3(0.0f, 1.0f, 0.0f));
            offset.Transform(atn::RotMatrix(direction, (float)M_PI * (i + 1) * 0.5f));
            offset *= 2.0f;
        }
        from = start + offset;
        to = goal + offset;
        from.y += 10.0f;
        to.y += 10.0f;
        if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, from, to, mask, 0, 0) != 0) {
            isHit = true;
            atn::Vector3 way(entry.mContact - from);
            float distance = way.GetLength();
            if (distance < length) {
                length = distance - owner->mColliSphere.mRadius;
            }
        }
    }
    if (isHit) {
        goal = start + direction * length;
    }
    from = goal;
    from.y += owner->mColliSphere.mRadius;
    if (atn::ColliList::GetInstance()->FindSphereHit(&entry, from, atn::constant::VEC3_ZERO, owner->mColliSphere.mRadius, mask, 0, 0) != 0) {
        goal.x = entry.mPosition.x;
        goal.z = entry.mPosition.z;
        goal.y = MAX(goal.y, entry.mPosition.y - owner->mColliSphere.mRadius);
    }
    float ground;
    float height = goal.y;
    float depth = lbl_8087F610 != 0 ? 50.0f : 30.0f;
    ground = goal.y - depth;
    isHit = false;
    for (int i = 0; i < 4; i++) {
        if (i == 0) {
            offset.Set(0.0f, 0.0f, 0.0f);
        } else {
            offset = owner->GetFront();
            offset.Transform(atn::RotMatrixY(2.0f * ((float)M_PI * i) / 3.0f));
            offset *= 2.0f;
        }
        from = goal + offset;
        to = goal + offset;
        from.y += 10.0f;
        to.y -= depth;
        if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, from, to, mask, 0, 0) != 0) {
            if (ground < entry.mContact.y) {
                ground = entry.mContact.y;
            }
            isHit = true;
        }
    }
    if (isHit) {
        goal.y = ground;
        if (height - ground > 20.0f && lbl_8087F610 == 0) {
            from = start;
            to = goal;
            from.y += 3.0f;
            to.y += 3.0f;
            if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, from, to, mask, 0, 0) != 0 &&
                entry.mNormal.Dot(atn::Vector3(0.0f, 1.0f, 0.0f)) > 0.9659258f) {
                goal.y = height;
            }
        }
    }
    atn::Vector3 way(goal - start);
    way.y = 0.0f;
    if (way.GetSquareLength() < 0.00001f) {
        goal += owner->GetFront() * 0.01f;
    } else if (way.GetNormalize().Dot(direction) < 0.0f) {
        goal = start + owner->GetFront() * 0.001f;
    }
    if (IsMpBattle()) {
        if (GameTask::instance_->GetCurrentMap()->GetMapId() == 1 &&
            GameTask::instance_->GetCurrentMap()->GetMapSubId() == 5) {
            atn::ColliEntry entry;
            atn::Vector3 from(goal);
            atn::Vector3 to(goal);
            from.y += 3.0f;
            to.y -= 100.0f;
            unsigned int mask = owner->GetColliMask() | 0x80000000;
            if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, from, to, mask, 0, 0) != 0) {
                goal.y = entry.mContact.y;
            }
        }
    }
}

// Hits everything around the position with a skill.
inline void ControlChargeAttackBase::Hit(const db::Skill* skill, const atn::Vector3& position,
                                         const atn::Vector3& rotation) {
    BattleTask* task = BattleTask::instance_;
    task->Explode(mOwner, skill, task->GetHitId(), position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
}

ControlChargeAttack::ControlChargeAttack(CharaTask* owner, const atn::Vector3& position, int a)
    : ControlChargeAttackBase(owner, position, 20.0f, a) {
    mOwner->SetCtrlModeSub(0xE);
    atn::Model& model = *mOwner->GetModel();
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x15D, 0.0f, 0, 0, 0.1f, 1);
    if (lbl_8087F610 == 0) {
        mUnk14.y += 9.0f * MIN(1.0f, (mUnk08 - mUnk14).GetLengthXZ() / 20.0f);
    }
    mOwner->SetPosition(mUnk14);
    model.SetMotionSpeed(0, 1.0f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

int ControlChargeAttack::VFunc01() {
    atn::Model& model = *mOwner->GetModel();
    float step = atn::RenderConfig::instance_->mFrameSpeed;
    mUnk20 = mUnk20 - step;
    float rate = MAX(0.0f, mUnk20 / 20.0f);
    mOwner->SetPosition(atn::Lerp(mUnk08, mUnk14, rate));
    if (mUnk28 == 0 && mUnk20 <= 0.0f) {
        mUnk28 = 1;
        mOwner->fn_8016DA4C();
        Hit(mOwner->mSkill, mOwner->GetPosition(), mOwner->GetDirection());
        if (mOwner->mStatus.HasTensionTime()) {
            const db::Skill* bonusSkill = db::GetSkill(5013);
            BattleTask* task = BattleTask::instance_;
            task->fn_800FB4B0(mOwner, bonusSkill, task->GetHitId(), mOwner->GetPosition(), 0, 30, -1, 1);
            if (mOwner->HasBufferedSkill(5013, 0) != 0) {
                mOwner->RemoveBufferedSkill(bonusSkill, mOwner);
            }
        }
        CharaTask* owner = mOwner;
        owner->mStatus.mMP = MAX(0.0f, owner->mStatus.mMP - 0.25f * owner->mStatus.mBaseParam.mMaxMP);
        mOwner->mStatus.SetConditionWithTime(0x4000000, 150, 0);
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 4.0f) {
        model.SetMotionSpeed(0, 0.2f);
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        return 1;
    }
    return 0;
}

ControlHighJumpAttack::ControlHighJumpAttack(CharaTask* owner, const atn::Vector3& position, int a, float height)
    : ControlChargeAttackBase(owner, position, height > 20.0f ? 50.0f : 20.0f, 0), mUnk2C(height) {
    mOwner->SetCtrlModeSub(0xE);
    atn::Model& model = *mOwner->GetModel();
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x1D2, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 0.5f);
    model.SetMotionFrame(0, 12.0f);
    mOwner->fn_801446F0();
    if (a != 0) {
        if (mOwner->mType == 0 || mOwner->mType == 3) {
            fn_801A4E08(mOwner, mUnk14, mUnk08);
        } else {
            atn::Vector3 start(mUnk08);
            start.y += 10.0f;
            atn::Vector3 end(start);
            end.y -= 30.0f;
            atn::ColliEntry entry;
            unsigned int mask = mOwner->GetColliMask() | 0x80000000;
            if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, mask, 0, 0) != 0) {
                mUnk08 = entry.mContact;
            }
            if (GetSquareLengthXZ(mUnk08 - mUnk14) < 0.00001f) {
                mUnk08 += mOwner->GetFront() * 0.01f;
            }
        }
    }
    atn::Vector3 direction(mUnk08 - mUnk14);
    if (direction.GetSquareLength() > 0.00001f) {
        mOwner->SetRotation(atn::Vector3(0.0f, atn::GetRotationFromDirection(direction).y, 0.0f));
    }
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_8010653C(mOwner, &mOwner->mModel);
    }
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

int ControlHighJumpAttack::VFunc01() {
    int result = 0;
    atn::Model& model = *mOwner->GetModel();
    float step = atn::RenderConfig::instance_->mFrameSpeed;
    mUnk20 = mUnk20 - step;
    float rate = MAX(0.0f, mUnk20 / mUnk24);
    atn::Vector3 position(atn::Lerp(mUnk08, mUnk14, rate));
    position.y += -mUnk2C * ((2.0f * rate - 1.0f) * (2.0f * rate - 1.0f)) + mUnk2C;
    mOwner->SetPosition(position);
    if (mUnk28 == 0) {
        if (model.GetMotionFrame(0) >= 17.9999f) {
            if (mUnk20 < 8.0f) {
                model.SetMotionSpeed(0, 1.0f);
            } else {
                model.SetMotionSpeed(0, 0.0f);
            }
        }
        if (mUnk20 <= 0.0f) {
            mUnk28 = 1;
            mOwner->fn_8016DA4C();
            const db::Skill* skill = mOwner->GetSkill();
            Hit(skill, mOwner->GetPosition() + mOwner->GetFront() * 10.0f, mOwner->GetDirection());
            if ((skill->mFlags & 0x40000) == 0x40000) {
                mOwner->mStatus.mTension = 0.0f;
                if (lbl_8087EE68 != 0 && lbl_8087EE68->FindTarget(mOwner, skill) != 0) {
                    lbl_8087EE68->RemoveTarget(mOwner, skill);
                }
            }
            if (mOwner->mType == 0 && lbl_8087F610 != 0) {
                CharaStatus& status = mOwner->mStatus;
                status.mMP = MAX(0.0f, status.mMP - 0.25f * status.mBaseParam.mMaxMP);
                mOwner->mStatus.SetConditionWithTime(0x4000000, 150, 0);
            }
        }
    } else {
        if (model.GetMotionFrame(0) >= 30.0f && model.GetMotionFrame(0) <= 34.0f) {
            model.SetMotionSpeed(0, 0.25f);
        } else {
            model.SetMotionSpeed(0, 1.0f);
        }
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_801065E4(mOwner);
        }
        switch (mOwner->mType) {
            case 2:
            case 3:
                mOwner->SetSkill(0);
                mOwner->fn_8015495C(0, 1, 1, 1);
                break;
        }
        result = 1;
    }
    return result;
}

void ControlHighJumpAttack::VFunc05() {
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801065E4(mOwner);
    }
}

ControlQuarkSeirenAttack::ControlQuarkSeirenAttack(CharaTask* owner, const atn::Vector3& position, int a,
                                                   float height)
    : ControlChargeAttackBase(owner, position, 77.0f, 0), mUnk2C(height) {
    mOwner->SetCtrlModeSub(0xE);
    atn::Model& model = *mOwner->GetModel();
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x179, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotionFrame(0, 0.0f);
    mOwner->fn_801446F0();
    if (a != 0) {
        if (mOwner->mType == 0) {
            fn_801A4E08(mOwner, mUnk14, mUnk08);
        } else {
            atn::Vector3 start(mUnk08);
            start.y += 10.0f;
            atn::Vector3 end(start);
            end.y -= 30.0f;
            atn::ColliEntry entry;
            unsigned int mask = mOwner->GetColliMask() | 0x80000000;
            if (atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, mask, 0, 0) != 0) {
                mUnk08 = entry.mContact;
            }
            if (GetSquareLengthXZ(mUnk08 - mUnk14) < 0.00001f) {
                mUnk08 += mOwner->GetFront() * 0.01f;
            }
        }
    }
    atn::Vector3 direction(mUnk08 - mUnk14);
    if (direction.GetSquareLength() < 0.00001f) {
        direction = mOwner->GetFront();
    }
    atn::Vector3 rotation(0.0f, atn::GetRotationFromDirection(direction).y, 0.0f);
    if (mOwner->mType != 0) {
        CharaTask* target = mOwner->mAIData.mTarget;
        if (target != 0) {
            rotation.y = target->GetKagenuiTargetRotate(direction);
        }
    }
    mOwner->SetRotation(rotation);
    if (mOwner->mVoiceTable != 0 && mOwner->mVoiceTable->GetVoiceName(0x24) != 0) {
        char name[256];
        // the game has a second zero behind the string in .rodata
        sprintf(name, "%s\0", mOwner->mVoiceTable->GetVoiceName(0x24));
        name[strlen(name) - 1] = 0;
        atn::SE::Play(name, 1.0f, 0, -1);
    }
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x24, 0, 1.0f, 10.0f);
    }
}

int ControlQuarkSeirenAttack::VFunc01() {
    CharaTask* owner = mOwner;
    int result = 0;
    atn::Model& model = *owner->GetModel();
    float step = atn::RenderConfig::instance_->mFrameSpeed;
    mUnk20 = mUnk20 - step;
    if (model.GetMotionFrame(0) < 61.0f) {
        owner->SetPosition(mUnk14);
    } else {
        owner->SetPosition(mUnk08);
    }
    if (mUnk28 == 0 && mUnk20 <= 0.0f) {
        mUnk28 = 1;
        mOwner->SetPosition(mUnk08);
        mOwner->fn_8016DA4C();
        const db::Skill* skill = mOwner->GetSkill();
        Hit(skill, mOwner->GetPosition() + mOwner->GetFront() * 10.0f, mOwner->GetDirection());
        if ((skill->mFlags & 0x40000) == 0x40000) {
            mOwner->mStatus.mTension = 0.0f;
            if (lbl_8087EE68 != 0 && lbl_8087EE68->FindTarget(mOwner, skill) != 0) {
                lbl_8087EE68->RemoveTarget(mOwner, skill);
            }
        }
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        switch (mOwner->mType) {
            case 2:
            case 3:
                mOwner->SetSkill(0);
                mOwner->fn_8015495C(0, 1, 1, 1);
                break;
        }
        result = 1;
    }
    return result;
}

void ControlQuarkSeirenAttack::VFunc05() {}

boost::function<void()> ControlQuarkSeirenAttack::VFunc02() const {
    if (mUnk28 != 0) {
        if ((mOwner->GetPosition() - mUnk08).GetSquareLength() < 900.0f) {
            return boost::bind(&CharaTask::SetProgramControl, mOwner,
                               new (MEMORY_TAG_0, "", "", 0) ControlBackStep(mOwner, mUnk14, 0));
        }
    }
    return ControlBase::VFunc02();
}

ControlZanTackle::ControlZanTackle(CharaTask* owner) : ControlBase(owner) {
    mOwner->SetCtrlModeSub(0xE);
    atn::Model& model = *mOwner->GetModel();
    if (mOwner->GetHide() != 0) {
        mOwner->EndHide();
    }
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x14A, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk0C = mOwner->mTurnRate;
    mUnk08 = BattleTask::instance_->GetHitId();
}

int ControlZanTackle::VFunc01() {
    float move = 0.0f;
    atn::Model& model = *mOwner->GetModel();
    int result = 0;
    atn::Vector3 rotation(mOwner->GetDirection());
    if (model.GetMotionNo(0) == 0x14A) {
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            model.SetMotion(0, 0x14B, 0.0f, 1, 0, 0.1f, 1);
        }
    } else if (model.GetMotionNo(0) == 0x14B) {
        move = 1.0f;
        if (mOwner->mType == 0) {
            float speed = mOwner->mCharaId == 700023 ? 0.05f : 0.03f;
            rotation.y += speed * ((float)M_PI * -atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0));
            if (Config::instance_->GetKeyInput().On(9) == 0) {
                model.SetMotion(0, 0x14C, 0.0f, 0, 0, 0.1f, 1);
            }
        }
        atn::Vector3 position(mOwner->GetPosition() + mOwner->GetFront() * 5.0f);
        BattleTask* task = BattleTask::instance_;
        task->Explode(mOwner, db::GetSkill(164), mUnk08, position, rotation, 0.0f, 0, 30, -1, -1, 1.0f);
    } else if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    mOwner->ControlActionSub(move, rotation, 2.5f, 0);
    mOwner->mUnk54C &= ~0x80;
    mOwner->mUnk54C &= ~0x100;
    return result;
}

void ControlZanTackle::VFunc05() {}

}  // namespace chr
