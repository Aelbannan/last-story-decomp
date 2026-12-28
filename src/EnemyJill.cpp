#include "EnemyJill.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "ApplySkill.h"
#include "BattleTask.h"
#include "GameMessageWindow.h"
#include "GameTextMessageWindow.h"
#include "GameTask.h"
#include "GameTextMessageWindow.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Keyboard.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "chr/ControlAttack.h"
#include "chr/ControlBase.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

EnemyJill::EnemyJill(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14B8(0),
      mActionTimer(0),
      mCameraActive(0),
      mNormalAttack(0),
      mGuardCounter(0),
      mHighJumpAttack(0),
      mSonicBoom(0),
      mEventDamageSkill(0),
      mEventPlayIndex(-1),
      mLastEventStarted(0),
      mWaitFrame(40),
      mAttackChanceFrame(9.0f),
      mAttackBonusRate(0.3f),
      mGuardBonusRate(0.0f),
      mAttackHit(0),
      mAttackHitTimer(0),
      mUnk1598(0),
      mUnk159C(0),
      mAttackWaitTimer(0),
      mUnk15A4(0),
      mLastAttackMode(6),
      mStopTalking(0),
      mDebugDisp(0),
      mDebugLog(0),
      mAttackTest(0),
      mCurrentColMat(0),
      mDamagedCount(0),
      mUnk17C0(0),
      mStartWithHighJump(1) {
    mBoss = 1;
    mParamFile.VFunc01("database/chara/special/db_enemy_jill.csv");
    atn::MindowsFolder* folder = mMindows.CreateFolder("EnemyJill");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddBool("DebugLog", &mDebugLog, 0, 0);
    folder->AddInt("WaitFrame", &mWaitFrame, 0, 1000000, 1, 0, 0);
    folder->AddFloat("AttackChanceFrame", &mAttackChanceFrame, 0.0f, 100000.0f, 1.0f, 0, 0);
    folder->AddFloat("AttackBonusRate", &mAttackBonusRate, 0.0f, 100000.0f, 1.0f, 0, 0);
    folder->AddInt("AttackTest", &mAttackTest, -1, 100, 1, 0, 0);
    folder->AddFloat("GuardBonusRate", &mGuardBonusRate, 0.0f, 100000.0f, 1.0f, 0, 0);
    folder->AddBool("StopTalking", &mStopTalking, 0, 0);
    folder->AddInt("ActionMode", &mActionMode, 0, 100000, 1, 0, 0);
    folder->AddVector3("Pos", &mPosition, -1000.0f, 1000.0f, 1.0f, 0, 0);
    folder->AddInt("EventPlayIndex", &mEventPlayIndex, 0, 100, 1, 0, 0);
    folder->AddFloat("HP", &mStatus.mHP, 0.0f, 100000.0f, 1.0f, 0, 0);
    mVoiceQueue.clear();
    mRecentVoices.clear();
    mVoice.clear();
    mEv114Efp.LoadRequest("ef_ev114.efp");
    mEv107a01Eff.LoadRequest("/effect/ef_ev107a_01.eff");
}

bool EnemyJill::Query() {
    if (!IsLoading() && !mParamFile.IsLoading() && !mEv114Efp.IsLoading() && !mEv107a01Eff.IsLoading()) {
        mActionMode = 6;
        mColMat[0] = atn::RenderConfig::Order()->GetColorMatrix();
        mCurrentColMat = &mColMat[0];
        fn_8032E3DC();
        mStatus.mImmuneCondition |= 0x140;
        mStatus.mImmuneCondition |= 0x10000;
        mStatus.mImmuneCondition |= 0x11;
        mStatus.mImmuneCondition |= 0x400000;
        mStatus.mImmuneCondition |= 0x4000;
        return true;
    }
    return false;
}

void EnemyJill::fn_8032E3DC() {
    atn::Csv csv(mParamFile.GetBuffer(), mParamFile.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';' || cell[0] == '\0') {
            continue;
        }
        if (strcmp(cell, "NormalAttack") == 0) {
            mNormalAttack = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "GuardCounter") == 0) {
            mGuardCounter = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "SonicBoom") == 0) {
            mSonicBoom = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "HighJumpAttack") == 0) {
            mHighJumpAttack = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "ChaosAttackSkill") == 0) {
            mChaosAttackSkill = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "AbsorbHPSkill") == 0) {
            mAbsorbHPSkill = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "EventDamageSkillID") == 0) {
            mEventDamageSkill = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "WaitFrame") == 0) {
            mWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackChanceFrame") == 0) {
            mAttackChanceFrame = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "AttackBonusRate") == 0) {
            mAttackBonusRate = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "GuardBonusRate") == 0) {
            mGuardBonusRate = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "Event") == 0) {
            EventParam event;
            event.mStartFlag = atoi(csv.GetNextCell());
            event.mMissFlag = atoi(csv.GetNextCell());
            event.mHpRate = atn::atof(csv.GetNextCell());
            event.mColMatIndex = atoi(csv.GetNextCell());
            mEvent.push_back(event);
        } else if (strcmp(cell, "Voice") == 0) {
            if (mVoice.size() < 5) {
                Event::String voice(csv.GetNextCell());
                mVoice.push_back(voice);
            }
        } else if (strcmp(cell, "ColMat") == 0) {
            int index = atoi(csv.GetNextCell());
            if (index < 4) {
                mColMat[index].mEnabled = 1;
                mColMat[index].mRow[0].x = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[0].y = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[0].z = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[1].x = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[1].y = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[1].z = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[2].x = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[2].y = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[2].z = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[3].x = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[3].y = atn::atof(csv.GetNextCell());
                mColMat[index].mRow[3].z = atn::atof(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

inline void EnemyJill::EndCamera(GameCamera* camera) {
    if (mCameraActive) {
        camera->fn_8026616C(0);
        camera->fn_8032ECA0()->End();
        camera->fn_80266174(0);
        mCameraActive = 0;
    }
}

void EnemyJill::LoopExecute() {
    if (mLastEventStarted == 0) {
        if (mCtrlMode == 2) {
            SetControlMode(3);
        }
        if (mAttackHit) {
            mAttackHitTimer--;
            if (mAttackHitTimer < 0) {
                mAttackHit = 0;
                mAttackHitTimer = 0;
            }
        } else {
            mAttackHitTimer = 0;
        }
        if (mAIData.mUnkC0 != 0) {
            mActionTimer++;
            mAttackWaitTimer++;
            fn_8032F6A8();
            if (mAIData.mTarget == 0) {
                mAIData.mTarget = PlayerManager::Order()->GetLeader();
            }
            if (fn_8032F608()) {
                fn_80332F78();
            }
            if (mEventPlayIndex >= 0) {
                const EventParam& event = mEvent[mEventPlayIndex];
                if (GameTask::Order()->GetLocalFlag(event.mStartFlag) != 1) {
                    if (GameTask::Order()->GetLocalFlag(event.mMissFlag) == 1) {
                        mColMatIndex = event.mColMatIndex;
                        fn_803333BC();
                        mUnk1598 = 1;
                    } else {
                        mStatus.mHP = mStatus.mBaseParam.mMaxHP * (0.05f + event.mHpRate);
                        if (mEventDamageSkill != 0) {
                            BattleTask::Order()->Explode(
                                this, mEventDamageSkill, BattleTask::Order()->GetHitId(),
                                mAIData.mTarget->GetPosition() + mAIData.mTarget->GetFront(), GetDirection(), 0.0f,
                                0, 30, -1, -1, 1.0f);
                        }
                    }
                    mEventPlayIndex = -1;
                }
            }
            if (mActionMode != 9) {
                GameCamera* camera = &GameTask::Order()->GetCamera();
                if (mCameraActive) {
                    camera->fn_8026616C(0);
                    camera->fn_8032ECA0()->End();
                    camera->fn_80266174(0);
                    mCameraActive = 0;
                }
            }
            switch (mActionMode) {
                case 7:
                    fn_8032FFF8();
                    break;
                case 8:
                    fn_80330218();
                    break;
                case 9:
                    fn_80330D74();
                    break;
                case 11:
                    fn_80331094();
                    break;
                case 12:
                    fn_8033135C();
                    break;
                case 14:
                    fn_803317F4();
                    break;
                case 15:
                    fn_80331DAC();
                    break;
                case 16:
                    fn_803323A0();
                    break;
                case 17:
                    fn_8033250C();
                    break;
                case 18:
                    fn_80331898();
                    break;
                default:
                    fn_8032FDE8();
                    fn_8032EF38();
                    break;
            }
        }
        ControlAction();
        fn_8014C540();
        Update();
        if (fn_8032FBF4()) {
            fn_8032FD30();
        }
        if (mDebugLog && atn::Keyboard::Order()->Press(atn::Keyboard::PORT_0, 'C')) {
            fn_80332BE0();
        }
    }
}

void EnemyJill::Draw() {
    EnemyTask::Draw();
}

int EnemyJill::GetOverrideAttackBonus(int a, const CharaTask* b) const {
    int result = 0;
    switch (a) {
        case 0:
            if (rand() % 1001 / 1000.0f < mAttackBonusRate) {
                result = 2;
            }
            break;
        case 1:
            if (rand() % 1001 / 1000.0f < mGuardBonusRate) {
                result = 3;
            }
            break;
    }
    return result;
}

inline void EnemyJill::SetAction(int mode) {
    mUnk14B8 = 0;
    mActionTimer = 0;
    mHitId = BattleTask::instance_->GetHitId();
    mRestHitNum = 1;
    mHitCount = 0;
    if (mActionMode != 6 && mActionMode != 7 && mActionMode != 14) {
        mLastAttackMode = mActionMode;
    }
    mActionMode = mode;
}

void EnemyJill::Damaged(AttackInfo& info, int a) {
    switch (mActionMode) {
        case 20:
        case 15:
        case 18:
            info.mUnk10 *= 0.0f;
            break;
        case 12:
            if (mModel.GetMotionFrame(0) < 10.0f) {
                info.mUnk10 *= 0.0f;
            }
            break;
    }
    EnemyTask::Damaged(info, a);
    mAttackHit = 0;
    mDamagedCount++;
    if (mCtrlMode == 6 && (mCtrlModeSub == 0x16 || mCtrlModeSub == 0x17 || mCtrlModeSub == 0x14)) {
        fn_80332628();
    }
}

void EnemyJill::SetDead() {
    mStatus.ClearCondition(32);
}

void EnemyJill::fn_8032EF38() {
    if (mCtrlMode == 3) {
        if (mAIData.mTarget != 0) {
            if (mStartWithHighJump) {
                if (mAttackWaitTimer >= mWaitFrame) {
                    fn_80332B44();
                    mStartWithHighJump = 0;
                }
            } else if (!fn_8032F0EC()) {
                SetAction(7);
                MoveToChara(mAIData.mTarget, 30.0f, 0);
            }
        } else {
            fn_80332628();
        }
    }
}

bool EnemyJill::fn_8032F0EC() {
    float distance = (mAIData.mTarget->GetPosition() - mPosition).GetLength();
    if (distance < 30.0f) {
        if (mAttackWaitTimer >= mWaitFrame) {
            if (mUnk1598) {
                mUnk1598 = 0;
                fn_80333024();
            } else if (rand() % 4 == 0) {
                fn_80332BE0();
            } else {
                fn_803326C0();
            }
        } else {
            if (mActionMode != 6) {
                fn_80332628();
            }
            return true;
        }
    } else if (distance > 80.0f && fn_8032F204() && mLastAttackMode != 9) {
        fn_80332B44();
    }
    return mActionMode != 6;
}

bool EnemyJill::fn_8032F204() {
    if (mAIData.mTarget == 0) {
        return false;
    }
    bool result = false;
    atn::Vector3 difference = mAIData.mTarget->mPosition - mPosition;
    if (difference.GetLength() > 45.0f) {
        atn::Vector3 start = mPosition;
        atn::Vector3 end = mAIData.mTarget->mPosition;
        start.y += 10.0f;
        end.y += 10.0f;
        if (!atn::ColliList::GetInstance()->FindSegmentHit(0, start, end, GetColliMask() | 0x80000000, 0, 0)) {
            result = true;
        }
    }
    return result;
}

bool EnemyJill::fn_8032F314() {
    if (mAIData.mTarget == 0) {
        return false;
    }
    bool result = false;
    atn::ColliEntry entry;
    float angle = rand() % 1001 / 1000.0f * (2 * (float)M_PI) + -(float)M_PI;
    atn::Vector3 toTarget = mAIData.mTarget->GetPosition() - mPosition;
    if (toTarget.GetSquareLength() < 0.0001f) {
        toTarget.x = 0.0f;
        toTarget.y = 0.0f;
        toTarget.z = 1.0f;
    } else {
        toTarget.Normalize();
    }
    for (unsigned int i = 0; i < 8; i++) {
        atn::Vector3 direction(0.0f, 0.0f, 1.0f);
        direction.Transform(atn::RotMatrix('y', (float)M_PI / 4 * i + angle));
        if (direction.Dot(toTarget) > 0.8660254f) {
            continue;
        }
        atn::Vector3 start = mPosition;
        atn::Vector3 end = mPosition + direction * 50.0f;
        start.y += 10.0f;
        end.y += 10.0f;
        if (!atn::ColliList::GetInstance()->FindSegmentHit(&entry, start, end, GetColliMask() | 0x80000000, 0, 0)) {
            mBackStepPosition = end;
            mBackStepPosition.y -= 10.0f;
            result = true;
            break;
        }
    }
    return result;
}

// Angle between two angles, the short way round.
float EnemyJill::LerpAngle(float from, float to, float rate) {
    float difference = to - from;
    if (difference > (float)M_PI) {
        return rate * (difference - 2 * (float)M_PI) + from;
    } else if (difference < -(float)M_PI) {
        return rate * (2 * (float)M_PI + difference) + from;
    }
    return rate * difference + from;
}

void EnemyJill::TurnToTarget(float rate) {
    if (mAIData.mTarget == 0) {
        return;
    }
    atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
    if (!(fabsf(direction.GetSquareLength()) < FLT_EPSILON)) {
        direction.Normalize();
    }
    float target = atn::GetRotationFromDirection(direction).y;
    float angle = LerpAngle(mRotation.y, target, rate);
    // The game computes this and does not use it. That it is in degrees follows from the constant order.
    float step = atn::RadToDeg(atn::NormalizeAngle(angle - mRotation.y));
    mRotation.y = angle;
    atn::NormalizeAngle(mRotation.y);
}

bool EnemyJill::fn_8032F608() {
    float distance = (mAIData.mTarget->mPosition - mPosition).GetLength();
    if (mCtrlMode == 6) {
        return false;
    }
    if (mAIData.mTarget != 0 && mAIData.mTarget->IsUnkI()) {
        return true;
    }
    return false;
}

void EnemyJill::fn_8032F6A8() {
    if (mVoiceQueue.empty()) {
        fn_8032F828();
    }
    bool play = true;
    if (mStopTalking) {
        play = false;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 != 0) {
        play = false;
    }
    if (GameUI::instance_ != 0) {
        if (GameUI::instance_->mMessageWindow != 0 && !GameUI::instance_->mMessageWindow->IsClosed()) {
            play = false;
        }
        if (GameUI::instance_->mTextMessageWindow != 0 && GameUI::instance_->mTextMessageWindow->mUnk50 != 0) {
            play = false;
        }
    }
    if (play && (mVoiceHandle.GetCore() == 0 || !mVoiceHandle.IsAttachedSound())) {
        mVoiceHandle = GameVoice::instance_->fn_803EA09C(this, mVoice[mVoiceQueue[0]].c_str(), 0, 1, 0, 1.0f);
        mVoiceQueue.pop_front();
    }
}

inline void EnemyJill::AddVoice(int voice) {
    mVoiceQueue.push_back(voice);
    if (mRecentVoices.full()) {
        mRecentVoices.pop_front();
    }
    mRecentVoices.push_back(voice);
}

void EnemyJill::fn_8032F828() {
    float rates[5];
    for (int i = 0; i < 5; i++) {
        rates[i] = 1.0f;
    }
    if (mRecentVoices.empty()) {
        for (int i = 0; i < 5; i++) {
            rates[i] *= 0.2f;
        }
    } else {
        float scale = 0.7f;
        for (int i = 0; i < mRecentVoices.size(); i++) {
            rates[mRecentVoices[i]] *= scale;
            scale *= 0.8f;
        }
        rates[mRecentVoices.back()] *= 0.001f;
    }
    int i;
    for (i = 0; i < 5; i++) {
        if (rand() % 1001 / 1000.0f < rates[i]) {
            AddVoice(i);
            break;
        }
    }
    if (i == 5) {
        int best = 0;
        for (int j = 0; j < 5; j++) {
            if (j != best && rates[j] > rates[best]) {
                best = j;
            }
        }
        AddVoice(best);
    }
}

bool EnemyJill::fn_8032FBF4() {
    if (mEventPlayIndex >= 0) {
        return false;
    }
    if (mAIData.mTarget == 0) {
        return false;
    }
    if (mAIData.mTarget->mCtrlMode != 6 || !mAIData.mTarget->IsAttackingFrame()) {
        return false;
    }
    if (mAIData.mTarget->mSkill == 0) {
        return false;
    }
    float rate = mStatus.mHP / mStatus.mBaseParam.mMaxHP;
    for (int i = mEvent.size() - 1; i >= 0; i--) {
        if (GameTask::instance_->GetLocalFlag(mEvent[i].mStartFlag) == 0 && rate <= mEvent[i].mHpRate) {
            return true;
        }
    }
    return false;
}

void EnemyJill::fn_8032FD30() {
    for (unsigned int i = 0; i < mEvent.size(); i++) {
        const EventParam& event = mEvent[i];
        if (GameTask::instance_->GetLocalFlag(event.mStartFlag) == 0) {
            GameTask::instance_->SetLocalFlag(event.mStartFlag, 1);
            mEventPlayIndex = i;
            mVoiceHandle.Stop(20, 0);
            mVoiceQueue.clear();
            if (mEventPlayIndex + 1 == mEvent.size()) {
                mLastEventStarted = 1;
            }
            break;
        }
    }
}

void EnemyJill::fn_8032FDE8() {
    switch (mCtrlMode) {
        case 6:
            if (mCtrlModeSub == 10) {
                SetAction(8);
                mIsMultiAttack = 0;
                mIsAttackNext = 0;
                mUnk59F = 1;
                SetSkill(mGuardCounter);
                static_cast<chr::ControlGuardCounter*>(mControl.get())->SetUnk1C(1);
            } else if (mCtrlModeSub == 0x27) {
                mActionTimer = 0;
            }
            break;
        case 7:
            SetControlMode(3);
            break;
        default:
            if (mAttackHit == 0) {
                mGuard = 1;
            }
            mLookTarget = mAIData.mTarget;
            SetControlMode(3);
            if (mDamagedCount > 5 && (mStatus.mCondition & 0x1000000) != 0x1000000) {
                if (rand() % 3 < 2 && fn_8032F314()) {
                    mAttackWaitTimer = 0;
                    SetAction(11);
                    mGuard = 0;
                    StartBackStep(mBackStepPosition, 0);
                } else {
                    mAttackWaitTimer = mAttackWaitTimer > mWaitFrame + 1 ? mAttackWaitTimer : mWaitFrame + 1;
                    mUnk17C0 = 1;
                }
                mDamagedCount = 0;
            }
            break;
    }
}

void EnemyJill::fn_8032FFF8() {
    if (mCtrlMode == 7) {
        if (mAIData.mTarget->IsUnkI()) {
            fn_80332628();
        }
        if (mPointMove.mUnk2C != 0) {
            if (!fn_8032F0EC()) {
                fn_80332628();
            }
        } else if (mActionTimer > 120) {
            fn_80332628();
        }
    } else {
        fn_80332628();
    }
}

// The player avoids an attack that has hit for a while.
inline void EnemyJill::SetAttackHit() {
    PlayerTask* player = PlayerManager::instance_->GetCharaTop();
    if (player != 0 && player->mGuard) {
        mAttackHit = 1;
        mAttackHitTimer = 30;
    } else {
        mAttackHit = 0;
    }
}

inline void EnemyJill::StartNormalAttack() {
    TurnToTarget(1.0f);
    int kind = fn_80041A28(0, this, mAIData.mTarget);
    if (mUnk17C0 && mAIData.mTarget->fn_8016ADF4(this)) {
        kind = 5;
    }
    mUnk17C0 = 0;
    if (kind == 2) {
        fn_8015783C(mNormalAttack, mAIData.mTarget->mPosition, 3.0f);
    } else if (kind == 5) {
        fn_8015802C(mNormalAttack, mAIData.mTarget);
    } else {
        fn_801562A0(mNormalAttack, mAIData.mTarget->mPosition, 0, 3.0f, 0, 0, 0);
    }
}

void EnemyJill::fn_80330218() {
    switch (mCtrlMode) {
        case 6:
            if (!fn_80158BB4()) {
                if ((mCtrlModeSub == 4 || mCtrlModeSub == 9) &&
                    mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 6.0001f) {
                    mModel.SetMotionSpeed(0, 6.0f / (6.0f + mAttackChanceFrame));
                }
                if (BattleTask::instance_ != 0 && fn_80158CA4()) {
                    if (mControl && mControl->VFunc10() > mHitCount) {
                        mHitCount = mControl->VFunc10();
                        mRestHitNum = 1;
                        mHitId = BattleTask::instance_->GetHitId();
                    }
                    if (mRestHitNum != 0) {
                        CalcBaseMatrix();
                        int hit = BattleTask::instance_->Attack(0, 0, this, mSkill, mHitId, 0.0f, 30, mRestHitNum);
                        if (hit != 0) {
                            SetAttackHit();
                        }
                        if (mRestHitNum > 0) {
                            mRestHitNum -= hit;
                        }
                    }
                }
            } else {
                if (mCtrlModeSub == 4 || mCtrlModeSub == 9 || mCtrlModeSub == 10) {
                    SetControlMode(3);
                }
                fn_80332628();
            }
            break;
        case 7:
            if (mAIData.mTarget->IsUnkI()) {
                fn_80332628();
            }
            if (mPointMove.mUnk2C != 0) {
                StartNormalAttack();
            } else {
                atn::Vector3 difference = mAIData.mTarget->mPosition - mPosition;
                if (difference.GetLength() < 25.0f) {
                    StartNormalAttack();
                } else if (mActionTimer > 120) {
                    fn_80332628();
                }
            }
            break;
        default:
            fn_80332628();
            break;
    }
}

void EnemyJill::fn_80330D74() {
    GameTask* game = GameTask::instance_;
    GameCamera* camera = &game->mCamera;
    switch (mCtrlMode) {
        case 6:
            if (mCtrlModeSub == 13) {
                break;
            }
            if (mCtrlModeSub == 14) {
                atn::Vector3 position = mPosition;
                position.y += 15.0f;
                if (!mCameraActive) {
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
                    mCameraActive = 1;
                } else {
                    camera->mTarget = this;
                    camera->mAttention.mPosition = position;
                }
            } else {
                EndCamera(camera);
                fn_80332628();
            }
            break;
        case 7:
            break;
        default:
            fn_80332628();
            break;
    }
}

void EnemyJill::fn_80331094() {
    switch (mCtrlMode) {
        case 6:
            if (mCtrlModeSub != 2) {
                fn_80332628();
                mActionTimer = mWaitFrame / 2;
            }
            break;
        case 7:
            break;
        default:
            if (rand() % 3 > 0 && fn_8032F204()) {
                fn_80332B44();
            } else {
                fn_80332628();
                mActionTimer = mWaitFrame / 2;
            }
            break;
    }
}

void EnemyJill::fn_8033135C() {
    atn::Vector3 move(0.0f, 0.0f, 5.0f / mModel.GetMotionEndFrame(0));
    move.Transform(atn::EulerMatrix(mRotation));
    mPosition += move;
    if (mCtrlMode == 6) {
        if (mCtrlModeSub == 0x16) {
            fn_80332628();
            return;
        }
        if (mModel.GetMotionFrame(0) >= 15.0f && mModel.GetMotionFrame(0) <= 20.0f) {
            BattleTask::instance_->Attack(0, 0, this, mChaosAttackSkill, mHitId, 0.0f, 10, mRestHitNum);
        } else if (mModel.GetMotionFrame(0) >= 27.0f && mModel.GetMotionFrame(0) <= 32.0f) {
            BattleTask::instance_->Attack(0, 0, this, mChaosAttackSkill, mHitId, 0.0f, 10, mRestHitNum);
        } else if (mModel.GetMotionFrame(0) >= 46.0f && mModel.GetMotionFrame(0) <= 51.0f) {
            if (BattleTask::instance_->Attack(0, 0, this, mNormalAttack, mHitId, 0.0f, 10, mRestHitNum)) {
                SetAttackHit();
            }
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_80332628();
        }
    } else {
        fn_80332628();
    }
}

void EnemyJill::fn_803317F4() {
    if (mCtrlMode != 6) {
        fn_80332628();
    }
}

void EnemyJill::fn_80331898() {
    if (mCtrlMode == 6) {
        if (mModel.GetMotionFrame(0) >= 10.0f) {
            atn::RenderConfig::ColorMatrix param = atn::RenderConfig::Order()->GetColorMatrix();
            param.mRow[0] = atn::Lerp(param.mRow[0], mColMat[mColMatIndex].mRow[0], 0.1f);
            param.mRow[1] = atn::Lerp(param.mRow[1], mColMat[mColMatIndex].mRow[1], 0.1f);
            param.mRow[2] = atn::Lerp(param.mRow[2], mColMat[mColMatIndex].mRow[2], 0.1f);
            param.mRow[3] = atn::Lerp(param.mRow[3], mColMat[mColMatIndex].mRow[3], 0.1f);
            atn::RenderConfig::Order()->SetColorMatrix(param);
        }
    } else {
        atn::EffectManager::instance_->GroupClear(this, 1000, 1);
        fn_80332628();
    }
}

inline void EnemyJill::StartAbsorb() {
    SetAction(16);
    mGuard = 0;
    StartOneMotion(0x143, 1, 0, -1.0f, -1.0f);
    atn::eff::nbEffGroup(this, 1000);
    atn::EffectManager::instance_->PlayEfp(mEv114Efp, &mModel, 1.0f);
}

inline void EnemyJill::EndAbsorb() {
    SetAction(17);
    mGuard = 0;
    StartOneMotion(0x144, 0, 0, -1.0f, -1.0f);
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
}

void EnemyJill::fn_80331DAC() {
    if (mCtrlMode == 6) {
        if (mCtrlModeSub != 0x27) {
            if (mAIData.mTarget->mCtrlMode != 6 || mAIData.mTarget->mCtrlModeSub != 0x82) {
                fn_80332628();
            } else {
                StartAbsorb();
            }
        } else if (fabsf(mModel.GetMotionFrame(0) - 20.0f) < FLT_EPSILON) {
            atn::Vector3 difference = mAIData.mTarget->GetPosition() - mPosition;
            atn::Vector3 rotation = atn::GetRotationFromDirection(difference.GetNormalize());
            float angle = atn::NormalizeDegree(atn::RadToDeg(rotation.y - mRotation.y));
            float distance = difference.GetLength();
            if (-25.0f < angle && angle < 25.0f && distance < 40.0f) {
                mAIData.mTarget->fn_8015C988(this, mAbsorbHPSkill);
            }
        }
    } else if (mAIData.mTarget->mCtrlMode != 6 || mAIData.mTarget->mCtrlModeSub != 0x82) {
        fn_80332628();
    } else {
        StartAbsorb();
    }
}

void EnemyJill::fn_803323A0() {
    if (mCtrlMode == 6) {
        if (mAIData.mTarget->mCtrlMode != 6 || mAIData.mTarget->mCtrlModeSub != 0x82) {
            EndAbsorb();
        }
    } else {
        EndAbsorb();
    }
}

void EnemyJill::fn_8033250C() {
    if (mCtrlMode == 6) {
        if (mCtrlModeSub != 0x27) {
            fn_80332628();
        }
    } else {
        fn_80332628();
    }
}

void EnemyJill::fn_80332628() {
    if (mActionMode != 6 && mActionMode != 7) {
        mAttackWaitTimer = 0;
    }
    SetAction(6);
}

void EnemyJill::fn_803326C0() {
    SetAction(8);
    if ((mAIData.mTarget->mPosition - mPosition).GetLength() < 25.0f) {
        mGuard = 0;
        StartNormalAttack();
    } else {
        MoveToChara(mAIData.mTarget, 30.0f, 0);
    }
}

void EnemyJill::fn_80332B44() {
    SetAction(9);
    mGuard = 0;
    StartCharge(mHighJumpAttack, 0, 0);
}

void EnemyJill::fn_80332BE0() {
    TurnToTarget(1.0f);
    SetAction(12);
    mGuard = 0;
    StartOneMotion(0x145, 0, 0, -1.0f, -1.0f);
}

void EnemyJill::fn_80332F78() {
    SetAction(14);
    mGuard = 0;
    StartOneMotion(0x140, 0, 0, -1.0f, -1.0f);
    mModel.SetMotionSpeed(0, 0.9f);
}

void EnemyJill::fn_80333024() {
    TurnToTarget(1.0f);
    SetAction(15);
    mGuard = 0;
    StartOneMotion(0x142, 0, 0, -1.0f, -1.0f);
}

void EnemyJill::fn_803333BC() {
    SetAction(18);
    mGuard = 0;
    StartOneMotion(0x140, 0, 0, -1.0f, -1.0f);
    atn::eff::nbEffGroup(this, 1000);
    atn::EffectManager::instance_->PlayEfp(mEv114Efp, &mModel, 1.0f);
}

