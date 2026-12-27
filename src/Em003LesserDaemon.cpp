#include "Em003LesserDaemon.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "HomingBullet.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlMagic.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Moves a sphere and finds what it hits first.
// Sets three colors of the material with this name (+0x18, +0x20 and +0x1C).
}

static inline float DegToRad(float degree) {
    return (float)M_PI / 180.0f * degree;
}

static inline atn::Color ToColor(GXColor color) {
    atn::Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

inline void Em003LesserDaemon::SetAction(int mode) {
    mActionMode = mode;
    SetControlMode(3);
    mUnk14B8 = 0;
}

inline void Em003LesserDaemon::StartWait() {
    SetAction(0);
    mUnk14BC = 0;
    mUnk14DC = 0;
}

inline void Em003LesserDaemon::TurnTo(const atn::Vector3& position) {
    atn::Vector3 direction = position - mPosition;
    float angle = atn::fn_80011034(direction).y;
    float move = atn::NormalizeAngle(angle - mRotation.y);
    move *= 0.3f;
    mRotation.y += move;
}

inline void Em003LesserDaemon::StartAttack() {
    SetAction(1);
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x156, 0.0f, 0, 0, 0.1f, 1);
    atn::eff::nbEffGroup(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1564, &mModel, 1.0f);
    mUnk14C4++;
}

inline void Em003LesserDaemon::StartDash() {
    SetAction(6);
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x14A, 0.0f, 0, 0, 0.1f, 1);
}

inline void Em003LesserDaemon::StartHomingLaser() {
    SetAction(7);
    CharaTask* target = mAIData.mTarget;
    fn_8015F568(target->mPosition, target, mHomingLaser);
    atn::eff::nbEffGroup(this, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1558, &mModel, 1.0f);
}

inline void Em003LesserDaemon::StartPenetrateLaser() {
    SetAction(8);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.1f, 1);
    atn::eff::nbEffGroup(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk154C, &mModel, 1.0f);
    mUnk164C = IsAngry() ? 3 : 1;
    mUnk1650 = -1;
}

inline int Em003LesserDaemon::GetFarthestPoint() {
    float max = 0.0f;
    int result = -1;
    for (unsigned int i = 0; i < mWarpPoint.size(); i++) {
        float distance = (mPosition - mWarpPoint[i]).GetSquareLength();
        if (distance > max) {
            result = i;
            max = distance;
        }
    }
    return result;
}

inline void Em003LesserDaemon::ThrowPenetrateLaser(const atn::Vector3& position, const atn::Vector3& target,
                                                   int count) {
    atn::Vector3 forward = target - position;
    forward.fn_800F7FF0();
    for (int i = 0; i < count; i++) {
        atn::Vector3 direction;
        direction = forward;
        float rate = (i - 0.5f * (count - 1)) / (0.5f * (count - 1));
        direction.fn_80011410(atn::RotMatrix('y', (float)M_PI / 4.0f * rate));
        BattleTask::instance_->Throw(this, mPenetrateLaser, position, direction, 0, 0, 0, 0.0f, 1.0f);
    }
}

inline void Em003LesserDaemon::StartDashToFarthestPoint() {
    int index = -1;
    float max = 0.0f;
    for (unsigned int i = 0; i < mWarpPoint.size(); i++) {
        float distance = (mPosition - mWarpPoint[i]).GetSquareLength();
        if (distance > max) {
            index = i;
            max = distance;
        }
    }
    if (index >= 0 && index < (int)mWarpPoint.size()) {
        mUnk15F4 = mWarpPoint[index];
        StartDash();
    }
}

Em003LesserDaemon::Em003LesserDaemon(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14B0(0),
      mUnk14B4(0),
      mUnk14B8(0),
      mUnk14BC(0),
      mPhase(0),
      mUnk14C4(0),
      mNormalAttack(0),
      mHomingLaser(0),
      mPenetrateLaser(0),
      mDeadExplodeSkill(0),
      mAttackCount(10000),
      mEnableBarrier(1),
      mUnk1624(0),
      mUnk1640(0),
      mUnk1644(0.0f),
      mUnk1648(1.0f),
      mUnk164C(0),
      mUnk1654(-1),
      mUnk1658(-1),
      mAttackRange(35.0f),
      mApproachRange(50.0f),
      mArrowRange(80.0f),
      mDashRange(60.0f),
      mUnk1670(0),
      mPiyoBarrierBreak(0),
      mPlayerHateRatio(1.0f),
      mUnk16C4(0),
      mUnk16C8(0.0f),
      mEventEndGlobalFlag(-1),
      mBarrierLocalFlag(-1),
      mBarrierBreakFlag(-1),
      mIsChild(0),
      mDebugDisp(0) {
    mUnk14DC = 0;
    mUnk14E4 = 0;
    for (unsigned int i = 0; i < 6; i++) {
        mWaitCount[i] = 60;
        mAngryWaitCount[i] = 30;
        mAngryCount[i] = 600;
        mBarrierHitCount[i] = 10;
    }
    Event::String path("database/chara/special/");
    Event::String name("db_em003_00_00.csv");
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
    mUnk1588.VFunc01(fileName.c_str());
    mUnk14EC.LoadRequest("/effect/ef_cm007.efp");
    mUnk14F8.LoadRequest("/data/effect/ef_sk047a.efp");
    mUnk1504.LoadRequest("/data/effect/ef_sk047b.efp");
    mUnk1510.LoadRequest("/data/effect/ef_sk047d.efp");
    mUnk151C.LoadRequest("/data/effect/ef_sk047e.efp");
    mUnk1540.LoadRequest("/data/effect/ef_sk047f.efp");
    mUnk154C.LoadRequest("/data/effect/ef_sk045a.efp");
    mUnk1558.LoadRequest("/data/effect/ef_sk046a.efp");
    mUnk1564.LoadRequest("/data/effect/ef_sk040.efp");
    mUnk1570.LoadRequest("/data/effect/ef_sk021a.efp");
    mUnk1534.LoadRequest("/effect/ef_bu040g_01.eff");
    mUnk1528.LoadRequest("/effect/ef_bu040h_01.eff");
    mUnk157C.LoadRequest("/effect/ef_bs007a.efp");
}

Em003LesserDaemon::~Em003LesserDaemon() {}

bool Em003LesserDaemon::Query() {
    if (!(IsLoading() || (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) || mUnk1588.IsLoading() || mUnk14EC.IsLoading() || mUnk14F8.IsLoading() || mUnk1504.IsLoading() ||
        mUnk1510.IsLoading() || mUnk151C.IsLoading() || mUnk1540.IsLoading() || mUnk154C.IsLoading() ||
        mUnk1558.IsLoading() || mUnk1564.IsLoading() || mUnk1570.IsLoading() || mUnk1534.IsLoading() ||
        mUnk1528.IsLoading() || mUnk157C.IsLoading())) {
        mStatus.mUnk18 |= 0x40;
        mStatus.mUnk18 |= 0x80;
        mStatus.mUnk18 |= 0x100;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x1;
        mStatus.mUnk18 |= 0x4;
        mStatus.mUnk18 |= 0x8;
        mStatus.mUnk18 |= 0x200;
        mStatus.mUnk18 |= 0x8000;
        mStatus.mUnk18 |= 0x800000;
        mStatus.mUnk18 |= 0x1000000;
        mStatus.mUnk18 |= 0x2000000;
        const GameScene* scene = GameTask::instance_->mUnk10D8;
        if (mUnk1588.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            unsigned int size = mUnk1588.GetSize();
            atn::Csv csv((const char*)mUnk1588.GetBuffer(), size);
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "NormalAttackID") == 0) {
                    mNormalAttack = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "HomingLaserID") == 0) {
                    mHomingLaser = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "PenetrateLaserID") == 0) {
                    mPenetrateLaser = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "DeadExplodeSkillID") == 0) {
                    mDeadExplodeSkill = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "DashAttackID") == 0) {
                    mDashAttack = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "EnableBarrier") == 0) {
                    mEnableBarrier = atoi(csv.GetNextCell());
                    if (mEnableBarrier != 0) {
                        mUnk1648 = 1.0f;
                    } else {
                        mUnk1648 = 0.0f;
                    }
                } else if (strcmp(cell, "BarrierHitCount") == 0) {
                    int phase = atoi(csv.GetNextCell()) * 2 - 1;
                    int count = atoi(csv.GetNextCell());
                    mBarrierHitCount[phase - 1] = count;
                    mBarrierHitCount[phase] = count;
                } else if (strcmp(cell, "AttackRange") == 0) {
                    mAttackRange = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "AttackCount") == 0) {
                    mAttackCount = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ApproachRange") == 0) {
                    mApproachRange = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "ArrowRange") == 0) {
                    mArrowRange = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "DashRange") == 0) {
                    mDashRange = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "MoveSpeed") == 0) {
                    mMoveSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "Boss") == 0) {
                    mUnk12A5_40 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "WaitCount") == 0) {
                    int phase = atoi(csv.GetNextCell()) * 2 - 1;
                    int count = atoi(csv.GetNextCell());
                    mWaitCount[phase - 1] = count;
                    mWaitCount[phase] = count;
                } else if (strcmp(cell, "AngryWaitCount") == 0) {
                    int phase = atoi(csv.GetNextCell()) * 2 - 1;
                    int count = atoi(csv.GetNextCell());
                    mAngryWaitCount[phase - 1] = count;
                    mAngryWaitCount[phase] = count;
                } else if (strcmp(cell, "AngryCount") == 0) {
                    int phase = atoi(csv.GetNextCell()) * 2 - 1;
                    int count = atoi(csv.GetNextCell());
                    mAngryCount[phase - 1] = count;
                    mAngryCount[phase] = count;
                } else if (strcmp(cell, "PiyoBarrierBreak") == 0) {
                    mPiyoBarrierBreak = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "PlayerHateRatio") == 0) {
                    mPlayerHateRatio = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "WarpPointID") == 0) {
                    while (true) {
                        int id = atoi(csv.GetNextCell());
                        if (id <= 0) {
                            break;
                        }
                        const gs::WarpPoint* point = scene->FindPoint(id);
                        if (point != 0) {
                            mWarpPoint.push_back(point->mPosition);
                        }
                    }
                } else if (strcmp(cell, "EventEndGlobalFlag") == 0) {
                    mEventEndGlobalFlag = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "BarrierLocalFlag") == 0) {
                    mBarrierLocalFlag = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "BarrierBreakFlag") == 0) {
                    mBarrierBreakFlag = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "Children") == 0) {
                    for (unsigned int i = 0; i < 2; i++) {
                        Em003LesserDaemon* child =
                            static_cast<Em003LesserDaemon*>(EnemyManager::instance_->FindByField58(atoi(csv.GetNextCell())));
                        if (child != 0) {
                            child->mIsChild = 1;
                            mChildren.push_back(child);
                        }
                    }
                }
            } while (csv.NextLine());
        }
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

inline void Em003LesserDaemon::ClearEnemyHate() {
    BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(this);
    if (hate != 0) {
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            int index = hate->fn_80108378(enemy);
            if (index >= 0) {
                hate->mUnk128[index] = 0.0f;
            }
        }
    }
}

void Em003LesserDaemon::UpdateAttack() {
    if (mModel.GetMotionFrame(0) >= 58.0f && mModel.GetMotionFrame(0) <= 68.0f) {
        float angle = atn::NormalizeAngle(2.0f * (float)M_PI * ((mModel.GetMotionFrame(0) - 58.0f) / 10.0f) -
                                          0.15f * (float)M_PI);
        BattleTask::instance_->Attack(0, 0, this, mNormalAttack, mUnk590, angle, 30, -1);
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartWait();
    }
}

void Em003LesserDaemon::UpdateBarrier() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        atn::eff::nbEffGroup(&mUnk1504, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk1504, &mModel, 1.0f);
        StartWait();
        if (mUnk12A5_40 == 1 && mUnk1640 >= 2 && mBarrierLocalFlag >= 0 &&
            GameTask::instance_->GetLocalFlag(mBarrierLocalFlag) == 0) {
            GameTask::instance_->SetLocalFlag(mBarrierLocalFlag, 1);
        }
        atn::SE::Play("SE_SP007_001", mPosition, 1.0f, 0, -1);
    }
    mUnk160C = MIN(1.0f, MAX(0.0f, (mModel.GetMotionFrame(0) - 16.0f) / 12.0f));
    mPosition = atn::Lerp(mUnk1600, mUnk15F4, mUnk160C);
}

inline void Em003LesserDaemon::UpdateApproach() {
    switch (mCtrlMode) {
    case 6:
        break;
    case 7:
        if ((mUnk15F4 - mPosition).fn_8000D3A4() < 20.0f || mUnk14BC > 600) {
            SetControlMode(3);
            StartWait();
        }
        break;
    default:
        StartWait();
        break;
    }
    mUnk12A7_10 = 1;
    ControlAction();
}

inline void Em003LesserDaemon::UpdateChildDamaged() {
    switch (mCtrlMode) {
    case 6:
    case 7:
        break;
    default:
        SetControlMode(3);
        fn_80170A20(mUnk14B0, -1.0f, 0);
        break;
    }
    mUnk12A7_10 = 1;
    ControlAction();
}

void Em003LesserDaemon::LoopExecute() {
    ClearEnemyHate();
    mUnk14B4 = 0;
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mUnk14DC != 0) {
        mUnk1454 = 0;
        mUnk14B0 = mUnk14DC;
    } else {
        mUnk1454 = 1;
        mUnk14B0 = mAIData.mTarget;
    }
    if (mUnk14B0 == 0) {
        mUnk14B0 = PlayerManager::instance_->GetHead();
    }
    mAIData.mTarget = mUnk14B0;
    if (mAIData.mPrevTarget != mAIData.mTarget) {
        mUnk14B4 = 1;
    }

    if (mUnk16C4 == 0 && mEventEndGlobalFlag >= 0 && GameTask::instance_->GetGlobalFlag(mEventEndGlobalFlag) == 1) {
        mUnk16C4 = 1;
        if (IsUnkI()) {
            fn_8024FCDC();
            SetControlMode(3);
        } else {
            if (mUnk1624 != 0) {
                atn::EffectManager::instance_->GroupClear(&mUnk1504, 0, 0);
                atn::eff::nbEffGroup(&mUnk1504, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk1504, &mModel, 1.0f);
            }
            fn_8016DA4C();
            StartWait();
            SetControlMode(3);
        }
    }

    if (mAIData.mUnkC0 == 0) {
        if (mActionMode != 0 && mActionMode != 2) {
            return;
        }
    } else {
        if (!IsAngry()) {
            GameUI::instance_->fn_803E6850(this, mUnk1624, mBarrierHitCount[mPhase], 0);
        }
        if (mCtrlMode == 2) {
            SetControlMode(3);
        }
        bool isAngry = IsAngry();
        mUnk14BC++;
        if (isAngry) {
            mUnk1670++;
        } else {
            mUnk1670 = 0;
        }
        switch (mActionMode) {
        case 1:
            UpdateAttack();
            break;
        case 2:
            vfunc57();
            break;
        case 6:
            fn_8024E7E4();
            break;
        case 7:
            fn_8024ED68();
            break;
        case 8:
            fn_8024F1DC();
            break;
        case 9:
            UpdateBarrier();
            break;
        case 10:
            UpdateApproach();
            break;
        case 12:
            UpdateChildDamaged();
            break;
        default:
            switch (mCtrlMode) {
            case 6:
            case 7:
                break;
            default:
                if (mUnk14B0 != 0) {
                    TurnTo(mUnk14B0->mPosition);
                }
                break;
            }
            mUnk12A7_10 = 1;
            ControlAction();
            fn_8024D120();
            break;
        }
    }
    fn_8014C540();
    Update();
    fn_8024BE94();
}

void Em003LesserDaemon::StartBombDead() {
    fn_8024FCDC();
}

void Em003LesserDaemon::fn_8024BE94() {
    static const char* const skinNames[] = {"em003_eye",    "em003_skin01", "em003_skin02",
                                            "em003_skin03", "em003_wep01",  "em003_wep02"};
    static const char* const lightName = "em003_light";
    static const char* const weaponLightName = "em003_wep_light";
    if (mAIData.mUnkC0 == 0) {
        return;
    }
    if (mUnk1624 == 0 && mActionMode != 12) {
        mUnk1648 = MAX(0.1f, mUnk1648 - 0.05f * atn::RenderConfig::instance_->GetFrameStep());
    } else {
        mUnk1648 = MIN(1.0f, mUnk1648 + 0.05f * atn::RenderConfig::instance_->GetFrameStep());
    }
    for (unsigned int i = 0; i < 6; i++) {
        const atn::Material* material = mModel.GetMaterialVariation(skinNames[i]);
        atn::Color color(mUnk1648, mUnk1648, mUnk1648, 1.0f);
        mModel.fn_80094958(skinNames[i], color, ToColor(material->mUnk20), ToColor(material->mUnk1C));
    }

    float light;
    if (mActionMode == 2) {
        light = 0.5f * (float)sin(DegToRad(mUnk1644)) + 0.5f;
        light *= 1.0f - MIN(1.0f, mModel.GetMotionFrame(0) / 20.0f);
    } else if (mActionMode == 12) {
        mUnk1644 += 20.0f * atn::RenderConfig::instance_->GetFrameStep();
        if (mUnk1644 >= 360.0f) {
            mUnk1644 -= 360.0f;
        }
        light = 0.5f * (float)sin(DegToRad(mUnk1644)) + 0.5f;
    } else {
        mUnk1644 += 4.0f * atn::RenderConfig::instance_->GetFrameStep();
        if (mUnk1644 >= 360.0f) {
            mUnk1644 -= 360.0f;
        }
        light = 0.5f * (float)sin(DegToRad(mUnk1644)) + 0.5f;
    }
    const atn::Material* material = mModel.GetMaterialVariation(lightName);
    atn::Color color(light, light, light, 1.0f);
    mModel.fn_80094958(lightName, color, ToColor(material->mUnk20), ToColor(material->mUnk1C));

    if (mActionMode == 1 || mActionMode == 12) {
        mUnk16C8 += 0.02f;
    } else {
        mUnk16C8 -= 0.02f;
    }
    mUnk16C8 = MAX(0.0f, MIN(1.0f, mUnk16C8));
    material = mModel.GetMaterialVariation(weaponLightName);
    atn::Color weaponColor(mUnk16C8, mUnk16C8, mUnk16C8, 1.0f);
    mModel.fn_80094958(weaponLightName, weaponColor, ToColor(material->mUnk20), ToColor(material->mUnk1C));
}

void Em003LesserDaemon::Draw() {
    DrawRegister();
}

void Em003LesserDaemon::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 12) {
        return;
    }
    if (mUnk1624 != 0) {
        mUnk14E4 = info.mAttacker;
        atn::Vector3 difference = mUnk14E4->mPosition - mPosition;
        if (difference.fn_8000D3A4() < mAttackRange) {
            mUnk14E8 = 1;
        } else {
            mUnk14E8 = 6;
        }
        int damage = 0;
        if (mUnk1624 > 0) {
            if (info.mUnk44 == 2) {
                damage = 10;
            } else if (info.mUnk44 == 1) {
                damage = 1;
            } else {
                damage = 3;
            }
            if (info.mSkill != 0) {
                bool isStrong = false;
                if (info.mAttacker != 0 && info.mAttacker->mStatus.fn_80133EE8(63) != 0) {
                    db::wp::SP* skills = info.mAttacker->mStatus.mUnk304.begin();
                    for (unsigned int i = 0; i < info.mAttacker->mStatus.mUnk304.size(); i++) {
                        if (skills[i].mUnk00 == 63 && skills[i].mUnk04 == 7) {
                            isStrong = true;
                        }
                    }
                }
                if (info.mSkill->mUnk74[6] > 0.0f || isStrong) {
                    info.mUnk64.mUnk14 = 6;
                    damage *= 2;
                }
            }
            mUnk1624 -= damage;
        }
        atn::Vector3 position = info.mUnk1C;
        atn::Vector3 rotation = atn::fn_80011034(info.mUnk28);
        if (mUnk1624 <= 0) {
            mUnk1624 = 0;
            DamageInfo damageInfo;
            damageInfo.mUnk00 = info.mUnk34;
            damageInfo.mUnk04 = info.mUnk38;
            mDamageInfos.push_back(damageInfo);
            atn::EffectManager::instance_->GroupClear(&mUnk1504, 0, 0);
            atn::eff::nbEffGroup(0, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk1540, &mModel, 1.0f);
            atn::SE::Play("SE_SP007_003", mPosition, 1.0f, 0, -1);
            mUnk1640++;
            if (mBarrierBreakFlag > 0) {
                GameTask::instance_->SetLocalFlag(mBarrierBreakFlag, 1);
            }
            for (unsigned int i = 0; i < mChildren.size(); i++) {
                if (mChildren[i]->mActionMode != 2) {
                    mChildren[i]->fn_8024FE18(0);
                }
            }
            atn::EffectManager::instance_->PlayEx(&mUnk1528, -1, 0, 0, &position, &rotation, 1.0f, 0, 0, -1, 1);
            if (mPiyoBarrierBreak == 0 || info.mSkill == 0 || (info.mSkill->mCondition.mUnk00 & 0x4000u) != 0x4000) {
                return;
            }
        } else {
            DamageInfo damageInfo;
            damageInfo.mUnk00 = info.mUnk34;
            damageInfo.mUnk04 = info.mUnk38;
            mDamageInfos.push_back(damageInfo);
            switch (info.mUnk44) {
            case 0:
            case 1:
                atn::eff::nbEffGroup(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk1510, mPosition, mRotation, 1.0f);
                break;
            case 2:
                atn::eff::nbEffGroup(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk151C, mPosition, mRotation, 1.0f);
                break;
            }
            atn::EffectManager::instance_->PlayEx(&mUnk1534, -1, 0, 0, &position, &rotation, 1.0f, 0, 0, -1, 1);
            atn::SE::Play("SE_UI001_008", mPosition, 1.0f, 0, -1);
            info.mUnk10 *= 0.0f;
            info.mUnk64.mKind = 4;
            info.mUnk90 = 1;
            info.mUnk84 = 1;
            info.mUnk64.mAmount = damage * 10;
            info.mUnk94 |= 0x40000000;
            return;
        }
    }
    if (mActionMode != 0 || mCtrlMode == 7) {
        info.mUnk10 *= 0.0f;
    }
    float force = info.mUnk10.GetSquareLength();
    if (!(fabsf(force) < FLT_EPSILON) && force >= 25.0f) {
        info.mUnk10.fn_800F7FF0();
        info.mUnk10 *= 4.9f;
    }
    if (mIsChild != 0) {
        SetAction(12);
        mUnk14BC = 0;
        fn_80170A20(mUnk14B0, -1.0f, 0);
        mStatus.fn_80133130(0x80000000, 100, 0);
        return;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em003LesserDaemon::DamagedSub(AttackInfo& info) {
    if (IsUnkI()) {
        fn_8024FCDC();
        return;
    }
    if (mCtrlMode == 6 && (mUnk560 == 0x16 || mUnk560 == 0x17 || mUnk560 == 0x36)) {
        if (mUnk560 == 0x17) {
            fn_8015E4B0(mUnk6B8, -1);
        }
        mUnk14BC += 30;
        StartWait();
    }
}

void Em003LesserDaemon::ControlMotion() {
    if (mCtrlMode == 6) {
        return;
    }
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    float speed = mUnk574.fn_8000D3A4();
    if (mUnk570 <= 0.01f || speed <= 0.01f) {
        mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
        return;
    }
    atn::Vector3 forward = fn_8014052C();
    atn::Vector3 direction = mUnk574;
    direction.fn_800F7FF0();
    float dot = forward.fn_801A03E8(direction);
    if (dot > (float)cos((float)M_PI / 4.0f)) {
        mModel.SetMotion(0, 0x1C6, 0.0f, 1, 0, 0.1f, 1);
    } else if (dot > (float)cos(3.0f * (float)M_PI / 4.0f)) {
        float angle = atn::fn_80011034(direction).y;
        if (atn::NormalizeAngle(angle - mRotation.y) > 0.0f) {
            mModel.SetMotion(0, 0x1C8, 0.0f, 1, 0, 0.1f, 1);
        } else {
            mModel.SetMotion(0, 0x1C9, 0.0f, 1, 0, 0.1f, 1);
        }
    } else {
        mModel.SetMotion(0, 0x1C7, 0.0f, 1, 0, 0.1f, 1);
    }
    mModel.SetMotionSpeed(0, 1.0f);
}

void Em003LesserDaemon::fn_8024D120() {
    if (mUnk14B0 == 0) {
        return;
    }
    if (mCtrlMode == 6) {
        return;
    }
    if (mUnk14E4 != 0) {
        mUnk14B0 = mUnk14E4;
    }
    atn::Vector3 targetPosition = mUnk14B0->GetPosition();
    float distance = (targetPosition - mPosition).fn_8000D3A4();
    if (mUnk1654 != 11 && mUnk14E4 != 0) {
        mUnk14DC = mUnk14E4;
        mUnk14E0 = mUnk14E8;
        if (distance < mAttackRange) {
            mUnk1654 = 1;
        } else {
            mUnk1654 = 6;
        }
        mUnk14E4 = 0;
    } else if (fn_80250884(45.0f) >= 3) {
        mUnk1654 = 13;
    }
    int wait;
    bool isAngry = mUnk1624 == 0;
    if (isAngry) {
        wait = mAngryWaitCount[mPhase];
    } else {
        wait = mWaitCount[mPhase];
    }
    switch (mPhase) {
    case 0:
    case 2:
    case 4:
        mPhase++;
        if (mEnableBarrier != 0) {
            if (mPhase == 2) {
                mUnk1654 = 7;
            } else if (mPhase == 4) {
                mUnk1654 = 6;
            }
            fn_8024FFE8();
            mUnk14C4 = 0;
        }
        break;
    case 1:
        if (mUnk1654 >= 0) {
            fn_8024E1C0();
        } else if (mUnk1670 > mAngryCount[mPhase]) {
            fn_802506AC();
            mPhase++;
        } else {
            mUnk14DC = 0;
            mUnk14E4 = 0;
            if (mUnk14BC > wait) {
                if (mUnk14C4 >= mAttackCount) {
                    StartDashToFarthestPoint();
                    mUnk14C4 = 0;
                } else if (distance < mAttackRange) {
                    StartAttack();
                } else if (distance < mApproachRange) {
                    if (mCtrlMode != 7 || mUnk14B4 != 0) {
                        fn_80170A20(mUnk14B0, -1.0f, 0);
                    }
                } else {
                    int count = 1;
                    if (IsAngry()) {
                        count = 2;
                    }
                    if (rand() % count == 0) {
                        StartPenetrateLaser();
                    } else {
                        StartDash();
                    }
                }
            }
        }
        break;
    case 3:
        if (mUnk1654 >= 0) {
            fn_8024E1C0();
        } else if (mUnk1670 > mAngryCount[mPhase]) {
            fn_802506AC();
            mPhase++;
        } else if (mUnk14BC > wait) {
            if (mUnk14C4 >= mAttackCount) {
                StartDashToFarthestPoint();
                mUnk14C4 = 0;
            } else if (distance < mAttackRange) {
                StartAttack();
            } else if (distance < mApproachRange) {
                if (mCtrlMode != 7 || mUnk14B4 != 0) {
                    fn_80170A20(mUnk14B0, -1.0f, 0);
                }
            } else if (distance < mArrowRange) {
                int count = 2;
                if (isAngry) {
                    count = 4;
                }
                if (rand() % count == 0) {
                    StartPenetrateLaser();
                } else {
                    StartDash();
                }
                StartPenetrateLaser();
            } else {
                int count = 1;
                if (isAngry) {
                    count = 2;
                }
                if (rand() % count == 0) {
                    StartHomingLaser();
                } else {
                    StartDash();
                }
            }
        }
        break;
    case 5:
        if (mUnk1654 >= 0) {
            fn_8024E1C0();
        } else if (mUnk1670 > mAngryCount[mPhase]) {
            fn_802506AC();
            mPhase = 4;
        } else if (mUnk14BC > wait) {
            if (mUnk14C4 >= mAttackCount) {
                StartDashToFarthestPoint();
                mUnk14C4 = 0;
            } else if (distance < mAttackRange) {
                StartAttack();
            } else if (distance < mApproachRange) {
                if (mCtrlMode != 7 || mUnk14B4 != 0) {
                    fn_80170A20(mUnk14B0, -1.0f, 0);
                }
            } else {
                int count = 2;
                if (isAngry && fn_8024F9B8()) {
                    count = 5;
                }
                switch (rand() % count) {
                case 0:
                    StartPenetrateLaser();
                    break;
                case 1:
                    StartHomingLaser();
                    break;
                default:
                    StartDash();
                    break;
                }
            }
        }
        break;
    }
}

void Em003LesserDaemon::fn_8024E1C0() {
    switch (mUnk1654) {
    case 7:
        StartHomingLaser();
        break;
    case 8:
        StartPenetrateLaser();
        break;
    case 6:
        if (fn_8024F9B8()) {
            StartDash();
        }
        break;
    case 11:
        mUnk15F4 = mUnk1610;
        StartDash();
        break;
    case 13:
        StartDashToFarthestPoint();
        break;
    case 1:
        StartAttack();
        break;
    }
    mUnk1654 = mUnk1658;
    mUnk1658 = -1;
}

void Em003LesserDaemon::vfunc57() {
    if (mIsChild != 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_801765D8();
        }
        return;
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 29) {
                atn::eff::nbEffGroup(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk14EC, &mModel, 1.0f);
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

void Em003LesserDaemon::fn_8024E7E4() {
    switch (mUnk14B8) {
    case 0:
        if (mUnk14B0 != 0) {
            atn::Vector3 target;
            target = mUnk15F4;
            atn::Vector3 direction = target - mPosition;
            float angle = atn::fn_80011034(direction).y;
            float move = atn::NormalizeAngle(angle - mRotation.y);
            move *= 0.3f;
            mRotation.y += move;
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotion(0, 0x14B, 1.0f, 1, 0, 0.1f, 1);
            mUnk14B8 = 1;
            atn::eff::nbEffGroup(0, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk1570, &mModel, 1.0f);
        }
        break;
    case 1: {
        atn::Vector3 target;
        target = mUnk15F4;
        atn::Vector3 move = target - mPosition;
        float distance = move.fn_8000D3A4();
        if (distance < 3.0f || mUnk14BC >= 90) {
            mModel.SetMotion(0, 0x14C, 1.0f, 0, 0, 0.1f, 1);
            mUnk14B8 = 2;
            return;
        }
        move.fn_800F7FF0();
        move.x *= MIN(distance, 5.0f);
        move.y *= MIN(distance, 5.0f);
        move.z *= MIN(distance, 5.0f);
        atn::ColliEntry entry;
        atn::Sphere sphere = fn_80176548(mPosition);
        atn::ColliList::GetInstance()->fn_8004D388(&entry, sphere.mCenter, move, sphere.mRadius, 0x80000000, &mColliCapsule, 0);
        atn::Vector3 position;
        position = entry.mPosition;
        position -= mUnk5A4;
        position.y -= sphere.mRadius;
        mPosition = position;
        BattleTask::instance_->Attack(0, 0, this, mDashAttack, mUnk590, 0.0f, 30, -1);
        break;
    }
    case 2:
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            StartWait();
        }
        break;
    }
}

void Em003LesserDaemon::fn_8024ED68() {
    bool isEnd = true;
    if (mUnk14B8 == 0 && mCtrlMode == 6) {
        switch (mUnk560) {
        case 29:
            isEnd = false;
            mUnk12A7_10 = 1;
            ControlAction();
            break;
        case 30: {
            const db::Skill* skill = mSkill;
            chr::ControlMagic* control = static_cast<chr::ControlMagic*>(mControl.get());
            bool isThrow = false;
            if (!control->IsUnk1D() && mModel.GetMotionFrame(0) >= 24.0f) {
                isThrow = true;
            }
            if (isThrow) {
                fn_8016DA4C();
                control->SetUnk1D(true);
                atn::Vector3 position(mPosition);
                position.y += 30.0f;
                atn::Vector3 forward = fn_8014052C();
                forward.y += 1.0f;
                forward.fn_800F7FF0();
                int count = 3;
                for (int i = 0; i < count; i++) {
                    atn::Vector3 direction;
                    direction = forward;
                    float rate = (i - 0.5f * (count - 1)) / (0.5f * (count - 1));
                    atn::Vector3 axis = fn_8014052C();
                    direction.fn_80011410(atn::RotMatrix(axis, (float)M_PI / 4.0f * rate));
                    HomingParam param;
                    param.mTarget = control->GetUnk14();
                    param.mUnk18 = rand() % 3 + 2;
                    param.mUnk10 = 0.188495561f;
                    BattleTask::instance_->Throw(this, skill, position, direction, &param, 0, 0, 0.0f, 1.0f);
                }
                atn::SE::Play("SE_EM003_003", position, 1.0f, 0, -1);
            } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                SetProgramControl(new (MEMORY_TAG_1, "", "", 0) chr::ControlMagicEnd(this));
            }
            isEnd = false;
            break;
        }
        case 31:
            isEnd = false;
            mUnk12A7_10 = 1;
            ControlAction();
            break;
        }
    }
    if (isEnd) {
        mUnk12A7_10 = 1;
        ControlAction();
        StartWait();
    }
}

void Em003LesserDaemon::fn_8024F1DC() {
    switch (mUnk14B8) {
    case 0:
        if (mUnk14B0 != 0) {
            atn::Vector3 position = mModel.GetNodeMatrix("lefthand")->GetTranslation();
            atn::Vector3 target = (mUnk14B0->mColliCapsule.GetStart() + mUnk14B0->mColliCapsule.GetEnd()) * 0.5f;
            atn::Vector3 direction = target - position;
            atn::Vector3 rotation = atn::fn_80011034(direction);
            rotation.x = MAX(-0.1f * (float)M_PI, MIN(0.1f * (float)M_PI, rotation.x));
            float startFrame = mModel.GetMotionEndFrame(0) - 32.0f;
            if (!(mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 18.0f)) {
                if (mModel.GetMotionFrame(0) >= startFrame) {
                    rotation.x *= MIN(1.0f, (mModel.GetMotionFrame(0) - startFrame) / 14.0f);
                } else {
                    rotation.x = 0.0f;
                }
            }
            if (mUnk1650 >= 0 && 5.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 8.0f) {
                atn::Vector3 point = mWarpPoint[mUnk1650];
                mPosition = point;
            }
            mRotation = rotation;
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 8.0f) {
                int count = mIsChild != 0 ? 3 : 5;
                ThrowPenetrateLaser(position, target, count);
                mUnk14B8 = 1;
            }
        }
        break;
    case 1:
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk164C--;
            if (mUnk164C > 0) {
                if (mWarpPoint.size() != 0) {
                    if (mUnk1650 < 0) {
                        mUnk1650 = GetFarthestPoint();
                    } else {
                        mUnk1650 = (mUnk1650 + 1) % mWarpPoint.size();
                    }
                    atn::EffectManager::instance_->PlayEfp(mUnk157C, &mModel, 1.0f);
                }
                mModel.SetMotion(0, 0x146, 1.0f, 0, 1, 0.1f, 1);
                mUnk14B8 = 0;
            } else {
                mModel.SetMotion(0, 0x147, 1.0f, 0, 0, 0.1f, 1);
                mUnk14B8 = 3;
            }
        }
        break;
    case 3: {
        atn::Vector3 rotation = mRotation;
        if (rotation.x > 0.0f) {
            rotation.x -= MIN(rotation.x, 0.05f);
        } else if (rotation.x < 0.0f) {
            rotation.x -= MIN(rotation.x, -0.05f);
        }
        mRotation = rotation;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            rotation.x = 0.0f;
            mRotation = rotation;
            StartWait();
        }
        break;
    }
    }
}

bool Em003LesserDaemon::fn_8024F9B8() {
    atn::Vector3 start = mPosition;
    atn::Vector3 end = mUnk14B0->mPosition;
    start.y += 10.0f;
    end.y = start.y;
    atn::Vector3 direction = end - start;
    if (direction.fn_8000D3A4() < mDashRange) {
        return false;
    }
    direction.fn_800F7FF0();
    end -= direction * 8.0f;
    atn::ColliEntry entry;
    if (!atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
        start = end;
        start.y += 5.0f;
        end.y -= 20.0f;
        if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, fn_80179D44() | 0x80000000, 0, 0) &&
            fabsf(entry.mUnk04.y - mPosition.y) < 5.0f) {
            start = entry.mUnk04;
            start.y += 0.5f + mUnk614.mRadius;
            int isHit = atn::ColliList::GetInstance()->fn_8004D388(&entry, start, atn::Vector3(0.0f, 0.0f, 0.0f), mUnk614.mRadius, fn_80179D44() | 0x80000000, 0, 0);
            atn::Vector3 position = entry.mPosition;
            position.y -= 0.5f + mUnk614.mRadius;
            if (!isHit) {
                mUnk15F4 = position;
                return true;
            }
            start = mPosition;
            end = position;
            start.y += 10.0f;
            end.y += 10.0f;
            if (!atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
                mUnk15F4 = position;
                return true;
            }
        }
    }
    return false;
}

void Em003LesserDaemon::fn_8024FCDC() {
    if (mIsChild != 0) {
        fn_8024FE18(1);
        return;
    }
    SetAction(2);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    atn::EffectManager::instance_->GroupClear(&mUnk1504, 0, 0);
    fn_800EB7A0();
    for (unsigned int i = 0; i < mChildren.size(); i++) {
        if (mChildren[i]->mActionMode != 2) {
            mChildren[i]->fn_8024FE18(0);
        }
    }
    mUnk14DC = 0;
    mUnk14E4 = 0;
}

void Em003LesserDaemon::fn_8024FE18(int explode) {
    mStatus.fn_8012DD70();
    SetAction(2);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x33, 0.0f, 0, 0, 0.1f, 1);
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    atn::EffectManager::instance_->GroupClear(&mUnk1504, 0, 0);
    if (explode) {
        mUnk590 = BattleTask::instance_->GetHitId();
        atn::Vector3 position = mPosition;
        position.y += 10.0f;
        BattleTask::instance_->Explode(this, mDeadExplodeSkill, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    } else {
        atn::eff::nbEffGroup(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk14EC, &mModel, 1.0f);
    }
    mUnk14DC = 0;
    mUnk14E4 = 0;
}

inline int Em003LesserDaemon::GetNearestPoint() {
    int result = -1;
    float min = 1e16f;
    for (unsigned int i = 0; i < mWarpPoint.size(); i++) {
        float distance = (mUnk1600 - mWarpPoint[i]).GetSquareLength();
        if (distance < min) {
            result = i;
            min = distance;
        }
    }
    return result;
}

void Em003LesserDaemon::fn_8024FFE8() {
    SetAction(9);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x142, 0.0f, 0, 0, 0.1f, 1);
    atn::eff::nbEffGroup(&mUnk1504, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk14F8, &mModel, 1.0f);
    mUnk1624 = mBarrierHitCount[mPhase];
    mUnk1600 = mPosition;
    mUnk15F4 = mPosition;
    mUnk160C = 0.0f;
    if (mChildren.size() == 0) {
        return;
    }

    // The three change places in a triangle. Everyone gets a goal and then a point to dash to.
    int no = rand() % 3;
    int action = mUnk1654;
    atn::Vector3 forward = fn_8014052C();
    atn::Vector3 side(20.0f, 0.0f, 0.0f);
    side.fn_80011410(atn::RotMatrix('y', mRotation.y));
    atn::Vector3 position[3];
    position[no] = mUnk1600;
    position[(no + 1) % 3] = mUnk1600 + side + forward;
    position[(no + 2) % 3] = mUnk1600 - side + forward;
    mUnk15F4 = position[0];

    int nearest = GetNearestPoint();
    atn::Vector3 goal[3];
    if (nearest < 3) {
        goal[no] = mWarpPoint[nearest + 3];
        goal[(no + 1) % 3] = mWarpPoint[(nearest + 1) % 3 + 3];
        goal[(no + 2) % 3] = mWarpPoint[(nearest + 2) % 3 + 3];
    } else {
        nearest -= 3;
        goal[no] = mWarpPoint[nearest];
        goal[(no + 1) % 3] = mWarpPoint[(nearest + 1) % 3];
        goal[(no + 2) % 3] = mWarpPoint[(nearest + 2) % 3];
    }
    mUnk1610 = goal[0];
    mUnk1654 = 11;
    mUnk1658 = rand() % 2 ? action : -1;
    for (unsigned int i = 0; i < mChildren.size(); i++) {
        mChildren[i]->fn_80176ACC();
        mChildren[i]->mStatus.ResetHpMp();
        mChildren[i]->mStatus.mHP = mStatus.mHP;
        mChildren[i]->mPosition = mPosition;
        mChildren[i]->mRotation = mRotation;
        mChildren[i]->mPhase = mPhase;
        mChildren[i]->fn_8024FFE8();
        mChildren[i]->mUnk15F4 = position[i + 1];
        mChildren[i]->mUnk1610 = goal[i + 1];
        mChildren[i]->mUnk1654 = 11;
        mChildren[i]->mUnk1658 = rand() % 2 ? action : -1;
    }
    if (GameTask::instance_->GetLocalFlag(250) == 0) {
        GameTask::instance_->SetLocalFlag(250, 1);
    }
}

void Em003LesserDaemon::fn_802506AC() {
    if (mWarpPoint.size() == 0) {
        StartWait();
        return;
    }
    SetControlMode(3);
    mActionMode = 10;
    mUnk14B8 = 0;
    mUnk14BC = 0;
    float max = 0.0f;
    int farthest = 0;
    if (mUnk14B0 != 0) {
        for (unsigned int i = 0; i < mWarpPoint.size(); i++) {
            float distance = (mWarpPoint[i] - mUnk14B0->mPosition).fn_8000D3A4();
            if (distance > max) {
                farthest = i;
                max = distance;
            }
        }
    } else {
        farthest = 0;
    }
    for (unsigned int i = 0; i < mChildren.size(); i++) {
        if (mChildren[i]->mActionMode != 2) {
            mChildren[i]->fn_8024FE18(0);
        }
    }
    mUnk15F4 = mWarpPoint[farthest];
    StartDash();
}

// Number of players and enemies of the other side within this distance.
int Em003LesserDaemon::fn_80250884(float distance) {
    int count = 0;
    atn::Vector3 position = mPosition;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (!player->IsUnkI() && (player->mPosition - position).GetSquareLength() < distance * distance) {
            count++;
        }
    }
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (!enemy->IsUnkI() && !enemy->fn_8016F3D0(this, 1) &&
            (enemy->mPosition - position).GetSquareLength() < distance * distance) {
            count++;
        }
    }
    return count;
}

// Removed by the linker. Reconstructed from the 15 texts from "Em003_LesserDaemon" at 0x80743982 to "BarrierHitCount3",
// behind those of all other functions, from the members with these names and from EnemyQuarkFirst::SetMindows; the name
// and body are not proven.
void Em003LesserDaemon::InitMindows() {
    atn::MindowsFolder* folder = mUnk16E8.CreateFolder("Em003_LesserDaemon");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddInt("Phase", &mPhase, 0, 5, 1, 0, 0);
    folder->AddInt("AngryCount1", &mAngryCount[0], 0, 10000, 1, 0, 0);
    folder->AddInt("WaitCount1", &mWaitCount[0], 0, 10000, 1, 0, 0);
    folder->AddInt("AngryWaitCount1", &mAngryWaitCount[0], 0, 10000, 1, 0, 0);
    folder->AddInt("AngryCount2", &mAngryCount[2], 0, 10000, 1, 0, 0);
    folder->AddInt("WaitCount2", &mWaitCount[2], 0, 10000, 1, 0, 0);
    folder->AddInt("AngryWaitCount2", &mAngryWaitCount[2], 0, 10000, 1, 0, 0);
    folder->AddInt("AngryCount3", &mAngryCount[4], 0, 10000, 1, 0, 0);
    folder->AddInt("WaitCount3", &mWaitCount[4], 0, 10000, 1, 0, 0);
    folder->AddInt("AngryWaitCount3", &mAngryWaitCount[4], 0, 10000, 1, 0, 0);
    folder->AddInt("BarrierHitCount1", &mBarrierHitCount[0], 0, 10000, 1, 0, 0);
    folder->AddInt("BarrierHitCount2", &mBarrierHitCount[2], 0, 10000, 1, 0, 0);
    folder->AddInt("BarrierHitCount3", &mBarrierHitCount[4], 0, 10000, 1, 0, 0);
}
