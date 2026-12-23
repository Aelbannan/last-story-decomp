#include "EnemyQuarkFirst.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "EnemyManager.h"
#include "EnemyQuarkSecond.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlAttack.h"
#include "chr/ControlDamage.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

extern const atn::Vector3 lbl_807C6B90;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target, int a,
                 const atn::Vector3& b, int c, int d);  // applies the damage of a skill
int fn_800FBA9C(BattleTask* battle, CharaTask* attacker, CharaTask* target, const db::Skill* skill, int a, float b);
// Looks at a node of a model.
void fn_8015783C(CharaTask* chara, const db::Skill* skill, const atn::Vector3* target, float a);  // starts an attack
void fn_8023A108(atn::EffectManager* manager, const atn::EfpFile* key, int group, int num);
void fn_80344DF4(EnemyQuarkSecond* enemy);  // starts the entry of EnemyQuarkSecond
void fn_80370BD0(GameTask* game, int a, int b, float c);  // ends a fade
void fn_8059C2AC(SkillEffectManager* manager, const CharaTask* target, const db::Skill* skill);  // ends an effect
}

// Angle between two angles, the short way round.
static inline float LerpAngle(float from, float to, float rate) {
    float difference = to - from;
    if (difference > (float)M_PI) {
        return rate * (difference - 2 * (float)M_PI) + from;
    } else if (difference < -(float)M_PI) {
        return rate * (2 * (float)M_PI + difference) + from;
    }
    return rate * difference + from;
}

// Turns to the current target; is the angle at or above the limit (degrees).
inline bool EnemyQuarkFirst::TurnToTarget(float rate, float limit) {
    if (mUnk14E4 != 0) {
        atn::Vector3 direction = mUnk14E4->mPosition - mPosition;
        if (!((float)__fabs(direction.GetSquareLength()) < FLT_EPSILON)) {
            PSVECNormalize((const Vec*)&direction, (Vec*)&direction);
        }
        float angle = LerpAngle(mRotation.y, atn::fn_80011034(direction).y, rate);
        float step = atn::NormalizeAngle(angle - mRotation.y);
        mRotation.y = angle;
        atn::NormalizeAngle(mRotation.y);
        if ((float)__fabs(atn::RadToDeg(step)) >= limit) {
            return true;
        }
    }
    return false;
}

// Looks for a free place around the target.
inline bool EnemyQuarkFirst::FindWarpPosition() {
    atn::Vector3 position = mAIData.mTarget->mPosition;
    for (int i = 0; i < 8; i++) {
        atn::Vector3 offset(0.0f, 0.0f, 12.0f);
        offset.fn_80011410(atn::RotMatrix('y', (float)M_PI * ((i + 2) % 8) / 4.0f));
        mUnk14EC = position + offset;
        atn::Vector3 start = position;
        start.y += 3.0f;
        atn::Vector3 end = mUnk14EC;
        end.y += 3.0f;
        if (!atn::ColliList::GetInstance()->fn_8004ED34(0, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
            return true;
        }
    }
    return false;
}

inline void EnemyQuarkFirst::StartWarpEffect() {
    if (mActionMode == 10) {
        fn_80232B7C(this, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk1528, &mModel, 1.0f);
    }
}

inline void EnemyQuarkFirst::EndWarpEffect() {
    if (mActionMode == 10) {
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
    }
}

inline void EnemyQuarkFirst::EndCamera(GameCamera* camera) {
    camera->mTarget = 0;
    camera->mUnk46C.mState = 0;
    camera->mAttention.mEnable = false;
    mUnk157C = 0;
}

// Can the skill hit the target.
inline bool EnemyQuarkFirst::IsHit(CharaTask* target, const db::Skill* skill) {
    return target->IsUnkA() && fn_800FBA9C(BattleTask::instance_, this, target, skill, -1, 0.0f) >= 0;
}

inline void EnemyQuarkFirst::NotifyEvent(const EventFlag& flag) {
    if (!fn_805A49E8(flag)) {
        fn_805A4A20(flag, 1);
    }
}

EnemyQuarkFirst::EnemyQuarkFirst(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point),
      mPhase(0),
      mUnk14D8(2),
      mUnk14DC(1),
      mUnk14E0(300.0f),
      mAttackDistance(60.0f),
      mWaitFrame(40),
      mChaseCancelFrame(200),
      mCounterWaitFrame(80),
      mNormalAttack(0),
      mPikeSkill(0),
      mJumpAttack(0),
      mSecond(0),
      mDebugDisp(0),
      mDebugLog(0),
      mUnk1578(0),
      mUnk157C(0),
      mManamia(0) {
    mUnk12A5_40 = 1;
    char name[0x100];
    char path[0x100];
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s", name);
    } else {
        sprintf(path, "/database/chara/special/db_enemy_quark_first.csv");
    }
    mUnk14B4.VFunc01(path);
    mUnk1528.LoadRequest("ef_bs007a.efp");
    mUnk1534.LoadRequest("ef_bu047a.efp");
    mUnk12AA_08 = 1;
    mUnk12A4_01 = 0;
}

EnemyQuarkFirst::~EnemyQuarkFirst() {}

bool EnemyQuarkFirst::Query() {
    if (IsLoading()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14B4.IsLoading()) {
        return false;
    }
    if (mUnk1528.IsLoading() || mUnk1534.IsLoading()) {
        return false;
    }
    fn_80334FDC((const char*)mUnk14B4.GetBuffer(), mUnk14B4.GetSize());
    mStatus.mUnk18 |= 0x140;
    mStatus.mUnk18 |= 0x10000;
    mStatus.mUnk18 |= 0x209;
    mStatus.mUnk18 |= 0x3800000;
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    vfunc61();
    mStatus.fn_80134674(2);
    mStatus.fn_80134674(3);
    int skillId = mJumpAttack->mId;
    SkillPack skill;
    skill.mUnk00 = skillId;
    mStatus.mUnk2CC[3] = skill;
    mStatus.mUnk2FC = 2.0f;
    return true;
}

void EnemyQuarkFirst::fn_80334FDC(const char* text, unsigned int size) {
    atn::Csv csv(text, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "Manamia") == 0) {
            mManamia = PlayerManager::GetInstance()->FindByField58(atn::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "NormalAttack") == 0) {
            mNormalAttack = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "CounterAttack") == 0) {
            mCounterAttack = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "PikeSkill") == 0) {
            mPikeSkill = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "JumpAttack") == 0) {
            mJumpAttack = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "StanceSkill") == 0) {
            mStanceSkill[0] = db::GetSkill(atoi(csv.GetNextCell()));
            mStanceSkill[1] = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "SecondScriptId") == 0) {
            mSecond = static_cast<EnemyQuarkSecond*>(
                EnemyManager::GetInstance()->FindByField58(atoi(csv.GetNextCell())));
        } else if (strcmp(cell, "WaitFrame") == 0) {
            mWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "CounterWaitFrame") == 0) {
            mCounterWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackDistance") == 0) {
            mAttackDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "ChaseCancelFrame") == 0) {
            mChaseCancelFrame = atn::atoi(csv.GetNextCell());
        } else if (strcmp(cell, "FullGuardActNotifyFlag") == 0) {
            fn_805A4984(mFullGuardActNotifyFlag, csv);
        } else if (strcmp(cell, "FullGuardHitNotifyFlag") == 0) {
            fn_805A4984(mFullGuardHitNotifyFlag, csv);
        } else if (strcmp(cell, "FullGuardBreakNotifyFlag") == 0) {
            fn_805A4984(mFullGuardBreakNotifyFlag, csv);
        } else if (strcmp(cell, "PowerHitActNotifyFlag") == 0) {
            fn_805A4984(mPowerHitActNotifyFlag, csv);
        } else if (strcmp(cell, "PowerHitHitNotifyFlag") == 0) {
            fn_805A4984(mPowerHitHitNotifyFlag, csv);
        }
    } while (csv.NextLine());
}

void EnemyQuarkFirst::LoopExecute() {
    float hpRate = mStatus.mHP / mStatus.mUnkE8.mUnk84;
    if (hpRate <= 0.4f) {
        mPhase = 2;
    } else if (hpRate <= 0.6f) {
        mPhase = 1;
    } else {
        mPhase = 0;
    }
    fn_8014C0B4(0, 326);
    fn_8014C0B4(1, 327);
    mStatus.mUnk2FC = 2.0f;
    if (mManamia != 0) {
        mManamia->mStatus.mUnk2FC = 1.5f;
    }
    if (mAIData.mTarget == 0) {
        mAIData.mTarget = PlayerManager::instance_->GetHead();
    }
    if (mCtrlMode == 6) {
        switch (mUnk560) {
        case 10:
            if (mActionMode != 1) {
                mUnk598 = 0;
                mUnk59D = 0;
                mUnk59C = 0;
                mUnk59F = 1;
                mUnk590 = BattleTask::instance_->GetHitId();
                const db::Skill* skill = db::GetSkill(229);
                mPrevSkill = mSkill;
                mSkill = skill;
                static_cast<chr::ControlGuardCounter*>(mControl.get())->SetUnk1C(1);
                mActionMode = 1;
            }
            break;
        case 141:
            if (mActionMode != 1) {
                mActionMode = 1;
            }
            break;
        case 128:
        case 20:
            if (mActionMode != 0) {
                SetActionMode(0);
            }
            break;
        }
    }
    vfunc63();
    if ((mActionMode >= 6 && mActionMode <= 7) || mActionMode == 0 || mActionMode == 10) {
        if (mAIData.mTarget != 0) {
            mSightControl.fn_80129978(&mAIData.mTarget->mModel, "neck", lbl_807C7030, 0.3f);
        }
    } else {
        mSightControl.fn_80129A48(0.3f);
    }
    if (mUnk157C && mActionMode != 8 && mActionMode != 2) {
        EndCamera(&GameTask::instance_->mCamera);
    }
    fn_8014C540();
    if ((mFlags & 1) != 1 && !mUnk12A4_02) {
        Update();
    }
}

int EnemyQuarkFirst::vfunc65(AttackInfo& info) {
    if (mActionMode == 2 || mActionMode == 10 || (mStatus.mUnk0C & 0x20) == 0x20) {
        return false;
    }
    int isGuard = 0;
    if (mUnk14D8 == 1) {
        if ((info.mSkill->mUnk90 & 0x80000) == 0x80000) {
            mUnk14D8 = 2;
            mUnk14E0 = 300.0f;
            fn_8059C2AC(SkillEffectManager::instance_, this, mStanceSkill[1]);
            NotifyEvent(mFullGuardBreakNotifyFlag);
            isGuard = 1;
        } else {
            if (mActionMode != 9) {
                info.mUnk48 = 1;
                info.mUnk10 *= 0.01f;
                isGuard = 1;
            }
            NotifyEvent(mFullGuardHitNotifyFlag);
        }
    }
    if (!isGuard) {
        info.mUnk10 *= 0.0f;
    }
    mStatus.fn_80134674(2);
    mStatus.fn_80134674(3);
    return true;
}

void EnemyQuarkFirst::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        SetActionMode(2);
        atn::Vector3 force = info.mUnk28 * 5.0f;
        force.y = 0.0f;
        mUnk6B8 = force;
        return;
    }
    if (mCtrlMode == 6) {
        if (mUnk560 == 23) {
            fn_8015E4B0(mUnk6B8, -1);
        }
        if (mUnk560 == 10 && mActionMode != 1) {
            mUnk590 = BattleTask::instance_->GetHitId();
            mUnk594 = 8;
            mUnk59C = 0;
            mUnk59D = 0;
            mUnk59F = 1;
            mUnk59E = 0;
            mUnk5A0 = 1.0f;
            mUnk14E4 = mAIData.mTarget;
            mUnk598 = 0;
            SetProgramControl(new (MEMORY_TAG_3, "", "", 0)
                                  chr::ControlAttackLastOne(this, -info.mUnk28, mUnk14E4, 10, mCounterAttack));
            mModel.SetMotionFrame(0, 12.0f);
        }
        if ((mUnk560 >= 22 && mUnk560 <= 23) || mUnk560 == 10) {
            SetActionMode(0);
        }
    }
}

void EnemyQuarkFirst::vfunc61() {
    SetControlMode(2);
    SetActionMode(0);
}

void EnemyQuarkFirst::SetActionMode(int mode) {
    mActionState = 0;
    mActionTimer = 0;
    mUnk14C4 = 0;
    mUnk14C8 = 0;
    mUnk14CC_80 = 0;
    mUnk14CC_40 = 0;
    mUnk14CC_20 = 0;
    mUnk14CC_10 = 0;
    mUnk14CC_08 = 1;
    mUnk14D0 = 0;
    mActionMode = mode;
    mUnk14E4 = 0;
    switch (mode) {
    case 0:
        mUnk14CC_40 = 1;
        break;
    case 6:
        mUnk12A7_20 = mUnk14D8 == 1;
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.mMotionSets[0].mSpeed = 1.0f;
        mModel.SetMotion(0, 326, 0.0f, 1, 0, 0.1f, 1);
        break;
    case 7:
        mUnk12A7_20 = 0;
        mUnk14E4 = mAIData.mTarget;
        mAIData.mPointMove.fn_80128930(mUnk14E4, mPosition, 0);
        mAIData.mPointMove.mUnk28 = 30.0f;
        mAIData.mPointMove.fn_801255C8();
        mUnk14CC_40 = 1;
        break;
    case 1:
        mUnk12A7_20 = 0;
        mUnk590 = BattleTask::instance_->GetHitId();
        mUnk594 = 8;
        mUnk598 = 0;
        mUnk59C = 0;
        mUnk59D = 0;
        mUnk59F = 0;
        mUnk5A0 = 1.0f;
        mUnk59E = 0;
        mUnk14E4 = mAIData.mTarget;
        if (!mUnk14E4->mUnk12A7_20 && mUnk14E4->IsEnableKyoro()) {
            atn::Vector3 direction = mUnk14E4->mPosition - mPosition;
            direction.y = 0.0f;
            PSVECNormalize((const Vec*)&direction, (Vec*)&direction);
            SetProgramControl(new (MEMORY_TAG_3, "", "", 0)
                                  chr::ControlAttackLastOne(this, direction, mUnk14E4, 9, mCounterAttack));
        } else {
            fn_8015783C(this, mNormalAttack, &mUnk14E4->mPosition, 0.0f);
        }
        mUnk598 = 0;
        break;
    case 8: {
        mUnk12A7_20 = 0;
        mUnk14E4 = mAIData.mTarget;
        TurnToTarget(1.0f, 0.0f);
        atn::Vector3 position = mUnk14E4->mPosition;
        StartCharge(mJumpAttack, 0, &position);
        break;
    }
    case 9: {
        mUnk14D8 = mUnk14DC;
        mUnk14DC = (mUnk14DC + 1) % 2;
        mUnk14E0 = 600.0f;
        if (mUnk14D8 == 1) {
            mUnk14E0 = 300.0f;
        }
        fn_8059C2AC(SkillEffectManager::instance_, this, mStanceSkill[0]);
        fn_8059C2AC(SkillEffectManager::instance_, this, mStanceSkill[1]);
        DamageResult damage;
        fn_8003EA3C(&damage, mStanceSkill[mUnk14D8], this, this, 0, lbl_807C6B90, 0, 0);
        if (mUnk14D8 == 0) {
            NotifyEvent(mPowerHitActNotifyFlag);
        } else if (mUnk14D8 == 1) {
            mStatus.ClearCondition(0x80000);
            fn_80168F3C();
            NotifyEvent(mFullGuardActNotifyFlag);
        }
        mUnk12A7_20 = 0;
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.mMotionSets[0].mSpeed = 1.0f;
        mModel.SetMotion(0, 371, 0.0f, 0, 0, 0.1f, 1);
        break;
    }
    case 10:
        mUnk14E4 = mAIData.mTarget;
        mAIData.mPointMove.fn_80128930(mUnk14E4, mPosition, 0);
        mAIData.mPointMove.mUnk28 = 30.0f;
        mAIData.mPointMove.fn_801255C8();
        mUnk14CC_40 = 1;
        StartWarpEffect();
        break;
    case 11:
        mUnk590 = BattleTask::instance_->GetHitId();
        mUnk594 = 8;
        mUnk598 = 0;
        mUnk59C = 0;
        mUnk59D = 0;
        mUnk59F = 0;
        mUnk59E = 0;
        mUnk5A0 = 1.0f;
        mUnk12A7_20 = 0;
        mUnk14E4 = mAIData.mTarget;
        TurnToTarget(1.0f, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.mMotionSets[0].mSpeed = 1.0f;
        mModel.SetMotion(0, 330, 0.0f, 0, 0, 0.1f, 1);
        mModel.SetMotionFrame(0, 0.0f);
        break;
    case 2:
        SetDead();
        SetControlMode(2);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotion(0, 54, 0.0f, 0, 1, 0.1f, 1);
        mModel.mMotionSets[0].mSpeed = 1.0f;
        if (GameVoice::instance_ != 0) {
            GameVoice::instance_->fn_803EA77C(this, 2, 0, 1.0f, 10.0f);
        }
        break;
    }
}

void EnemyQuarkFirst::vfunc63() {
    mActionTimer++;
    mUnk14E0 -= atn::RenderConfig::instance_->GetFrameStep();
    if (mUnk14E0 <= 0.0f && mCtrlMode == 2 && ((mActionMode >= 6 && mActionMode <= 7) || mActionMode == 0)) {
        SetActionMode(9);
    }
    atn::Vector3 difference;
    if (mAIData.mTarget != 0) {
        difference = mAIData.mTarget->mPosition - mPosition;
    }
    switch (mActionMode) {
    case 0:
        if (vfunc60() && mCtrlMode == 2) {
            if (mUnk14D8 == 1) {
                SetActionMode(6);
            } else if (mStatus.mUnk228 >= 1.0f) {
                mUnk14EC.Set(0.0f, 0.0f, 0.0f);
                mUnk1578 = 8;
                SetActionMode(10);
            } else {
                SetActionMode(7);
            }
        }
        vfunc64();
        break;
    case 6:
        if (mUnk14CC_80) {
            if (mUnk14D8 == 1) {
                SetActionMode(6);
            } else {
                SetActionMode(7);
            }
        }
        vfunc64();
        break;
    case 7:
        if (mAIData.mTarget != mUnk14E4) {
            SetActionMode(7);
        } else if (mControl.get() == 0) {
            if (mUnk14CC_80) {
                if (difference.GetSquareLength() < mAttackDistance * mAttackDistance) {
                    SetActionMode(1);
                } else {
                    SetActionMode(7);
                }
            } else if (mActionTimer > mChaseCancelFrame) {
                mAIData.mPointMove.fn_80127D8C(0, 0, 0);
                int random = rand() % 100;
                if (fn_803383E4()) {
                    if (random < 60) {
                        SetActionMode(11);
                    } else {
                        mUnk1578 = 7;
                        SetActionMode(10);
                    }
                } else if (FindWarpPosition()) {
                    mUnk1578 = 7;
                    SetActionMode(10);
                } else {
                    SetActionMode(6);
                }
            }
        }
        vfunc64();
        break;
    case 1:
    case 8:
        if (mUnk14CC_80) {
            EndWarpEffect();
            SetActionMode(6);
            SetControlMode(2);
        }
        vfunc64();
        break;
    case 9:
        if (mUnk14CC_80) {
            if (mUnk14D8 == 1) {
                SetActionMode(6);
            } else {
                SetActionMode(7);
            }
        }
        vfunc64();
        break;
    case 10:
        if (mUnk14CC_80) {
            EndWarpEffect();
            SetActionMode(mUnk1578);
        }
        vfunc64();
        break;
    case 11:
        if (mUnk14CC_80) {
            SetActionMode(6);
        }
        vfunc64();
        break;
    case 2:
        if (mUnk14CC_80) {
            GameTask::instance_->SetLocalFlag(207, 1);
            fn_801765D8();
        }
        vfunc64();
        break;
    default:
        SetActionMode(0);
        break;
    }
}

void EnemyQuarkFirst::vfunc64() {
    atn::Vector3 rotation = mRotation;
    float distance = 0.0f;
    float speed = 1.0f;
    if (mCtrlMode == 2) {
        switch (mActionMode) {
        case 6:
            if (mActionTimer > mWaitFrame) {
                mUnk14CC_80 = 1;
            }
            break;
        case 7: {
            mAIData.mPointMove.fn_80126214();
            if (mAIData.mPointMove.mUnk2C != 0) {
                mUnk14CC_80 = 1;
            }
            atn::Vector3 move = mAIData.mPointMove.mUnk58;
            distance = move.GetSquareLength();
            if (distance > 0.0001f) {
                rotation = atn::fn_80011034(move.GetNormalize());
            } else {
                rotation = mRotation;
            }
            speed = 0.15f;
            break;
        }
        case 1:
            mUnk14CC_80 = 1;
            break;
        case 8:
            mUnk14CC_80 = 1;
            break;
        case 9:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.mMotionSets[0].mSpeed = 1.0f;
                mModel.SetMotion(0, 372, 0.0f, 1, 0, 0.1f, 1);
            }
            if (mActionTimer > mCounterWaitFrame) {
                mUnk14CC_80 = 1;
            }
            if (mActionTimer == mCounterWaitFrame - 20) {
                EndWarpEffect();
            }
            break;
        case 10: {
            mAIData.mPointMove.fn_80126214();
            if (mAIData.mPointMove.mUnk2C != 0) {
                mUnk14CC_80 = 1;
            }
            atn::Vector3 move = mAIData.mPointMove.mUnk58;
            distance = move.GetSquareLength();
            if (distance > 0.0001f) {
                rotation = atn::fn_80011034(move.GetNormalize());
            } else {
                rotation = mRotation;
            }
            speed = 0.15f;
            if (mActionState == 0) {
                if (mActionTimer > 15) {
                    mPosition = mUnk14EC;
                    mActionState++;
                    mActionTimer = 0;
                }
            } else if (mActionTimer > 15) {
                mUnk14CC_80 = 1;
            }
            break;
        }
        case 11:
            if (mActionState == 0) {
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mActionState++;
                    mModel.mUnk34C = 1;
                    mModel.mMotionSets[0].mUnk20 = 1.0f;
                    mModel.mMotionSets[0].mSpeed = 2.0f;
                    mModel.SetMotion(0, 331, 0.0f, 0, 0, 0.1f, 1);
                } else if (mModel.GetMotionFrame(0) >= 22.0f) {
                    mPosition = mUnk14EC;
                } else if (mModel.GetMotionFrame(0) >= 20.0f) {
                    mPosition = atn::Lerp(mUnk14F8, mUnk14EC, (mModel.GetMotionFrame(0) - 20.0f) * 0.5f);
                } else {
                    mPosition = mUnk14F8;
                    TurnToTarget(0.2f, 0.0f);
                }
                if (mModel.GetMotionFrame(0) >= 21.0f && mModel.GetMotionFrame(0) <= 25.0f) {
                    BattleTask::instance_->Attack(this, mPikeSkill, mUnk590, 0.0f, 30, -1);
                }
            } else if (mActionState == 1) {
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mActionState++;
                    mModel.mUnk34C = 1;
                    mModel.mMotionSets[0].mUnk20 = 1.0f;
                    mModel.mMotionSets[0].mSpeed = 1.0f;
                    mModel.SetMotion(0, 332, 0.0f, 0, 0, 0.1f, 1);
                }
            } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk14CC_80 = 1;
            }
            break;
        case 2:
            if (mModel.GetMotionNo(0) != 333) {
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mModel.mUnk34C = 1;
                    mModel.mMotionSets[0].mUnk20 = 1.0f;
                    mModel.SetMotion(0, 333, 0.0f, 0, 1, 0.1f, 1);
                    mModel.mMotionSets[0].mSpeed = 0.5f;
                    mPosition.Set(0.0f, 0.0f, 0.0f);
                    mUnk14E4 = PlayerManager::instance_->GetHead();
                    TurnToTarget(1.0f, 0.0f);
                    GameTask::instance_->SetLocalFlag(206, 1);
                    fn_80344DF4(mSecond);
                    mSecond->mPosition = mPosition;
                    mSecond->mRotation = mRotation;
                    fn_80232B7C(&mUnk1534, 0);
                    atn::EffectManager::instance_->PlayEfp(mUnk1534, &mModel, 1.0f);
                    fn_8023A108(atn::EffectManager::instance_, &mUnk1534, 0, 10);
                    atn::SE::Play("SE_DG040_105", 1.0f, 0, -1);
                    BattleTask* battle = BattleTask::instance_;
                    battle->Explode(PlayerManager::instance_->GetHead(), db::GetSkill(1920), battle->GetHitId(),
                                    mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
                    return;
                }
            } else {
                GameCamera* camera = &GameTask::instance_->mCamera;
                if (mActionState == 0) {
                    if (mModel.GetMotionFrame(0) >= 50.0f) {
                        GameTask::instance_->fn_80370B78(-1, 20, 0, -100.0f);
                        mActionState++;
                    }
                } else if (mActionState == 1) {
                    if (mModel.GetMotionFrame(0) >= 60.0f) {
                        fn_8016E4C4(0);
                        atn::EffectManager::instance_->GroupClear(&mUnk1534, 0, 0);
                        fn_80370BD0(GameTask::instance_, 60, 5, -100.0f);
                        mActionState++;
                    }
                } else if (!mSecond->mUnk16B4) {
                    mUnk14CC_80 = 1;
                    if (mUnk157C) {
                        EndCamera(camera);
                    }
                }
                if (!mUnk14CC_80) {
                    atn::Vector3 position = mPosition;
                    position.y += 15.0f;
                    if (mUnk157C == 0) {
                        GameCamera::Param param = camera->mDefaultParam;
                        param.mPitch = 0.0f;
                        param.mAngleOfView = 0.7853982f;
                        param.mLength = 15.0f;
                        param.mOffsetY = 8.0f;
                        camera->mTarget = this;
                        camera->StartParamChange(param, 0.05f);
                        camera->StartAttention(position);
                        mUnk157C = 1;
                    } else {
                        camera->mTarget = this;
                        camera->mAttention.mPosition = position;
                    }
                }
                return;
            }
            break;
        }
        fn_8013CB68(distance, rotation, mMoveSpeed * speed, 0);
    } else {
        switch (mActionMode) {
        case 1:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk14CC_80 = 1;
            }
            if (fn_80158CA4()) {
                if (mControl && mControl->VFunc10() > mUnk598) {
                    mUnk598 = mControl->VFunc10();
                    mUnk594 = 8;
                    mUnk590 = BattleTask::instance_->GetHitId();
                }
                fn_80144710();
                if (mUnk560 == 141 && mModel.GetMotionNo(0) == 366 && mControl->VFunc10() == 0 &&
                    !mUnk14E4->mUnk12A7_20) {
                    if (IsHit(mUnk14E4, db::GetSkill(227)) &&
                        !(mUnk14E4->mCtrlMode == 6 && mUnk14E4->mUnk560 == 142)) {
                        mUnk14E4->SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlDamageLastOne(
                            mUnk14E4, fn_8014052C(), 9));
                        mUnk14E4->mModel.SetMotionFrame(0, mModel.GetMotionFrame(0));
                    }
                }
                if (BattleTask::instance_->Attack(this, mSkill, mUnk590, 0.0f, 30, -1) > 0 && mUnk14D8 == 0) {
                    NotifyEvent(mPowerHitHitNotifyFlag);
                }
            }
            fn_8013A258();
            break;
        case 8: {
            GameCamera* camera = &GameTask::instance_->mCamera;
            if (mCtrlMode == 6) {
                if (mUnk560 == 13) {
                } else if (mUnk560 == 14) {
                    atn::Vector3 position = mPosition;
                    position.y += 15.0f;
                    if (mUnk157C == 0) {
                        GameCamera::Param param = camera->mDefaultParam;
                        param.mPitch = -0.43633232f;
                        param.mAngleOfView = 0.7853982f;
                        param.mLength = 15.0f;
                        param.mOffsetY = 8.0f;
                        camera->mTarget = this;
                        camera->StartParamChange(param, 0.05f);
                        atn::Vector3 attention = mPosition;
                        attention.y += 25.0f;
                        camera->StartAttention(attention);
                        mUnk157C = 1;
                    } else {
                        camera->mTarget = this;
                        camera->mAttention.mPosition = position;
                    }
                } else {
                    mUnk14CC_80 = 1;
                }
            } else {
                mUnk14CC_80 = 1;
            }
            fn_8013A258();
            break;
        }
        default:
            fn_805A4258();
            break;
        }
    }
}

bool EnemyQuarkFirst::fn_803383E4() {
    atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
    direction.y = 0.0f;
    float length = PSVECMag((const Vec*)&direction);
    if (length > 12.0f) {
        PSVECNormalize((const Vec*)&direction, (Vec*)&direction);
        atn::ColliEntry entry;
        atn::Vector3 start = mPosition;
        start.y += 5.0f;
        atn::Vector3 end = start;
        end += direction * (length - 12.0f);
        if (!atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
            mUnk14F8 = mPosition;
            mUnk14EC = end;
            mUnk14EC.y = mPosition.y;
            return true;
        }
    }
    return false;
}

void EnemyQuarkFirst::SetMindows(atn::MindowsFolder* folder) {
    folder = mUnk156C.CreateFolder("EnemyQuarkFirst");
    fn_805A5224(folder);
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddBool("DebugLog", &mDebugLog, 0, 0);
    folder->AddInt("ActionMode", &mActionMode, 0, 100000, 1, 0, 0);
    folder->AddInt("Phase", &mPhase, 0, 2, 1, 0, 0);
    folder->AddInt("WaitFrame", &mWaitFrame, 0, 500, 1, 0, 0);
    folder->AddInt("ChaseCancelFrame", &mChaseCancelFrame, 0, 500, 1, 0, 0);
    folder->AddFloat("AttackDistance", &mAttackDistance, 0.0f, 500.0f, 1.0f, 0, 0);
    folder->AddFloat("HP", &mStatus.mHP, 0.0f, 50000.0f, 1.0f, 0, 0);
}

int EnemyQuarkFirst::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& a,
                                       const atn::Vector3& b) const {
    if (mUnk14D8 == 1 && !mStatus.fn_80267B30()) {
        if (mCtrlMode != 6) {
            return 2;
        }
        return mUnk560 == 10 ? 3 : 1;
    }
    return 0;
}

int EnemyQuarkFirst::GetOverrideAttackBonus(int a, const CharaTask* b) const {
    if (a == 1 && mUnk14D8 == 1 && mActionMode != 9 && mActionMode != 1 && !mStatus.fn_80267B30()) {
        return 3;
    }
    return -1;
}
