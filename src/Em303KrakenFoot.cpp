#include "Em303KrakenFoot.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Em302Kraken.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

inline void Em303KrakenFoot::ResetAction() {
    mUnk14B8 = 0;
    mActionTimer = 0;
    mHitId = BattleTask::instance_->GetHitId();
}

inline void Em303KrakenFoot::ChangeActionMode(int mode) {
    ResetAction();
    mActionMode = mode;
    SetControlMode(3);
}

inline void Em303KrakenFoot::StartMotion(int motionNo, float frame, int loop, int force) {
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, frame, loop, force, 0.1f, 1);
}

// Lets go of the caught character and moves it out of the wall between it and the foot.
inline void Em303KrakenFoot::ReleaseTarget() {
    if (mCaughtChara != 0) {
        mCaughtChara->SetAttachMatrix(0);
        atn::Vector3 end = mCaughtChara->mPosition;
        atn::Vector3 start = mPosition;
        start.y = end.y;
        atn::ColliEntry entry;
        if (lbl_8087EE98->FindSegmentHit(&entry, start, end, 0x80000000, 0, 0)) {
            entry.mPosition += entry.mNormal;
            mCaughtChara->mPosition = entry.mPosition;
        }
        mCaughtChara = 0;
    }
}

inline void Em303KrakenFoot::StartStagger() {
    ChangeActionMode(16);
    StartMotion(51, 0.0f, 0, 1);
    if (mCaughtChara != 0) {
        if (mCaughtChara->IsUnkD()) {
            mCaughtChara->StartRelease(-1);
        }
        ReleaseTarget();
    }
}

inline void Em303KrakenFoot::StartHoldEnd() {
    ChangeActionMode(10);
    StartMotion(330, 0.0f, 0, 1);
    ReleaseTarget();
}

Em303KrakenFoot::Em303KrakenFoot(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mActionTimer(0), mActionState(0), mYOffset(20.0f), mTarget(0),
      mCaughtChara(0), mSwingSkill(0), mPoundSkill(0), mHoldDamageInterval(0), mCatchDistance(0.0f), mBasePoint(0),
      mUnk14EC(0), mCatchNotifyFlagKind(-1), mCatchNotifyFlag(0), mKraken(0), mDebugDisp(0) {
    mStatus.mBaseParam.mFlags |= 0x200;
    char path[0x100];
    const char* name = strstr(point->mUserData, "db_name=");
    if (name != 0) {
        sprintf(path, "/database/chara/special/%s\0", name + 8);
    } else {
        sprintf(path, "/database/chara/special/db_em303_00_00.csv\0");
    }
    mParamFile.VFunc01(path);
    mBd006Efp.LoadRequest("/effect/ef_bd006.efp");
}

Em303KrakenFoot::~Em303KrakenFoot() {}

bool Em303KrakenFoot::fn_802E2328() const {
    if (IsUnkI()) {
        return true;
    }
    return mActionState != 1 && mActionState != 2;
}

float Em303KrakenFoot::fn_802E2360() {
    float shake = 0.0f;
    float rate = (60.0f - (PlayerManager::instance_->GetCharaTop()->mPosition - mPosition).GetLength()) / 60.0f;
    if (rate > 0.0f) {
        if (mActionMode == 2 && mModel.mMotionSets[0].mMotionNo == 47 && 10.0f < mModel.GetMotionFrame(0) &&
            mModel.GetMotionFrame(0) < 20.0f) {
            shake += 0.5f * rate;
        }
        if (mActionMode == 13 && mModel.GetMotionFrame(0) >= 25.0f && mModel.GetMotionFrame(0) <= 34.0f) {
            shake += 0.5f * rate;
        }
    }
    return shake;
}

void Em303KrakenFoot::fn_802E2468(Em302Kraken* kraken) {
    mKraken = kraken;
}

bool Em303KrakenFoot::Query() {
    if (IsLoading()) {
        return false;
    }
    if (mGimmick != 0 && !mGimmick->IsQueriedTask()) {
        return false;
    }
    if (mParamFile.IsLoading()) {
        return false;
    }
    if (mBd006Efp.IsLoading()) {
        return false;
    }
    atn::MindowsFolder* folder = mMindows.CreateFolder("Em303KrakenFoot");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    if (mGimmick != 0) {
        mGimmick->SetTaskPause(0);
        mGimmick->FreezeTask();
    }
    mStatus.mImmuneCondition |= 0x1C0;
    mStatus.mImmuneCondition |= 0x10000;
    mStatus.mImmuneCondition |= 0xC21D;
    mStatus.mImmuneCondition |= 0x3800000;
    unsigned int size = mParamFile.GetSize();
    fn_802E2640(mParamFile.GetBuffer(), size);
    mCatchPointMatrix = mModel.GetNodeMatrix("catch_point");
    mStatus.mBaseParam.mFlags |= 2;
    mUnk54C |= 0x200;
    mStatus.mBaseParam.mFlags |= 0x28;
    mPointMove.mMovePointType = 1;
    ChangeActionMode(0);
    return true;
}

void Em303KrakenFoot::fn_802E2640(const char* str, unsigned int len) {
    atn::Csv csv(str, len);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "SwingSkillId") == 0) {
            mSwingSkill = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "PoundSkillId") == 0) {
            mPoundSkill = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "HoldDamageInterval") == 0) {
            mHoldDamageInterval = ::atoi(csv.GetNextCell());
        } else if (strcmp(cell, "CatchDistance") == 0) {
            mCatchDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "YOffset") == 0) {
            mYOffset = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "BasePoint") == 0) {
            mBasePoint = GameTask::instance_->FindPoint(atn::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "CatchNotifyFlag") == 0) {
            mCatchNotifyFlagKind = csv.GetNextCell()[0] == 'G';
            mCatchNotifyFlag = ::atoi(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

void Em303KrakenFoot::LoopExecute() {
    fn_802E3604();
    mActionTimer++;
    if (mAIData.mUnkC0 == 0 || mTarget == 0) {
        SetControlMode(3);
    } else {
        switch (mActionMode) {
        case 7:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
                mActionState = 0;
            }
            break;
        case 8:
            fn_802E3EE8();
            break;
        case 9:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
            }
            break;
        case 11:
            fn_802E470C();
            break;
        case 10:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
            }
            break;
        case 12:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                if (mActionState == 0) {
                    fn_802E554C(10);
                } else {
                    ChangeActionMode(0);
                }
            } else if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 23.0f) {
                BattleTask::Order()->Attack(this, mSwingSkill, mHitId, 0.0f, 30, -1);
            }
            break;
        case 13:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
            } else if (mModel.GetMotionFrame(0) >= 24.0f && mModel.GetMotionFrame(0) <= 28.0f) {
                BattleTask::Order()->Attack(this, mPoundSkill, mHitId, 0.0f, 30, -1);
            }
            break;
        case 14:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
            } else if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 22.0f) {
                BattleTask::Order()->Attack(this, mPoundSkill, mHitId, 0.0f, 30, -1);
            }
            break;
        case 15:
            if (mCtrlMode != 6) {
                SetControlMode(3);
            }
            fn_802E37DC();
            if (mActionTimer >= mUnk14EC) {
                ChangeActionMode(0);
            }
            break;
        case 2:
            vfunc57();
            break;
        default:
            if (mCtrlMode != 6) {
                if (mCtrlMode == 7) {
                    if (mActionState == 1 && mTarget != mPointMove.mTarget) {
                        SetControlMode(3);
                    }
                } else {
                    switch (mActionState) {
                    case 1:
                        MoveToChara(mTarget, -1.0f, 0);
                        break;
                    case 3:
                        if (mBasePoint != 0) {
                            MoveToWarpPoint(mBasePoint->mId, 0);
                        }
                        break;
                    }
                }
            }
            fn_802E37DC();
            fn_802E3B24();
            break;
        }
    }
    mPosition.y = mYOffset;
    fn_8014C540();
    Update();
    MoveCollision();
}

void Em303KrakenFoot::MoveCollision() {
    atn::Vector3 position = mPosition;
    const atn::Matrix3x4* reference = mModel.GetNodeMatrix("reference");
    if (reference != 0) {
        position = reference->GetTranslation();
    }
    mColliSphere.mRadius = mCollisionRadius;
    mColliSphere.mCenter = position + mColliOffset;
    mColliSphere.mCenter.y += mColliSphere.mRadius;
    atn::Vector3 start = mColliSphere.mCenter;
    atn::Vector3 end = start;
    end.y += mCollisionHeight - 2.0f * mColliSphere.mRadius;
    mColliCapsule.Set(start, end, mColliSphere.mRadius);
}

void Em303KrakenFoot::Draw() {
    DrawRegister();
}

void Em303KrakenFoot::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 7 || mActionMode == 10) {
        return;
    }
    if (info.mUnk44 == 1 && info.mSkill != 0 && info.mSkill->mId != 507 && info.mSkill->mId != 508) {
        return;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em303KrakenFoot::DamagedSub(AttackInfo& info) {
    bool physical = false;
    if (info.mSkill->mType == 0) {
        physical = true;
    }
    if (IsUnkI()) {
        if (physical) {
            fn_802E55B0(1);
        } else {
            fn_802E55B0(2);
        }
    } else {
        StartStagger();
    }
}

void Em303KrakenFoot::UpdateDamageSphere() {
    mDamageSpheres.clear();
    DamageSphere sphere;
    sphere.mRadius = mCollisionRadius;
    sphere.mPosition = mPosition + mColliOffset;
    if (mStatus.mBaseParam.CheckParamFlag(0x40)) {
        sphere.mPosition.y -= sphere.mRadius;
    } else {
        sphere.mPosition.y += sphere.mRadius;
    }
    mDamageSpheres.push_back(sphere);
}

PlayerTask* Em303KrakenFoot::GetNearestPlayer() {
    float minLength = 1e16f;
    PlayerTask* result = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetCharaTop(); player != 0; player = player->GetNext()) {
        if (player->IsUnkD() && (player->mUnk54C & 0x2000) != 0x2000) {
            float length = (player->mPosition - mPosition).GetSquareLength();
            if (length < minLength) {
                result = player;
                minLength = length;
            }
        }
    }
    return result;
}

void Em303KrakenFoot::fn_802E3604() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mActionMode == 8 || mActionMode == 9 || mActionMode == 10 || mActionMode == 11) {
        mUnk1454 = 0;
    } else {
        PlayerTask* player = PlayerManager::instance_->GetCharaTop();
        if (player->mAttractHate && !(player->mCtrlMode == 6 && player->mCtrlModeSub == 17)) {
            mUnk1454 = 0;
            mTarget = player;
        } else if (mActionState == 0) {
            mUnk1454 = 0;
            mTarget = GetNearestPlayer();
        } else {
            mUnk1454 = 1;
            mTarget = mAIData.mTarget;
        }
    }
    mAIData.mTarget = mTarget;
}

void Em303KrakenFoot::fn_802E37DC() {
    float power = 0.0f;
    float speed = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 7) {
        mPointMove.Update();
        atn::Vector3 move = mPointMove.mUnk58;
        power = move.GetLength();
        if (power > 0.0001f) {
            rotation = atn::GetRotationFromDirection(move.GetNormalize());
        }
        if (mActionMode == 11) {
            atn::Vector3 diff = mKraken->mPosition - mPosition;
            diff.y = 0.0f;
            if (diff.GetLength() < 70.0f) {
                power = 0.0f;
                speed = 0.0f;
                rotation = mRotation;
            }
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(power, rotation, speed * mMoveSpeed, 0);
}

void Em303KrakenFoot::fn_802E3B24() {
    switch (mActionState) {
    case 0: {
        bool isFree = true;
        if (mKraken != 0) {
            const KrakenFootOrder* order = mKraken->fn_802DC8B0();
            if (order != 0) {
                if (order->mActionMode == 15) {
                    fn_802E554C(order->mTime);
                    mActionState = 0;
                } else {
                    mOrderedActionMode = order->mActionMode;
                    mActionState = 1;
                    isFree = false;
                }
            }
        }
        if (isFree && mActionTimer > 30) {
            atn::Vector3 diff = mTarget->GetPosition() - mPosition;
            diff.y = 0.0f;
            if (diff.GetLength() < 30.0f) {
                fn_802E4D6C();
            }
        }
        break;
    }
    case 1:
        if (mTarget != 0) {
            float distance = (mTarget->GetPosition() - mPosition).GetLength();
            switch (mOrderedActionMode) {
            case 12:
                if (distance < 60.0f) {
                    fn_802E4D6C();
                    mActionState = 2;
                }
                break;
            case 13:
                if (distance < 60.0f) {
                    fn_802E500C();
                    mActionState = 2;
                }
                break;
            case 14:
                if (distance < 60.0f) {
                    fn_802E52AC();
                    mActionState = 2;
                }
                break;
            case 8:
                if (distance < mCatchDistance) {
                    fn_802E3E38(mTarget);
                    mActionState = 2;
                }
                break;
            }
        }
        break;
    case 2:
        mActionState = 3;
        break;
    case 3:
        if (mBasePoint != 0) {
            atn::Vector3 diff = mBasePoint->mPosition - mPosition;
            diff.y = 0.0f;
            if (diff.GetLength() < 5.0f) {
                fn_802E554C(5);
                mActionState = 0;
            }
        } else {
            fn_802E554C(5);
            mActionState = 0;
        }
        break;
    }
}

void Em303KrakenFoot::fn_802E3D60() {
    ChangeActionMode(7);
    SetVisible(1);
    mColliCapsule.SetFlags(1);
    PlayModelEfp();
    if (mBasePoint != 0) {
        mPosition = mBasePoint->mPosition;
        mRotation.y = mBasePoint->mRotationY;
    }
    StartMotion(45, 1.0f, 0, 1);
}

void Em303KrakenFoot::fn_802E3E38(CharaTask* target) {
    if (target != 0) {
        ChangeActionMode(8);
        StartMotion(319, 0.0f, 0, 1);
        mTarget = target;
        mCaughtChara = 0;
    }
}

bool Em303KrakenFoot::CanCatch(CharaTask* target) {
    bool result = true;
    float length = 1e16f;
    if (target != 0) {
        length = (target->mPosition - mPosition).GetSquareLength();
    }
    if (length < mCatchDistance * mCatchDistance) {
        if (target->IsUnkI()) {
            result = false;
        }
        if (target->mCtrlMode == 6 && (target->mCtrlModeSub == 17 || target->mCtrlModeSub == 48 || target->mCtrlModeSub == 77)) {
            result = false;
        }
    } else {
        result = false;
    }
    return result;
}

void Em303KrakenFoot::fn_802E3EE8() {
    atn::Vector3 diff(mTarget->mPosition.x - mPosition.x, 0.0f, mTarget->mPosition.z - mPosition.z);
    float angle = atn::GetRotationFromDirection(diff).y;
    if (mCaughtChara == 0 && mModel.GetMotionFrame(0) >= 22.0f) {
        mRotation.y = angle;
        if (CanCatch(mTarget)) {
            mCaughtChara = mTarget;
            if (mCaughtChara != 0) {
                if (mCatchPointMatrix != 0) {
                    mCaughtChara->fn_801595BC(mCatchPointMatrix, 30, 472, -1);
                }
                if (GameTask::instance_ != 0 && !mCaughtChara->IsUnkG()) {
                    int value = mCaughtChara->IsPlayer() ? -1 : mCaughtChara->mScriptID;
                    if (mCatchNotifyFlagKind == 0) {
                        GameTask::Order()->SetLocalFlag(mCatchNotifyFlag, value);
                    } else if (mCatchNotifyFlagKind == 1) {
                        GameTask::Order()->SetGlobalFlag(mCatchNotifyFlag, value, 0);
                    }
                }
                if (GameVoice::instance_ != 0) {
                    GameVoice::instance_->PlayBattleVoice(mCaughtChara, 42, 0, 1.0f, 10.0f);
                }
            }
        } else {
            ChangeActionMode(9);
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        ChangeActionMode(11);
        StartMotion(321, 0.0f, 1, 1);
        if (mCaughtChara != 0) {
            mCaughtChara->mModel.SetMotion(0, 472, 0.0f, 1, 0, 0.1f, 1);
        }
    }
    if (mCaughtChara != 0 && !(mCaughtChara->mCtrlMode == 6 && mCaughtChara->mCtrlModeSub == 17)) {
        if (!mCaughtChara->IsUnkI()) {
            StartStagger();
        } else {
            mCaughtChara->StartKnockdown(-GetFront(), -1, 0);
            StartHoldEnd();
        }
    }
}

void Em303KrakenFoot::fn_802E470C() {
    if (mActionTimer > mHoldDamageInterval) {
        mActionTimer = 0;
    }
    CharaTask* target = mCaughtChara;
    if (target == 0 || !target->IsUnkD() || target->mCtrlMode != 6 || target->mCtrlModeSub != 17) {
        if (target->IsPlayer() && !target->IsUnkI()) {
            atn::Vector3 diff = mKraken->mPosition - mPosition;
            diff.y = 0.0f;
            if (mKraken->mBattleState == 1) {
                mKraken->fn_802DC5B4(this);
                mCaughtChara->fn_8016C4D8(mKraken, mPosition);
                StartHoldEnd();
                return;
            }
        }
        StartStagger();
    } else {
        atn::Vector3 diff = mKraken->mPosition - mPosition;
        diff.y = 0.0f;
        float distance = diff.GetLength() - 70.0f;
        diff.Normalize();
        if (distance > 0.0001f) {
            if (distance > 2.0f) {
                distance = 2.0f;
            }
            mPosition += diff * distance;
        }
        atn::Vector3 direction = GetFront();
        direction.y = 0.0f;
        direction.Normalize();
        atn::Vector3 back = atn::RotMatrix('y', M_PI) * diff.GetNormalize();
        float limit = cos(10.0f * (float)M_PI / 180.0f);
        if (direction.Dot(back) < limit) {
            if (atn::NormalizeAngle(acos(direction.Dot(back))) < 0.0f) {
                mRotation.y += 10.0f * (float)M_PI / 180.0f;
            } else {
                mRotation.y -= 10.0f * (float)M_PI / 180.0f;
            }
        }
    }
}

void Em303KrakenFoot::fn_802E4D6C() {
    ChangeActionMode(12);
    StartMotion(322, 0.0f, 0, 1);
    atn::Vector3 diff(mTarget->mPosition.x - mPosition.x, 0.0f, mTarget->mPosition.z - mPosition.z);
    float angle = atn::GetRotationFromDirection(diff).y;
    if (mModel.GetMotionFrame(0) < 10.0f) {
        return;
    }
    mRotation.y = angle;
}

void Em303KrakenFoot::fn_802E500C() {
    ChangeActionMode(13);
    StartMotion(333, 0.0f, 0, 1);
    atn::Vector3 diff(mTarget->mPosition.x - mPosition.x, 0.0f, mTarget->mPosition.z - mPosition.z);
    float angle = atn::GetRotationFromDirection(diff).y;
    if (mModel.GetMotionFrame(0) < 10.0f) {
        return;
    }
    mRotation.y = angle;
}

void Em303KrakenFoot::fn_802E52AC() {
    ChangeActionMode(14);
    StartMotion(325, 0.0f, 0, 1);
    atn::Vector3 diff(mTarget->mPosition.x - mPosition.x, 0.0f, mTarget->mPosition.z - mPosition.z);
    float angle = atn::GetRotationFromDirection(diff).y;
    if (mModel.GetMotionFrame(0) < 10.0f) {
        return;
    }
    mRotation.y = angle;
}

void Em303KrakenFoot::fn_802E554C(int time) {
    ChangeActionMode(15);
    mUnk14EC = time;
}

void Em303KrakenFoot::fn_802E55B0(int type) {
    ResetAction();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    SetControlMode(3);
    mModel.mActiveSetNum = 1;
    mModel.mMotionSets[0].mWeight = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    switch (type) {
    case 1:
        mModel.SetMotion(0, 47, 0.0f, 0, 0, 0.1f, 1);
        atn::eff::nbEffGroup(0, 0);
        atn::EffectManager::instance_->PlayEfp(mBd006Efp, &mModel, 1.0f);
        break;
    case 2:
        mModel.SetMotion(0, 48, 0.0f, 0, 0, 0.1f, 1);
        break;
    case 3:
        mModel.SetMotionSpeed(0, 0.5f);
        mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
        break;
    }
    if (mCaughtChara != 0) {
        if (mCaughtChara->IsUnkD()) {
            mCaughtChara->StartRelease(-1);
        }
        ReleaseTarget();
    }
}

void Em303KrakenFoot::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mDeadTime > 0) {
            mDeadTime--;
        } else {
            mDeadDone = 1;
            Deactivate();
            fn_800EE360();
        }
    } else {
        mDeadTime = 30;
    }
}

void Em303KrakenFoot::ControlMotion() {
    if (mActionMode != 11) {
        mModel.mActiveSetNum = 1;
        mModel.mMotionSets[0].mWeight = 1.0f;
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
    }
}
