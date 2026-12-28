#include "Em101ElderZesyaSecond.h"

#include <float.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlMagic.h"
#include "db/CharaParam.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

static const char* const sBarrierSounds[] = {"SE_SP007_001", "SE_SP007_003"};

inline void Em101ElderZesyaSecond::ResetAction() {
    mUnk14D4 = 0;
    mActionTimer = 0;
    mHitId = BattleTask::instance_->GetHitId();
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
}

inline int Em101ElderZesyaSecond::CountNearPlayers(const atn::Vector3& position, float range) const {
    atn::Vector3 center(position);
    int count = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetCharaTop(); player != 0; player = player->GetNext()) {
        if ((player->mStatus.mCondition & 0x20) != 0x20) {
            if ((player->mPosition - center).GetSquareLength() < range * range) {
                count++;
            }
        }
    }
    return count;
}

Em101ElderZesyaSecond::Em101ElderZesyaSecond(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mCenterWarpPoint(0), mTarget(0), mUnk14D4(0), mActionTimer(0),
      mBarrierReady(0), mSkillIndex(0), mNearPlayerCount(0), mBarrierActive(0), mUnk15CC(1), mUnk15D0(1),
      mBarrierType(0), mDamagedCount(0), mBarrierBreakCount(0), mUnk15E4(0) {
    mBoss = 1;
    mWarpCount = 0;
    mWarpCountDist = 1e16f;
    mWarpPoint.clear();
    Event::String path("database/chara/special/");
    Event::String name("db_em101_03_00.csv");
    atn::Csv csv(point->mUserData, strlen(point->mUserData));
    do {
        const char* cell = csv.GetNextCell();
        if (cell == 0 || strcmp(cell, "") == 0) {
            break;
        }
        if (strncmp(cell, "db_name=", 8) == 0) {
            name = cell + 8;
        }
    } while (csv.NextLine());
    Event::String fileName(path + name);
    mParamFile.LoadRequest(fileName.c_str());
    mCm00200Efp.LoadRequest("cm002_00.efp");
    mSk026aEfp.LoadRequest("ef_sk026a.efp");
    mBs007aEfp.LoadRequest("ef_bs007a.efp");
    mBs066eEfp.LoadRequest("ef_bs066e.efp");
    mBs067aEfp.LoadRequest("ef_bs067a.efp");
    mBs067bEfp.LoadRequest("ef_bs067b.efp");
    mUi002bEfp.LoadRequest("ef_ui002b.efp");
    mEfp.reset(new (MEMORY_TAG_1, "", "", 0) atn::EfpFile);
    mEfp->LoadRequest("ef_bu013.efp");
    mSkillIds[0] = 1510;
    mSkillIds[1] = 1514;
    mUnk12AA_08 = 1;
    mUnk12AB_20 = 1;
}

Em101ElderZesyaSecond::~Em101ElderZesyaSecond() {}

bool Em101ElderZesyaSecond::Query() {
    if (!IsLoading() && (mGimmick == 0 || mGimmick->IsQueriedTask()) && !mParamFile.IsLoading() &&
        !mCm00200Efp.IsLoading() && !mBs066eEfp.IsLoading() && !mBs067aEfp.IsLoading() && !mBs067bEfp.IsLoading() &&
        !mUi002bEfp.IsLoading() && !mBs007aEfp.IsLoading()) {
        if (mParamFile.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mScene != 0) {
            atn::Csv csv(mParamFile.GetBuffer(), mParamFile.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "warp_count") == 0) {
                    mWarpCount = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "warp_count_dist") == 0) {
                    mWarpCountDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "warp_point") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const gs::WarpPoint* point = GameTask::instance_->mScene->FindPoint(id);
                        if (point != 0) {
                            mWarpPoint.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "center_warp_point") == 0) {
                    mCenterWarpPoint = GameTask::instance_->mScene->FindPoint(::atoi(csv.GetNextCell()));
                }
            } while (csv.NextLine());
        }
        mStatus.mImmuneCondition |= 0x141;
        mStatus.mImmuneCondition |= 0x10000;
        mStatus.mImmuneCondition |= 0x21C;
        mStatus.mImmuneCondition |= 0x80C000;
        mStatus.mImmuneCondition |= 0x3000000;
        atn::Sphere shape;
        shape.mRadius = 20.0f;
        shape.mCenter = atn::Vector3(0.0f, -10000.0f, 0.0f);
        mBarrierSphere.SetShape(shape);
        mBarrierSphere.SetFlags(3);
        mBarrierSphere.SetOwner(this);
        mBarrierSphere.SetAttribute(0x80);
        if (mGimmick != 0) {
            mGimmick->SetTaskPause(0);
            mGimmick->FreezeTask();
        }
        return true;
    }
    return false;
}

inline atn::Color Em101ElderZesyaSecond::GetBarrierColor() const {
    return mBarrierType == 0 ? atn::Color(0.0f, 1.0f, 0.35f, 1.0f) : atn::Color(1.0f, 0.3f, 0.0f, 1.0f);
}

inline void Em101ElderZesyaSecond::PlayBarrierEfp() {
    atn::EffectManager::GetInstance()->PlayEfp(mBs067aEfp, &mModel, 0, atn::constant::VEC3_ZERO, atn::constant::VEC3_ZERO, 1.0f,
                                               GetBarrierColor(), -1, -1, 1);
}

inline void Em101ElderZesyaSecond::ControlBarrier() {
    float frame = mModel.GetMotionFrame(0);
    if (fabsf(frame - 24.0f) < FLT_EPSILON) {
        mBarrierActive = 1;
        mUnk1558 = 0;
        atn::EffectManager::instance_->mDirector.mKind = 2;
        atn::eff::nbEffGroup(this, 1001);
        PlayBarrierEfp();
        atn::EffectManager::instance_->mDirector.mKind = 0;
        atn::SE::Play(sBarrierSounds[0], mPosition, 1.0f, 0, -1);
        int flag = mBarrierType == 0 ? 233 : 234;
        if (GameTask::instance_->GetLocalFlag(flag) == 0) {
            GameTask::instance_->SetLocalFlag(flag, 1);
        }
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        const wchar_t* format = gGameTextList->GetText(82);
        atn::swprintf(text, format, mIdTable->mName);
        BattleTask::instance_->AddLogMessage(text);
    } else if (frame >= mModel.GetMotionEndFrame(0)) {
        mChantFrame = 0.0f;
        ResetAction();
        mActionMode = 0;
        SetControlMode(3);
    }
}

inline void Em101ElderZesyaSecond::UpdateMagicFlag() {
    if (mCtrlModeSub == 30 && mControl && static_cast<chr::ControlMagic*>(mControl.get())->IsMagicStarted() &&
        GameTask::instance_->GetLocalFlag(236) == 0) {
        GameTask::instance_->SetLocalFlag(236, 1);
    }
}

void Em101ElderZesyaSecond::LoopExecute() {
    mTarget = mAIData.mTarget;
    if (mTarget == 0) {
        mAIData.mTarget = mTarget = PlayerManager::instance_->GetCharaTop();
    }
    mActionTimer++;
    if (mActionMode != 10 && mActionMode != 11) {
        mNearPlayerCount += CountNearPlayers(mPosition, mWarpCountDist);
    }
    if (mDamagedCount > 2 || GameTask::instance_->GetLocalFlag(232) == 1) {
        mBarrierReady = 1;
    }
    if (mAIData.mBattleMode == 0 || mTarget == 0) {
        SetControlMode(3);
    } else {
        switch (mActionMode) {
            case 2:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mUnk12A4_02 = 1;
                    mColliCapsule.ClearFlags(1);
                    mDeadDone = 1;
                    Deactivate();
                    fn_800EE360();
                }
                break;
            case 7:
                UpdateCharge();
                break;
            case 8:
                UpdateExplosion();
                break;
            case 10:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    AppearAtOtherPoint();
                }
                break;
            case 11:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    if (mBarrierReady == 1 && mBarrierActive == 0) {
                        ResetAction();
                        mActionMode = 9;
                        SetControlMode(3);
                        mModel.mActiveSetNum = 1;
                        mModel.mMotionSets[0].mWeight = 1.0f;
                        mModel.SetMotionSpeed(0, 1.0f);
                        mModel.SetMotion(0, 0x6A, 0.0f, 0, 0, 0.1f, 1);
                    } else {
                        ResetAction();
                        mActionMode = 0;
                        SetControlMode(3);
                    }
                }
                break;
            case 9:
                ControlBarrier();
                break;
            default:
                if (mCtrlMode == 6) {
                    UpdateMagicFlag();
                } else {
                    SetControlMode(3);
                }
                UpdateMove();
                if (mCtrlMode != 6) {
                    if (mNearPlayerCount >= mWarpCount) {
                        mNearPlayerCount = 0;
                        ResetAction();
                        mActionMode = 10;
                        SetControlMode(3);
                        mModel.mActiveSetNum = 1;
                        mModel.mMotionSets[0].mWeight = 1.0f;
                        mModel.SetMotionSpeed(0, 1.0f);
                        mModel.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
                        atn::eff::nbEffGroup(this, 0x65);
                        atn::EffectManager::instance_->PlayEfp(mBs007aEfp, &mModel, 1.0f);
                    } else if (mTarget != 0) {
                        int index = 1;
                        SkillEffectManager* manager = SkillEffectManager::instance_;
                        if (manager->HasEffect(db::GetSkill(mSkillIds[1]), this)) {
                            index = 0;
                        }
                        StartSkillCharge(index);
                    }
                }
                break;
        }
    }
    fn_8014C540();
    Update();
    for (PlayerTask* player = PlayerManager::instance_->GetCharaTop(); player != 0; player = player->GetNext()) {
        if (player->mType != 0 && player->IsUnkD()) {
            BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(player);
            if (hate != 0) {
                int index = hate->GetCharaIndex(this);
                if (index >= 0) {
                    hate->mHateRate[index] = 100.0f;
                }
            }
        }
    }
    atn::Sphere shape;
    shape.mRadius = 20.0f;
    if (mBarrierActive != 0) {
        shape.mCenter = mModel.GetNodeMatrix("spine")->GetTranslation();
    } else {
        shape.mCenter = atn::Vector3(0.0f, -10000.0f, 0.0f);
    }
    mBarrierSphere.SetShape(shape);
}

void Em101ElderZesyaSecond::Draw() {
    DrawRegister();
}

void Em101ElderZesyaSecond::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 10 || mActionMode == 11) {
        info.mIsPopupShown = 1;
        info.mEffectKind = 2;
        info.mResult.mAmount = 0;
        info.mIsHateAdded = 0;
    } else if (mBarrierActive != 0) {
        if (info.mAttacker != 0 && info.mSkill != 0) {
            bool broken = false;
            if (mBarrierType == 0 && info.mSkill->mAttributes[3] > 0.0f) {
                broken = true;
            }
            if (mBarrierType == 1 && info.mSkill->mAttributes[0] > 0.0f) {
                broken = true;
            }
            if (broken) {
                if (mUnk15D0 != 0) {
                    if (GameTask::instance_->GetLocalFlag(230) == 0) {
                        GameTask::instance_->SetLocalFlag(230, 1);
                    }
                    mUnk15D0 = 0;
                }
                StartBarrierBreak();
                return;
            }
        }
        if (mUnk15CC != 0) {
            GameTask::instance_->SetLocalFlag(231, 1);
            mUnk15CC = 0;
        }
        info.mResult.mKind = 1;
        info.mIsPopupShown = 1;
        info.mEffectKind = 1;
        info.mResult.mAmount = 0;
        info.mIsHateAdded = 0;
        if (info.mAttacker != 0 && info.mKind == 0 && info.mAttacker->mCtrlMode == 6 &&
            (info.mAttacker->mCtrlModeSub == 4 || info.mAttacker->mCtrlModeSub == 5)) {
            info.mAttacker->StartGuarded(0);
        }
    } else {
        if (info.mAttacker != 0 && info.mAttacker->mType != 0) {
            info.mForce *= 0.0f;
        }
        ApplyDamage(info);
        DamagedSub(info);
    }
}

void Em101ElderZesyaSecond::DamagedSub(AttackInfo& info) {
    mDamagedCount++;
    if (mCtrlMode == 6) {
        if (mCtrlModeSub == 22 || mCtrlModeSub == 23) {
            if (mCtrlModeSub == 23) {
                StartDamageReaction(mPushVelocity, -1);
            }
            mActionMode = 0;
            ResetAction();
            mNearPlayerCount = mWarpCount;
        }
        if (mCtrlModeSub == 30 && info.mAttacker != 0 && info.mAttacker->mType == 0) {
            StartDamageReaction(info.mDirection * 2.0f, -1);
        }
    }
    if ((mStatus.mCondition & 0x20) == 0x20) {
        if (GameTask::instance_->GetLocalFlag(38) > 0 && info.mAttacker != 0 && info.mAttacker->mType == 0) {
            ClearConditionEffect();
            fn_80178A6C();
            fn_8015495C(0, 1, 1, 1);
            fn_8016DA4C();
            mActionMode = 2;
            mModel.mActiveSetNum = 1;
            mModel.mMotionSets[0].mWeight = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
            AddDefeatExp();
        } else {
            mStatus.ClearCondition(0x20);
            mStatus.mHP = 1.0f;
            StartDamageReaction(info.mDirection * 2.0f, -1);
        }
    }
}

void Em101ElderZesyaSecond::UpdateMove() {
    atn::Vector3 direction(mRotation);
    float power = 0.0f;
    float speed = 1.0f;
    atn::Vector3 target(mTarget->GetPosition());
    atn::Vector3 distance = target - mPosition;
    distance.GetLength();
    if (mCtrlMode == 7) {
        mPointMove.Update();
        atn::Vector3 move(mPointMove.mMoveVector);
        power = move.GetLength();
        if (power > 0.0001f) {
            direction = atn::GetRotationFromDirection(move.GetNormalize());
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(power, direction, mMoveSpeed * speed, 1);
}

void Em101ElderZesyaSecond::UpdateCharge() {
    bool isEnd = false;
    mSkill = db::GetSkill(mSkillIds[mSkillIndex]);
    mChantTime = mSkill->mCastTime;
    if (mChantFrame < mSkill->mCastTime) {
        mChantFrame += 1.0f;
        if (mChantFrame == mSkill->mCastTime) {
            isEnd = true;
        }
    } else {
        isEnd = true;
    }
    float maxHeight = 12.0f;
    if (mPosition.y - mRiseStartPosition.y < maxHeight) {
        mPosition.y += 0.08f;
    }
    if (isEnd) {
        mChantFrame = 0.0f;
        mSkillTarget = mTarget;
        mSkillPlace.mTarget = mTarget->mPosition;
        if (mSkillIndex == 0) {
            ResetAction();
            mActionMode = 8;
            SetControlMode(3);
            mModel.mActiveSetNum = 1;
            mModel.mMotionSets[0].mWeight = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x6B, 0.0f, 0, 0, 0.1f, 1);
        } else {
            ResetAction();
            mActionMode = 0;
            SetControlMode(3);
            if (mCenterWarpPoint != 0) {
                mSkillPlace.mTarget = mCenterWarpPoint->mPosition;
                StartMagic(1, 1.0f);
            } else {
                StartMagic(0, 1.0f);
            }
        }
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
    }
}

void Em101ElderZesyaSecond::UpdateExplosion() {
    mSkill = db::GetSkill(mSkillIds[mSkillIndex]);
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        atn::EffectManager::instance_->GroupClear(this, 1000, 1);
        mChantFrame = 0.0f;
        ResetAction();
        mActionMode = 0;
        SetControlMode(3);
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMagicEnd(this));
    } else if (fabsf(mModel.GetMotionFrame(0) - 12.0f) < FLT_EPSILON) {
        mExplodePosition = mTarget->mPosition;
        atn::Vector3 start = mExplodePosition + atn::Vector3(0.0f, 1.0f, 0.0f);
        atn::Vector3 end = mExplodePosition + atn::Vector3(0.0f, -100.0f, 0.0f);
        atn::ColliEntry entry;
        if (gColliList->FindSegmentHit(&entry, start, end, 0x80000000, 0, 0)) {
            mExplodePosition = entry.mPosition;
        }
        mExplodePosition += atn::Vector3(0.0f, 0.0f, 1.0f);
        atn::eff::nbEffGroup(this, 1000);
        atn::EffectManager::instance_->PlayEfp(mBs066eEfp, mExplodePosition, mRotation, 1.0f);
        atn::SE::Play("SE_SP016_001_2", 1.0f, 0, -1);
    } else if (fabsf(mModel.GetMotionFrame(0) - 62.0f) < FLT_EPSILON) {
        wchar_t text[256];
                    memset(text, 0, sizeof(text));
        atn::swprintf(text, gGameTextList->GetText(81), mIdTable->mName);
        BattleTask::instance_->AddLogMessage(text);
        BattleTask::instance_->Explode(this, mSkill, mHitId, mExplodePosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em101ElderZesyaSecond::StartSkillCharge(int index) {
    ResetAction();
    mActionMode = 7;
    SetControlMode(6);
    mCtrlModeSub = 29;
    mSkillIndex = index;
    mSkill = db::GetSkill(mSkillIds[index]);
    mRiseStartPosition = mPosition;
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
    mChantFrame = 0.0f;
    atn::eff::nbEffGroup(this, 0);
    if (mSkillIndex == 0) {
        atn::EffectManager::instance_->PlayEfp(mSk026aEfp, &mModel, 1.0f);
    } else {
        atn::EffectManager::instance_->PlayEfp(mCm00200Efp, &mModel, 1.0f);
    }
}

void Em101ElderZesyaSecond::AppearAtOtherPoint() {
    ResetAction();
    mActionMode = 11;
    SetControlMode(3);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
    SelectFarPoint(mWarpPosition, mWarpRotationY);
    atn::ColliEntry entry;
    mPosition = mWarpPosition;
    atn::Vector3 end = atn::Vector3(0.0f, -100.0f, 0.0f) + mWarpPosition;
    if (gColliList->FindSegmentHit(&entry, mWarpPosition, end, 0x80000000, &mColliCapsule, 0)) {
        mPosition = entry.mPosition;
    }
    mRotation.y = mWarpRotationY;
    atn::eff::nbEffGroup(this, 0x65);
    atn::EffectManager::instance_->PlayEfp(mBs007aEfp, &mModel, 1.0f);
}

void Em101ElderZesyaSecond::StartBarrierBreak() {
    mBarrierActive = 0;
    atn::EffectManager::instance_->GroupClear(this, 1001, 0);
    atn::EffectManager::instance_->GroupClear(this, 1002, 0);
    atn::eff::nbEffGroup(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUi002bEfp, &mModel, 1.0f);
    atn::SE::Play(sBarrierSounds[1], mPosition, 1.0f, 0, -1);
    GameTask::instance_->SetShake(5, 1.0f, 2.0f);
    mBarrierBreakCount++;
    if (mBarrierBreakCount < 2) {
        mBarrierType = 0;
    } else if (mBarrierBreakCount < 4) {
        mBarrierType = 1;
    } else {
        mBarrierType = (mBarrierType + 1) % 2;
    }
}

int Em101ElderZesyaSecond::SelectFarPoint(atn::Vector3& position, float& angle) {
    if (mWarpPoint.size() == 0) {
        return 0;
    }
    for (unsigned int i = 0; i < mWarpPoint.size() - 1; i++) {
        for (unsigned int j = mWarpPoint.size() - 1; j > i; j--) {
            float a = (mWarpPoint[j]->mPosition - mPosition).GetSquareLength();
            unsigned int previous = j - 1;
            float b = (mWarpPoint[previous]->mPosition - mPosition).GetSquareLength();
            if (a > b) {
                std::swap(mWarpPoint[j], mWarpPoint[previous]);
            }
        }
    }
    int count = mWarpPoint.size() > 3 ? 3 : mWarpPoint.size();
    int index = rand() % count;
    position = mWarpPoint[index]->mPosition;
    angle = mWarpPoint[index]->mRotationY;
    return 1;
}

int Em101ElderZesyaSecond::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& position,
                                             const atn::Vector3& direction) const {
    if (mBarrierActive != 0 && skill != 0) {
        bool broken = false;
        if (mBarrierType == 0 && skill->mAttributes[3] > 0.0f) {
            broken = true;
        }
        if (mBarrierType == 1 && skill->mAttributes[0] > 0.0f) {
            broken = true;
        }
        if (!broken) {
            return 4;
        }
    }
    return 0;
}
