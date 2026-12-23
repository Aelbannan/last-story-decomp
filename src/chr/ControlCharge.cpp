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

extern TacView* lbl_8087F9F8;

// Functions that are not decompiled yet, called through their current symbols.
extern "C" {
void fn_80018608(AIManager* manager, CharaTask* chara, const db::Skill* skill);             // 0x80018608
void fn_800FB4B0(BattleTask* task, CharaTask* attacker, const db::Skill* skill, int hitId,
                 const atn::Vector3& position, int a, int b, int c, int d);  // 0x800FB4B0
int fn_801240B4(ConfigKeyInput* input, int button);                          // 0x801240B4
void fn_80373FC4(GameTask* task);                                            // 0x80373FC4
int fn_803CC1A4(GameScene* scene, const atn::Vector3& position, const atn::Vector3& direction, float a,
                float b);  // 0x803CC1A4
}

namespace chr {

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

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
    return lbl_8087F610 == 0 && Config::instance_->mPlayer.mTacViewWind != 0;
}

inline bool ControlCharge::IsTacViewWind() const {
    return IsTacViewWindMode() && mOwner->mCharaId == 1;
}

// Moves the goal of an attack to a place that the owner can reach from the start.
void fn_801A4E08(CharaTask* owner, const atn::Vector3& start, atn::Vector3& goal);

ControlCharge::ControlCharge(CharaTask* owner, int a, const atn::Vector3* b, int c)
    : ControlMoveCursor(owner), mUnk2C(0.0f), mUnk30(0), mUnk34(0), mUnk3C(c) {
    mOwner->SetUnk560(0xD);
    atn::Model& model = mOwner->mModel;
    if (mOwner->GetUnk12A4_80() != 0) {
        mOwner->fn_801539E0();
    }
    if (BattleTask::instance_ != 0 && mOwner->mUnk648 != 0) {
        BattleTask::instance_->fn_80105950(mOwner, &mOwner->mModel);
    }
    mUnk40 = mOwner->mSkill;
    const db::Skill* skill;
    if (mOwner->mType == 0) {
        skill = mUnk40->mUnkC8 > 0 ? db::GetSkill(mUnk40->mUnkC8) : mUnk40;
    } else {
        skill = mUnk40;
    }
    mOwner->SetSkill(skill);
    mUnk28 = skill->mUnk58;
    mUnk14 = mOwner->GetPosition();
    if (b != 0) {
        mUnk08 = *b;
        atn::Vector3 direction(mUnk08 - mUnk14);
        direction.y = 0.0f;
        direction.fn_800F7FF0();
        mOwner->SetRotation(GetRotation(direction));
        mUnk38 = 1;
    } else {
        if (!IsTacViewWind()) {
            mUnk08 = mUnk14 + mOwner->fn_8014052C() * (10.0f + mUnk28);
        } else {
            mUnk08 = mUnk14 + mOwner->fn_8014052C() * 20.0f;
        }
        mUnk38 = 0;
    }
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x173, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    atn::ColliEntry entry;
    atn::Vector3 start(mUnk14);
    atn::Vector3 end(mUnk14);
    start.y += 5.0f;
    end.y -= 60.0f;
    if (fn_801404F8()->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0) != 0) {
        mUnk14 = entry.mUnk04;
    }
    if (a != 0) {
        mUnk2C = mUnk40->mUnkC0;
    }
    owner = mOwner;
    if (owner->mType != 0) {
        CharaTask* target = owner->mAIData.mTarget;
        if (target != 0) {
            atn::Vector3 direction(target->GetTargetPosition(1) - owner->GetPosition());
            direction.y = 0.0f;
            mOwner->SetRotation(GetRotation(direction));
        }
    }
}

int ControlCharge::VFunc01() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    float rate = 1.0f;
    float bonus = 0.0f;
    bonus += rate * mOwner->mStatus.fn_80134168(0x2B, -1) / 100.0f;
    rate += bonus;
    if ((mOwner->mStatus.mUnk14 & 0x2000) == 0x2000) {
        rate *= BattleTask::instance_->fn_8010CA24();
    }
    mUnk2C += rate * atn::RenderConfig::instance_->mFrameStep;
    if (mOwner->mType == 0) {
        if (!IsTacViewWind()) {
            fn_801C3458(0, 0.0f, 250.0f, 2.0f * (float)M_PI);
        }
        const db::Skill* skill = mUnk40;
        if (skill->mUnkC8 > 0) {
            skill = db::GetSkill(skill->mUnkC8);
        }
        const db::Skill* fullSkill = mUnk40;
        mOwner->SetSkill(mUnk2C >= fullSkill->mUnkC0 ? fullSkill : skill);
        mUnk28 = mOwner->mSkill->mUnk58;
        if (model.GetMotionFrame(0) > model.GetMotionEndFrame(0)) {
            model.SetMotion(0, 0x174, 0.0f, 1, 0, 0.1f, 1);
        }
        if (mUnk34 == 0 && mUnk2C >= fullSkill->mUnkC0) {
            mUnk34 = 1;
            if (BattleTask::instance_ != 0) {
                BattleTask::instance_->fn_801059F8(mOwner);
                BattleTask::instance_->fn_80105A08(mOwner, &mOwner->mModel);
            }
        }
        atn::Vector3 position(mOwner->GetPosition());
        if (position.y - mUnk14.y < 4.0f && fn_801C3D1C() && mUnk40->mType == 1) {
            position.y += 4.0f * rate / fullSkill->mUnkC0;
        }
        mOwner->SetPosition(position);
        int isReleased = 0;
        if (mUnk3C != 0) {
            isReleased = !atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_0);
        } else {
            switch (SetConfig::instance_->mUnk20) {
                case 0:
                    isReleased = !fn_801240B4(&Config::instance_->GetUnk48C(), 9);
                    break;
                case 1:
                    isReleased = !fn_801240B4(&Config::instance_->GetUnk48C(), 9);
                    break;
                case 2:
                    isReleased = fn_801240B4(&Config::instance_->GetUnk48C(), 0);
                    break;
            }
        }
        if (isReleased) {
            if (mUnk3C == 0 && !IsTacViewWind()) {
                if (mUnk2C >= skill->mUnkC0) {
                    if (mUnk2C < fullSkill->mUnkC0) {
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
                wind.mUnk04 = mOwner->GetPosition() + mOwner->fn_8014052C() * 5.0f;
                wind.mUnk10 = 100.0f;
                wind.mUnk14 = false;
                lbl_8087F9F8->mUnk15D8 = wind;
            }
            fn_80373FC4(GameTask::instance_);
            result = 1;
        }
        mOwner->mUnkF6C = mUnk08;
        mOwner->mUnkF78 = mUnk28;
        mOwner->mUnkFB8 = mUnk2C;
    } else {
        const db::Skill* skill = mOwner->mSkill;
        CharaTask* target = mOwner->mAIData.mTarget;
        if (skill == 0 || (target == 0 && mUnk38 == 0)) {
            mOwner->fn_8016DA4C();
            mUnk2C = 0.0f;
            result = 1;
        } else {
            mUnk28 = skill->mUnk58;
            if (mUnk38 == 0) {
                if (skill->mId == 6024 || skill->mId == 6033) {
                    AiTarget* aiTarget = lbl_8087EE68->fn_800185B4(mOwner, skill);
                    if (aiTarget != 0 && aiTarget->mType == 0 && aiTarget->mChara != 0 && aiTarget->mChara->IsUnkD()) {
                        target = aiTarget->mChara;
                    }
                    mUnk08 = target->GetKagenuiTargetPosition(mOwner);
                } else {
                    mUnk08 = target->GetTargetPosition(1);
                    mUnk08 -= (target->GetPosition() - mOwner->GetPosition()).GetNormalize() * 15.0f;
                }
            }
            if (mUnk2C >= skill->mUnkC0) {
                BattleTask::instance_->fn_801059F8(mOwner);
                mUnk30 = 1;
                result = 1;
            }
        }
        mOwner->mUnkFB8 = mUnk2C;
    }
    if (result != 0 && mUnk30 != 0) {
        const db::Skill* skill = mOwner->mSkill;
        if ((skill->mId == 6024 || skill->mId == 6033) && (skill->mUnkAC & 0x40000) == 0x40000 &&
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
        if ((skill->mId == 6024 || skill->mId == 6033) && (skill->mUnkAC & 0x40000) == 0x40000) {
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
    if (mOwner->GetUnk12A4_80() != 0) {
        mOwner->fn_801539E0();
    }
    mUnk14 = mOwner->GetPosition();
    mUnk08 = position;
    if (a != 0) {
        fn_801A4E08(mOwner, mUnk14, mUnk08);
    }
    atn::Vector3 direction(mUnk08.x - mUnk14.x, 0.0f, mUnk08.z - mUnk14.z);
    mOwner->SetRotation(GetRotation(direction));
}

atn::Vector3 ControlChargeAttackBase::VFunc04() const { return mUnk08; }

int ControlChargeAttackBase::VFunc08() { return mUnk20 < 10.0f; }

int ControlChargeAttackBase::VFunc07() { return mUnk28 != 0 && mUnk20 > -6.0f; }

void fn_801A4E08(CharaTask* owner, const atn::Vector3& start, atn::Vector3& goal) {
    atn::Vector3 direction(goal - start);
    if (GetSquareLengthXZ(direction) < 0.00001f) {
        goal += owner->fn_8014052C() * 0.01f;
        return;
    }
    direction.fn_800F7FF0();
    atn::ColliEntry entry;
    unsigned int mask = owner->fn_80179D44() | 0x80000000;
    atn::Vector3 from(start);
    atn::Vector3 to(goal);
    atn::Vector3 offset;
    from.y += 3.0f;
    to.y += 3.0f;
    bool isRetry = true;
    int count = 0;
    while (isRetry) {
        isRetry = false;
        if (fn_801404F8()->fn_8004ED34(&entry, from, to, mask, 0, 0) != 0) {
            if (fn_803CC1A4(GameTask::instance_->mUnk10D8, entry.mUnk04, direction, 6.0f, 0.25881904f) != 0) {
                from = entry.mUnk04 + direction * 0.1f;
                isRetry = (from - to).GetSquareLength() > 1.0f;
            } else if (entry.mUnk28.fn_801A03E8(atn::Vector3(0.0f, 1.0f, 0.0f)) > 0.70710677f) {
                from.y += 3.0f;
                to.y += 3.0f;
                isRetry = count < 2;
                count++;
            } else {
                atn::Vector3 way(entry.mUnk04 - from);
                goal = start + direction * (way.fn_8000D3A4() - owner->mUnk620);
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
            offset = direction.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f));
            offset.fn_80011410(atn::RotMatrix(direction, (float)M_PI * (i + 1) * 0.5f));
            offset *= 2.0f;
        }
        from = start + offset;
        to = goal + offset;
        from.y += 10.0f;
        to.y += 10.0f;
        if (fn_801404F8()->fn_8004ED34(&entry, from, to, mask, 0, 0) != 0) {
            isHit = true;
            atn::Vector3 way(entry.mUnk04 - from);
            float distance = way.fn_8000D3A4();
            if (distance < length) {
                length = distance - owner->mUnk620;
            }
        }
    }
    if (isHit) {
        goal = start + direction * length;
    }
    from = goal;
    from.y += owner->mUnk620;
    if (fn_801404F8()->fn_8004D388(&entry, from, lbl_807C7030, owner->mUnk620, mask, 0, 0) != 0) {
        goal.x = entry.mPosition.x;
        goal.z = entry.mPosition.z;
        goal.y = MAX(goal.y, entry.mPosition.y - owner->mUnk620);
    }
    float height = goal.y;
    float depth = lbl_8087F610 != 0 ? 50.0f : 30.0f;
    float ground = goal.y - depth;
    isHit = false;
    for (int i = 0; i < 4; i++) {
        if (i == 0) {
            offset.Set(0.0f, 0.0f, 0.0f);
        } else {
            offset = owner->fn_8014052C();
            offset.fn_80011410(atn::RotMatrixY(2.0f * ((float)M_PI * i) / 3.0f));
            offset *= 2.0f;
        }
        from = goal + offset;
        to = goal + offset;
        from.y += 10.0f;
        to.y -= depth;
        if (fn_801404F8()->fn_8004ED34(&entry, from, to, mask, 0, 0) != 0) {
            if (ground < entry.mUnk04.y) {
                ground = entry.mUnk04.y;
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
            if (fn_801404F8()->fn_8004ED34(&entry, from, to, mask, 0, 0) != 0 &&
                entry.mUnk28.fn_801A03E8(atn::Vector3(0.0f, 1.0f, 0.0f)) > 0.9659258f) {
                goal.y = height;
            }
        }
    }
    atn::Vector3 way(goal - start);
    way.y = 0.0f;
    if (way.GetSquareLength() < 0.00001f) {
        goal += owner->fn_8014052C() * 0.01f;
    } else if (way.GetNormalize().fn_801A03E8(direction) < 0.0f) {
        goal = start + owner->fn_8014052C() * 0.001f;
    }
    if (IsMpBattle()) {
        if (GameTask::instance_->GetCurrentMap()->GetMapId() == 1 &&
            GameTask::instance_->GetCurrentMap()->GetMapSubId() == 5) {
            atn::ColliEntry entry;
            atn::Vector3 from(goal);
            atn::Vector3 to(goal);
            from.y += 3.0f;
            to.y -= 100.0f;
            unsigned int mask = owner->fn_80179D44() | 0x80000000;
            if (fn_801404F8()->fn_8004ED34(&entry, from, to, mask, 0, 0) != 0) {
                goal.y = entry.mUnk04.y;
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
    mOwner->SetUnk560(0xE);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x15D, 0.0f, 0, 0, 0.1f, 1);
    if (lbl_8087F610 == 0) {
        mUnk14.y += 9.0f * MIN(1.0f, (mUnk08 - mUnk14).fn_801C3910() / 20.0f);
    }
    mOwner->SetPosition(mUnk14);
    model.SetMotionSpeed(0, 1.0f);
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

int ControlChargeAttack::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float step = atn::RenderConfig::instance_->mFrameStep;
    mUnk20 = mUnk20 - step;
    float rate = MAX(0.0f, mUnk20 / 20.0f);
    mOwner->SetPosition(atn::Lerp(mUnk08, mUnk14, rate));
    if (mUnk28 == 0 && mUnk20 <= 0.0f) {
        mUnk28 = 1;
        mOwner->fn_8016DA4C();
        Hit(mOwner->mSkill, mOwner->GetPosition(), mOwner->GetDirection());
        if (mOwner->mStatus.HasUnk2F4()) {
            const db::Skill* bonusSkill = db::GetSkill(5013);
            BattleTask* task = BattleTask::instance_;
            fn_800FB4B0(task, mOwner, bonusSkill, task->GetHitId(), mOwner->GetPosition(), 0, 30, -1, 1);
            if (mOwner->fn_801789D8(5013, 0) != 0) {
                mOwner->fn_80178864(bonusSkill, mOwner);
            }
        }
        CharaTask* owner = mOwner;
        owner->mStatus.mUnk08 = MAX(0.0f, owner->mStatus.mUnk08 - 0.25f * owner->mStatus.mUnkE8.mUnk88);
        mOwner->mStatus.fn_80133130(0x4000000, 150, 0);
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
    mOwner->SetUnk560(0xE);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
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
            unsigned int mask = mOwner->fn_80179D44() | 0x80000000;
            if (fn_801404F8()->fn_8004ED34(&entry, start, end, mask, 0, 0) != 0) {
                mUnk08 = entry.mUnk04;
            }
            if (GetSquareLengthXZ(mUnk08 - mUnk14) < 0.00001f) {
                mUnk08 += mOwner->fn_8014052C() * 0.01f;
            }
        }
    }
    atn::Vector3 direction(mUnk08 - mUnk14);
    if (direction.GetSquareLength() > 0.00001f) {
        mOwner->SetRotation(atn::Vector3(0.0f, GetRotation(direction).y, 0.0f));
    }
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_8010653C(mOwner, &mOwner->mModel);
    }
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

int ControlHighJumpAttack::VFunc01() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    float step = atn::RenderConfig::instance_->mFrameStep;
    mUnk20 = mUnk20 - step;
    float rate = MAX(0.0f, mUnk20 / mUnk24);
    atn::Vector3 position(atn::Lerp(mUnk08, mUnk14, rate));
    float height = 2.0f * rate - 1.0f;
    position.y += -mUnk2C * (height * height) + mUnk2C;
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
            const db::Skill* skill = mOwner->mSkill;
            Hit(skill, mOwner->GetPosition() + mOwner->fn_8014052C() * 10.0f, mOwner->GetDirection());
            if ((skill->mUnkAC & 0x40000) == 0x40000) {
                mOwner->mStatus.mUnk228 = 0.0f;
                if (lbl_8087EE68 != 0 && lbl_8087EE68->fn_800185B4(mOwner, skill) != 0) {
                    fn_80018608(lbl_8087EE68, mOwner, skill);
                }
            }
            if (mOwner->mType == 0 && lbl_8087F610 != 0) {
                CharaStatus& status = mOwner->mStatus;
                status.mUnk08 = MAX(0.0f, status.mUnk08 - 0.25f * status.mUnkE8.mUnk88);
                mOwner->mStatus.fn_80133130(0x4000000, 150, 0);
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
    mOwner->SetUnk560(0xE);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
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
            unsigned int mask = mOwner->fn_80179D44() | 0x80000000;
            if (fn_801404F8()->fn_8004ED34(&entry, start, end, mask, 0, 0) != 0) {
                mUnk08 = entry.mUnk04;
            }
            if (GetSquareLengthXZ(mUnk08 - mUnk14) < 0.00001f) {
                mUnk08 += mOwner->fn_8014052C() * 0.01f;
            }
        }
    }
    atn::Vector3 direction(mUnk08 - mUnk14);
    if (direction.GetSquareLength() < 0.00001f) {
        direction = mOwner->fn_8014052C();
    }
    atn::Vector3 rotation(0.0f, GetRotation(direction).y, 0.0f);
    if (mOwner->mType != 0) {
        CharaTask* target = mOwner->mAIData.mTarget;
        if (target != 0) {
            rotation.y = target->GetKagenuiTargetRotate(direction);
        }
    }
    mOwner->SetRotation(rotation);
    if (mOwner->mUnk7C != 0 && mOwner->mUnk7C->fn_8021FD7C(0x24) != 0) {
        char name[256];
        sprintf(name, "%s", mOwner->mUnk7C->fn_8021FD7C(0x24));
        name[strlen(name) - 1] = 0;
        atn::SE::Play(name, 1.0f, 0, -1);
    }
    if (GameVoice::instance_ != 0) {
        GameVoice::instance_->fn_803EA77C(mOwner, 0x24, 0, 1.0f, 10.0f);
    }
}

int ControlQuarkSeirenAttack::VFunc01() {
    CharaTask* owner = mOwner;
    atn::Model& model = owner->mModel;
    int result = 0;
    float step = atn::RenderConfig::instance_->mFrameStep;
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
        const db::Skill* skill = mOwner->mSkill;
        Hit(skill, mOwner->GetPosition() + mOwner->fn_8014052C() * 10.0f, mOwner->GetDirection());
        if ((skill->mUnkAC & 0x40000) == 0x40000) {
            mOwner->mStatus.mUnk228 = 0.0f;
            if (lbl_8087EE68 != 0 && lbl_8087EE68->fn_800185B4(mOwner, skill) != 0) {
                fn_80018608(lbl_8087EE68, mOwner, skill);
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
    mOwner->SetUnk560(0xE);
    atn::Model& model = mOwner->mModel;
    if (mOwner->GetUnk12A4_80() != 0) {
        mOwner->fn_801539E0();
    }
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x14A, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk0C = mOwner->mUnk56C;
    mUnk08 = BattleTask::instance_->GetHitId();
}

int ControlZanTackle::VFunc01() {
    float move = 0.0f;
    atn::Model& model = mOwner->mModel;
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
            if (fn_801240B4(&Config::instance_->GetUnk48C(), 9) == 0) {
                model.SetMotion(0, 0x14C, 0.0f, 0, 0, 0.1f, 1);
            }
        }
        atn::Vector3 position(mOwner->GetPosition() + mOwner->fn_8014052C() * 5.0f);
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
