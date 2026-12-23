#include "Em101LittleZesya.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Em101ElderZesya.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "HomingBullet.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "chr/ControlDive.h"
#include "db/CharaParam.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
void fn_801561E4(CharaTask* chara, const db::Skill* skill);                 // attacks straight ahead
}

static inline float LengthXZ(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}

static inline void Transform(const atn::Matrix3x4& matrix, atn::Vector3& v) {
    PSMTXMultVec(matrix.m, (const Vec*)&v, (Vec*)&v);
}

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

inline void Em101LittleZesya::GetWarpPosition(const CharaTask* target, atn::Vector3& position, float& angle) {
    if (target == 0) {
        return;
    }
    int no = GameTask::instance_->mUnk10D8->fn_803C1560(target->mPosition, 0, 0, 0, -1.0f, 1);
    position = GameTask::instance_->mUnk10D8->mUnk98[no - 1].mPosition;
    angle = GetRotation(target->mPosition - position).y;
    atn::Vector3 difference = position - target->mPosition;
    difference.y = 0.0f;
    if (difference.fn_8000D3A4() > 40.0f) {
        position = target->mPosition + difference.GetNormalize() * 40.0f;
        atn::ColliEntry entry;
        atn::Vector3 end = atn::Vector3(0.0f, -500.0f, 0.0f) + position;
        if (fn_8004ED34(lbl_8087EE98, &entry, &position, &end, 0x80000000, &mColliCapsule, 0)) {
            position = entry.mPosition;
        }
    }
}

inline void Em101LittleZesya::ResetAction(int mode) {
    mUnk14D0 = 0;
    mUnk14F4 = 0;
    mActionMode = mode;
    SetControlMode(3);
}

inline void Em101LittleZesya::EndAction() {
    ResetAction(0);
    atn::EffectManager::instance_->GroupClear(this, 500, 1);
    atn::EffectManager::instance_->GroupClear(this, 0x66, 1);
}

inline void Em101LittleZesya::StartAttack() {
    mUnk14D0 = 0;
    mUnk14F4 = 0;
    mActionMode = 1;
    fn_801561E4(this, db::GetSkill(200));
    mUnk598 = 0;
    atn::Vector3 direction = mUnk14B8->mPosition - mPosition;
    direction.fn_800F7FF0();
    mRotation.y = GetRotation(direction).y;
}

inline void Em101LittleZesya::StartSlash() {
    ResetAction(9);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x142, 1.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionFrame(0, 0.0f);
    GetWarpPosition(mUnk14B8, mUnk154C, mUnk1558);
    mPosition = mUnk154C;
    mRotation.y = mUnk1558;
    mUnk1540 = 0.0f;
}

inline void Em101LittleZesya::StartWarp() {
    ResetAction(11);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x1C4, 0.0f, 1, 0, 0.1f, 1);
    fn_80232B7C(this, 0x65);
    atn::EffectManager::instance_->PlayEfp(mUnk156C, &mModel, 1.0f);
}

inline void Em101LittleZesya::StartWarpSlash() {
    StartWarp();
    mUnk1548 = 1;
}

inline void Em101LittleZesya::StartAppear() {
    ResetAction(12);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x1C4, 0.0f, 1, 0, 0.1f, 1);
    if (mWaitPoint != 0) {
        mPosition = mWaitPoint->mPosition;
        mRotation.y = mWaitPoint->mRotationY;
    }
    fn_80232B7C(this, 0x65);
    atn::EffectManager::instance_->PlayEfp(mUnk156C, &mModel, 1.0f);
}

inline void Em101LittleZesya::StartRecover() {
    ResetAction(13);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x1C4, 0.0f, 1, 0, 0.1f, 1);
    fn_80232B7C(this, 500);
    atn::EffectManager::instance_->PlayEfp(mUnk1578, &mModel, 1.0f);
}

inline void Em101LittleZesya::StartShot() {
    ResetAction(14);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
    if (mShootPoint != 0) {
        mPosition = mShootPoint->mPosition;
    }
    fn_80232B7C(this, 0x66);
    atn::EffectManager::instance_->PlayEfp(mUnk1584, &mModel, 1.0f);
}

// Index of the point of the high jump attack that is nearest to a position.
inline int Em101LittleZesya::GetNearestPoint(const atn::Vector3& position) {
    float minLength = 1e16f;
    int index = -1;
    for (unsigned int i = 0; i < mHighJumpAttackPoint.size(); i++) {
        float length = LengthXZ(position - mHighJumpAttackPoint[i]);
        if (minLength > length) {
            minLength = length;
            index = i;
        }
    }
    return index;
}

inline void Em101LittleZesya::SetJumpPoint() {
    if (mUnk15BC != 0) {
        mUnk1590 = mHighJumpAttackPoint[GetNearestPoint(mReservation.mPosition)];
    } else {
        atn::Vector3 center;
        center = lbl_807C7030;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            center += player->mPosition;
        }
        center *= 1.0f / PlayerManager::instance_->GetCount();
        mUnk1590 = mHighJumpAttackPoint[GetNearestPoint(center)];
    }
}

Em101LittleZesya::Em101LittleZesya(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mWaitPoint(0), mUnk14D0(0), mUnk14EC(0), mUnk14F0(0),
      mUnk14F4(0), mUnk14F8(0), mUnk1514(0), mNormalAttack(0), mHighJumpAttack(0), mWarpSlash(0), mUnk152C(0),
      mUnk1530(0), mUnk1534(120), mUnk1538(50), mUnk1540(0.0f), mUnk1548(0), mUnk154C(0.0f, 0.0f, 0.0f),
      mUnk1558(0.0f), mUnk155C(0.0f), mUnk1560(0.0f), mUnk1564(0.0f), mRecoverRate(0.05f), mWaitFrame(90),
      mAttackChanceFrame(9.0f), mDebugDisp(0) {
    mUnk12A5_40 = 1;
    mUnk12AA_08 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_em101_01_00.csv");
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
    mUnk14B0.VFunc01(fileName.c_str());
    const_cast<CharaParam*>(mParam)->mUnk9C |= 0x1000;
    atn::MindowsFolder* folder = mUnk15C8.CreateFolder("Em101LittleZesya");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddInt("WaitFrame", &mWaitFrame, 0, 1000000, 1, 0, 0);
    folder->AddFloat("AttackChanceFrame", &mAttackChanceFrame, 0.0f, 100000.0f, 1.0f, 0, 0);
    mUnk156C.LoadRequest("/effect/ef_bs007a.efp");
    mUnk1578.LoadRequest("cm002_00.efp");
    mUnk1584.LoadRequest("/effect/ef_sc019a.efp");
    mUnk12AB_20 = 1;
}

Em101LittleZesya::~Em101LittleZesya() {}

bool Em101LittleZesya::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk156C.IsLoading() &&
        !mUnk1578.IsLoading() && !mUnk1584.IsLoading() && !mUnk14B0.IsLoading()) {
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC21D;
        mStatus.mUnk18 |= 0x3800000;
        mActionMode = 0;
        SetControlMode(3);
        fn_8025CFF4();
        mUnk1518 = mMoveSpeed;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em101LittleZesya::fn_8025CFF4() {
    GameScene* scene = GameTask::instance_->mUnk10D8;
    atn::Csv csv(mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] != ';' && cell[0] != '\0') {
            if (strcmp(cell, "WaitFrame") == 0) {
                mWaitFrame = ::atoi(csv.GetNextCell());
            } else if (strcmp(cell, "AttackChanceFrame") == 0) {
                mAttackChanceFrame = atn::atof(csv.GetNextCell());
            } else if (strcmp(cell, "WaitPointID") == 0) {
                mWaitPoint = scene->FindPoint(atn::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "ShootPointID") == 0) {
                mShootPoint = scene->FindPoint(atn::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "HighJumpAttackPointID") == 0) {
                while (true) {
                    int id = ::atoi(csv.GetNextCell());
                    if (id <= 0) {
                        break;
                    }
                    const GameScene::Point* point = scene->FindPoint(id);
                    if (point != 0) {
                        mHighJumpAttackPoint.push_back(point->mPosition);
                    }
                }
            } else if (strcmp(cell, "NormalAttackID") == 0) {
                mNormalAttack = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "HighJumpAttackID") == 0) {
                mHighJumpAttack = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "LightSwordID") == 0) {
                mLightSword = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "WarpSlashID") == 0) {
                mWarpSlash = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "RecoverRate") == 0) {
                mRecoverRate = atn::atof(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

void Em101LittleZesya::LoopExecute() {
    mUnk14B8 = mAIData.mTarget;
    if (mUnk14B8 == 0) {
        mUnk14B8 = PlayerManager::instance_->GetHead();
    }
    if (mAIData.mUnkC0 != 0 && mUnk14B8 != 0) {
        mUnk14D0++;
        fn_8025D7B0();
    }
    mUnk14F0 = mUnk14EC;
    fn_8014C540();
    fn_80145334();
}

void Em101LittleZesya::fn_8025D6D0() {
    mUnk14F8 = 1;
    mUnk14FC = mPosition;
    mUnk1508 = mRotation;
}

void Em101LittleZesya::fn_8025D704() {
    mColliCapsule.SetFlags(1);
    fn_8016DA4C();
    EndAction();
    SetControlMode(3);
    fn_8015495C(0, 1, 1, 1);
    mUnk14F8 = 0;
}

void Em101LittleZesya::fn_8025D7B0() {
    if (mUnk14F8 > 0) {
        return;
    }
    if (mCtrlMode == 2) {
        SetControlMode(3);
    }
    if (mUnk15BC != 0 && --mReservation.mFrame <= 0 && mCtrlMode == 3) {
        switch (mReservation.mAction) {
            case 0:
                fn_8025F07C();
                break;
            case 1:
                fn_8025F45C();
                break;
            case 2:
                fn_8025E008();
                break;
        }
        mUnk15BC = 0;
        return;
    }
    switch (mActionMode) {
        case 1:
            fn_8025DE7C();
            break;
        case 11:
            fn_8025E100();
            break;
        case 9:
            fn_8025E748();
            break;
        case 12:
            fn_8025E834();
            break;
        case 13:
            fn_8025E930();
            break;
        case 8:
            fn_8025F35C();
            break;
        case 10:
            fn_8025F754();
            break;
        case 14:
            fn_8025E9E4();
            break;
        default:
            fn_8025DE54();
            if (mCtrlMode != 6) {
                fn_8025D90C();
            }
            break;
    }
}

void Em101LittleZesya::fn_8025D90C() {
    atn::Vector3 target(mUnk14B8->GetPosition());
    float length = (target - mPosition).fn_8000D3A4();
    if (mNormalAttack == 0) {
        return;
    }
    float range = mNormalAttack->mUnk40 + mStatus.mUnkE8.mUnk28;
    mUnk1538 = mStatus.fn_80316F74() ? 150 : 50;
    mUnk153C = mStatus.fn_80316F74() ? 240 : 80;
    if (mUnk1530->IsUnk16AC() == false) {
        if (mUnk14D0 > mUnk153C) {
            StartShot();
        }
    } else if (length <= range) {
        if (mUnk14D0 > mUnk1538) {
            StartAttack();
        }
    } else if (mUnk14D0 > mUnk1534) {
        StartWarpSlash();
    }
}

void Em101LittleZesya::fn_8025DE54() {
    switch (mCtrlMode) {
        case 6:
        case 7:
            break;
        default:
            mUnk12A7_20 = 1;
            mUnkFC0 = mUnk14B8;
            break;
    }
    fn_80139560();
}

void Em101LittleZesya::fn_8025DE7C() {
    if (fn_80158BB4()) {
        EndAction();
    } else {
        fn_80139560();
        if (BattleTask::instance_ != 0 && fn_80158CA4()) {
            if (mControl && mControl->VFunc10() > mUnk598) {
                mUnk598 = mControl->VFunc10();
                mUnk594 = 1;
                mUnk590 = BattleTask::instance_->GetHitId();
            }
            fn_80144710();
            BattleTask::instance_->Attack(0, 0, this, mSkill, mUnk590, 0.0f, 30, -1);
        }
    }
}

void Em101LittleZesya::fn_8025E008() {
    StartWarp();
    mUnk1548 = 2;
}

void Em101LittleZesya::fn_8025E100() {
    if (mUnk14D0 > 10) {
        if (mUnk1548 == 1) {
            StartSlash();
        } else if (mUnk1548 == 3) {
            StartShot();
        } else {
            StartAppear();
        }
    }
}

void Em101LittleZesya::fn_8025E748() {
    if (17.0f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 19.0f) {
        BattleTask::instance_->Attack(0, 0, this, mWarpSlash, mUnk590, 0.0f, 30, -1);
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    }
    mUnk1540 = mModel.GetMotionFrame(0);
}

void Em101LittleZesya::fn_8025E834() {
    if (mUnk14D0 > 10) {
        StartRecover();
    }
}

void Em101LittleZesya::fn_8025E930() {
    mStatus.mUnkE8.mUnk8C += mRecoverRate;
    if (mStatus.mHP / mStatus.mUnkE8.mUnk84 >= 0.99f) {
        EndAction();
    }
}

void Em101LittleZesya::fn_8025E9E4() {
    if (mUnk14F4 == 0) {
        if (mModel.GetMotionFrame(0) > 60.0f) {
            mUnk12CC = 1.0f;
            atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
            fn_8025EAE4();
            mUnk14F4 = 1;
        }
    } else if (mModel.GetMotionFrame(0) >= 100.0f) {
        EndAction();
    }
}

void Em101LittleZesya::fn_8025EAE4() {
    if (mLightSword == 0) {
        return;
    }
    int no = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        atn::Vector3 position(GetModel()->GetNodeMatrix("spine")->GetTranslation());
        atn::Vector3 offset(0.0f, 0.0f, 30.0f);
        atn::Matrix3x4 node(*GetModel()->GetNodeMatrix("spine"));
        node.m[0][3] = 0.0f;
        node.m[1][3] = 0.0f;
        node.m[2][3] = 0.0f;
        Transform(node, offset);
        position += offset;
        float angle = 360.0f / PlayerManager::instance_->GetCount() * no;
        atn::Vector3 direction(6.0f, 0.0f, 3.0f);
        atn::Matrix3x4 rotation = atn::RotMatrix('z', (float)M_PI / 180.0f * angle);
        Transform(rotation, direction);
        atn::Matrix3x4 matrix;
        atn::SetEuler(matrix, mRotation);
        Transform(matrix, direction);
        HomingParam param;
        PlayerTask* leader = PlayerManager::instance_->GetHead();
        if (leader->GetUnk12A4_10()) {
            if (player != leader) {
                continue;
            }
            param.mTarget = leader;
        } else {
            param.mTarget = player->IsUnkD() ? player : leader;
        }
        param.mUnk18 = 10.0f;
        param.mUnk04 = 0.3f;
        param.mUnk0C = 2.5f;
        param.mUnk10 = (float)M_PI / 6.0f;
        param.mUnk14 = mLightSword->mUnk5C;
        BattleTask::instance_->Throw(this, mLightSword, position, direction, &param, 0x24, 30, 0.0f, 1.0f);
        no++;
    }
}

void Em101LittleZesya::fn_8025F07C() {
    mActionMode = 8;
    mUnk14D0 = 0;
    mUnk14F4 = 0;
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    const wchar_t* format = lbl_8087F1E4->GetText(84);
    atn::swprintf(text, format, mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
    atn::Vector3 rotation(0.0f, GetRotation(mPosition - mUnk1590).y, 0.0f);
    SetProgramControl(new (MEMORY_TAG_1, "", "", 0) chr::ControlWarp(this, mUnk1590, rotation));
}

void Em101LittleZesya::fn_8025F35C() {
    switch (mCtrlMode) {
        case 6:
            if (mUnk560 != 2) {
                EndAction();
                mUnk14D0 = mWaitFrame / 2;
            }
            break;
        case 7:
            break;
        default:
            EndAction();
            mUnk14D0 = mWaitFrame / 2;
            break;
    }
    fn_80139560();
}

void Em101LittleZesya::fn_8025F45C() {
    mActionMode = 10;
    mUnk14D0 = 0;
    mUnk14F4 = 0;
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    const wchar_t* format = lbl_8087F1E4->GetText(85);
    atn::swprintf(text, format, mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
    SetJumpPoint();
    StartCharge(mHighJumpAttack, 0, &mUnk1590);
}

void Em101LittleZesya::fn_8025F754() {
    if (mCtrlMode != 6) {
        EndAction();
    }
    fn_80139560();
}

void Em101LittleZesya::Damaged(AttackInfo& info, int a) {
    switch (mActionMode) {
        case 10:
            info.mUnk10 *= 0.0f;
            info.mUnk64.mUnk00 = 3;
            info.mUnk90 = 0;
            info.mUnk84 = 2;
            info.mUnk88 = info.mSkill->mUnkC4;
            info.mUnk64.mUnk04 = 0;
            return;
        case 11:
        case 12:
        case 13:
            info.mUnk10 *= 0.0f;
            break;
    }
    fn_80151448(info);
    DamagedSub(info);
    mUnk14D0 += 30;
}

void Em101LittleZesya::DamagedSub(AttackInfo& info) {
    if (mCtrlMode == 6) {
        if (mUnk560 == 22 || mUnk560 == 23 || mUnk560 == 20) {
            if (mUnk560 == 23) {
                fn_8015E4B0(mUnk6B8, -1);
            }
            mActionMode = 0;
            mUnk14D0 = 0;
            mUnk14F4 = 0;
        }
    }
    float hpRate = mStatus.mHP / mStatus.mUnkE8.mUnk84;
    if (hpRate < 0.5f) {
        if (info.mAttacker != 0 && info.mAttacker->mType == 0 && GameTask::instance_->GetLocalFlag(107) == 0) {
            GameTask::instance_->SetLocalFlag(107, 1);
        }
        if (mUnk15BC == 0) {
            Reservation reservation;
            reservation.mAction = 2;
            float angle;
            GetWarpPosition(mUnk1530, reservation.mPosition, angle);
            reservation.mFrame = 20;
            fn_8025FE30(reservation);
        }
    }
    if (hpRate < 0.2f) {
        mStatus.mHP = 0.2f * mStatus.mUnkE8.mUnk84;
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        mStatus.ClearCondition(0x20);
        fn_8015E4B0(info.mUnk28 * 2.0f, -1);
    }
}

void Em101LittleZesya::fn_8025FE30(const Reservation& reservation) {
    mUnk15BC = 1;
    mReservation = reservation;
}
