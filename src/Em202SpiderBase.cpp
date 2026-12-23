#include "Em202SpiderBase.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

static const float PI = 3.1415927f;

// Color of the body while the guard is disabled. Em202_01_BSpider uses it too (0x80270568).
extern const atn::Color lbl_807C8398(0.7f, 0.2f, 0.2f, 1.0f);

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
int fn_8004D314(atn::ColliList* list, atn::Vector3* result, const atn::Vector3* position, const atn::Vector3* move,
                float radius, unsigned int mask, int a, int b, float c);  // is there ground
void fn_80126214(CharaPointMove* pointMove);
void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float distance, float speed);
atn::Vector3 fn_801781B0(const CharaTask* chara);  // middle of the collision capsule
}

static inline float LengthXZ(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

inline int Em202SpiderBase::GetNeedleWaitFrame() const {
    return mNeedle != 0 ? mNeedle->mUnk68 : 90;
}

inline int Em202SpiderBase::GetTackleWaitFrame() const {
    return mTackle != 0 ? mTackle->mUnk68 : 60;
}

inline float Em202SpiderBase::GetTackleDistance() const {
    float distance = 30.0f;
    if (mTackle != 0) {
        distance = mTackle->mUnk40;
    }
    return distance;
}

// Is condition 19 or 24 set.
inline bool Em202SpiderBase::IsGuardDisabled() const {
    return (mStatus.mUnk0C & 0x80000) == 0x80000 || (mStatus.mUnk0C & 0x1000000) == 0x1000000;
}

inline void Em202SpiderBase::ResetAction() {
    mUnk14B0 = 0;
    mUnk158C = 0;
    mUnk1594 = GetNeedleWaitFrame();
    mUnk590 = BattleTask::instance_->GetHitId();
    mUnk151C.Stop(15, 0);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
}

inline void Em202SpiderBase::StartWait() {
    ResetAction();
    mActionMode = 6;
    SetControlMode(3);
}

inline void Em202SpiderBase::StartApproach() {
    ResetAction();
    mActionMode = 10;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    mUnk1584 = mUnk1580;
}

inline void Em202SpiderBase::StartKeepDistance() {
    ResetAction();
    mActionMode = 11;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    mUnk1590 = GetTackleWaitFrame();
    mUnk1584 = mUnk1580;
}

inline void Em202SpiderBase::StartStun() {
    ResetAction();
    mActionMode = 15;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 0.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 1, 0.1f, 1);
    fn_80232B7C(this, 200);
    atn::EffectManager::instance_->PlayEfp(mUnk15B0, &mModel, 1.0f);
    BattleTask::GetInstance()->fn_80108F38(fn_801781B0(this), 0x80);
}

inline void Em202SpiderBase::StartJump(const atn::Vector3& a, const atn::Vector3& b) {
    ResetAction();
    mActionMode = 13;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 104, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 target = a + b;
    mUnk159C = mModel.GetMotionEndFrame(0);
    mUnk1548 = (target - mPosition) / mUnk159C;
    float gravity = -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
    mUnk1548.y -= 0.5f * (mUnk159C * gravity);
    mUnk1590 = 0;
    mColliCapsule.ClearFlags(1);
}

inline void Em202SpiderBase::UpdateJump() {
    mUnk1590++;
    if (mUnk1590 >= mUnk159C) {
        StartWait();
        mColliCapsule.SetFlags(1);
    } else {
        atn::Vector3 prevPosition(mPosition);  // not used
        mPosition += mUnk1548;
        mUnk1548.y += -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
    }
}

Em202SpiderBase::Em202SpiderBase(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B0(0), mUnk14B4(0), mNeedleChargeTime(60), mNeedleChargeTime2(15),
      mNeedleDist(70.0f), mNeedleTheta(180.0f), mAttackDist(30.0f), mGuardTheta(PI), mUnk153C(0), mUnk1540(0.0f),
      mUnk1544(0.0f), mUnk1554(0), mUnk157C(0), mUnk1580(0), mUnk1584(0), mUnk158C(0), mUnk1590(90), mUnk1594(90),
      mUnk159C(0), mUnk15A0(1.0f), mUnk15C4(1.0f, 1.0f, 1.0f, 1.0f), mDebugDisp(0) {
    Event::String path("database/chara/special/");
    Event::String name("db_em202_base_00.csv");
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
    Event::String fileName(fn_8006AFF8(path, name));
    mUnk15BC.VFunc01(fileName.c_str());
    mMoveSpeed = 0.5f;
    mTackle = db::GetSkill(1016);
    mNeedle = db::GetSkill(1015);
    mUnk15A4.LoadRequest("/effect/ef_uc001.efp");
    mUnk1520.LoadRequest("/effect/ef_sk002d.efp");
    mUnk14DC.LoadRequest("/effect/ef_uc007.efp");
    mUnk15B0.LoadRequest("/effect/ef_sc003_01b.efp");
}

Em202SpiderBase::~Em202SpiderBase() {}

bool Em202SpiderBase::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk15A4.IsLoading() &&
        !mUnk1520.IsLoading() && !mUnk14DC.IsLoading() && !mUnk15BC.IsLoading()) {
        if (mUnk15BC.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            atn::Csv csv(mUnk15BC.GetBuffer(), mUnk15BC.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "NormalAttack") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mUnk157C |= 2;
                    }
                } else if (strcmp(cell, "Needle") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mUnk157C |= 4;
                    }
                } else if (strcmp(cell, "Move") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mUnk157C |= 1;
                    }
                } else if (strcmp(cell, "BasePoints") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* basePoint = GameTask::instance_->FindPoint(id);
                        if (basePoint != 0) {
                            mBasePoints.push_back(basePoint);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "NeedleChargeTime") == 0) {
                    mNeedleChargeTime = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleChargeTime2") == 0) {
                    mNeedleChargeTime2 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackDist") == 0) {
                    mAttackDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleDist") == 0) {
                    mNeedleDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "EscapeCount") == 0) {
                    mEscapeCount = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "EscapeSpeed") == 0) {
                    mEscapeSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "GuardTheta") == 0) {
                    mGuardTheta = PI / 180.0f * atn::atof(csv.GetNextCell());
                    // The angle is in radians here, so this never applies.
                    if ((float)__fabs(mGuardTheta - 180.0f) < FLT_EPSILON) {
                        mGuardTheta = 179.0f;
                    }
                } else if (strcmp(cell, "NeedleTheta") == 0) {
                    mNeedleTheta = PI / 180.0f * atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "TackleID") == 0) {
                    mTackle = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "NeedleID") == 0) {
                    mNeedle = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "NeedleChargeSE") == 0) {
                    sprintf(mNeedleChargeSE, "%s", csv.GetNextCell());
                } else if (strcmp(cell, "MoveSE") == 0) {
                    sprintf(mMoveSE, "%s", csv.GetNextCell());
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x4218;
        mStatus.mUnk18 |= 0x3800000;
        mUnk15D4.CreateFolder("em308_ParmCrab")->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em202SpiderBase::LoopExecute() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mActionMode == 9) {
        mUnk1454 = 0;
    } else {
        mUnk1454 = 1;
        mUnk1580 = mAIData.mTarget;
    }
    mAIData.mTarget = mUnk1580;
    mUnk14B0++;
    if (mAIData.mUnkC0 == 0 || mUnk1580 == 0) {
        SetControlMode(3);
        if (mActionMode == 2) {
            vfunc57();
        } else {
            fn_802847CC();
        }
    } else {
        switch (mActionMode) {
            case 7: {
                if (fn_80158BB4()) {
                    mActionMode = 6;
                    if (mCtrlMode == 6 && mUnk560 == 4) {
                        SetControlMode(3);
                    }
                }
                float frame = mModel.GetMotionFrame(0);
                if (frame >= 17.0f && frame <= 22.0f) {
                    fn_80144710();
                    int hitId = mUnk590;
                    BattleTask::instance_->Attack(0, 0, this, db::GetSkill(1011), hitId, 0.0f, 30, -1);
                }
                break;
            }
            case 8:
                fn_80285064();
                break;
            case 2:
                vfunc57();
                break;
            case 9:
                fn_802857B4();
                break;
            case 10:
                fn_80285B7C();
                break;
            case 11:
                fn_80285FA0();
                break;
            case 12:
                fn_802868A0();
                break;
            case 13:
                if (mUnk158C == 0) {
                    UpdateJump();
                }
                break;
            case 14:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                }
                break;
            case 15:
                if (mUnk14B0 >= 450) {
                    StartWait();
                }
                break;
            default:
                if (mCtrlMode < 6 || mCtrlMode > 7) {
                    mCtrlMode = 3;
                    fn_80170A20(mUnk1580, -1.0f, 0);
                }
                fn_802847CC();
                fn_80284CC8();
                break;
        }
    }
    fn_8014C540();
    fn_80145334();
    atn::Vector3 start(mPosition);
    start.y -= 2.0f;
    if (mActionMode == 8) {
        atn::Vector3 offset = fn_8014052C() * 10.0f;
        start += offset;
        mUnk620 = mUnk5B0;
        mUnk614 = start;
        mUnk614.y += mUnk620;
    }
    atn::Vector3 end;
    end = start;
    end.y = mPosition.y + mUnk5B0;
    mColliCapsule.Set(start, end, mUnk5B0);
}

void Em202SpiderBase::Draw() {
    atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);
    if (IsGuardDisabled()) {
        color = lbl_807C8398;
    }
    mUnk15C4 = Lerp(mUnk15C4, color, 0.15f);
    mModel.fn_80092954("em202_body")->SetUnk18(ToGXColor(mUnk15C4));
    mModel.fn_80092954("em202_tail")->SetUnk18(ToGXColor(mUnk15C4));
    fn_80149A30();
}

void Em202SpiderBase::Damaged(AttackInfo& info, int a) {
    if (!IsGuardDisabled() && mActionMode != 14) {
        if (mActionMode == 8) {
            info.mUnk10 = lbl_807C7030;
        }
        if (info.mSkill->mType != 1 && !((float)__fabs(mGuardTheta) < FLT_EPSILON)) {
            bool guard = false;
            float dot = (info.mUnk1C - mPosition).fn_801A03E8(fn_8014052C());
            if (mActionMode == 8) {
                if (dot < -(float)cos(mGuardTheta / 2.0f)) {
                    guard = true;
                }
            } else if (dot > (float)cos(mGuardTheta / 2.0f)) {
                guard = true;
            }
            if (guard) {
                info.mUnk10 = lbl_807C7030;
                info.mUnk48 = 1;
            }
        }
        if (info.mUnk48 == 0 && mActionMode == 8 && mUnk158C == 1) {
            atn::EffectManager::instance_->GroupClear(this, 0, 0);
            mUnk151C.Stop(0, 0);
        }
    }
    if (mActionMode == 15) {
        info.mUnk10 *= 0.0f;
    }
    float squareLength = info.mUnk10.GetSquareLength();
    if (!((float)__fabs(squareLength) < FLT_EPSILON) && squareLength >= 25.0f) {
        info.mUnk10.fn_800F7FF0();
        info.mUnk10 *= 4.9f;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em202SpiderBase::DamagedSub(AttackInfo& info) {
    mUnk1554++;
    if (mCtrlMode == 6 && (mUnk560 == 0x16 || mUnk560 == 0x17)) {
        mActionMode = 6;
        ResetAction();
        mUnk151C.Stop(15, 0);
        atn::EffectManager::instance_->GroupClear(this, 200, 0);
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_80287788();
    } else if (info.mSkill != 0 && info.mSkill->mId == 6033) {
        StartStun();
    }
}

void Em202SpiderBase::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    StartJump(a, b);
}

void Em202SpiderBase::StartGuarded(int a) {
    ResetAction();
    mActionMode = 14;
    SetControlMode(6);
    mUnk560 = 0x16;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 477, 0.0f, 0, 0, 0.05f, 1);
}

void Em202SpiderBase::fn_802847CC() {
    float distance = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation;
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move(mPointMove.mUnk58);
        distance = move.fn_8000D3A4();
        if (distance > 0.0001f) {
            rotation = GetRotation(move.GetNormalize());
        }
        const CharaTask* target = mUnk1580;
        move = target->mPosition - mPosition;
        move.y = 0.0f;
        move.fn_800F7FF0();
        atn::DirectionToRotation(move);
        mRotation.y = move.y;
        if (mActionMode == 12) {
            rate *= mEscapeSpeed;
        }
        fn_801426A4(this, rotation, distance, mMoveSpeed * rate);
    } else if (mCtrlMode == 6) {
        fn_8013A258();
    } else {
        rotation = mRotation;
        fn_8013CB68(distance, rotation, mMoveSpeed * rate, 0);
    }
}

void Em202SpiderBase::fn_80284CC8() {
    mUnk1594--;
    if (mUnk1554 >= mEscapeCount && !mBasePoints.empty()) {
        fn_802878EC(mUnk1580);
    }
    if (mUnk1580 != mUnk1584) {
        SetControlMode(3);
        mUnk1594 = GetNeedleWaitFrame();
        if (fn_80287400(mUnk1580, 6)) {
            return;
        }
    }
    atn::Vector3 difference = mUnk1580->mPosition - mPosition;
    float distance = LengthXZ(difference);
    if (mUnk1594 < 0) {
        SetControlMode(3);
        if (distance <= mNeedleDist) {
            if (!fn_80287400(mUnk1580, 8)) {
                fn_8028702C(mUnk1580);
            }
        } else {
            mUnk1594 = GetNeedleWaitFrame();
        }
    } else {
        atn::Vector3 move(0.0f, -3.0f, 0.0f);
        if (fn_8004D314(lbl_8087EE98, 0, &mPosition, &move, 3.0f, 0x80000000, 0, 0, 0.0f)) {
            if (distance < GetTackleDistance()) {
                SetControlMode(3);
                if (!fn_80287400(mUnk1580, 11)) {
                    StartKeepDistance();
                }
            } else if (distance < mAttackDist) {
                SetControlMode(3);
                if (!fn_80287400(mUnk1580, 10)) {
                    StartApproach();
                }
            }
        }
    }
}

void Em202SpiderBase::fn_80285064() {
    switch (mUnk158C) {
        case 0:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk158C = 1;
                fn_80232B7C(this, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk1520, &mModel, 1.0f);
                mUnk151C = atn::SE::Play(mNeedleChargeSE, mPosition, 1.0f, 0, -1);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 323, 0.0f, 1, 0, 0.1f, 1);
            }
            break;
        case 1:
            mUnk1598++;
            if (mUnk1598 >= mNeedleChargeTime) {
                mUnk158C = 2;
                mUnk1598 = 0;
                SetControlMode(6);
                mUnk560 = 4;
                atn::EffectManager::instance_->GroupClear(this, 0, 1);
                mUnk151C.Stop(15, 0);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 324, 0.0f, 0, 0, 0.1f, 1);
            }
            break;
        case 2: {
            float frame = mModel.GetMotionFrame(0);
            if (12.5f < frame && frame < 13.5f) {
                mUnk1598++;
                if (mUnk1598 < mNeedleChargeTime2) {
                    mModel.SetMotionFrame(0, 12.0f);
                }
            } else if (fn_80158BB4()) {
                StartWait();
            } else {
                frame = mModel.GetMotionFrame(0);
                if (frame >= 7.0f && frame < 8.0f) {
                    atn::Vector3 rotation = GetRotation(mUnk1580->fn_80148B0C(0)->mPosition - mPosition);
                    if (rotation.y - mRotation.y >= mNeedleTheta / 2.0f) {
                        rotation.y = mNeedleTheta / 2.0f;
                    } else if (rotation.y - mRotation.y <= -mNeedleTheta / 2.0f) {
                        rotation.y = -mNeedleTheta / 2.0f;
                    }
                    atn::Matrix3x4 matrix = atn::EulerMatrix(rotation);
                    atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                    atn::Vector3 direction(0.0f, 0.0f, 3.0f);
                    PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
                    if (mNeedle != 0) {
                        BattleTask::instance_->Throw(this, mNeedle, position, direction, 0, 0, 0, 0.0f, 1.0f);
                    }
                }
            }
            break;
        }
    }
}

void Em202SpiderBase::fn_802857B4() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        switch (mUnk1538) {
            case 6:
                StartWait();
                break;
            case 7:
                fn_80286CB0(mUnk1588);
                break;
            case 8:
                fn_80286CB0(mUnk1588);
                break;
            case 10:
                if (!fn_80287400(mUnk1588, 10)) {
                    StartApproach();
                }
                break;
            case 11:
                if (!fn_80287400(mUnk1580, 11)) {
                    StartKeepDistance();
                }
                break;
            case 12:
                fn_802878EC(mUnk1580);
                break;
        }
    } else if (5.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 16.0f) {
        mUnk153C += 2;
        mRotation.y =
            atn::NormalizeAngle(mUnk1540 + mUnk153C * atn::NormalizeAngle(mUnk1544 - mUnk1540) / 12.0f);
    }
}

void Em202SpiderBase::fn_80285B7C() {
    atn::Vector3 rotation;
    atn::Vector3 difference = mUnk1580->mPosition - mPosition;
    float distance = LengthXZ(difference);
    rotation = GetRotation(difference);
    float tackleDistance = GetTackleDistance();
    if (mUnk1554 >= mEscapeCount && !mBasePoints.empty()) {
        fn_802878EC(mUnk1580);
    }
    if (distance < tackleDistance) {
        SetControlMode(3);
        if (!fn_80287400(mUnk1580, 11) && !fn_80287400(mUnk1580, 11)) {
            StartKeepDistance();
        }
    } else if (distance > mAttackDist) {
        SetControlMode(3);
        if (!fn_80287400(mUnk1580, 8)) {
            fn_8028702C(mUnk1580);
        }
    } else {
        if (mCtrlMode < 6 || mCtrlMode > 7) {
            mCtrlMode = 3;
            fn_80170A20(mUnk1580, -1.0f, 0);
        }
        fn_802847CC();
    }
}

void Em202SpiderBase::fn_80285FA0() {
    atn::Vector3 rotation;
    atn::Vector3 difference = mUnk1580->mPosition - mPosition;
    float distance = LengthXZ(difference);
    float rate = 1.0f;
    rotation = GetRotation(difference);
    if (mUnk1554 >= mEscapeCount && !mBasePoints.empty()) {
        fn_802878EC(mUnk1580);
        return;
    }
    if (distance > mAttackDist) {
        SetControlMode(3);
        if (!fn_80287400(mUnk1580, 8)) {
            fn_8028702C(mUnk1580);
        }
    } else if (distance > 0.8f * mAttackDist) {
        SetControlMode(3);
        if (!fn_80287400(mUnk1580, 10) && !fn_80287400(mUnk1580, 10)) {
            StartApproach();
        }
    } else if (mUnk1590 < 0) {
        SetControlMode(3);
        if (!fn_80287400(mUnk1580, 7)) {
            fn_80286CB0(mUnk1580);
        }
    } else {
        float tackleDistance = GetTackleDistance();
        if (distance >= 0.8f * tackleDistance && distance <= 1.2f * tackleDistance) {
            mUnk158C = 1;
        } else if (distance < 0.8f * tackleDistance) {
            mUnk158C = 0;
        } else if (distance > 1.2f * tackleDistance) {
            mUnk158C = 2;
        }
        if (mUnk158C == 0) {
            distance = tackleDistance * (1.0f - distance / tackleDistance);
            rotation = distance <= 0.0f ? mRotation : GetRotation(difference.GetNormalize());
            rotation.y -= PI;
        } else if (mUnk158C == 1) {
            distance = 0.0f;
        } else if (mUnk158C == 2) {
            distance *= distance / tackleDistance;
        }
        const CharaTask* target = mUnk1580;
        mRotation.y = GetRotation(target->mPosition - mPosition).y;
        fn_801426A4(this, rotation, distance, mMoveSpeed * rate);
        mUnk1590--;
    }
}

void Em202SpiderBase::fn_802868A0() {
    atn::Vector3 rotation;
    atn::Vector3 difference = mUnk1564 - mPosition;
    float distance = LengthXZ(difference);
    rotation = GetRotation(difference);
    if (distance < 20.0f) {
        SetControlMode(3);
        mUnk1554 = 0;
        if (!fn_80287400(mUnk1580, 8)) {
            fn_8028702C(mUnk1580);
        }
    } else {
        if (mCtrlMode < 6 || mCtrlMode > 7) {
            mCtrlMode = 3;
            fn_8017039C(mUnk1560->mId, 0);
        }
        fn_802847CC();
    }
}

void Em202SpiderBase::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 29) {
                fn_80232B7C(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk15A4, &mModel, 1.0f);
                StopModelEfp(1);
            }
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else {
        mUnk1434 = 30;
    }
}

void Em202SpiderBase::fn_80286CB0(CharaTask* target) {
    if ((mUnk157C & 2) != 2) {
        if (!fn_80287400(target, 8)) {
            fn_8028702C(mUnk1580);
        }
    } else if (!fn_80287400(target, 7)) {
        ResetAction();
        mActionMode = 7;
        SetControlMode(6);
        mUnk560 = 4;
        mUnk590 = BattleTask::instance_->GetHitId();
        atn::Vector3 position(target->mPosition);
        mRotation = GetRotation((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 319, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202SpiderBase::fn_8028702C(CharaTask* target) {
    if ((mUnk157C & 4) != 4) {
        if (!fn_80287400(target, 6)) {
            StartWait();
        }
    } else if (!fn_80287400(target, 8)) {
        mActionMode = 8;
        SetControlMode(3);
        ResetAction();
        atn::Vector3 position(target->mPosition);
        atn::Vector3 rotation = GetRotation((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.y = rotation.y;
        mRotation.z = 0.0f;
        mUnk1598 = 0;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
    }
}

int Em202SpiderBase::fn_80287400(CharaTask* target, int mode) {
    if (mActionMode == 9) {
        return 0;
    }
    mUnk1540 = mRotation.y;
    mUnk1544 = GetRotation(target->mPosition - mPosition).y;
    float angle = atn::NormalizeAngle(mUnk1544 - mUnk1540);
    if (-PI / 8.0f < angle && angle < PI / 8.0f) {
        return 0;
    }
    mUnk153C = 0;
    mUnk1538 = mode;
    mUnk1588 = target;
    ResetAction();
    mActionMode = 9;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
    return 1;
}

void Em202SpiderBase::fn_80287788() {
    atn::EffectManager::instance_->GroupClear(this, 0, 0);
    mUnk151C.Stop(0, 0);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
    ResetAction();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
    mUnk6B8 = lbl_807C7030;
    fn_800EB7A0();
}

void Em202SpiderBase::fn_802878EC(CharaTask* target) {
    if (fn_80287400(target, 12)) {
        return;
    }
    ResetAction();
    mActionMode = 12;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    mUnk1584 = mUnk1580;
    // Looks for the farthest point; those behind the spider count double.
    float maxDistance = 0.0f;
    int id = -1;
    mUnk1560 = 0;
    for (int i = 0; i < mBasePoints.size(); i++) {
        atn::Vector3 difference = mBasePoints[i]->mPosition - mPosition;
        float distance = LengthXZ(difference);
        atn::Vector3 direction = mBasePoints[i]->mPosition - mPosition;
        atn::Vector3 rotation = GetRotation(direction.GetNormalize());
        float angle = atn::NormalizeAngle(rotation.y - mRotation.y);
        if (angle > PI / 2 || angle < -PI / 2) {
            distance *= 2.0f;
        }
        if (distance > maxDistance) {
            maxDistance = distance;
            id = mBasePoints[i]->mId;
            mUnk1564 = mBasePoints[i]->mPosition;
            mUnk1560 = mBasePoints[i];
        }
    }
    if (mUnk1560 != 0) {
        fn_8017039C(id, 8);
    } else {
        StartWait();
    }
}
