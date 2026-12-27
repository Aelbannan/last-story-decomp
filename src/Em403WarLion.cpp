#include "Em403WarLion.h"

#include <boost/bind.hpp>
#include <math.h>
#include <revolution/MTX.h>
#include <stdlib.h>
#include <string.h>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "Config.h"
#include "FriendManager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GimmickManager.h"
#include "GimmickCommon.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/ModelChunk.h"
#include "atn/NodeChunk.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "chr/ControlStickByQuark.h"
#include "db/Skill.h"
#include "gmk/ScriptParam.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Does an attack hit the target; below 0 if not.
// Not declared in revolution/MTX.h.
void C_QUATRotAxisRad(Quaternion* q, const Vec* axis, f32 radian);
}

// Point of the scene for the jumps. The names are descriptive.
struct JumpPoint {
    int mId;
    int mUnk04;
    int mUnk08;
};

static const JumpPoint sJumpPoints[10] = {
    {600, 0, 0}, {605, 0, 0}, {601, 1, 0}, {609, 0, 1}, {602, 1, 0},
    {608, 0, 1}, {603, 1, 0}, {607, 0, 1}, {604, 1, 0}, {606, 0, 1},
};

static inline float GetMotionLength(const atn::Model& model, int motionNo) {
    atn::Motion* motion = model.GetMotion(motionNo);
    return motion != 0 ? motion->fn_800A08D4() : 30.0f;
}

static inline atn::Quaternion RotQuaternionX(float angle) {
    atn::Quaternion result;
    atn::Vector3 axis(1.0f, 0.0f, 0.0f);
    C_QUATRotAxisRad((Quaternion*)&result, (const Vec*)&axis, angle);
    return result;
}

static inline void Rotate(atn::Quaternion& rotation, const atn::Quaternion& q) {
    PSQUATMultiply((const Quaternion*)&q, (const Quaternion*)&rotation, (Quaternion*)&rotation);
}

static inline void Rotate(atn::Matrix3x4& matrix, const atn::Matrix3x4& rotation) {
    PSMTXConcat(rotation.m, matrix.m, matrix.m);
}

inline void Em403WarLion::ResetAction(int action) {
    mUnk14C4 = 0;
    mUnk14C8 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = action;
    SetControlMode(3);
}

inline void Em403WarLion::SetMotion(int motionNo, float frame, int loop, int a) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, frame, loop, a, 0.1f, 1);
}

inline void Em403WarLion::PlayDiveEffect() {
    atn::eff::nbEffGroup(this, 101);
    atn::EffectManager::instance_->PlayEfp(mUnk15FC, &mModel, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(0.0f, 0.0f, 0.0f),
                                           1.0f);
}

inline void Em403WarLion::StartAction17() {
    ResetAction(17);
    SetMotion(0x146, 0.0f, 1, 0);
    mUnk1598->fn_8015AF40(&mUnk159C);
    mUnk15CC = 0;
}

inline void Em403WarLion::StartAction18(float speed) {
    ResetAction(18);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x148, 0.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, speed);
}

Em403WarLion::Em403WarLion(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId), mUnk14B0(0.0f, 0.0f, 0.0f), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0),
      mUnk14C8(0), mUnk14CC(0), mUnk14D0(0), mUnk14D4(0), mUnk14DC(0.0f, 0.0f, 0.0f), mUnk14E8(0.0f, 0.0f, 0.0f),
      mUnk14F4(0), mUnk1598(0), mUnk15CC(0), mUnk15D0(0), mUnk15D4(0), mUnk15D8(0), mUnk15DC(0), mUnk15E0(0),
      mUnk15E4(0), mUnk15E8(0), mUnk15EC(0), mUnk15F0(0), mUnk15F4(0), mDebugDisp(0) {
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mUnk1524.Clear();
    mUnk15FC.LoadRequest("/effect/ef_bs001a.efp");
    mUnk14A8_80 = 1;
}

Em403WarLion::~Em403WarLion() {}

bool Em403WarLion::Query() {
    bool result = true;
    if (IsLoading()) {
        result = false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        result = false;
    }
    if (mUnk15FC.IsLoading()) {
        result = false;
    }
    if (result) {
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x8219;
        mStatus.mUnk18 |= 0x2800000;
        mUnk56C = 0.125f;
        mUnk500.x = 0.8f;
        mUnk500.z = 1.0f;
        mModel.SetNodeCallback(boost::bind(&Em403WarLion::fn_803258D4, this, _1, _2));
        mModel.fn_80091CFC("neck");
        mModel.fn_80091CFC("waist");
        mModel.fn_8031F2A4(boost::bind(&Em403WarLion::fn_803256F8, this, _1, _2));
        atn::Vector3 limit((float)M_PI / 4, (float)M_PI / 5, 0.0f);
        mSightControl.SetUnk24(limit);
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

// Nothing calls this function and it is not in the game. The two strings are in the string pool between those of Query
// and those of 0x803256F8, which no other function explains.
void Em403WarLion::InitMindows() {
    atn::MindowsFolder* folder = mUnk1608.CreateFolder("em403_war_lion");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
}

void Em403WarLion::LoopExecute() {
    mUnk14C8++;
    mUnk14BC = mAIData.mTarget;
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    bool isAngry = fn_80323C18();
    bool hasTarget = true;
    if (mAIData.mUnkC0 == 0 || mAIData.mTarget == 0) {
        hasTarget = false;
    }
    if (!hasTarget) {
        SetControlMode(3);
        fn_802657FC(6);
    } else {
        if (mUnk14CC == 0 && mActionMode != 9 && mActionMode != 10 && mActionMode != 11 && mActionMode != 20 &&
            mActionMode != 21 && !fn_80323C18()) {
            int count = 0;
            atn::Vector3 escapePosition;
            float escapeRotation;
            if (fn_80329ED8(&count, &escapePosition, &escapeRotation)) {
                mUnk14D0++;
                if (mUnk14D0 >= 8) {
                    mUnk14DC = fn_8032A650(&mUnk14FC, 0, 1);
                    atn::Vector3 next = fn_8032A894(mUnk14FC, 0);
                    mUnk14E8 = atn::fn_80011034(next - mUnk14DC);
                    mUnk14CC = 1;
                    mUnk14F8 = rand() % 3 + 4;
                    fn_8032C3CC(&mUnk14F8, mUnk14FC);
                    mUnk14D0 = 0;
                    mUnk15F8 = BattleTask::GetInstance()->GetHitId();
                } else {
                    mUnk14DC = escapePosition;
                    mUnk14E8.Set(0.0f, escapeRotation, 0.0f);
                }
                if (mUnk15D4 != 0) {
                    fn_80326F0C();
                    mUnk15D4 = 0;
                } else if (mUnk15D8 != 0) {
                    fn_80327018();
                    mUnk15D8 = 0;
                } else if (mUnk15DC != 0) {
                    fn_80327118();
                    mUnk15DC = 0;
                } else {
                    fn_803271A4();
                }
            }
        }
        if (mUnk14BC != 0) {
            switch (mActionMode) {
                case 7:
                    fn_80327E78();
                    break;
                case 8:
                    fn_80327EF0();
                    break;
                case 9:
                    fn_80328270();
                    break;
                case 10:
                    fn_8032853C();
                    break;
                case 21:
                    fn_803288C4();
                    break;
                case 11:
                    fn_803289EC();
                    break;
                case 12:
                    fn_80328B74();
                    break;
                case 13:
                    fn_80328C6C();
                    break;
                case 14:
                    fn_8032932C();
                    break;
                case 15:
                    fn_8032943C();
                    break;
                case 16:
                    fn_80329744();
                    break;
                case 17:
                    fn_80329A20();
                    break;
                case 18:
                    fn_80329CFC();
                    break;
                case 19:
                    fn_80329C7C();
                    break;
                case 20:
                    fn_80329D7C();
                    break;
                case 2:
                    vfunc57();
                    break;
                default:
                    if (mCtrlMode != 6) {
                        fn_803267E8();
                    }
                    if (mActionMode == 6) {
                        fn_80327E1C();
                    }
                    break;
            }
            mUnk12A4_01 = 0;
            if ((mActionMode >= 8 && mActionMode <= 15) || (mActionMode >= 20 && mActionMode <= 21) || mActionMode == 2) {
                mSightControl.fn_80129A48(0.3f);
            } else {
                mSightControl.fn_80129978(mUnk14BC->GetModel(), "neck", lbl_807C7030, 0.3f);
            }
            SetUnk14A8_04(mActionMode != 20);
        }
    }
    for (PlayerTask* player = FriendManager::GetInstance()->GetFriendTop(); player != 0; player = player->GetNext()) {
        BattleTask::HateStruct* hate = BattleTask::GetInstance()->GetHateStruct(player);
        if (hate != 0) {
            int index = hate->fn_80108378(this);
            if (index >= 0) {
                if (mUnk14CC == 1 || mUnk14CC == 2) {
                    hate->mUnk128[index] = 0.0f;
                } else {
                    hate->mUnk128[index] = 1.0f;
                }
            }
        }
    }
    mUnk14B0.y *= 0.8f;
    float angle = rotation.y + mUnk14B0.y - mRotation.y;
    float limit = atn::math::DegreeToRadian(50.0f);
    if (atn::fn_80011220(angle) > limit) {
        angle = limit * (angle / atn::fn_80011220(angle));
    }
    mUnk14B0.y = angle;
    fn_8014C540();
    Update();
    mUnk15EC--;
    if (isAngry && !fn_80323C18()) {
        mUnk15D4 = 1;
    }
    mUnk159C = atn::TransMatrix(0.0f, 0.0f, 10.0f);
    mUnk159C.fn_80149624((float)M_PI);
    mUnk159C.fn_801495E8(mModel.fn_80266154());
}

void Em403WarLion::Draw() {
    DrawRegister();
    if (Config::instance_->mDrawCharaColli) {
        atn::DrawHelper::instance_->fn_80063484(mPosition.x, 3.0f + mPosition.y, mPosition.z, mRotation.y, 0.0f, 12.0f, (float)M_PI / 2, 20, 0xFFFF0000);
    }
}

void Em403WarLion::Damaged(AttackInfo& info, int a) {
    if (info.mSkill->mId == 10000) {
        fn_80151448(info);
        DamagedSub(info);
        return;
    }
    if (mActionMode == 9 || mActionMode == 10 || mActionMode == 19 || mActionMode == 17 || mActionMode == 16 ||
        mActionMode == 20) {
        info.mUnk10 *= 0.0f;
    }
    if (info.mSkill->mId == 208) {
        fn_80151448(info);
        DamagedSub(info);
        return;
    }
    info.mUnk10 *= 0.0f;
    if (mActionMode == 11 && (info.mSkill->mCondition.mUnk00 & 0x4000u) == 0x4000) {
        info.mUnk64.mAmount = 0;
        info.mUnk90 = 1;
        return;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em403WarLion::DamagedSub(AttackInfo& info) {
    bool isReleased = false;
    if (mActionMode == 17) {
        mUnk15CC++;
        if (IsUnkI() || mUnk15CC > 3) {
            isReleased = true;
        }
    } else if (mActionMode == 20) {
        mUnk15F4++;
    } else if (mUnk15EC > 0) {
        mUnk15F0++;
        if (mUnk15F0 > 5) {
            mUnk15DC = 1;
            mUnk15F0 = 0;
        }
    }
    if (isReleased) {
        if (mUnk1598 != 0) {
            mUnk1598->fn_8015B238();
            mUnk1598 = 0;
        }
        if (mActionMode != 9 && mActionMode != 10 && mActionMode != 19) {
            mActionMode = 6;
        }
    }
    if (mActionMode == 18 && mCtrlMode == 6) {
        mActionMode = 6;
    }
    if (mCtrlMode == 6 && mUnk560 == 0x17) {
        fn_8015E4B0(mUnk6B8, -1);
    }
    if ((info.mSkill->mCondition.mUnk00 & 0x1000000) == 0x1000000) {
        mStatus.fn_80133130(0x4000, 10, 0);
        mStatus.ClearCondition(0x1000000);
    }
    if ((mStatus.mUnk0C & 0x4000) == 0x4000 &&
        ((info.mSkill->mCondition.mUnk00 & 0x4000u) == 0x4000 || (info.mSkill->mCondition.mUnk00 & 0x1000000) == 0x1000000 ||
         (info.mAttacker != 0 && info.mAttacker->mStatus.fn_80133EE8(24) != 0))) {
        ResetAction(20);
        mStatus.ClearCondition(0x4000);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 0.2f);
        mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
        mUnk15F4 = 0;
        BattleTask::instance_->fn_80107A68(&mModel);
        BattleTask::instance_->fn_801079C0(&mModel, &mModel);
        GameTask::instance_->SetLocalFlag(91, 1);
    }
    if (IsUnkI()) {
        mUnk14C4 = 0;
        mUnk14C8 = 0;
        mUnk590 = BattleTask::instance_->GetHitId();
        ClearConditionEffect();
        fn_80178A6C();
        fn_8015495C(0, 1, 1, 1);
        fn_8016DA4C();
        mActionMode = 2;
        SetMotion(0x2E, 0.0f, 0, 0);
        if (mUnk1598 != 0) {
            mUnk1598->fn_8016EB48(0, 0, 0);
        }
        fn_800EB7A0();
    }
}

atn::Vector3 Em403WarLion::GetConditionEffOffset() const {
    atn::Vector3 offset(0.0f, 0.0f, -7.0f);
    offset.fn_80011410(atn::RotMatrix('y', mRotation.y));
    return offset;
}

void Em403WarLion::fn_803241E8() {
    float speed = 0.0f;
    float moveSpeed = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 0 || mCtrlMode == 5 || mCtrlMode == 9 || mUnk12A7_04) {
        rotation = mRotation;
    } else if (mCtrlMode == 1) {
        rotation = mRotation;
    } else if (mCtrlMode == 7) {
        if (IsUnkI()) {
            speed = 0.0f;
            rotation = mRotation;
        } else {
            mPointMove.fn_80126214();
            atn::Vector3 direction = mPointMove.mUnk58;
            speed = direction.fn_8000D3A4();
            if (speed > 0.0001f) {
                rotation = atn::fn_80011034(direction.GetNormalize());
            } else {
                rotation = mRotation;
            }
        }
    } else if (mCtrlMode == 3) {
        if (mUnk14CC == 0) {
            atn::Vector3 direction = mUnk14BC->GetPosition() - mPosition;
            float distance = direction.fn_8000D3A4();
            if (distance < 0.00001f) {
                rotation = mRotation;
                speed = 0.0f;
            } else {
                direction.fn_800F7FF0();
                if (distance < 40.0f) {
                    speed = 0.0f;
                } else if (distance > 55.0f) {
                    speed = 0.6f;
                    atn::Vector3 difference = mAIData.fn_8011BF3C(0) - mPosition;
                    rotation = atn::fn_80011034(difference);
                    rotation.y -= (float)M_PI / 4;
                } else {
                    speed = 0.6f;
                    rotation = atn::fn_80011034(direction);
                    rotation.y -= (float)M_PI / 2;
                    float angle = atn::NormalizeAngle(rotation.y - mRotation.y);
                    if (atn::fn_80011220(angle) >= atn::math::DegreeToRadian(75.0f)) {
                        fn_8016D454(angle);
                        return;
                    }
                }
            }
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_80324A38(speed, rotation, moveSpeed, 0);
}

// CharaTask::fn_8013CB68 for this enemy.
void Em403WarLion::fn_80324A38(float speed, const atn::Vector3& direction, float moveSpeed, int a) {
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    float difference = atn::NormalizeAngle(direction.y - rotation.y);
    float step = atn::RenderConfig::instance_->GetFrameStep();
    moveSpeed *= step;
    float y = rotation.y;
    float turnRate = mUnk56C;
    float turnScale = fabsf(difference / (float)M_PI);
    turnScale *= 0.75f;
    turnRate *= 1.0f + turnScale;
    float turnAngle = difference * turnRate;
    y += turnAngle;
    rotation.y = y;
    mUnk570 *= 0.85f;
    if (mUnk570 < 0.001f) {
        mUnk570 = 0.0f;
    }
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    if (speed > 0.4f) {
        speed = (speed - 0.4f) / 0.6f;
        speed *= moveSpeed;
        float limit = 0.25f;
        if (mUnk570 < 0.5f) {
            limit = 0.0f;
        }
        float turn = (float)__fabs(difference / (float)M_PI) - limit;
        if (turn < 0.0f) {
            turn = 0.0f;
        }
        turn /= 1.0f - limit;
        speed *= 1.0f - 1.5f * turn;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
    } else {
        speed = 0.0f;
    }
    mUnk580 += 0.25f * (0.7f * difference) - 0.4f * mUnk580;
    if ((float)__fabs(mUnk580) < 0.001f) {
        mUnk580 = 0.0f;
    }
    mUnk570 += 0.26f * speed - 0.125f * mUnk570;
    ControlMotion();
    mUnk574.x *= 0.3f;
    mUnk574.z *= 0.3f;
    atn::Vector3 move;
    move.x = mUnk570 * sinf(rotation.y);
    move.y = 0.0f;
    move.z = mUnk570 * cosf(rotation.y);
    move *= step;
    if (mUnk570 > 1.0f) {
        move *= 2.0f;
    }
    if (!((mStatus.mUnkE8.mUnk9C & 1) == 1)) {
        mUnk574.y += step * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
    }
    move += mUnk6B8;
    mUnk6B8.x *= 0.8f;
    mUnk6B8.z *= 0.8f;
    mUnk6B8.y = 0.0f;
    if (mUnk6B8.fn_8000D3A4() < 0.1f) {
        mUnk6B8.Set(0.0f, 0.0f, 0.0f);
    }
    move += mUnk574;
    if (move.y < -6.0f) {
        move.y = -6.0f;
    }
    bool isRotate = true;
    atn::Vector3 prevPosition = position;
    atn::ColliEntry entry;
    atn::Sphere shape = fn_80176548(position);
    unsigned int mask = a ? 0x80000000 : 0;
    if (mType == 0) {
        mask |= 0x20;
    } else if (mType == 3) {
        mask |= 0x40;
    } else if (mType == 2) {
        mask |= 0x80;
    }
    int hit = lbl_8087EE98->fn_8004D388(&entry, shape.mCenter, move, shape.mRadius, mask, &mColliCapsule, 0);
    position = entry.mPosition;
    position -= mUnk5A4;
    position.y -= shape.mRadius;
    if (hit && prevPosition.y - position.y < 0.95f * -move.y) {
        move.y = 0.0f;
    }
    mUnk12A7_08 = entry.mTransform != 0 && entry.mTransform->mField00 == 0x1A;
    atn::Vector3 actual = move + (position - prevPosition);
    float angle = 0.0f;
    if (actual.GetSquareLength() > 0.001f && speed > 0.001f) {
        angle = atn::NormalizeAngle(atn::fn_80011034(actual.GetNormalize()).y - mRotation.y);
    }
    angle *= 2.0f;
    mUnk584 = MAX(MIN(mUnk584 - 0.5f * angle, (float)M_PI / 3), -(float)M_PI / 3);
    mUnk584 *= 0.9f;
    if ((mUnk54C & 2) == 2 && position.y < 0.0f) {
        position.y = 0.0f;
    }
    mPosition = position;
    if (isRotate) {
        mRotation = rotation;
    }
    mUnk574 = move;
    mUnk574.x /= step;
    mUnk574.z /= step;
}

void Em403WarLion::ControlMotion() {
    if (mUnk12A7_40) {
        return;
    }
    if (mCtrlMode == 6 && mControl && !mControl->VFunc13()) {
        return;
    }
    if (mCtrlMode == 9 || mUnk12A7_04) {
        return;
    }
    if (mCtrlMode == 2 && mAIData.mUnkE2 >= 20 && mAIData.mUnkE2 <= 22 && !mAIData.mUnkE0_4000) {
        return;
    }
    float step = atn::RenderConfig::instance_->GetFrameStep();
    float walkLength = GetMotionLength(mModel, mUnk484[1]);
    if (0.0f == walkLength) {
        walkLength = 1.0f;
    }
    float runLength = GetMotionLength(mModel, mUnk484[3]);
    if (0.0f == runLength) {
        runLength = 1.0f;
    }
    float walk = mUnk500.x;
    float run = mUnk500.z;
    float speed = mUnk570 / step;
    float blend;
    float walkSpeed;
    float runSpeed;
    if (speed < walk) {
        blend = speed / walk;
        walkSpeed = 1.0f;
        runSpeed = 0.0f;
    } else if (speed < run) {
        blend = 1.0f;
        runSpeed = 0.0f;
        walkSpeed = 1.0f + (speed - walk) / (run - walk);
    } else {
        blend = 2.0f;
        walkSpeed = 0.0f;
        runSpeed = 0.1f * (speed / run - 1.0f) + 1.0f;
    }
    if ((atn::RenderManager::instance_->mCamera.GetPosition() - mPosition).GetSquareLength() > 250.0f * 250.0f) {
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        if (blend < 0.5f) {
            mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else if (blend < 1.5f) {
            mModel.SetMotion(0, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, walkSpeed);
        } else {
            mModel.SetMotion(0, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, runSpeed);
        }
    } else {
        mModel.mUnk34C = 3;
        float idleWeight = 1.0f - blend;
        if (idleWeight < 0.0f) {
            idleWeight = 0.0f;
        } else if (idleWeight > 1.0f) {
            idleWeight = 1.0f;
        }
        mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
        mModel.mMotionSets[0].mUnk20 = idleWeight;
        mModel.SetMotionSpeed(0, 1.0f);
        float walkWeight = 1.0f - fabsf(1.0f - blend);
        if (walkWeight < 0.0f) {
            walkWeight = 0.0f;
        } else if (walkWeight > 1.0f) {
            walkWeight = 1.0f;
        }
        mModel.SetMotion(1, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(1, walkSpeed);
        mModel.mMotionSets[1].mUnk20 = walkWeight;
        float runWeight = blend - 1.0f;
        if (runWeight < 0.0f) {
            runWeight = 0.0f;
        } else if (runWeight > 1.0f) {
            runWeight = 1.0f;
        }
        mModel.SetMotion(2, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(2, runSpeed);
        mModel.mMotionSets[2].mUnk20 = runWeight;
    }
}

// Motion callback: turns the neck and the spine.
void Em403WarLion::fn_803256F8(atn::MotionBuffer* buffers, int count) {
    for (int i = 0; i < count; i++) {
        const char* name = mModel.mLod[0].mChunk->mNodes[i]->mName;
        if (strcmp(name, "neck") == 0) {
            if (mUnk648 == 0) {
                atn::Quaternion rotation;
                rotation = buffers[i].mRotation;
                Rotate(rotation, RotQuaternionX(mUnk580 - 0.7f * mUnk584));
                buffers[i].mRotation = rotation;
            }
        } else if (strcmp(name, "spine") == 0) {
            if (mUnk648 == 0 && !mUnk12A4_80 && !mUnk12A7_40) {
                atn::Quaternion rotation;
                rotation = buffers[i].mRotation;
                Rotate(rotation, RotQuaternionX(0.9f * mUnk580 + mUnk584));
                buffers[i].mRotation = rotation;
            }
        }
    }
}

// Node callback: turns the neck and the waist.
void Em403WarLion::fn_803258D4(atn::Matrix3x4* matrix, const atn::NodeChunk& node) {
    if (mSightControl.fn_8012A288(matrix, node)) {
        return;
    }
    const char* name = node.mName;
    if (strcmp(name, "neck") == 0) {
        if (mUnk648 == 0) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            Rotate(*matrix, atn::RotMatrix('y', mUnk580 - 0.7f * mUnk584));
            matrix->SetTranslation(translation);
        }
    } else if (strcmp(name, "waist") == 0) {
        if (mCtrlMode != 8) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            Rotate(*matrix, atn::EulerMatrix(0.0f, mUnk14B0.y, 0.1f * mUnk14B0.y));
            matrix->SetTranslation(translation);
        }
    }
}

void Em403WarLion::UpdateCollision() {
    mUnk614.mRadius = mUnk5B0;
    mUnk614.mRadius *= 2.0f;
    atn::Vector3 offset(0.0f, 0.0f, -10.0f);
    offset.fn_80011410(atn::EulerMatrix(mRotation));
    mUnk614.mCenter = mPosition + mUnk5A4 + offset;
    mUnk614.mCenter.y += mUnk614.mRadius;
    atn::Vector3 start(mPosition.x, mPosition.y + mUnk614.mRadius, mPosition.z);
    atn::Vector3 end;
    int nodeNo = mModel.GetNodeNoByName("tale", 0);
    if (nodeNo > -1) {
        end = atn::GetTranslation(mModel.mUnk008.mNodeMtx[nodeNo]);
        end.y -= 1.0f;
    } else {
        end = start;
        end.y += mUnk5B4 - 2.0f * mUnk614.mRadius;
    }
    mColliCapsule.Set(start, end, mUnk614.mRadius);
    mColliCapsule.ClearFlags(0x80000000);
    mUnk148C = atn::GetTranslation(*mModel.GetNodeMatrix("neck"));
    mUnk1498 = 5.0f;
}

void Em403WarLion::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mRadius = 5.0f;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mPosition.y += sphere.mRadius;
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 5.0f;
    sphere.mPosition = atn::GetTranslation(*mModel.GetNodeMatrix("tale"));
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em403WarLion::UpdateDamageSphere() {
    if (mDamageSpheres.size() != 0) {
        mDamageSpheres[0].mRadius = mColliCapsule.GetRadius();
        mDamageSpheres[0].mPosition = mColliCapsule.GetStart();
        mDamageSpheres[1].mRadius = mColliCapsule.GetRadius();
        mDamageSpheres[1].mPosition = mColliCapsule.GetEnd();
    }
}

void Em403WarLion::fn_803267E8() {
    if (mUnk15D4 != 0) {
        fn_80326F0C();
        mUnk15D4 = 0;
    } else if (mUnk15D8 != 0) {
        fn_80327018();
        mUnk15D8 = 0;
    } else if (mUnk15DC != 0) {
        fn_80327118();
        mUnk15DC = 0;
    } else if (mUnk14BC != 0) {
        atn::Vector3 target = mUnk14BC->GetPosition();
        atn::Vector3 difference = target - mPosition;
        float distance = difference.fn_8000D3A4();
        if (mUnk14CC == 0) {
            if (mUnk14C8 > (fn_80323C18() ? 30 : 180)) {
                if (distance < 40.0f) {
                    if (fn_80323C18() && rand() % 50 < 30) {
                        mUnk15DC = 1;
                    }
                    bool isJump = false;
                    if (rand() % 50 < 10) {
                        atn::ColliEntry entry;
                        atn::Vector3 start = mPosition;
                        start.y += 10.0f;
                        atn::Vector3 end = start + difference.GetNormalize() * 500.0f;
                        if (fn_801404F8()->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
                            entry.mUnk04 -= difference.GetNormalize() * mUnk614.mRadius;
                            if ((entry.mUnk04 - start).fn_8000D3A4() > 80.0f) {
                                mUnk1500 = entry.mUnk04;
                                mUnk1500.y = mPosition.y;
                                mUnk1518.Set(0.0f, atn::fn_80011034(difference).y, 0.0f);
                                fn_803279D4();
                                isJump = true;
                            }
                        }
                    }
                    if (!isJump) {
                        fn_80326E60(0);
                    }
                } else if (fn_80323C18()) {
                    if (rand() % 3 != 0) {
                        atn::ColliEntry entry;
                        atn::Vector3 start = mPosition;
                        start.y += 10.0f;
                        atn::Vector3 end = start + difference.GetNormalize() * 500.0f;
                        if (fn_801404F8()->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
                            entry.mUnk04 -= difference.GetNormalize() * mUnk614.mRadius;
                            if ((entry.mUnk04 - start).fn_8000D3A4() > 60.0f) {
                                mUnk1500 = entry.mUnk04;
                                mUnk1500.y = mPosition.y;
                                mUnk1518.Set(0.0f, atn::fn_80011034(difference).y, 0.0f);
                                fn_803279D4();
                            }
                        }
                    } else {
                        fn_80327118();
                    }
                } else {
                    atn::Vector3 escapePosition;
                    float escapeRotation;
                    fn_8032A3D4(&escapePosition, &escapeRotation, target, mUnk14BC->GetDirection().y, 20.0f);
                    mUnk14DC = escapePosition;
                    mUnk14E8.Set(0.0f, escapeRotation, 0.0f);
                    fn_803271A4();
                }
            }
        } else if (mUnk14CC == 1) {
            if (mUnk15E4 == 0) {
                mUnk15E4 = 1;
                GameTask::GetInstance()->SetLocalFlag(90, 3);
            }
            if (mUnk14F8 <= 0) {
                mUnk14CC = 0;
                mUnk1500 = fn_8032A894(mUnk14FC, &mUnk14FC);
                mUnk1518 = atn::fn_80011034(mUnk1500 - mPosition);
                fn_803278B4();
            } else {
                mUnk14F8--;
                fn_8032A9F4(&mUnk1524, mUnk14FC, &mUnk14FC);
                if (mUnk14F8 % 3 == 0) {
                    mUnk15F8 = BattleTask::GetInstance()->GetHitId();
                }
                fn_803272A8();
            }
        } else if (mUnk14CC == 2) {
            mUnk14CC = 3;
            mUnk1500 = fn_8032A894(mUnk14FC, &mUnk14FC);
            mUnk1518 = atn::fn_80011034(mUnk1500 - mPosition);
            fn_803278B4();
        } else if (mUnk14CC == 3) {
            float angle =
                atn::NormalizeDegree(atn::RadToDeg(atn::fn_80011034(difference.GetNormalize()).y - GetDirection().y));
            if (atn::fn_80011220(angle) <= 60.0f && distance < 200.0f) {
                atn::Vector3 start = mPosition;
                start.y += 10.0f;
                atn::Vector3 end = target;
                end.y += 10.0f;
                if (fn_801404F8()->fn_8004ECC0(0, start, end, 0x80000000, &mColliCapsule, 0) == 0) {
                    mUnk14CC = 4;
                    fn_80327A64();
                }
            }
        } else if (mUnk14CC == 4) {
            mUnk14CC = 0;
            mUnk1598 = 0;
        }
    }
}

// Finds the ground below the position. Inlined in 0x80328270 and 0x8032853C, the name is descriptive.
int Em403WarLion::FindGround(atn::ColliEntry* entry, const atn::Vector3& position) {
    atn::Vector3 down(0.0f, -100.0f, 0.0f);
    return lbl_8087EE98->fn_8004ED34(entry, position, down + position, 0x80000000, &mColliCapsule, 0);
}

void Em403WarLion::fn_80326E60(int a) {
    ResetAction(8);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x156, 0.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, a != 0 ? 2.0f : 1.0f);
}

void Em403WarLion::fn_80326F0C() {
    ResetAction(9);
    SetMotion(0x13F, 0.0f, 0, 0);
    PlayDiveEffect();
    mUnk15DC = 0;
}

void Em403WarLion::fn_80327018() {
    ResetAction(10);
    SetMotion(0x13F, 0.0f, 0, 0);
    PlayDiveEffect();
}

void Em403WarLion::fn_80327118() {
    ResetAction(21);
    SetMotion(0x14D, 0.0f, 0, 0);
}

void Em403WarLion::fn_803271A4() {
    ResetAction(11);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.5f);
    mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
    PlayDiveEffect();
}

void Em403WarLion::fn_803272A8() {
    ResetAction(13);
    SetMotion(0x142, 0.0f, 0, 1);
    mRotation = atn::fn_80011034(mUnk1524.GetPosition(1.0f / 27.0f) - mUnk1524.GetPosition(0.0f));
}

void Em403WarLion::fn_803278B4() {
    ResetAction(14);
    SetMotion(0x143, 0.0f, 0, 1);
    mRotation = mUnk1518;
    mUnk150C = mUnk1500 - mPosition;
    mUnk150C *= 1.0f / mModel.GetMotionEndFrame(0);
}

void Em403WarLion::fn_803279D4() {
    ResetAction(15);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.5f);
}

void Em403WarLion::fn_80327A64() {
    ResetAction(16);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.5f);
    mUnk1574 = mPosition;
    mUnk1580 = mUnk14BC->mPosition;
    atn::Vector3 direction = mUnk1580 - mPosition;
    direction.y = 0.0f;
    mUnk1580 -= direction.GetNormalize() * 10.0f;
    mRotation = atn::fn_80011034(direction.GetNormalize());
    GameTask::instance_->SetLocalFlag(93, 2);
    mUnk1598 = mUnk14BC;
    if (mUnk1598 != 0) {
        mUnk1598->SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlMatHoldPre(mUnk1598, this));
    }
}

void Em403WarLion::fn_80327E1C() {
    if (mUnk14CC == 3 && (mCtrlMode < 6 || mCtrlMode > 7)) {
        fn_80170A20(mUnk14BC, -1.0f, 0);
    }
    fn_803241E8();
}

void Em403WarLion::fn_80327E78() {
    if (mUnk14C8 > 60) {
        ResetAction(6);
        return;
    }
    fn_80324A38(0.0f, mRotation, 0.0f, 0);
}

void Em403WarLion::fn_80327EF0() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        ResetAction(6);
        return;
    }
    if (mModel.GetMotionFrame(0) < 20.0f) {
        atn::Vector3 direction = mUnk14BC->GetPosition() - mPosition;
        float angle = atn::NormalizeDegree(
            atn::RadToDeg(atn::fn_80011034(direction.GetNormalize()).y - mRotation.y));
        // The limit is in radians, the angle is not.
        float absAngle = atn::fn_80011220(angle);
        if (absAngle > atn::math::DegreeToRadian(2.0f)) {
            angle = angle / absAngle * atn::math::DegreeToRadian(2.0f);
        }
        mRotation.y += angle;
    }
    if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 26.0f) {
        fn_80144710();
        BattleTask::instance_->Attack(0, 0, this, db::GetSkill(0x672), mUnk590, 0.0f, 30, -1);
    }
}

void Em403WarLion::fn_80328270() {
    if (mUnk14C4 == 0) {
        if (mModel.GetMotionFrame(0) >= 6.0f) {
            mUnk14C4 = 1;
            SetMotion(0x140, 1.0f, 0, 0);
            atn::ColliEntry entry;
            atn::Vector3 position(-18.0f, 30.0f, 600.0f);
            const gs::WarpPoint* point = GameTask::instance_->GetScene()->FindPoint(610);
            if (point != 0) {
                position = point->mPosition;
            }
            mPosition = position;
            if (FindGround(&entry, position)) {
                mPosition = entry.mPosition;
            }
        }
    } else if (mUnk14C4 == 1) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14C4 = 2;
            SetMotion(0x14A, 0.0f, 0, 0);
        } else if (mModel.GetMotionFrame(0) <= 10.0f) {
            fn_80144710();
            const db::Skill* skill = db::GetSkill(0x673);
            BattleTask::instance_->Explode(this, skill, mUnk590, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        }
    } else {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            GameTask::instance_->SetLocalFlag(205, 1);
            ResetAction(6);
        }
    }
}

void Em403WarLion::fn_8032853C() {
    if (mUnk14C4 == 0) {
        if (mModel.GetMotionFrame(0) >= 6.0f) {
            mUnk14C4 = 1;
            SetMotion(0x140, 1.0f, 0, 0);
            atn::ColliEntry entry;
            atn::Vector3 position(-18.0f, 30.0f, 600.0f);
            const gs::WarpPoint* point = GameTask::instance_->GetScene()->FindPoint(610);
            if (point != 0) {
                position = point->mPosition;
            }
            mPosition = position;
            if (FindGround(&entry, position)) {
                mPosition = entry.mPosition;
            }
        }
    } else if (mUnk14C4 == 1) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14C4 = 2;
            SetMotion(0x14D, 0.0f, 0, 0);
        } else if (mModel.GetMotionFrame(0) <= 10.0f) {
            fn_80144710();
            const db::Skill* skill = db::GetSkill(0x673);
            BattleTask::instance_->Explode(this, skill, mUnk590, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        }
    } else {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            ResetAction(6);
        } else if (45.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 47.0f &&
                   GameTask::instance_->GetLocalFlag(92) < 1) {
            GameTask::instance_->SetLocalFlag(92, 1);
            SkillEffectManager::instance_->fn_8059C330(0);
            for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0;
                 gimmick = gimmick->GetNext()) {
                if (gimmick->GetKind() == 40 && gimmick->GetNo() == 1) {
                    gmk::ScriptParam param(2);
                    gimmick->ScriptTrigger(&param);
                    break;
                }
            }
        }
    }
}

void Em403WarLion::fn_803288C4() {
    if (mUnk14C4 == 0) {
        if (mModel.GetMotionFrame(0) >= 40.0f) {
            mUnk14C4 = 1;
            const db::Skill* skill = db::GetSkill(0x675);
            BattleTask::instance_->Explode(this, skill, mUnk590, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
            GameTask::instance_->SetShake(10, 4.0f, 10.0f);
        }
    } else if (mUnk14C4 == 1) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            ResetAction(6);
        }
    }
}

void Em403WarLion::fn_803289EC() {
    if (mModel.GetMotionFrame(0) >= 6.0f) {
        if (mUnk15E0 == 0) {
            mUnk15E0 = 1;
            GameTask::instance_->SetLocalFlag(90, 1);
        }
        ResetAction(12);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotion(0, 0x140, 1.0f, 0, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 2.0f);
        atn::ColliEntry entry;
        mPosition = mUnk14DC;
        atn::Vector3 down(0.0f, -100.0f, 0.0f);
        if (lbl_8087EE98->fn_8004ED34(&entry, mUnk14DC, down + mUnk14DC, 0x80000000, &mColliCapsule, 0)) {
            mPosition = entry.mPosition;
        }
        mRotation = mUnk14E8;
        atn::EffectManager::instance_->GroupClear(this, 101, 1);
    }
}

void Em403WarLion::fn_80328B74() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        if (mUnk14CC == 1) {
            ResetAction(6);
        } else {
            fn_80326E60(1);
        }
    }
}

void Em403WarLion::fn_80328C6C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        ResetAction(6);
        return;
    }
    mPosition = mUnk1524.GetPosition(1.0f / 27.0f * mUnk14C8);
    atn::Vector3 previous = mUnk1524.GetPosition(1.0f / 27.0f * (mUnk14C8 - 1));
    mRotation = atn::fn_80011034(mPosition - previous);
    if (mModel.GetMotionFrame(0) >= 5.0f && mModel.GetMotionFrame(0) <= 25.0f) {
        fn_80144710();
        BattleTask::instance_->Attack(0, 0, this, db::GetSkill(0x674), mUnk15F8, 0.0f, 30, -1);
    }
}

void Em403WarLion::fn_8032932C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        ResetAction(6);
        return;
    }
    mPosition += mUnk150C;
    if (mModel.GetMotionFrame(0) >= 5.0f && mModel.GetMotionFrame(0) <= 25.0f) {
        fn_80144710();
        BattleTask::instance_->Attack(0, 0, this, db::GetSkill(0x674), mUnk590, 0.0f, 30, -1);
    }
}

void Em403WarLion::fn_8032943C() {
    if (mUnk14C4 == 0) {
        if (mModel.GetMotionFrame(0) >= 20.0f) {
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.5f);
            mModel.SetMotion(0, 0x20, 0.0f, 1, 1, 0.1f, 1);
            mRotation = mUnk1518;
            mUnk150C = (mUnk1500 - mPosition).GetNormalize() * 100.0f;
            mUnk150C *= 1.0f / mModel.GetMotionEndFrame(0);
            mUnk14C4 = 1;
        } else {
            float angle = atn::NormalizeAngle(mUnk1518.y - mRotation.y);
            angle *= 0.1f;
            mRotation.y += angle;
        }
        return;
    }
    if ((mPosition - mUnk1500).fn_8000D3A4() < 10.0f) {
        ResetAction(6);
        return;
    }
    mPosition += mUnk150C;
    fn_80144710();
    BattleTask::instance_->Attack(0, 0, this, db::GetSkill(0x674), mUnk590, 0.0f, 30, -1);
    atn::Vector3 hit;
    atn::Vector3 start = mPosition;
    start.y += 15.0f;
    atn::Vector3 end = mPosition;
    end.y -= 15.0f;
    if (lbl_8087EE98->fn_8004ECC0(&hit, start, end, 0x80000000, 0, 0)) {
        mPosition.y = hit.y;
    }
}

void Em403WarLion::fn_80329744() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        if (mUnk1598 != 0) {
            mUnk1598->fn_8015AF40(&mUnk159C);
            StartAction17();
        } else {
            ResetAction(6);
        }
        return;
    }
    float end = mModel.GetMotionEndFrame(0) - 6.0f;
    if (mModel.GetMotionFrame(0) <= end) {
        float rate = MAX(0.0f, MIN(1.0f, (mModel.GetMotionFrame(0) - 22.0f) / (end - 22.0f)));
        mPosition = atn::Lerp(mUnk1574, mUnk1580, rate);
        return;
    }
    if (mUnk14C4 == 0) {
        mUnk14C4 = 1;
        return;
    }
    mModel.SetMotionSpeed(0, 1.0f);
    if (mUnk1598 != 0 && mUnk1598->mCtrlMode == 6) {
        if (mUnk1598->mUnk560 == 0x6D) {
            if (mModel.GetMotionFrame(0) < 50.0f) {
                mModel.SetMotionSpeed(0, 0.02f);
            }
        } else if (mUnk1598->mUnk560 == 0xA) {
            StartAction18(0.7f);
            mUnk1598 = 0;
        }
    }
}

void Em403WarLion::fn_80329A20() {
    if (mUnk1598 == 0 || mUnk1598->mCtrlMode != 6 || mUnk1598->mUnk560 != 0x6E) {
        bool isDamaged = mUnk1598->mCtrlMode == 6 && mUnk1598->mUnk560 == 0xA;
        StartAction18(isDamaged ? 0.7f : 1.0f);
        if (mUnk1598->IsUnkD() && !isDamaged) {
            mUnk1598->fn_8015B238();
        }
        mUnk1598 = 0;
    } else if (mUnk1598->mModel.GetMotionNo(0) == 0x21D && mUnk14C8 > 90) {
        ResetAction(19);
        SetMotion(0x147, 0.0f, 0, 0);
        mUnk1598->fn_8015B520();
        mUnk1598 = 0;
    } else if (mUnk15E8 == 0 && mUnk14C8 == 10) {
        if (GameTask::instance_->GetLocalFlag(91) < 1) {
            GameTask::instance_->SetLocalFlag(91, 1);
        }
        mUnk15E8 = 1;
    }
}

void Em403WarLion::fn_80329C7C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        ResetAction(6);
    }
}

void Em403WarLion::fn_80329CFC() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        ResetAction(6);
    }
}

void Em403WarLion::fn_80329D7C() {
    if (mUnk15F4 > 5 || mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk15EC = 450;
        mUnk14CC = 0;
        mUnk15DC = 1;
        mUnk15F0 = 0;
        BattleTask::instance_->fn_80107A68(&mModel);
        ResetAction(6);
    }
}

void Em403WarLion::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        StopModelEfp(1);
        mUnk12A6_80 = 1;
        fn_800EE360();
        return;
    }
    mUnk1434 = 0;
}

bool Em403WarLion::fn_80329ED8(int* count, atn::Vector3* position, float* rotationY) {
    (*count)++;
    if (*count > 5) {
        return true;
    }
    bool isAttacked = false;
    float attackRotation = 0.0f;
    float length = 40.0f;
    atn::Vector3 attackPosition(0.0f, 0.0f, 0.0f);
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (!player->IsUnkA() || !player->IsAttackingFrame()) {
            continue;
        }
        if (player->GetUnk560() == 4 || player->GetUnk560() == 5) {
            if (BattleTask::instance_->fn_800FBA9C(player, this, player->mSkill, -1, 0.0f) >= 0) {
                attackPosition = player->mPosition;
                attackRotation = player->mRotation.y;
                length = 15.0f;
                isAttacked = true;
                break;
            }
        } else if (player->GetUnk560() == 30) {
            if (player->mSkill != 0 && player->mSkill->mType == 1) {
                atn::Vector3 direction = player->fn_80158E1C().GetNormalize();
                atn::Vector3 start = player->mPosition;
                start.y += 20.0f;
                atn::Vector3 end = start + direction * 1000.0f;
                atn::ColliEntry entry;
                if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0, &player->mColliCapsule, 0) &&
                    (entry.mOwner->GetFlags() & 2) == 2 && entry.mOwner->GetOwner() == this) {
                    attackPosition = mPosition;
                    attackRotation = atn::fn_80011034(direction).y;
                    length = 40.0f;
                    isAttacked = true;
                    break;
                }
            }
        } else if (player->GetUnk560() == 14) {
            atn::Vector3 direction = player->fn_80158E1C();
            if (BattleTask::instance_->fn_800FBE70(player, this, player->mSkill, -1, direction, 1, -1) >= 0) {
                attackPosition = direction;
                attackRotation = player->mRotation.y;
                isAttacked = true;
                break;
            }
        } else {
            attackPosition = player->mPosition;
            attackRotation = player->mRotation.y;
            isAttacked = true;
            break;
        }
    }
    if (isAttacked) {
        fn_8032A3D4(position, rotationY, attackPosition, attackRotation, length);
        return true;
    }
    return false;
}

void Em403WarLion::fn_8032A3D4(atn::Vector3* position, float* rotationY, const atn::Vector3& center,
                                      float angle, float length) {
    atn::ColliEntry entry;
    atn::Vector3 move(0.0f, 0.0f, length);
    atn::Vector3 start = center;
    start.y += mUnk614.mRadius;
    atn::Vector3 farthest;
    float maxDistance = 0.0f;
    float farthestRotation = mRotation.y;
    for (int i = 0; i < 2; i++) {
        float side = (float)M_PI * i + angle - (float)M_PI / 2;
        atn::Vector3 end = atn::RotMatrixY(side) * move;
        lbl_8087EE98->fn_8004D388(&entry, start, end, mUnk614.mRadius, 0x80000000, &mColliCapsule, 0);
        end = entry.mPosition;
        float distance = (end - start).GetSquareLength();
        if (distance > maxDistance) {
            farthestRotation = atn::NormalizeAngle((float)M_PI + side);
            maxDistance = distance;
            farthest = end;
        }
    }
    *position = farthest;
    *rotationY = farthestRotation;
}

atn::Vector3 Em403WarLion::fn_8032A650(int* id, int a, int b) {
    atn::Vector3 result = lbl_807C7030;
    atn::Vector3 center = lbl_807C7030;
    int count = 1;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (player->IsUnkA()) {
            count++;
            center += player->mPosition;
        }
    }
    float rate = 1.0f / count;
    center *= rate;
    int farthestId = 0;
    float maxDistance = 0.0f;
    for (int i = 0; i < 10; i++) {
        const JumpPoint& jump = sJumpPoints[i];
        if (jump.mUnk08 == a && jump.mUnk04 == b) {
            const gs::WarpPoint* point = GameTask::instance_->GetScene()->FindPoint(jump.mId);
            if (point != 0) {
                float distance = (point->mPosition - center).GetSquareLength();
                if (distance > maxDistance) {
                    maxDistance = distance;
                    result = point->mPosition;
                    farthestId = point->mId;
                }
            }
        }
    }
    if (id != 0) {
        *id = farthestId;
    }
    return result;
}

atn::Vector3 Em403WarLion::fn_8032A894(int id, int* nextId) {
    atn::Vector3 result = lbl_807C7030;
    int next = 0;
    for (int i = 0; i < 10; i++) {
        if (id == sJumpPoints[i].mId) {
            next = i == 9 ? sJumpPoints[0].mId : sJumpPoints[i + 1].mId;
        }
    }
    const gs::WarpPoint* point = GameTask::instance_->GetScene()->FindPoint(next);
    if (point != 0) {
        result = point->mPosition;
    }
    if (nextId != 0) {
        *nextId = next;
    }
    return result;
}

bool Em403WarLion::fn_8032A9F4(Unk8032AF90* path, int id, int* lastId) {
    int last = 0;
    int middle = 0;
    atn::Vector3 middlePosition = lbl_807C7030;
    atn::Vector3 lastPosition = lbl_807C7030;
    atn::Vector3 startPosition = lbl_807C7030;
    for (int i = 0; i < 10; i++) {
        if (id == sJumpPoints[i].mId) {
            int next = i + 1;
            if (next == 10) {
                next = 0;
            }
            middle = sJumpPoints[next].mId;
            int second = next + 1;
            if (second == 10) {
                second = 0;
            }
            last = sJumpPoints[second].mId;
            break;
        }
    }
    const gs::WarpPoint* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
    if (point != 0) {
        startPosition = point->mPosition;
    }
    point = GameTask::GetInstance()->GetScene()->FindPoint(middle);
    if (point != 0) {
        middlePosition = point->mPosition;
    }
    point = GameTask::GetInstance()->GetScene()->FindPoint(last);
    if (point != 0) {
        lastPosition = point->mPosition;
    }
    std::vector<atn::Vector3> points;
    points.push_back(startPosition);
    points.push_back(middlePosition);
    points.push_back(lastPosition);
    path->fn_8032AF90(points);
    if (lastId != 0) {
        *lastId = last;
    }
    return true;
}

bool Em403WarLion::fn_8032C3CC(int* count, int id) {
    int index;
    for (index = 0; index < 10; index++) {
        if (id == sJumpPoints[index].mId) {
            break;
        }
    }
    int last = (index + *count * 2) % 10;
    while (sJumpPoints[last].mUnk04 == 0) {
        (*count)++;
        last = (index + *count * 2) % 10;
    }
    return true;
}

bool Em403WarLion::vfunc55() {
    if (mActionMode == 16 && mModel.GetMotionFrame(0) < 42.0f) {
        return true;
    }
    return false;
}

float Em403WarLion::GetConditionEffScale() const {
    return 3.6f;
}
