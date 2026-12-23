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

// Order from the kraken to one of its feet, sizeof 0x08. The name is descriptive.
struct KrakenFootOrder {
    int mActionMode;  // +0x00
    int mTime;        // +0x04, frames to wait if the mode is 15
};

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_80126214(CharaPointMove* pointMove);
void fn_801595BC(CharaTask* chara, const atn::Matrix3x4* matrix, int a, int motionNo, int b);  // is caught
void fn_8015AC48(CharaTask* chara, int a);                                                    // is released
void fn_8016C4D8(CharaTask* chara, CharaTask* attacker, const atn::Vector3& position);
void fn_802DC5B4(Em302Kraken* kraken, Em303KrakenFoot* foot);
const KrakenFootOrder* fn_802DC8B0(Em302Kraken* kraken);
}

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

static inline atn::Vector3 operator*(const atn::Matrix3x4& matrix, const atn::Vector3& v) {
    atn::Vector3 result(v);
    PSMTXMultVec(matrix.m, (const Vec*)&result, (Vec*)&result);
    return result;
}

void Em303KrakenFoot::ResetAction() {
    mUnk14B8 = 0;
    mUnk14BC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

void Em303KrakenFoot::ChangeActionMode(int mode) {
    ResetAction();
    mActionMode = mode;
    SetControlMode(3);
}

void Em303KrakenFoot::StartMotion(int motionNo, float frame, int loop, int force) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, frame, loop, force, 0.1f, 1);
}

// Lets go of the caught character and moves it out of the wall between it and the foot.
void Em303KrakenFoot::ReleaseTarget() {
    if (mUnk14D0 != 0) {
        mUnk14D0->SetUnkF1C(0);
        atn::Vector3 end = mUnk14D0->mPosition;
        atn::Vector3 start = mPosition;
        start.y = end.y;
        atn::ColliEntry entry;
        if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 0x80000000, 0, 0)) {
            entry.mPosition += entry.mUnk28;
            mUnk14D0->mPosition = entry.mPosition;
        }
        mUnk14D0 = 0;
    }
}

void Em303KrakenFoot::StartStagger() {
    ChangeActionMode(16);
    StartMotion(51, 0.0f, 0, 1);
    if (mUnk14D0 != 0) {
        if (mUnk14D0->IsUnkD()) {
            fn_8015AC48(mUnk14D0, -1);
        }
        ReleaseTarget();
    }
}

void Em303KrakenFoot::StartHoldEnd() {
    ChangeActionMode(10);
    StartMotion(330, 0.0f, 0, 1);
    ReleaseTarget();
}

Em303KrakenFoot::Em303KrakenFoot(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mYOffset(20.0f), mUnk14CC(0),
      mUnk14D0(0), mSwingSkill(0), mPoundSkill(0), mHoldDamageInterval(0), mCatchDistance(0.0f), mBasePoint(0),
      mUnk14EC(0), mCatchNotifyFlagKind(-1), mCatchNotifyFlag(0), mUnk1504(0), mDebugDisp(0) {
    mStatus.mUnkE8.mUnk9C |= 0x200;
    char path[0x100];
    const char* name = strstr(point->mUserData, "db_name=");
    if (name != 0) {
        sprintf(path, "/database/chara/special/%s\0", name + 8);
    } else {
        sprintf(path, "/database/chara/special/db_em303_00_00.csv\0");
    }
    mUnk14B0.VFunc01(path);
    mUnk14F8.LoadRequest("/effect/ef_bd006.efp");
}

Em303KrakenFoot::~Em303KrakenFoot() {}

bool Em303KrakenFoot::fn_802E2328() const {
    if (IsUnkI()) {
        return true;
    }
    return mUnk14C0 != 1 && mUnk14C0 != 2;
}

float Em303KrakenFoot::fn_802E2360() {
    float shake = 0.0f;
    float rate = (60.0f - (PlayerManager::instance_->GetHead()->mPosition - mPosition).fn_8000D3A4()) / 60.0f;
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
    mUnk1504 = kraken;
}

bool Em303KrakenFoot::Query() {
    if (fn_8013655C()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14B0.IsLoading()) {
        return false;
    }
    if (mUnk14F8.IsLoading()) {
        return false;
    }
    atn::MindowsFolder* folder = mUnk1508.CreateFolder("Em303KrakenFoot");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    mStatus.mUnk18 |= 0x1C0;
    mStatus.mUnk18 |= 0x10000;
    mStatus.mUnk18 |= 0xC21D;
    mStatus.mUnk18 |= 0x3800000;
    unsigned int size = mUnk14B0.GetSize();
    fn_802E2640((const char*)mUnk14B0.GetBuffer(), size);
    mUnk14D4 = mModel.GetNodeMatrix("catch_point");
    mStatus.mUnkE8.mUnk9C |= 2;
    mUnk54C |= 0x200;
    mStatus.mUnkE8.mUnk9C |= 0x28;
    mPointMove.mUnkA0 = 1;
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

void Em303KrakenFoot::MoveCollision() {
    atn::Vector3 position = mPosition;
    const atn::Matrix3x4* reference = mModel.GetNodeMatrix("reference");
    if (reference != 0) {
        position = reference->GetTranslation();
    }
    mUnk620 = mUnk5B0;
    mUnk614 = position + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 start = mUnk614;
    atn::Vector3 end = start;
    end.y += mUnk5B4 - 2.0f * mUnk620;
    mColliCapsule.Set(start, end, mUnk620);
}

void Em303KrakenFoot::LoopExecute() {
    fn_802E3604();
    mUnk14BC++;
    if (mAIData.mUnkC0 == 0 || mUnk14CC == 0) {
        SetControlMode(3);
    } else {
        switch (mActionMode) {
        case 7:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
                mUnk14C0 = 0;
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
                if (mUnk14C0 == 0) {
                    fn_802E554C(10);
                } else {
                    ChangeActionMode(0);
                }
            } else if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 23.0f) {
                BattleTask::GetInstance()->Attack(this, mSwingSkill, mUnk590, 0.0f, 30, -1);
            }
            break;
        case 13:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
            } else if (mModel.GetMotionFrame(0) >= 24.0f && mModel.GetMotionFrame(0) <= 28.0f) {
                BattleTask::GetInstance()->Attack(this, mPoundSkill, mUnk590, 0.0f, 30, -1);
            }
            break;
        case 14:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeActionMode(0);
            } else if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 22.0f) {
                BattleTask::GetInstance()->Attack(this, mPoundSkill, mUnk590, 0.0f, 30, -1);
            }
            break;
        case 15:
            if (mCtrlMode != 6) {
                SetControlMode(3);
            }
            fn_802E37DC();
            if (mUnk14BC >= mUnk14EC) {
                ChangeActionMode(0);
            }
            break;
        case 2:
            vfunc57();
            break;
        default:
            if (mCtrlMode != 6) {
                if (mCtrlMode == 7) {
                    if (mUnk14C0 == 1 && mUnk14CC != mPointMove.mTarget) {
                        SetControlMode(3);
                    }
                } else {
                    switch (mUnk14C0) {
                    case 1:
                        fn_80170A20(mUnk14CC, -1.0f, 0);
                        break;
                    case 3:
                        if (mBasePoint != 0) {
                            fn_8017039C(mBasePoint->mId, 0);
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
    fn_80145334();
    MoveCollision();
}

void Em303KrakenFoot::Draw() {
    fn_80149A30();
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
    sphere.mRadius = mUnk5B0;
    sphere.mPosition = mPosition + mUnk5A4;
    if ((mStatus.mUnkE8.mUnk9C & 0x40) == 0x40) {
        sphere.mPosition.y -= sphere.mRadius;
    } else {
        sphere.mPosition.y += sphere.mRadius;
    }
    mDamageSpheres.push_back(sphere);
}

PlayerTask* Em303KrakenFoot::GetNearestPlayer() {
    float minLength = 1e16f;
    PlayerTask* result = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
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
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player->mUnk12A4_10 && !(player->mCtrlMode == 6 && player->mUnk560 == 17)) {
            mUnk1454 = 0;
            mUnk14CC = player;
        } else if (mUnk14C0 == 0) {
            mUnk1454 = 0;
            mUnk14CC = GetNearestPlayer();
        } else {
            mUnk1454 = 1;
            mUnk14CC = mAIData.mTarget;
        }
    }
    mAIData.mTarget = mUnk14CC;
}

void Em303KrakenFoot::fn_802E37DC() {
    float power = 0.0f;
    float speed = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move = mPointMove.mUnk58;
        power = move.fn_8000D3A4();
        if (power > 0.0001f) {
            rotation = GetRotation(move.GetNormalize());
        }
        if (mActionMode == 11) {
            atn::Vector3 diff = mUnk1504->mPosition - mPosition;
            diff.y = 0.0f;
            if (diff.fn_8000D3A4() < 70.0f) {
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
    switch (mUnk14C0) {
    case 0: {
        bool isFree = true;
        if (mUnk1504 != 0) {
            const KrakenFootOrder* order = fn_802DC8B0(mUnk1504);
            if (order != 0) {
                if (order->mActionMode == 15) {
                    fn_802E554C(order->mTime);
                    mUnk14C0 = 0;
                } else {
                    mUnk14C4 = order->mActionMode;
                    mUnk14C0 = 1;
                    isFree = false;
                }
            }
        }
        if (isFree && mUnk14BC > 30) {
            atn::Vector3 diff = mUnk14CC->GetPosition() - mPosition;
            diff.y = 0.0f;
            if (diff.fn_8000D3A4() < 30.0f) {
                fn_802E4D6C();
            }
        }
        break;
    }
    case 1:
        if (mUnk14CC != 0) {
            float distance = (mUnk14CC->GetPosition() - mPosition).fn_8000D3A4();
            switch (mUnk14C4) {
            case 12:
                if (distance < 60.0f) {
                    fn_802E4D6C();
                    mUnk14C0 = 2;
                }
                break;
            case 13:
                if (distance < 60.0f) {
                    fn_802E500C();
                    mUnk14C0 = 2;
                }
                break;
            case 14:
                if (distance < 60.0f) {
                    fn_802E52AC();
                    mUnk14C0 = 2;
                }
                break;
            case 8:
                if (distance < mCatchDistance) {
                    fn_802E3E38(mUnk14CC);
                    mUnk14C0 = 2;
                }
                break;
            }
        }
        break;
    case 2:
        mUnk14C0 = 3;
        break;
    case 3:
        if (mBasePoint != 0) {
            atn::Vector3 diff = mBasePoint->mPosition - mPosition;
            diff.y = 0.0f;
            if (diff.fn_8000D3A4() < 5.0f) {
                fn_802E554C(5);
                mUnk14C0 = 0;
            }
        } else {
            fn_802E554C(5);
            mUnk14C0 = 0;
        }
        break;
    }
}

void Em303KrakenFoot::fn_802E3D60() {
    ChangeActionMode(7);
    fn_8016E4C4(1);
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
        mUnk14CC = target;
        mUnk14D0 = 0;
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
        if (target->mCtrlMode == 6 && (target->mUnk560 == 17 || target->mUnk560 == 48 || target->mUnk560 == 77)) {
            result = false;
        }
    } else {
        result = false;
    }
    return result;
}

void Em303KrakenFoot::fn_802E3EE8() {
    atn::Vector3 diff(mUnk14CC->mPosition.x - mPosition.x, 0.0f, mUnk14CC->mPosition.z - mPosition.z);
    float angle = GetRotation(diff).y;
    if (mUnk14D0 == 0 && mModel.GetMotionFrame(0) >= 22.0f) {
        mRotation.y = angle;
        if (CanCatch(mUnk14CC)) {
            mUnk14D0 = mUnk14CC;
            if (mUnk14D0 != 0) {
                if (mUnk14D4 != 0) {
                    fn_801595BC(mUnk14D0, mUnk14D4, 30, 472, -1);
                }
                if (GameTask::instance_ != 0 && !mUnk14D0->IsUnkG()) {
                    int value = mUnk14D0->IsPlayer() ? -1 : mUnk14D0->mUnk58;
                    if (mCatchNotifyFlagKind == 0) {
                        GameTask::GetInstance()->SetLocalFlag(mCatchNotifyFlag, value);
                    } else if (mCatchNotifyFlagKind == 1) {
                        GameTask::GetInstance()->SetGlobalFlag(mCatchNotifyFlag, value, 0);
                    }
                }
                if (GameVoice::instance_ != 0) {
                    GameVoice::instance_->fn_803EA77C(mUnk14D0, 42, 0, 1.0f, 10.0f);
                }
            }
        } else {
            ChangeActionMode(9);
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        ChangeActionMode(11);
        StartMotion(321, 0.0f, 1, 1);
        if (mUnk14D0 != 0) {
            mUnk14D0->mModel.SetMotion(0, 472, 0.0f, 1, 0, 0.1f, 1);
        }
    }
    if (mUnk14D0 != 0 && !(mUnk14D0->mCtrlMode == 6 && mUnk14D0->mUnk560 == 17)) {
        if (!mUnk14D0->IsUnkI()) {
            StartStagger();
        } else {
            mUnk14D0->fn_8015E7A0(-fn_8014052C(), -1, 0);
            StartHoldEnd();
        }
    }
}

void Em303KrakenFoot::fn_802E470C() {
    if (mUnk14BC > mHoldDamageInterval) {
        mUnk14BC = 0;
    }
    CharaTask* target = mUnk14D0;
    if (target == 0 || !target->IsUnkD() || target->mCtrlMode != 6 || target->mUnk560 != 17) {
        if (target->IsPlayer() && !target->IsUnkI()) {
            atn::Vector3 diff = mUnk1504->mPosition - mPosition;
            diff.y = 0.0f;
            if (mUnk1504->mUnk14B8 == 1) {
                fn_802DC5B4(mUnk1504, this);
                fn_8016C4D8(mUnk14D0, mUnk1504, atn::Vector3(mPosition));
                StartHoldEnd();
                return;
            }
        }
        StartStagger();
    } else {
        atn::Vector3 diff = mUnk1504->mPosition - mPosition;
        diff.y = 0.0f;
        float distance = diff.fn_8000D3A4() - 70.0f;
        diff.fn_800F7FF0();
        if (distance > 0.0001f) {
            if (distance > 2.0f) {
                distance = 2.0f;
            }
            mPosition += diff * distance;
        }
        atn::Vector3 direction = fn_8014052C();
        direction.y = 0.0f;
        direction.fn_800F7FF0();
        atn::Vector3 back = atn::RotMatrix('y', M_PI) * diff.GetNormalize();
        float limit = cos(10.0f * (float)M_PI / 180.0f);
        if (direction.fn_801A03E8(back) < limit) {
            if (atn::NormalizeAngle(acos(direction.fn_801A03E8(back))) < 0.0f) {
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
    atn::Vector3 diff(mUnk14CC->mPosition.x - mPosition.x, 0.0f, mUnk14CC->mPosition.z - mPosition.z);
    float angle = GetRotation(diff).y;
    if (mModel.GetMotionFrame(0) < 10.0f) {
        return;
    }
    mRotation.y = angle;
}

void Em303KrakenFoot::fn_802E500C() {
    ChangeActionMode(13);
    StartMotion(333, 0.0f, 0, 1);
    atn::Vector3 diff(mUnk14CC->mPosition.x - mPosition.x, 0.0f, mUnk14CC->mPosition.z - mPosition.z);
    float angle = GetRotation(diff).y;
    if (mModel.GetMotionFrame(0) < 10.0f) {
        return;
    }
    mRotation.y = angle;
}

void Em303KrakenFoot::fn_802E52AC() {
    ChangeActionMode(14);
    StartMotion(325, 0.0f, 0, 1);
    atn::Vector3 diff(mUnk14CC->mPosition.x - mPosition.x, 0.0f, mUnk14CC->mPosition.z - mPosition.z);
    float angle = GetRotation(diff).y;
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
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    switch (type) {
    case 1:
        mModel.SetMotion(0, 47, 0.0f, 0, 0, 0.1f, 1);
        fn_80232B7C(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk14F8, &mModel, 1.0f);
        break;
    case 2:
        mModel.SetMotion(0, 48, 0.0f, 0, 0, 0.1f, 1);
        break;
    case 3:
        mModel.SetMotionSpeed(0, 0.5f);
        mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
        break;
    }
    if (mUnk14D0 != 0) {
        if (mUnk14D0->IsUnkD()) {
            fn_8015AC48(mUnk14D0, -1);
        }
        ReleaseTarget();
    }
}

void Em303KrakenFoot::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else {
        mUnk1434 = 30;
    }
}

void Em303KrakenFoot::ControlMotion() {
    if (mActionMode != 11) {
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
    }
}
