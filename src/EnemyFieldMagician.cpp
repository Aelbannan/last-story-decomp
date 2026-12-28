#include "EnemyFieldMagician.h"

#include <stdlib.h>
#include <string.h>

#include "AttackInfo.h"
#include "GameScene.h"
#include "GameTask.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"
#include "gs/ScenePoint.h"
#include "std/basic_string.h"

// 0x80749DA0; the name is descriptive.
static const char* const sFieldSounds[] = {"SE_SP007_001", "SE_SP007_002", "SE_SP007_003"};

// The shapes of the whole and of the weak field.
inline void EnemyFieldMagician::SetFieldColli(bool field, bool weak) {
    mFieldColli[0].SetFlag(1, field);
    mFieldColli[1].SetFlag(1, weak);
}

// Plays an effect of the field in front of the magician.
inline void EnemyFieldMagician::PlayFieldEfp(int index) {
    atn::Vector3 position = mPosition;
    position += GetFront() * 10.0f;
    position.y += 15.0f;
    atn::eff::nbEffGroup(mFieldEfps, 0);
    atn::EffectManager::instance_->PlayEfp(mFieldEfps[index], position, mRotation, 1.0f);
}

inline void EnemyFieldMagician::StopFieldSound() {
    if (atn::SoundManager::instance_ != 0) {
        atn::SoundManager::instance_->StopOwner(this, 15);
    }
}

inline void EnemyFieldMagician::StartLocalFlag(int flag) {
    if (flag >= 0 && GameTask::instance_->GetLocalFlag(flag) == 0) {
        GameTask::instance_->SetLocalFlag(flag, 1);
    }
}

EnemyFieldMagician::EnemyFieldMagician(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mFieldActive(0),
      mWeakFieldTimer(0),
      mUnk1610(0),
      mWarpPointIndex(0),
      mWarpAfterDamage(0),
      mSetPoint(point),
      mFieldWeakTime(90),
      mWarpPointLoop(0),
      mFieldExecuteLocalFlag(-1),
      mFieldWeakLocalFlag(-1),
      mFieldBreakLocalFlag(-1),
      mFieldUnuseLocalFlag(-1) {
    mUnk54C |= 0x2000000;
    mFieldEfps[0].LoadRequest("ef_sk051a.efp");
    mFieldEfps[1].LoadRequest("ef_sk051b.efp");
    mFieldEfps[2].LoadRequest("ef_sk051c.efp");
    mFieldEfps[3].LoadRequest("ef_sk051d.efp");
    mBs007aEfp.LoadRequest("ef_bs007a.efp");
    mFieldColli[0].LoadRequest("ef_col00n.hcb");
    mFieldColli[0].ClearFlags(1);
    mFieldColli[1].LoadRequest("ef_col01n.hcb");
    mFieldColli[1].ClearFlags(1);
    mModel.LoadMotion(319, "na000_skn00a_04.motion");
    mModel.LoadMotion(320, "na000_skn00b_04.motion");
    mBu040g01Eff.LoadRequest("ef_bu040g_01.eff");
    std::string path;
    const char* name = strstr(point->mUserData, "db_name=");
    if (name != 0) {
        path = name + 8;
        path = "/database/chara/special/" + path;
    }
    if (!path.empty()) {
        mParamFile.LoadRequest(path.c_str());
    }
}

bool EnemyFieldMagician::Query() {
    for (int i = 0; i < 4; i++) {
        if (mFieldEfps[i].IsLoading()) {
            return false;
        }
    }
    for (int i = 0; i < 2; i++) {
        if (mFieldColli[i].IsLoading()) {
            return false;
        }
    }
    if (mParamFile.IsLoading()) {
        return false;
    }
    if (mBs007aEfp.IsLoading() || mBu040g01Eff.IsLoading()) {
        return false;
    }
    if (EnemyTask::Query()) {
        ReadParameter();
        mStatus.mImmuneCondition |= 0x140;
        mStatus.mImmuneCondition |= 0x10000;
        mStatus.mImmuneCondition |= 5;
        mStatus.mImmuneCondition |= 0x400000;
        return true;
    }
    return false;
}

void EnemyFieldMagician::ReadParameter() {
    unsigned int size = mParamFile.GetSize();
    atn::Csv csv(mParamFile.GetBuffer(), size);
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] != '\0' && cell[0] != ';') {
            if (strcmp(cell, "FieldWeakTime") == 0) {
                mFieldWeakTime = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "WarpPoint") == 0) {
                for (unsigned int i = 0; i < 8; i++) {
                    int id = atoi(csv.GetNextCell());
                    if (id > 0) {
                        const gs::WarpPoint* point = GameTask::instance_->FindPoint(id);
                        if (point != 0) {
                            mWarpPoints.push_back(point);
                        }
                    }
                }
            } else if (strcmp(cell, "WarpPointLoop") == 0) {
                mWarpPointLoop = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "FieldExecuteLocalFlag") == 0) {
                mFieldExecuteLocalFlag = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "FieldWeakLocalFlag") == 0) {
                mFieldWeakLocalFlag = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "FieldBreakLocalFlag") == 0) {
                mFieldBreakLocalFlag = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "FieldUnuseLocalFlag") == 0) {
                mFieldUnuseLocalFlag = atoi(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

void EnemyFieldMagician::LoopExecute() {
    bool unuse = false;
    if (mFieldUnuseLocalFlag >= 0 && GameTask::instance_ != 0 &&
        GameTask::instance_->GetLocalFlag(mFieldUnuseLocalFlag) == 1) {
        unuse = true;
    }
    if (mCtrlMode == 7 || unuse) {
        if (mActionMode >= 6) {
            mActionMode = 0;
        }
        if (mFieldActive) {
            atn::EffectManager::instance_->GroupClear(mFieldEfps, 0, 0);
            StopFieldSound();
            SetFieldColli(false, false);
            mFieldActive = 0;
        }
        mWarpAfterDamage = 0;
    }
    switch (mActionMode) {
        case 6:
            UpdateFieldStart();
            Update();
            UpdateStatus();
            break;
        case 7:
            mUnk1610++;
            if (mUnk1610 >= 600) {
                GameTask::instance_->SetGlobalFlagOnce(247);
            }
            Update();
            UpdateStatus();
            break;
        case 8:
        case 9:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                if (mActionMode == 8) {
                    AppearAtNextPoint();
                } else {
                    mActionMode = 0;
                }
            }
            Update();
            UpdateStatus();
            break;
        default:
            if (!mFieldActive && mCtrlMode == 2 && mAIData.mBattleMode == 1 && !unuse) {
                if (mWarpAfterDamage) {
                    mActionMode = 8;
                    mModel.SetMotion(0, 490, 0.0f, 0, 0, 0.1f, 1);
                    mModel.mActiveSetNum = 1;
                    mModel.SetMotionSpeed(0, 1.0f);
                    mModel.SetMotionWeight(0, 1.0f);
                    atn::eff::nbEffGroup(&mBs007aEfp, 0);
                    atn::EffectManager::instance_->PlayEfp(mBs007aEfp, &mModel, atn::Vector3(0.0f, 0.0f, 0.0f),
                                                                  atn::Vector3(0.0f, 0.0f, 0.0f), 1.0f);
                    mWarpAfterDamage = 0;
                } else {
                    mActionMode = 6;
                    mModel.SetMotion(0, 319, 0.0f, 0, 0, 0.2f, 1);
                    mModel.mActiveSetNum = 1;
                    mModel.SetMotionWeight(0, 1.0f);
                    mModel.SetMotionSpeed(0, 1.0f);
                    mFieldActive = 0;
                }
                Update();
                UpdateStatus();
            } else {
                LoopExecuteChara();
            }
            break;
    }
    UpdateField();
}

void EnemyFieldMagician::UpdateField() {
    if (mFieldActive && mWeakFieldTimer > 0) {
        mWeakFieldTimer--;
        if (mWeakFieldTimer == 0) {
            SetFieldColli(true, false);
            atn::EffectManager::instance_->GroupClear(mFieldEfps, 0, 1);
            PlayFieldEfp(3);
            atn::SE::Play(sFieldSounds[0], mPosition, 1.0f, 0, -1);
            StopFieldSound();
        }
    }
    for (int i = 0; i < 2; i++) {
        if ((mFieldColli[i].GetFlags() & 1) == 1) {
            atn::Matrix3x4 matrix = mModel.mPose.mMtx;
            matrix.Translate(0.0f, 15.0f, 10.0f);
            mFieldColli[i].SetMatrix(matrix);
        }
    }
}

void EnemyFieldMagician::UpdateFieldStart() {
    mUnk1610 = 0;
    if (mModel.GetMotionFrame(0) > 5.0f && mModel.GetMotionFrame(0) < 20.0f) {
        mPosition.y += 1.5f * atn::RenderConfig::instance_->GetFrameStep();
    }
    if (!mFieldActive && mModel.GetMotionFrame(0) >= 20.0f) {
        SetFieldColli(true, false);
        PlayFieldEfp(0);
        atn::SE::Play(sFieldSounds[0], mPosition, 1.0f, 0, -1);
        StopFieldSound();
        mFieldActive = 1;
        mWeakFieldTimer = 0;
        StartLocalFlag(mFieldExecuteLocalFlag);
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mActionMode = 7;
        mModel.SetMotion(0, 320, 1.0f, 1, 0, 0.1f, 1);
        mModel.mActiveSetNum = 1;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotionWeight(0, 1.0f);
    }
}

void EnemyFieldMagician::AppearAtNextPoint() {
    mActionMode = 9;
    mModel.SetMotion(0, 490, 0.0f, 0, 0, 0.1f, 1);
    mModel.mActiveSetNum = 1;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotionWeight(0, 1.0f);
    if (mWarpPoints.empty()) {
        mPosition = mSetPoint->mPosition;
        mRotation.y = mSetPoint->mRotationY;
    } else {
        const gs::WarpPoint* point = mWarpPoints[mWarpPointIndex];
        mPosition = point->mPosition;
        mRotation.y = point->mRotationY;
        if (mWarpPointLoop) {
            mWarpPointIndex = (mWarpPointIndex + 1) % mWarpPoints.size();
        } else if (mWarpPointIndex + 1 < (int)mWarpPoints.size()) {
            mWarpPointIndex++;
        }
    }
    atn::eff::nbEffGroup(&mBs007aEfp, 0);
    atn::EffectManager::instance_->PlayEfp(mBs007aEfp, &mModel, 1.0f);
}

void EnemyFieldMagician::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 8 || mActionMode == 9) {
        info.mHitEffectType = -1;
        info.mResult.mKind = 3;
        info.mIsPopupShown = 0;
        info.mEffectKind = 2;
        return;
    }
    if (info.mSkill->mId >= 506 && info.mSkill->mId <= 508) {
        return;
    }
    if (mFieldActive && info.mAttacker != 0) {
        if (info.mKind == 0) {
            atn::Vector3 start = info.mAttacker->mPosition;
            atn::Vector3 end = mPosition;
            start.y += 10.0f;
            end.y += 10.0f;
            atn::ColliSegment segment;
            segment.mStart = start;
            segment.mEnd = end;
            atn::ColliEntry* entries = gColliList->GetEntries();
            if (mFieldColli[0].Collide2(entries, 0x100, &segment, 0, 0)) {
                CharaTask* attacker = info.mAttacker;
                if (attacker->mCtrlMode == 6) {
                    switch (attacker->mCtrlModeSub) {
                        case 4:
                        case 5:
                        case 9:
                            attacker->StartGuarded(0);
                            break;
                    }
                }
                info.mHitEffectType = -1;
                info.mResult.mKind = 3;
                info.mIsPopupShown = 0;
                info.mEffectKind = 2;
                atn::eff::nbEffGroup(0, 0);
                atn::EffectManager::instance_->PlayEx(&mBu040g01Eff, &entries[0].mContact, &mRotation, 1.0f);
                return;
            }
        } else if (info.mKind == 2) {
            atn::Vector3 direction = info.mDirection;
            direction.y = 0.0f;
            direction.Normalize();
            if (direction.Dot(-GetFront()) >= 0.0f) {
                bool weak = mWeakFieldTimer > 0;
                bool damage = false;
                if (info.mSkill->mType == 1 && info.mSkill->mAttributes[2] < 0.1f) {
                    SetFieldColli(false, true);
                    mWeakFieldTimer = mFieldWeakTime;
                    info.mIsPopupShown = 0;
                    atn::EffectManager::instance_->GroupClear(mFieldEfps, 0, 1);
                    PlayFieldEfp(1);
                    if (atn::SoundManager::instance_ != 0) {
                        atn::SoundManager::instance_->mNextOwner = this;
                        atn::SE::Play(sFieldSounds[1], mPosition, 1.0f, 0, -1);
                        atn::SoundManager::instance_->mNextOwner = 0;
                    }
                    StartLocalFlag(mFieldWeakLocalFlag);
                }
                if (weak && info.mSkill->mType == 0) {
                    damage = true;
                }
                if (!damage) {
                    return;
                }
            }
        }
    }
    ApplyDamage(info);
    DamagedSub(info);
}

void EnemyFieldMagician::DamagedSub(AttackInfo& info) {
    BattleCharaTask::DamagedSub(info);
    if (mFieldActive || mActionMode == 6) {
        if (mActionMode >= 6) {
            if (mActionMode == 7 && mCtrlMode == 6 && mCtrlModeSub == 22) {
                if (info.mForce.GetSquareLength() < 16.0f) {
                    if (info.mForce.GetSquareLength() < 0.00001f) {
                        info.mForce = -GetFront();
                    } else {
                        info.mForce.Normalize();
                    }
                    info.mForce *= 4.0f;
                }
                StartKnockdown(info.mForce, -1, 0);
            }
            mActionMode = 0;
        }
        if (mFieldActive) {
            atn::EffectManager::instance_->GroupClear(mFieldEfps, 0, 0);
            PlayFieldEfp(2);
            atn::SE::Play(sFieldSounds[2], mPosition, 1.0f, 0, -1);
            StopFieldSound();
            SetFieldColli(false, false);
            mFieldActive = 0;
            StartLocalFlag(mFieldBreakLocalFlag);
        }
    }
    mWarpAfterDamage = 1;
}

bool EnemyFieldMagician::IsEnableKyoro() const {
    return false;
}

