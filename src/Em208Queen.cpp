#include "Em208Queen.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "PlayerManager.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/ColliSphere.h"
#include "atn/D2A_Task.h"
#include "atn/DrawHelper.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "atn/StringUtil.h"
#include "boost/function.hpp"
#include "db/Database.h"
#include "db/Skill.h"
#include "gmk/ScriptParam.h"

// Points that the tackle can go to.
static const int sTacklePoints[] = {601, 602, 603, 604, 605, 606, 607, 608};
static const int TACKLE_POINT_COUNT = sizeof(sTacklePoints) / sizeof(sTacklePoints[0]);

// Place of the mouth when it catches, from the position of the queen.
static const atn::Vector3 sCatchOffset(3.882f, 98.679f, 10.846f);

// Is it one of the two skills that make the queen drop the character in its mouth?
static inline bool IsDropSkill(const db::Skill* skill) {
    return skill->mId == 2000 || skill->mId == 2009;
}

// Part of the HP that a bite takes. A function of its own: 0x802CB43C keeps its float results as statements.
static inline float GetBiteHP(int maxHp) {
    return maxHp * 0.1f;
}

// Damage of a bite: a tenth of the HP, but the last point stays.
static inline int GetBiteDamage(int hp, int maxHp) {
    return MIN((int)GetBiteHP(maxHp), hp - 1);
}

inline void Em208Queen::ResetAction() {
    mUnk14B8 = 0;
    mUnk14BC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

inline void Em208Queen::SetAction(int mode) {
    ResetAction();
    mActionMode = mode;
    SetControlMode(3);
}

// Starts action 8.
inline void Em208Queen::StartRoar() {
    ResetAction();
    mActionMode = 8;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x142, 0.0f, 0, 0, 0.1f, 1);
}

// Starts action 9 and turns to the target.
inline void Em208Queen::StartCatch() {
    ResetAction();
    mActionMode = 9;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 direction(mUnk14B0->mPosition.x - mPosition.x, 0.0f, mUnk14B0->mPosition.z - mPosition.z);
    mRotation = atn::GetRotationFromDirection(direction);
    GameTask::instance_->SetLocalFlag(93, 2);
}

Em208Queen::Em208Queen(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId),
      mUnk14B8(0),
      mUnk14BC(0),
      mUnk14C0(1),
      mUnk14C4(0),
      mUnk14C8(0),
      mNowHungryRate(0.0f),
      mUnk14D0(0),
      mUnk14D4(0),
      mUnk14D8(0),
      mUnk150C(0),
      mUnk1510(-1),
      mUnk1514(0),
      mUnk1528(0),
      mUnk152C(1),
      mUnk1530(0.0f, 0.0f, 0.0f),
      mUnk153C(1),
      mDebugDisp(0),
      mHungryJump(0.2f),
      mHungryTackle(0.4f) {
    mUnk12A5_40 = 1;
    mUnk1540 = atn::D2A_Task::SetTask(this, "ui_point_slash.d2a", 0);
    mUnk1540->SetTaskPause(1);
}

Em208Queen::~Em208Queen() {}

bool Em208Queen::Query() {
    bool ready = true;
    if (IsLoading() || (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) || !IsChildTaskAllQueried()) {
        ready = false;
    }
    if (ready) {
        mStatus.mImmuneCondition |= 0x1C0;
        mStatus.mImmuneCondition |= 0x10000;
        mStatus.mImmuneCondition |= 0xC21D;
        mStatus.mImmuneCondition |= 0x3800000;
        atn::MindowsFolder* folder = mUnk1548.CreateFolder("em208");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        folder->AddFloat("Hungry_Jump", &mHungryJump, 0.0f, 1.0f, 0.1f, 0, 0);
        folder->AddFloat("Hungry_Tackle", &mHungryTackle, 0.0f, 1.0f, 0.1f, 0, 0);
        folder->AddFloat("NowHungryRate", &mNowHungryRate, 0.0f, 1.0f, 0.1f, 0, 0);
        mUnk14C0 = 1;
        mNowHungryRate = 0.0f;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        mUnk1540->SetTaskPause(0);
        mUnk1540->FreezeTask();
        mUnk1540->SetLoop(0);
        mPointMove.SetUnkA0(1);
        return true;
    }
    return false;
}

// Action 8, roars and starts a skill.
inline void Em208Queen::UpdateRoar() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80178A6C();
        SetAction(6);
    } else if (mUnk14BC == 50) {
        const db::Skill* skill = db::GetSkill(1661);
        atn::Vector3 position(-450.0f, 0.0f, -1100.0f);
        const gs::WarpPoint* point = GameTask::instance_->GetScene()->FindPoint(607);
        if (point != 0) {
            position = point->mPosition;
        }
        SkillEffectManager::instance_->Play(skill, this, this, position, atn::Vector3(0.0f, 0.0f, 0.0f), 1.0f,
                                            0);
    }
}

// Action 10, eats for two seconds.
inline void Em208Queen::UpdateEat() {
    if (mUnk14BC >= 120) {
        if (mUnk14D0 != 0 && mUnk14D0->mType != 2) {
            BattleTask::instance_->fn_801031D0(this, mUnk14D0, 1);
            if (mUnk14D0->mModel.GetMotionNo(0) != 0x220 && mUnk14D0->mModel.GetMotionNo(0) != 0x221) {
                ResetAction();
                mActionMode = 13;
                SetControlMode(3);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 0x147, 0.0f, 0, 0, 0.1f, 1);
            } else if (mUnk14D4 == 0) {
                ResetAction();
                mActionMode = 12;
                SetControlMode(3);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 0x148, 0.0f, 0, 0, 0.1f, 1);
            }
        } else {
            ResetAction();
            mActionMode = 11;
            SetControlMode(3);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x147, 0.0f, 0, 0, 0.1f, 1);
        }
    }
}

void Em208Queen::LoopExecute() {
    if (mActionMode == 15) {
        mUnk56C = 1.0f / 6.0f;
    } else {
        mUnk56C = 0.1f;
    }
    mUnk14B4 = mUnk14B0;
    mUnk14B0 = mAIData.mTarget;
    if (mAIData.mUnkC0 == 0 || mUnk14B0 == 0) {
        SetControlMode(3);
    } else if (mUnk14B0 != 0) {
        switch (mActionMode) {
        case 7:
            fn_802CA490();
            break;
        case 8:
            UpdateRoar();
            break;
        case 9:
            fn_802CA8C0();
            break;
        case 10:
            UpdateEat();
            break;
        case 11:
            fn_802CAFB8();
            break;
        case 12:
            fn_802CB1CC();
            break;
        case 13:
            fn_802CB43C();
            break;
        case 14:
            fn_802CB74C();
            break;
        case 15:
            fn_802CB8A0();
            break;
        case 2:
            vfunc57();
            break;
        default:
            if (mCtrlMode != 6) {
                if (mCtrlMode == 7) {
                    if (mUnk14B4 != mUnk14B0) {
                        SetControlMode(3);
                        MoveToChara(mUnk14B0, -1.0f, 0);
                    }
                } else {
                    SetControlMode(3);
                    MoveToChara(mUnk14B0, -1.0f, 0);
                }
            }
            fn_802C9880();
            fn_802C9BF8();
            break;
        }
    }
    fn_8014C540();
    Update();
    if (mActionMode == 13) {
        mUnk14DC.SetIdentity();
        mUnk14DC.RotateY((float)M_PI + mRotation.y);
        mUnk14DC.SetTranslation(mModel.GetNodeMatrix("eat_point")->GetTranslation());
    } else {
        mUnk14DC = *mModel.GetNodeMatrix("eat_point");
    }
    if ((mActionMode == 12 || mActionMode == 13) && mUnk14BC >= 5) {
        if (mUnk14D0 != 0) {
            mUnk14D0->CalcBaseMatrix();
            mUnk14D0->mModel.CalcMatrixStack(0);
            mUnk14D0->fn_80148B38(40.0f);
        }
    }
    mUnk14BC++;
}

void Em208Queen::Draw() {
    DrawRegister();
    if (mAIData.mUnkC0 != 0) {
        PlayerTask* player = PlayerManager::instance_->GetCharaTop();
        if (mActionMode == 10 && mUnk14D0 != player) {
            if (mUnk1540->IsFreezeTask()) {
                mUnk1540->MeltTask();
                mUnk1540->SetTimer(0.0f);
                mUnk1540->SetPlaying(1);
            }
            if (mUnk1544 == 0) {
                mUnk1540->SetTimer(2.0f);
            }
            if (mUnk1540->IsFinished()) {
                mUnk1540->SetTimer(5.0f);
            }
            atn::Vector3 position = mModel.GetNodeMatrix("head")->GetTranslation();
            position.y += 2.0f;
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(position);
            mUnk1540->GetVars().SetVariablePos("base_point", screen.x, 0);
            mUnk1540->GetVars().SetVariablePos("base_point", screen.y, 1);
            const wchar_t* text = lbl_8087F1E4->GetText(365);
            if (text != 0) {
                mUnk1540->GetVars().SetVariableString("string0001(1)", text);
                mUnk1540->GetVars().SetVariableString("string0005(1)", text);
                mUnk1540->GetVars().SetVariableString("string0006(1)", text);
            }
        } else if (!mUnk1540->IsFreezeTask()) {
            mUnk1540->FreezeTask();
        }
    }
    mUnk1544 = 0;
}

void Em208Queen::Damaged(AttackInfo& info, int a) {
    if (info.mAttacker == this) {
        info.mUnk64.mAmount = 0;
        info.mUnk84 = 2;
        info.mUnk88 = -1;
        info.mUnk90 = 0;
        info.mUnk8C = 0;
        return;
    }
    info.mUnk10 *= 0.0f;
    if (IsDropSkill(info.mSkill) && info.mUnk40 == 1 && mActionMode == 10) {
        info.mUnk0C |= 0x880;
    }
    if (mActionMode == 14) {
        info.mUnk0C |= 0x80;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em208Queen::DamagedSub(AttackInfo& info) {
    float oldRate = (mStatus.mHP + info.mUnk64.mAmount) / mStatus.mBaseParam.mMaxHP;
    float rate = mStatus.mHP / mStatus.mBaseParam.mMaxHP;
    float limit = 0.0f;
    switch (mUnk14C4) {
    case 0:
        limit = 0.7f;
        break;
    case 1:
        limit = 0.4f;
        break;
    default:
        limit = 0.0f;
        break;
    }
    if (rate <= limit && limit < oldRate) {
        mUnk14C8 = 1;
        mUnk14C4++;
    }
    if (IsDropSkill(info.mSkill) && info.mUnk40 == 1 && mActionMode == 10) {
        fn_802CC39C();
    }
    if (IsUnkI()) {
        fn_802CC708();
    }
}

void Em208Queen::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mRadius = mUnk5B0;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mPosition.y += mUnk5B0;
    mDamageSpheres.push_back(sphere);
    sphere.mPosition = mModel.GetNodeMatrix("head")->GetTranslation();
    sphere.mRadius = 15.0f;
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em208Queen::UpdateDamageSphere() {
    if (!mDamageSpheres.empty()) {
        mDamageSpheres[0].mPosition = mColliCapsule.mShape.mStart;
        mDamageSpheres[0].mRadius = mColliCapsule.mShape.mRadius;
        mDamageSpheres[1].mPosition = mModel.GetNodeMatrix("head")->GetTranslation();
    }
}

void Em208Queen::UpdateCollision() {
    mUnk614.mRadius = mUnk5B0;
    atn::Vector3 offset(0.0f, 0.0f, -10.0f);
    offset.Transform(atn::EulerMatrix(mRotation));
    mUnk614.mCenter = mPosition + mUnk5A4 + offset;
    mUnk614.mCenter.y += mUnk614.mRadius;
    atn::Vector3 start;
    atn::Vector3 end;
    const atn::Matrix3x4* left = mModel.GetNodeMatrix("leftleg");
    const atn::Matrix3x4* right = mModel.GetNodeMatrix("rightleg");
    start = (left->GetTranslation() + right->GetTranslation()) * 0.5f;
    end = mModel.GetNodeMatrix("neck")->GetTranslation();
    mColliCapsule.Set(start, end, 2.0f * mUnk614.mRadius);
    mColliCapsule.SetEnable(0);
}

void Em208Queen::ControlMotion() {
    if (mCtrlMode == 6 && (mUnk560 == 4 || mUnk560 == 22 || mUnk560 == 23 || mUnk560 == 59 || mUnk560 == 63 ||
                           mUnk560 == 39)) {
        return;
    }
    if (mUnk570 < 0.01f) {
        mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
    } else {
        if (mModel.GetMotionNo(0) == 0x20 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotionFrame(0, 0.0f);
        }
        mModel.SetMotion(0, 0x20, 0.0f, 1, 0, 0.1f, 1);
        if (mActionMode == 15) {
            mModel.SetMotionSpeed(0, 3.5f);
        } else {
            mModel.SetMotionSpeed(0, 1.5f);
        }
    }
}

void Em208Queen::fn_802C9880() {
    float speed = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 7) {
        mPointMove.Update();
        atn::Vector3 move = mPointMove.mUnk58;
        if (mActionMode == 15) {
            rate *= 3.5f;
            speed = move.GetLength();
        } else {
            rate *= 1.5f;
            if ((mUnk14B0->mPosition - mPosition).GetLength() < 35.0f) {
                speed = 0.0f;
            } else {
                speed = move.GetLength();
            }
        }
        if (speed > 0.0001f) {
            rotation = atn::GetRotationFromDirection(move.GetNormalize());
        } else {
            rotation = mRotation;
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(speed, rotation, mMoveSpeed * rate, 0);
}

void Em208Queen::fn_802C9BF8() {
    CharaTask* chara = mUnk14B0;
    atn::Vector3 target = chara->mPosition;
    atn::Vector3 direction = target - mPosition;
    float distance = direction.GetLength();
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    if (mUnk14C8 != 0) {
        atn::swprintf(text, lbl_8087F1E4->GetText(120), mUnk60->mName);
        BattleTask::instance_->AddLogMessage(text);
        if (mUnk14C4 == 1) {
            atn::swprintf(text, lbl_8087F1E4->GetText(121), mUnk60->mName);
            BattleTask::instance_->AddLogMessage(text);
        } else {
            atn::swprintf(text, lbl_8087F1E4->GetText(122), mUnk60->mName);
            BattleTask::instance_->AddLogMessage(text);
        }
        StartRoar();
        mUnk14C8 = 0;
        return;
    }
    if (mUnk14B0 != 0) {
        atn::Vector3 rotation = atn::GetRotationFromDirection(direction.GetNormalize());
        float angle = atn::NormalizeDegree(atn::RadToDeg(rotation.y - mRotation.y));  // not used by the game
        if (mUnk14C0 == 0) {
            bool jump = true;
            if (mUnk1528 >= mUnk152C) {
                jump = false;
                mUnk1528 = 0;
            }
            if (distance < 35.0f || 100.0f < distance) {
                jump = false;
            }
            if (jump) {
                atn::swprintf(text, lbl_8087F1E4->GetText(123), mUnk60->mName);
                BattleTask::instance_->AddLogMessage(text);
                fn_802CC19C(0, atn::Vector3(0.0f, 0.0f, 0.0f));
                mUnk1528++;
                mNowHungryRate -= mHungryJump;
            } else {
                float rate = mStatus.mHP / mStatus.mBaseParam.mMaxHP;
                if (rate < 0.4f) {
                    mUnk150C = 2;
                } else if (rate < 0.7f) {
                    mUnk150C = 2;
                } else {
                    mUnk150C = 1;
                }
                atn::swprintf(text, lbl_8087F1E4->GetText(124), mUnk60->mName);
                BattleTask::instance_->AddLogMessage(text);
                fn_802CC4C8(6, 0);
                mNowHungryRate -= mHungryTackle;
            }
        } else if (mUnk14C0 == 1) {
            if (mNowHungryRate >= 1.0f) {
                mUnk14C0 = 0;
                atn::swprintf(text, lbl_8087F1E4->GetText(125), mUnk60->mName);
                BattleTask::instance_->AddLogMessage(text);
            }
            if (mUnk14BC > 45 && distance < 35.0f) {
                atn::swprintf(text, lbl_8087F1E4->GetText(126), mUnk60->mName);
                BattleTask::instance_->AddLogMessage(text);
                StartCatch();
            }
        }
    }
}

void Em208Queen::fn_802CA490() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        if (mNowHungryRate <= 0.0f) {
            mUnk14C0 = 1;
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            atn::swprintf(text, lbl_8087F1E4->GetText(127), mUnk60->mName);
            BattleTask::instance_->AddLogMessage(text);
        }
        SetAction(6);
        return;
    }
    if (mModel.GetMotionFrame(0) > 36.0f && mModel.GetMotionFrame(0) <= 56.0f) {
        if (mUnk153C != 0) {
            atn::Vector3 move = mUnk1530;
            move.y += Config::instance_->GetGravity();
            atn::ColliEntry entry;
            atn::Sphere sphere = fn_80176548(mPosition);
            lbl_8087EE98->FindSphereHit(&entry, sphere.mCenter, move, sphere.mRadius, 0x20000000, &mColliCapsule, 0);
            mPosition = entry.mPosition;
            mPosition -= mUnk5A4;
            mPosition.y -= sphere.mRadius;
        } else {
            mPosition += mUnk1530;
        }
    }
    if (mModel.GetMotionFrame(0) >= 56.0f && mModel.GetMotionFrame(0) <= 59.0f) {
        const db::Skill* skill = db::GetSkill(1660);
        atn::Vector3 position = mPosition;  // not used by the game
        BattleTask::Order()->Explode(this, skill, mUnk590, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
    if (mModel.GetMotionFrame(0) >= 59.0f && mModel.GetMotionFrame(0) <= 65.0f) {
        const db::Skill* skill = db::GetSkill(1660);
        atn::Vector3 position = mModel.GetNodeMatrix("rightfoot")->GetTranslation();  // not used by the game
        BattleTask::Order()->Explode(this, skill, mUnk590, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
    if (mModel.GetMotionFrame(0) >= 36.0f && mModel.GetMotionFrame(0) <= 56.0f) {
        atn::Vector3 position = mModel.GetNodeMatrix("center_chara")->GetTranslation();
        fn_802CC834(position, 100, 50.0f, 2.0f * (float)M_PI);
    }
    if (mDebugDisp != 0) {
        const db::Skill* skill = db::GetSkill(1660);
        atn::DrawHelper::instance_->DrawLineSphere(mPosition, skill->mEffect.mRadius, 0.0f, 0xFFFF0000);
    }
}

void Em208Queen::fn_802CA8C0() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        if (mUnk14D0 == 0 && mUnk14D8 == 0) {
            SetAction(6);
        } else {
            mNowHungryRate += 0.3f;
            ResetAction();
            mActionMode = 10;
            SetControlMode(3);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x146, 0.0f, 1, 0, 0.1f, 1);
        }
        return;
    }
    if (mUnk14BC == 47) {
        CalcBaseMatrix();
        mUnk14D0 = 0;
        mUnk14D4 = 0;
        mUnk14D8 = 0;
        atn::Vector3 center = mPosition + atn::Vector3(0.0f, 15.0f, 40.0f) * atn::RotMatrix('y', mRotation.y);
        float charaDistance = 1e16f;
        bool found = false;
        for (PlayerTask* player = PlayerManager::instance_->GetCharaTop(); player != 0; player = player->GetNext()) {
            if (player->IsUnkD()) {
                if (player->fn_80155D70()) {
                    found = true;
                } else {
                    float distance = (player->mPosition - center).GetSquareLength();
                    if (distance < 35.0f * 35.0f) {
                        distance *= 1.25f;
                        if (distance < charaDistance) {
                            mUnk14D0 = player;
                            charaDistance = distance;
                        }
                    }
                }
            }
        }
        for (EnemyTask* enemy = EnemyManager::instance_->GetCharaTop(); enemy != 0; enemy = enemy->GetNext()) {
            if (enemy->IsUnkD()) {
                float distance = (enemy->mPosition - center).GetSquareLength();
                if (distance < 35.0f * 35.0f && distance < charaDistance) {
                    mUnk14D0 = enemy;
                    charaDistance = distance;
                }
            }
        }
        float gimmickDistance = 1e16f;
        for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
            if (gimmick->mKind == 7 && gimmick->mState == 1) {
                float distance = (gimmick->mPosition - center).GetSquareLengthXZ();
                if (distance < 35.0f * 35.0f && distance < gimmickDistance) {
                    mUnk14D8 = gimmick;
                    gimmickDistance = distance;
                }
            }
        }
        if (mUnk14D8 != 0 && (gimmickDistance < charaDistance || found)) {
            mUnk14D0 = 0;
            atn::Vector3 position = mPosition + sCatchOffset * atn::RotMatrix('y', mRotation.y);
            position.y -= 10.0f;
            gmk::ScriptParam param;
            param.mState = 6;
            param.mUnk14 = position;
            param.mUnk10 = PlayerManager::instance_->GetCharaTop();
            param.mUnk04 = 118;
            mUnk14D8->ScriptTrigger(&param);
        } else if (mUnk14D0 != 0) {
            atn::Vector3 position = mPosition + sCatchOffset * atn::RotMatrix('y', mRotation.y);
            mUnk14D0->mActionMode = 0;
            if (mUnk14D0->mType == 0) {
                mUnk14D0->fn_8015B808(position, 148);
            } else {
                mUnk14D0->fn_8015B808(position, 222);
            }
            if (mUnk14D0->mUnk1208 != 0) {
                mUnk14D4 = 1;
            }
        }
        fn_802CC834(center, 100, 30.0f, 2.0f * (float)M_PI);
    }
    if (mDebugDisp != 0) {
        atn::Vector3 center = mPosition + atn::Vector3(0.0f, 15.0f, 40.0f) * atn::RotMatrix('y', mRotation.y);
        atn::DrawHelper::instance_->DrawLineSphere(center, 35.0f, 0.0f, 0xFFFF0000);
    }
}

void Em208Queen::fn_802CAFB8() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        SetAction(6);
        return;
    }
    if (mUnk14BC == 5 && mUnk14D0 != 0) {
        if (mUnk14D0->mType == 2) {
            Battle::ApplyResult result;
            result.mAmount = -mUnk14D0->mStatus.mHP * 0.2f;
            result.mKind = 1;
            atn::Vector3 position = GetDamageSphere(0)->mPosition;
            position += atn::Vector3(0.0f, 15.0f, 0.0f);
            mStatus.ApplyDamage(result.mAmount, 0, 0);
            BattleTask::instance_->PopupDamage(result, position, this, mUnk14D0, 0, 0);
            BattleTask::instance_->fn_80105BD8(&mUnk14D0->mModel);
            mUnk14D0->StopModelEfp(1);
            mUnk14D0->SetDead();
            mUnk14D0->mUnk12A6_80 = 1;
            mUnk14D0->Deactivate();
            mNowHungryRate += 1.0f;
        }
        mNowHungryRate = MIN(mNowHungryRate, 1.0f);
        mUnk14D0 = 0;
    }
}

void Em208Queen::fn_802CB1CC() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        SetAction(6);
        return;
    }
    if (mUnk14BC == 5) {
        if (mUnk14D0 != 0) {
            if (mUnk14D0->mType != 2 && mUnk14D0->mUnk1208 == 0) {
                mUnk14D0->fn_8015BAF0(&mUnk14DC, 300);
                mNowHungryRate += 0.5f;
            }
            mNowHungryRate = MIN(mNowHungryRate, 1.0f);
        }
    } else if (mUnk14BC == 26) {
        if (mUnk14D0 != 0) {
            atn::Vector3 direction(1.0f, -3.0f, 1.0f);
            direction.Normalize();
            direction *= 20.0f;
            direction.Transform(atn::RotMatrix('y', mRotation.y));
            atn::Vector3 start = mPosition;
            start.y += 3.0f;
            atn::Vector3 end = mUnk14D0->mPosition;
            end.y += 3.0f;
            atn::ColliEntry entry;
            if (lbl_8087EE98->FindSegmentHit(&entry, start, end, 0x80000000, 0, 0) && (entry.mOwner->GetFlags() & 4) == 4) {
                entry.mPosition += entry.mUnk28;
                mUnk14D0->mPosition = entry.mPosition;
            }
            mUnk14D0->SetDead();
            mUnk14D0->StartKnockdown(direction, -1, 0);
            mUnk14D0 = 0;
        }
    }
}

void Em208Queen::fn_802CB43C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        SetAction(6);
        return;
    }
    if (mUnk14BC == 5) {
        if (mUnk14D0 != 0) {
            atn::Vector3 offset(0.0f, 0.0f, 3.0f);
            offset.Transform(atn::RotMatrix('y', mRotation.y));
            mUnk14D0->fn_8015BDD8(&mUnk14DC, offset);
            mNowHungryRate += 0.5f;
            CharaStatus& status = mUnk14D0->mStatus;
            int hp = status.mHP;
            int damage = GetBiteDamage(hp, status.mBaseParam.mMaxHP) < 0 ? 0 : GetBiteDamage(hp, status.mBaseParam.mMaxHP);
            status.ApplyDamage(damage, 0, 0);
            atn::Vector3 position = mUnk14D0->GetDamageSphere(0)->mPosition;
            position += atn::Vector3(0.0f, 15.0f, 10.0f) * atn::RotMatrix('y', mUnk14D0->mRotation.y);
            Battle::ApplyResult result;
            result.mKind = 1;
            result.mAmount = damage;
            BattleTask::instance_->PopupDamage(result, position, this, mUnk14D0, 0, 0);
        }
        mNowHungryRate = MIN(mNowHungryRate, 1.0f);
    } else if (mUnk14BC == 12) {
        mUnk14D0 = 0;
    }
}

void Em208Queen::fn_802CB74C() {
    if (mUnk14B8 == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14B8 = 1;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x14B, 0.0f, 1, 0, 0.1f, 1);
        }
    } else if (mUnk14B8 == 1) {
        if (mUnk14BC >= 180) {
            mUnk14B8 = 2;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x14C, 0.0f, 0, 0, 0.1f, 1);
            BattleTask::instance_->fn_80107A68(&mModel);
        }
    } else if (mUnk14B8 == 2) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            SetAction(6);
        }
    }
}

void Em208Queen::fn_802CB8A0() {
    atn::Vector3 rotation = mRotation;
    atn::Vector3 move = mUnk151C - mPosition;
    float speed = move.GetLength();
    float rate = 3.5f;
    if (speed > 0.0001f) {
        rotation = atn::GetRotationFromDirection(move.GetNormalize());
    } else {
        rotation = mRotation;
    }
    fn_8013CB68(speed, rotation, mMoveSpeed * rate, 0);
    if (mUnk570 > 0.05f) {
        const db::Skill* skill = db::GetSkill(1662);
        BattleTask::Order()->Explode(this, skill, mUnk590, mPosition, mRotation, 0.0f, 0, 60, -1, -1, 1.0f);
    }
    fn_802CC834(mPosition, 100, 35.0f, 2.0f * (float)M_PI);
    atn::Vector3 diff = mPosition - mUnk151C;
    if (diff.GetSquareLength() < 35.0f * 35.0f) {
        if (--mUnk150C <= 0) {
            if (mNowHungryRate <= 0.0f) {
                mUnk14C0 = 1;
                wchar_t text[256];
                memset(text, 0, sizeof(text));
                atn::swprintf(text, lbl_8087F1E4->GetText(127), mUnk60->mName);
                BattleTask::instance_->AddLogMessage(text);
                for (PlayerTask* player = PlayerManager::instance_->GetCharaTop(); player != 0; player = player->GetNext()) {
                    BattleTask::instance_->fn_801031D0(this, player, 1);
                }
            }
            switch (mUnk1518) {
            case 6:
                SetAction(6);
                return;
            case 7:
                fn_802CC19C(0, atn::Vector3(0.0f, 0.0f, 0.0f));
                return;
            case 9:
                StartCatch();
                return;
            case 8:
                StartRoar();
                return;
            }
        } else {
            fn_802CC4C8(6, 0);
        }
        mUnk1514 = 0;
    } else {
        atn::Vector3 start = mPosition;
        start.y += 10.0f;
        atn::Vector3 end = mUnk151C;
        end.y += 10.0f;
        atn::ColliEntry entry;
        if (lbl_8087EE98->FindSegmentHit(&entry, start, end, 0x20000000, 0, 0)) {
            mUnk14C0 = 1;
            fn_802CC19C(1, mUnk151C);
            mNowHungryRate -= mHungryJump;
        }
    }
}

void Em208Queen::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        if (mUnk1434 > 0) {
            mUnk1434--;
        } else {
            mColliCapsule.ClearFlags(1);
            mUnk12A6_80 = 1;
            Deactivate();
            fn_800EE360();
        }
    } else {
        mUnk1434 = 15;
    }
}

void Em208Queen::fn_802CC19C(int fixed, atn::Vector3 position) {
    ResetAction();
    mActionMode = 7;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 target = mUnk14B0->mPosition;
    if (fixed) {
        mUnk153C = 0;
        target = position;
    } else {
        mUnk153C = 1;
        atn::Vector3 offset = atn::Vector3(0.0f, 0.0f, 10.0f) * atn::RotMatrix('y', mUnk14B0->mRotation.y);
        target += offset;
        atn::Vector3 start = target;
        atn::Vector3 end = target;
        start.y += 10.0f;
        end.y -= 1000.0f;
        lbl_8087EE98->FindSegmentHitPosition(&target, start, end, 0x20000000, &mColliCapsule, 0);
    }
    mUnk1530 = (target - mPosition) / 20.0f;
}

void Em208Queen::fn_802CC39C() {
    ResetAction();
    mActionMode = 14;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x14A, 0.0f, 0, 0, 0.1f, 1);
    mNowHungryRate = 1.0f;
    if (mUnk14D0 != 0) {
        if (mUnk14D0->mCtrlMode == 6 && (mUnk14D0->mUnk560 == 113 || mUnk14D0->mUnk560 == 114)) {
            mUnk14D0->SetUnk574(atn::Vector3(0.0f, -0.1f, 0.0f));
            mUnk14D0->StartDropDown(atn::constant::VEC3_ZERO);
            mUnk14D0->fn_8015495C(0, 1, 1, 1);
        }
        mUnk14D0 = 0;
    }
    BattleTask::instance_->fn_801079C0(&mModel, &mModel);
}

inline int Em208Queen::SelectTacklePoint() const {
    int ids[TACKLE_POINT_COUNT];
    int count = 0;
    for (int i = 0; i < TACKLE_POINT_COUNT; i++) {
        int id = sTacklePoints[i];
        const gs::WarpPoint* point = GameTask::instance_->GetScene()->FindPoint(id);
        if (point != 0 && (point->mPosition - mPosition).GetSquareLength() > 170.0f * 170.0f) {
            ids[count++] = point->mId;
        }
    }
    return count > 0 ? ids[rand() % count] : -1;
}

void Em208Queen::fn_802CC4C8(int next, CharaTask* target) {
    ResetAction();
    mActionMode = 15;
    SetControlMode(3);
    mUnk1518 = next;
    if (target != 0) {
        mUnk1510 = -1;
        mUnk151C = target->mPosition;
        return;
    }
    mUnk1510 = SelectTacklePoint();
    mUnk1514 = 0;
    const gs::WarpPoint* point = GameTask::instance_->GetScene()->FindPoint(mUnk1510);
    if (point == 0) {
        SetAction(6);
    } else {
        mUnk151C = point->mPosition;
    }
}

void Em208Queen::fn_802CC708() {
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
    StopModelEfp(1);
    if (mUnk14D0 != 0) {
        mUnk14D0->SetUnk574(atn::Vector3(0.0f, -0.1f, 0.0f));
        mUnk14D0->StartDropDown(atn::constant::VEC3_ZERO);
        mUnk14D0->fn_8015495C(0, 1, 1, 1);
        mUnk14D0 = 0;
    }
    AddDefeatExp();
}

void Em208Queen::fn_802CC834(atn::Vector3 position, int damage, float distance, float angle) {
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (gimmick->mKind == 1) {
            atn::Vector3 target = gimmick->Slot19();
            atn::Vector3 diff(target.x - mPosition.x, 0.0f, target.z - mPosition.z);
            float length = diff.GetLength();
            const atn::ColliSphere* colli = static_cast<const atn::ColliSphere*>(gimmick->Slot18());
            if (colli != 0) {
                length -= colli->GetRadius();
            }
            if (length <= distance) {
                diff.Normalize();
                atn::Vector3 front(0.0f, 0.0f, 1.0f);
                front.Transform(atn::RotMatrix('y', mRotation.y));
                front.y = 0.0f;
                if ((float)acos(diff.Dot(front)) <= angle * 0.5f) {
                    GimmickDamageParam param;
                    memset(&param, 0, sizeof(param));
                    param.mUnk00 = damage;
                    gimmick->Slot15(&param);
                }
            }
        }
    }
}

bool Em208Queen::fn_802CCA0C() const {
    return IsUnkD() && mActionMode == 10;
}

atn::Vector3 Em208Queen::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mDamageSpheres[0].mPosition;
        position.y = mPosition.y;
    } else {
        position = mDamageSpheres[0].mPosition;
    }
    return position;
}
