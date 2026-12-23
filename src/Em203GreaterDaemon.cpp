#include "Em203GreaterDaemon.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <boost/function.h>

#include "BattleTask.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "HomingBullet.h"
#include "PlayerManager.h"
#include "Random.h"
#include "SkillEffectManager.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

static const float PI = 3.1415927f;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
// Draws a point.
void fn_80063D3C(atn::DrawHelper* helper, const atn::Vector3* position, unsigned int color, float size, float arg4);
// Gives a character the result of an attack without a skill.
void fn_80108C10(BattleTask* battle, const AttackInfo::Unk64& result, const atn::Vector3& position, CharaTask* attacker,
                 CharaTask* target, int, int);
void fn_80168E60(CharaTask* chara);
void fn_8059B670(SkillEffectManager* manager, const db::Skill* skill, CharaTask* owner, CharaTask* target,
                 const atn::Vector3* position, const atn::Vector3* rotation, const boost::function<void()>& callback,
                 float scale);
}

// Angle of the breath at its start and at its end, in degrees.
float lbl_8087DC38 = -15.0f;
float lbl_8087DC3C = -70.0f;

static inline float LengthXZ(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}

static inline atn::Matrix3x4 ZeroMatrix() {
    atn::Matrix3x4 result;
    memset(&result, 0, sizeof(result));
    return result;
}

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

inline void Em203GreaterDaemon::Unk1674::Clear() {
    mUnk0C = ZeroMatrix();
    mUnk3C = ZeroMatrix();
    mUnk70 = 0;
    mUnk00 = lbl_807C7030;
    mUnk6C = 0;
}

inline void Em203GreaterDaemon::ResetAction() {
    mUnk14B4 = 0;
    mUnk14B8 = 0;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    mUnk1510 = 0.0f;
    mUnk15D4 = 0;
}

inline void Em203GreaterDaemon::StartGroundWait() {
    mActionMode = 14;
    ResetAction();
    SetControlMode(6);
    SetUnk560(4);
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x153, 0.0f, 1, 0, 0.1f, 1);
}

inline void Em203GreaterDaemon::StartTakeOff() {
    ResetAction();
    mActionMode = 17;
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 10, 0.0f, 0, 0, 0.1f, 1);
    SetControlMode(6);
    SetUnk560(4);
    GameScene* scene = GameTask::GetInstance()->GetScene();
    int no = scene->fn_803C1560(mPosition, fn_80179D44(), 0, 1, -1.0f, 1);
    const GameScene::Unk98* point = &scene->mUnk98[no - 1];
    mUnk151C = point->mPosition - mPosition;
    mUnk1528 = atn::NormalizeAngle(GetRotation(mUnk1978 - point->mPosition).y - mRotation.y);
    mUnk153C = 0;
}

// The stun starts only after the damage on the ground, and not during some actions.
inline bool Em203GreaterDaemon::IsStunEnable(int mode) const {
    if (mUnk14C0 != 3) {
        return false;
    }
    if (mode == 13) {
        return false;
    }
    if (mode == 19) {
        return false;
    }
    if (mode == 11) {
        if (mUnk14B4 == 0 && mModel.GetMotionFrame(0) <= 50.0f) {
            return false;
        }
    }
    return true;
}

inline void Em203GreaterDaemon::LookAtCenter() {
    mRotation.y = GetRotation((mUnk1978 - mPosition).GetNormalize()).y;
}

inline bool Em203GreaterDaemon::IsWaitEnd() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 2.0f) {
        mRotation.y = GetRotation((mUnk1978 - mPosition).GetNormalize()).y;
        return true;
    }
    return false;
}

Em203GreaterDaemon::Em203GreaterDaemon(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B0(0), mUnk14B4(0), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0),
      mUnk14C8(0), mSpecialBreathID(0), mCenterPoint(0), mUnk1510(0.0f), mUnk1514(0.0f), mFlyingDist(1695.0f),
      mUnk1544(0), mUnk1548(0), mUnk154C(0), mUnk1558(0.0f), mUnk15D4(0), mUnk15E4(0.0f), mUnk1628(0),
      mUnk162C(0), mUnk1640(0), mUnk1974(0), mUnk1990(0), mFlySpeed(0.1f), mBulletSpeed(3.0f), mAngryAttachWaitTime(3),
      mAbsorbTime(1), mAbsorbNum(3), mAbsorbValue(10), mBreathExplodeDelay(20), mGrandTime(5), mGrandAttackTime(35),
      mGrandBreathTime(35) {
    mUnk12A5_40 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_em203_00_00.csv");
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
    mUnk1984.VFunc01(fileName.c_str());
    mUnk1504 = 0x34;
    mUnk1508 = 0x33;
    mUnk152C = 0;
    mUnk1530 = 0;
    mUnk151C.Set(0.0f, 0.0f, 0.0f);
    mUnk1944.mUnk00.LoadRequest("/effect/hateline/hate_line_06a.eff");
    mUnk1944.mUnk0C.LoadRequest("/effect/hateline/ef_ui003_01.eff");
    mUnk192C.mUnk00.LoadRequest("/effect/hateline/hate_line_06a.eff");
    mUnk192C.mUnk0C.LoadRequest("/effect/hateline/hate_line_06b.eff");
    mUnk195C.mUnk00.LoadRequest("/effect/hateline/hate_line_03a.eff");
    mUnk195C.mUnk0C.LoadRequest("/effect/hateline/hate_line_03b.eff");
    mUnk15B8.LoadRequest("/effect/hateline/ef_bs014a.efp");
    mUnk155C.LoadRequest("/effect/hateline/ef_bs012a.efp");
    mUnk1568.LoadRequest("/effect/hateline/ef_bs012b_01.eff");
    mUnk1574.LoadRequest("ef_ev093.efp");
    mUnk15D8.LoadRequest("/effect/ef_mb005c.efp");
    mUnk1634.LoadRequest("/effect/ef_bs034c.efp");
}

Em203GreaterDaemon::~Em203GreaterDaemon() {}

bool Em203GreaterDaemon::Query() {
    if (!fn_8013655C() && !mUnk1984.IsLoading() && !mUnk15B8.IsLoading() && !mUnk155C.IsLoading() &&
        !mUnk1568.IsLoading() && !mUnk1574.IsLoading() && !mUnk1944.IsLoading() && !mUnk192C.IsLoading() &&
        !mUnk195C.IsLoading() && !mUnk15D8.IsLoading() && !mUnk1634.IsLoading()) {
        mPointMove.SetUnkA0(2);
        fn_80288E30(1.0f);
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        GameScene* scene = GameTask::GetInstance()->GetScene();
        if (mUnk1984.GetBuffer() != 0 && scene != 0) {
            atn::Csv csv(mUnk1984.GetBuffer(), mUnk1984.GetSize());
            int skill;
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "FlyingDist") == 0) {
                    mFlyingDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "FlySpeed") == 0) {
                    mFlySpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "HoverSpeed") == 0) {
                    mHoverSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "BulletSpeed") == 0) {
                    mBulletSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "LimitAngle") == 0) {
                    mLimitAngle = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "AngryAttachWaitTime") == 0) {
                    mAngryAttachWaitTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AbsorbTime") == 0) {
                    mAbsorbTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AbsorbNum") == 0) {
                    mAbsorbNum = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AbsorbValue") == 0) {
                    mAbsorbValue = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "StunTime") == 0) {
                    mStunTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "StunAttackNum") == 0) {
                    mStunAttackNum = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "BreathExplodeDelay") == 0) {
                    mBreathExplodeDelay = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GrandTime") == 0) {
                    mGrandTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GrandAttackTime") == 0) {
                    mGrandAttackTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GrandBreathTime") == 0) {
                    mGrandBreathTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "Arganan") == 0) {
                    int id = atn::atoi(csv.GetNextCell());
                    mArganan = PlayerManager::GetInstance()->FindByField58(id);
                } else if (strcmp(cell, "FlyPoint") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
                        if (point != 0) {
                            mFlyPoint.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "HoverPoint") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
                        if (point != 0) {
                            mHoverPoint.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "CenterPoint") == 0) {
                    int id = atn::atoi(csv.GetNextCell());
                    mCenterPoint = GameTask::GetInstance()->GetScene()->FindPoint(id);
                } else if (strcmp(cell, "1stStepSkill") == 0) {
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mStepSkill[0].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "2ndStepSkill") == 0) {
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mStepSkill[1].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "3rdStepSkill") == 0) {
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mStepSkill[2].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "4thStepSkill") == 0) {
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mStepSkill[3].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "5thStepSkill") == 0) {
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mStepSkill[4].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "LaserID") == 0) {
                    mLaserID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "BreathID") == 0) {
                    mBreathID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "FlareID") == 0) {
                    mFlareID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "AbsorbSkill") == 0) {
                    mAbsorbSkill = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "TackleID") == 0) {
                    mTackleID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "ClawID") == 0) {
                    mClawID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "SpecialBreathID") == 0) {
                    mSpecialBreathID = db::GetSkill(::atoi(csv.GetNextCell()));
                }
            } while (csv.NextLine());
        }
        fn_802914F8();
        const GameScene::Point* point = GameTask::GetInstance()->GetScene()->FindPoint(1001);
        if (point != 0) {
            mUnk1978 = point->mPosition;
        } else {
            mUnk1978.Set(0.0f, 200.0f, 0.0f);
        }
        mRotation.y = atn::fn_80011034((mUnk1978 - mPosition).GetNormalize()).y;
        return true;
    }
    return false;
}

void Em203GreaterDaemon::LoopExecute() {
    fn_8028ADF4();
    if (mAIData.mUnkC0 == 0) {
        SetControlMode(3);
    } else {
        if (mArganan != 0) {
            mArganan->SetTaskPause(1);
            mArganan->fn_80145334();
            mArganan->mColliCapsule.ClearFlags(1);
        }
        mUnk14B8++;
        if (mUnk14B0 != 0) {
            switch (mActionMode) {
            case 7:
                fn_8028BFE0();
                break;
            case 9:
                fn_8028C834();
                break;
            case 10:
                fn_8028CB38();
                break;
            case 21:
                fn_8028F1D0();
                break;
            case 11:
                fn_8028CFE0();
                break;
            case 12:
                fn_8028D5C8();
                break;
            case 13:
                fn_8028DF34();
                break;
            case 15:
                fn_8028E1A0();
                mUnk153C++;
                break;
            case 16:
                fn_8028E488();
                mUnk153C++;
                break;
            case 14: {
                atn::Vector3 target(mUnk14B0->GetPosition());
                atn::Vector3 distance(target - mPosition);
                LengthXZ(distance);
                if ((mStatus.mUnk0C & 4) != 4) {
                    if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.4f) {
                        mUnk14C0 = 4;
                    } else {
                        mUnk14C0 = 0;
                    }
                    ResetAction();
                    mActionMode = 17;
                    mModel.SetUnk34C(1);
                    mModel.SetUnk20(0, 1.0f);
                    mModel.SetMotionSpeed(0, 1.0f);
                    mModel.SetMotion(0, 10, 0.0f, 0, 0, 0.1f, 1);
                    SetControlMode(6);
                    SetUnk560(4);
                    GameScene* scene = GameTask::GetInstance()->GetScene();
                    int no = scene->fn_803C1560(mPosition, fn_80179D44(), 0, 1, -1.0f, 1);
                    const GameScene::Unk98* point = &scene->mUnk98[no - 1];
                    mUnk151C = point->mPosition - mPosition;
                    mUnk1528 = atn::NormalizeAngle(GetRotation(mUnk1978 - point->mPosition).y - mRotation.y);
                    mUnk153C = 0;
                } else {
                    fn_8028B75C(1);
                }
                mUnk153C++;
                break;
            }
            case 17: {
                float start = 24.999f;
                float length = 20.0f;
                float frame = mModel.GetMotionFrame(0);
                if (frame >= start && frame < start + length) {
                    mPosition += mUnk151C / length * atn::RenderConfig::instance_->mFrameStep;
                    mRotation.y += mUnk1528 / length * atn::RenderConfig::instance_->mFrameStep;
                } else if (mModel.GetMotionFrame(0) > start + length) {
                    LookAtCenter();
                }
                if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0) - 2.0f) {
                    fn_8028F4AC();
                }
                break;
            }
            case 18:
                fn_8028E800();
                break;
            case 19:
                fn_8028EDC4();
                break;
            case 20:
                fn_8028EF20();
                break;
            default:
                if (IsWaitEnd()) {
                    fn_8028B47C();
                }
                break;
            }
        }
    }
    fn_8014C540();
    fn_80145334();
}

void Em203GreaterDaemon::Draw() {
    fn_80149A30();
}

void Em203GreaterDaemon::Damaged(AttackInfo& info, int a) {
    bool down = mStatus.fn_8029597C();
    info.mUnk10 *= 0.0f;
    if (mUnk14C8 != 0 || info.mSkill == mAbsorbSkill) {
        info.mUnk64.mUnk04 = 0;
        info.mUnk4C = 0;
        return;
    }
    if (mActionMode == 18) {
        info.mUnk0C |= 0x80;
    }
    fn_80151448(info);
    DamagedSub(info);
    if (mActionMode != 21 && info.mSkill != 0) {
        if ((info.mSkill->mUnkAC & 0x40000) == 0x40000) {
            if (IsStunEnable(mActionMode)) {
                mActionMode = 20;
                ResetAction();
                SetControlMode(6);
                SetUnk560(4);
                mUnk590 = BattleTask::GetInstance()->GetHitId();
                mModel.SetUnk34C(1);
                mModel.SetUnk20(0, 1.0f);
                mModel.SetMotionSpeed(0, 0.5f);
                mModel.SetMotion(0, 0x37, 0.0f, 0, 0, 0.1f, 1);
                mUnk14B4 = 0;
                mUnk151C = atn::Vector3(0.0f, -80.0f, 0.0f);
                mUnk1528 = 0.0f;
                mUnk1974 = 0;
                atn::EffectManager::GetInstance()->GroupClear(this, -2, 1);
            }
        } else if (!down && (mStatus.mUnk0C & 4) == 4) {
            ResetAction();
            mActionMode = 19;
            SetControlMode(3);
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x37, 0.0f, 0, 0, 0.1f, 1);
            atn::EffectManager::GetInstance()->GroupClear(this, -2, 1);
            mStatus.fn_80133130(4, 600, 0);
            mUnk14C0 = 3;
            if (GameTask::GetInstance()->GetLocalFlag(230) == 0) {
                GameTask::GetInstance()->SetLocalFlag(230, 1);
            }
        }
    }
}

void Em203GreaterDaemon::DamagedSub(AttackInfo& info) {
    if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.1f && mUnk14C8 == 0) {
        mUnk14C8 = 1;
        if ((mStatus.mUnk0C & 4) == 4) {
            mStatus.ClearCondition(4);
            fn_80168E60(this);
        }
    }
    if ((unsigned int)(mActionMode - 6) <= 6 && info.mSkill != 0 && info.mUnk44 == 2) {
        const db::Skill* skill = db::GetSkill(info.mSkill->mUnk6C);
        if (info.mAttacker != 0 && skill != 0 && skill->mId != 0 && skill->mUnk02 != 7) {
            info.mUnk94 |= 0x20000000;
            atn::Vector3 position(mPosition + (info.mAttacker->mPosition - mPosition) * 0.5f);
            if (mCenterPoint != 0) {
                atn::Vector3 direction(position - mCenterPoint->mPosition);
                if (direction.fn_8000D3A4() > 100.0f) {
                    direction.fn_800F7FF0();
                    direction *= GetRandom(80.0f, 100.0f);
                    position = mCenterPoint->mPosition + direction;
                    position.y += 100.0f;
                }
            }
            fn_8059B670(SkillEffectManager::instance_, skill, info.mAttacker, 0, &position, &lbl_807C7030,
                        boost::function<void()>(), 1.0f);
        }
    }
}

bool Em203GreaterDaemon::vfunc55() {
    if (mActionMode == 11 && mUnk14B4 == 0) {
        if (220.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 225.0f) {
            return true;
        }
    } else if (mActionMode == 9 && mUnk14B4 == 1) {
        if (27.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 33.0f) {
            return true;
        }
    }
    return false;
}

void Em203GreaterDaemon::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mRadius = 5.0f;
    sphere.mPosition = mModel.GetNodeMatrix("tail")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 10.0f;
    sphere.mPosition = mModel.GetNodeMatrix("head")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 5.0f;
    sphere.mPosition = mModel.GetNodeMatrix("rightmiddle1")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 5.0f;
    sphere.mPosition = mModel.GetNodeMatrix("leftmiddle1")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 20.0f;
    sphere.mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 10.0f;
    sphere.mPosition = mModel.GetNodeMatrix("leftfoot")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    sphere.mRadius = 10.0f;
    sphere.mPosition = mModel.GetNodeMatrix("rightfoot")->GetTranslation();
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 1;
}

void Em203GreaterDaemon::UpdateDamageSphere() {
    if (mDamageSpheres.empty()) {
        return;
    }
    int i = 0;
    mDamageSpheres[i].mRadius = 25.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("tail")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 12.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("head")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 8.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("rightmiddle1")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 8.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("leftmiddle1")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 20.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 10.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("leftfoot")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 10.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("rightfoot")->GetTranslation();
}

atn::Vector3 Em203GreaterDaemon::GetTargetPosition(int a) const {
    atn::Vector3 position(mPosition);
    if (a == 0) {
        position = mPosition;
    } else {
        position = mModel.GetNodeMatrix("tail")->GetTranslation();
    }
    return position;
}

void Em203GreaterDaemon::fn_8028AA38(const atn::Vector3* points, float rate) {
    atn::Vector3 position(atn::fn_8028AC70(points[0], points[1], points[2], points[3], rate < 1.0f ? rate : 1.0f));
    atn::Vector3 direction(position - mPosition);
    direction.fn_800F7FF0();
    atn::Vector3 rotation(atn::fn_80011034(direction));
    if (mActionMode == 7) {
        mUnk1514 += (position - mPosition).fn_8000D3A4();
    }
    mPosition = position;
    atn::Vector3 before(points[1] - points[0]);
    atn::Vector3 current(points[2] - points[1]);
    atn::Vector3 after(points[3] - points[2]);
    if (before.GetSquareLength() < 0.0001f) {
        before = current;
    }
    if (after.GetSquareLength() < 0.0001f) {
        after = current;
    }
    before.fn_800F7FF0();
    current.fn_800F7FF0();
    after.fn_800F7FF0();
    float beforeAngle = atn::fn_80011034(before).y;
    float currentAngle = atn::fn_80011034(current).y;
    float afterAngle = atn::fn_80011034(after).y;
    float start = atn::NormalizeAngle(currentAngle - beforeAngle);
    float end = atn::NormalizeAngle(afterAngle - currentAngle);
    atn::Lerp(start, end, rate);
    if (mActionMode == 7) {
        mRotation.y = atn::NormalizeAngle(atn::fn_80011034(mUnk1978 - mPosition).y) - PI / 2.0f;
    } else {
        mRotation.y = atn::NormalizeAngle(atn::fn_80011034(mUnk1978 - mPosition).y);
    }
}

void Em203GreaterDaemon::fn_8028ADF4() {
    CharaTask* target = mUnk14B0;
    int kind = mUnk1640;
    if (mActionMode == 11) {
        if (PlayerManager::GetInstance()->GetHead()->GetUnk12A4_10()) {
            mUnk1640 = 3;
        } else {
            mUnk1640 = 2;
        }
        mUnk14B0 = PlayerManager::GetInstance()->GetHead();
    } else if (mActionMode == 12) {
        mUnk1640 = 1;
        mUnk14B0 = mArganan;
    } else {
        mUnk1640 = 0;
        if (PlayerManager::GetInstance()->GetHead()->GetUnk12A4_10()) {
            mUnk14B0 = PlayerManager::GetInstance()->GetHead();
        } else {
            mUnk14B0 = mAIData.mTarget;
        }
    }
    if (mUnk14B0 == 0) {
        mUnk14B0 = PlayerManager::GetInstance()->GetHead();
    }
    if (mUnk1640 != kind || mUnk14B0 != target) {
        atn::EffectManager::GetInstance()->GroupClear(mUnk1674, 0, 0);
        fn_802914F8();
        fn_8029207C();
    }
    fn_802921F8();
}

void Em203GreaterDaemon::fn_8028AFD8(int curve) {
    bool arrived = false;
    float step;
    if (mActionMode == 7) {
        step = 1.0f / mFlySpeed;
    } else {
        step = 1.0f / mHoverSpeed;
    }
    int previous;
    int from;
    int to;
    int next;
    if (mActionMode == 7) {
        int start = GameTask::GetInstance()->GetScene()->fn_803C1560(mUnk152C->mPosition, fn_80179D44(), 0, 2, -1.0f, 1);
        int end = GameTask::GetInstance()->GetScene()->fn_803C1560(mUnk1530->mPosition, fn_80179D44(), 0, 2, -1.0f, 1);
        from = mUnk1504;
        previous = mUnk1508;
        to = GameTask::GetInstance()->GetScene()->GetNextPoint(from, end);
        if (to == 0) {
            to = GameTask::GetInstance()->GetScene()->GetNextPoint(from, start);
        }
        mUnk150C = to;
        next = GameTask::GetInstance()->GetScene()->GetNextPoint(to, end);
        if (next == 0) {
            next = GameTask::GetInstance()->GetScene()->GetNextPoint(from, start);
        }
    } else if (mActionMode == 8) {
        int start = GameTask::GetInstance()->GetScene()->fn_803C1560(mUnk152C->mPosition, fn_80179D44(), 0, 1, -1.0f, 1);
        int end = GameTask::GetInstance()->GetScene()->fn_803C1560(mUnk1530->mPosition, fn_80179D44(), 0, 1, -1.0f, 1);
        from = mUnk1504;
        previous = mUnk1508;
        to = GameTask::GetInstance()->GetScene()->GetNextPoint(from, end);
        if (to == 0) {
            to = start;
        }
        mUnk150C = to;
        next = GameTask::GetInstance()->GetScene()->GetNextPoint(to, end);
        if (next == 0) {
            next = start;
        }
    }
    atn::Vector3 points[4];
    points[0] = GameTask::GetInstance()->GetScene()->mUnk98[previous - 1].mPosition;
    points[1] = GameTask::GetInstance()->GetScene()->mUnk98[from - 1].mPosition;
    points[2] = GameTask::GetInstance()->GetScene()->mUnk98[to - 1].mPosition;
    points[3] = GameTask::GetInstance()->GetScene()->mUnk98[next - 1].mPosition;
    if (curve != 0) {
        (points[2] - points[1]).fn_8000D3A4();
        mUnk1510 += step;
        fn_8028AA38(points, mUnk1510);
        if (mUnk1510 >= 1.0f) {
            arrived = true;
        }
    } else {
        float previousLength = LengthXZ(points[0] - mPosition);
        float length = LengthXZ(points[2] - mPosition);
        if (length < previousLength) {
            arrived = true;
        }
    }
    if (arrived) {
        mUnk1508 = mUnk1504;
        mUnk1504 = to;
        mUnk1510 = 0.0f;
    }
    if (mUnk1990 != 0) {
        int no = GameTask::GetInstance()->GetScene()->fn_803C1560(mUnk14B0->GetPosition(), fn_80179D44(), 0, 1, -1.0f, 1);
        fn_80063D3C(atn::DrawHelper::instance_, &GameTask::GetInstance()->GetScene()->mUnk98[no - 1].mPosition, 0xFF0000FF,
                    10.0f, 10000.0f);
    }
}

void Em203GreaterDaemon::fn_8028B47C() {
    if (mUnk14B0 == 0) {
        return;
    }
    atn::Vector3 target(mUnk14B0->GetPosition());
    float length = (target - mPosition).fn_8000D3A4();
    if (mUnk14C8 != 0) {
        fn_80292C9C();
        fn_8028F560();
        return;
    }
    int next = mUnk14C0;
    if (next == 0) {
        bool found = fn_80292C9C();
        if (mUnk152C == mUnk1530 || !found) {
            mUnk14C0 = 1;
        } else {
            fn_8028F560();
            if (mUnk14C4 == 0) {
                mUnk14C0 = 1;
                mUnk14C4 = 1;
            } else {
                mUnk14C0 = 2;
            }
        }
    } else if (next == 1) {
        fn_8028FB30();
        mUnk14C0 = 0;
    } else if (next == 3) {
        mUnk14C0 = 0;
    } else if (next == 4) {
        fn_8029055C();
        mUnk14C0 = 0;
    } else if (next == 2) {
        std::vector<int>& skill = mStepSkill[0];
        if (!skill.empty()) {
            switch (skill[mUnk1628]) {
            case 1:
                if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.4f) {
                    fn_8029055C();
                } else if (fn_80291390(mFlareID)) {
                    fn_8028F8E4();
                }
                break;
            case 5:
                fn_8028FC28();
                break;
            case 2:
                fn_8028FA60();
                break;
            case 3:
                if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.5f) {
                    fn_8028F998();
                } else if (fn_80291390(mFlareID)) {
                    fn_8028F8E4();
                }
                break;
            }
            mUnk1628++;
            if (mUnk1628 >= (int)mStepSkill[mUnk14BC].size()) {
                mUnk1628 = 0;
            }
            if (mUnk1628 == 0) {
                int flag = GameTask::GetInstance()->GetLocalFlag(155);
                next = 1;
                if (flag == 0) {
                    next = 2;
                }
            }
        }
        mUnk14C0 = next;
    }
}

void Em203GreaterDaemon::fn_8028B75C(int force) {
    if (mUnk14C8 != 0) {
        mUnk14C0 = 0;
        StartTakeOff();
        return;
    }
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 position(mModel.GetNodeMatrix("spine")->GetTranslation());
    atn::Vector3 direction(target - position);
    direction.y = 0.0f;
    float length = direction.fn_8000D3A4();
    if (length < 0.00001f) {
        direction.Set(0.0f, 0.0f, 1.0f);
        length = 0.1f;
    } else {
        direction.fn_800F7FF0();
    }
    float limit = -0.5f;
    atn::Vector3 front(fn_8014052C());
    if (direction.fn_801A03E8(front) > limit) {
        if (length <= 45.0f + mClawID->mUnk40) {
            if (force == 0 || mUnk14B8 > mGrandAttackTime) {
                fn_8028FDB0();
            }
        } else if ((mStatus.mUnk0C & 4) != 4) {
            if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.4f) {
                mUnk14C0 = 4;
            } else {
                mUnk14C0 = 0;
            }
            StartTakeOff();
        } else {
            fn_80290088();
        }
    } else {
        fn_80290088();
    }
}

void Em203GreaterDaemon::fn_8028BFE0() {
    if (mUnk14B4 == 0) {
        float end = mModel.GetMotionEndFrame(0) - 2.0f;
        if (mModel.GetMotionFrame(0) >= end) {
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x143, 0.0f, 1, 0, 0.1f, 1);
            mUnk14B4 = 1;
            mPosition = mUnk152C->mPosition;
            mUnk14B8 = 0;
        } else {
            mPosition += mUnk151C / end;
            mRotation.y += mUnk1528 / end;
        }
    } else if (mUnk14B4 == 1) {
        int no = GameTask::GetInstance()->GetScene()->fn_803C1560(mUnk1530->mPosition, fn_80179D44(), 0, 2, -1.0f, 1);
        if (mUnk150C == no && mUnk1514 > mFlyingDist) {
            if (mUnk14C8 != 0) {
                if (GameTask::GetInstance()->GetLocalFlag(20) == 0) {
                    GameTask::GetInstance()->SetLocalFlag(20, 1);
                }
            } else {
                mModel.SetUnk34C(1);
                mModel.SetUnk20(0, 1.0f);
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 0x144, 0.0f, 0, 0, 0.1f, 1);
                mUnk14B4 = 2;
                mUnk1514 = 0.0f;
                GameScene* scene = GameTask::GetInstance()->GetScene();
                int end = scene->fn_803C1560(mUnk1530->mPosition, fn_80179D44(), 0, 1, -1.0f, 1);
                mUnk151C = scene->mUnk98[end - 1].mPosition - mPosition;
                mUnk1528 = atn::NormalizeAngle(GetRotation(mUnk1978 - mUnk1530->mPosition).y - mRotation.y);
                return;
            }
        }
        fn_8028AFD8(1);
    } else if (mUnk14B4 == 2) {
        float end = mModel.GetMotionEndFrame(0) - 2.0f;
        if (mModel.GetMotionFrame(0) >= end) {
            fn_8028F4AC();
            mRotation.y = GetRotation((mUnk1978 - mPosition).GetNormalize()).y;
            GameScene* scene = GameTask::GetInstance()->GetScene();
            int no = scene->fn_803C1560(mUnk1530->mPosition, fn_80179D44(), 0, 1, -1.0f, 1);
            mPosition = scene->mUnk98[no - 1].mPosition;
        } else {
            mPosition += mUnk151C / end;
            mRotation.y += mUnk1528 / end;
        }
    }
}

void Em203GreaterDaemon::fn_8028C834() {
    if (mUnk14B4 == 0) {
        if (fn_802913B0() && mModel.GetMotionFrame(0) >= 28.0f) {
            SetControlMode(6);
            SetUnk560(0x1E);
            mUnk14B4 = 1;
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.1f, 1);
        }
    } else if (mUnk14B4 == 1) {
        if (mModel.GetMotionFrame(0) >= 31.0f) {
            const wchar_t* format = lbl_8087F1E4->GetText(94);
            wchar_t text[256];
            atn::swprintf(text, format, mUnk60->mName);
            BattleTask::GetInstance()->fn_80109828((const char*)text);
            atn::Vector3 position(mModel.GetNodeMatrix("chin")->GetTranslation());
            atn::Vector3 direction(mUnk14B0->GetPosition() - position);
            direction.GetNormalize();
            BattleTask::GetInstance()->Throw(this, mUnk15D0, position, direction, 0, 0x100, 0, 0.0f, 1.0f);
            mUnk14B4 = 2;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 2.0f) {
        fn_8028F4AC();
    }
}

void Em203GreaterDaemon::fn_8028CB38() {
    if (mUnk14B4 == 0) {
        if (fn_802913B0() && mModel.GetMotionFrame(0) >= 28.0f) {
            SetControlMode(6);
            SetUnk560(0x1E);
            mUnk14B4 = 1;
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x14F, 0.0f, 0, 0, 0.1f, 1);
            fn_80290674();
            mUnk14B8 = 0;
            mUnk1550 = BattleTask::GetInstance()->GetHitId();
            mUnk1554 = BattleTask::GetInstance()->GetHitId();
            if (GameTask::GetInstance()->GetLocalFlag(150) == 0) {
                GameTask::GetInstance()->SetLocalFlag(150, 1);
            }
            mUnk1558 = (mUnk14B0->GetPosition() - mPosition).fn_801C3910();
            atn::EffectManager::GetInstance()->fn_800F7FA8(this, 1000);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk155C, &mModel, 1);
        }
    } else if (mUnk14B4 == 1) {
        float end = mModel.GetMotionEndFrame(0);
        if (mModel.GetMotionFrame(0) > end) {
            fn_8028F4AC();
        }
        if (75.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) < 150.0f) {
            if (mUnk154C == 0) {
                mUnk154C = 1;
                mUnk1548 = 0;
                atn::EffectManager::GetInstance()->GroupClear(this, 1000, 1);
                atn::EffectManager::GetInstance()->fn_800F7FA8(this, 1000);
                atn::EffectManager::GetInstance()->PlayEx(&mUnk1568, -1, 5, &mUnk1580, 0, 0, 1.0f, 0, 0, -1, 1);
            }
        } else if (mUnk154C != 0) {
            mUnk154C = 0;
            mUnk1548 = 0;
            atn::EffectManager::GetInstance()->GroupClear(this, 1000, 1);
        }
        if (mUnk154C != 0) {
            float rate = (mModel.GetMotionFrame(0) - 75.0f) / 75.0f;
            atn::Vector3 direction(0.0f, -1.0f, 0.0f);
            direction.fn_80011410(
                atn::RotMatrixX(atn::math::DegreeToRadian(atn::Lerp(lbl_8087DC38, lbl_8087DC3C, rate))));
            direction.fn_80011410(atn::EulerMatrix(mRotation));
            mUnk1580 = atn::EulerMatrix(atn::fn_80011034(direction));
            const atn::Matrix3x4* matrix = mModel.GetNodeMatrix("chin");
            atn::Vector3 position(matrix != 0 ? matrix->GetTranslation() : mPosition);
            mUnk1580.SetTranslation(position);
            mUnk1548++;
            if (mUnk1548 % 3 == 0) {
                atn::Vector3 start;
                atn::Vector3 end;
                start = position;
                end = start + direction * 1000.0f;
                atn::ColliEntry entry;
                if (fn_8004ED34(fn_801404F8(), &entry, &start, &end, 0x80000000, 0, 0)) {
                    atn::Vector3 hit(entry.mUnk04);
                    BattleTask::GetInstance()->Explode(this, mBreathID, mUnk1550, hit, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
                }
            }
            GameTask::GetInstance()->GetCamera().SetShake(1, 0.1f, 0.1f);
        }
    }
}

void Em203GreaterDaemon::fn_8028CFE0() {
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0) - 1.0f) {
            mRotation.y = GetRotation((mUnk1978 - mPosition).GetNormalize()).y;
            atn::EffectManager::GetInstance()->GroupClear(this, 0, 1);
            fn_8028F4AC();
            return;
        }
        if (mModel.GetMotionFrame(0) >= 10.0f && mModel.GetMotionFrame(0) < 11.0f) {
            if (GameTask::GetInstance()->GetLocalFlag(151) == 0) {
                GameTask::GetInstance()->SetLocalFlag(151, 1);
            }
        }
        if (mModel.GetMotionFrame(0) >= 32.0f && mModel.GetMotionFrame(0) < 33.0f) {
            atn::Vector3 offset(0.0f, 0.0f, 30.0f);
            fn_80232B7C(this, 0);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk15B8, &mModel, offset, lbl_807C7030, 2.0f);
        }
        if (mModel.GetMotionFrame(0) >= 212.0f && mModel.GetMotionFrame(0) < 213.0f) {
            SetControlMode(6);
            SetUnk560(0x1E);
            atn::EffectManager::GetInstance()->GroupClear(this, 0, 1);
            fn_80290AB4();
        }
        if (mModel.GetMotionFrame(0) <= 50.0f) {
            // Not used afterwards; the game computes it all the same.
            atn::Vector3 move(0.0f, 0.0f, 400.0f / mModel.GetMotionEndFrame(0));
            float rate = 1.0f / 50.0f;
            float angle = PI / 50.0f;
            mRotation.y += angle;
            mPosition += mUnk151C * rate;
        } else if (mModel.GetMotionFrame(0) >= 50.0f) {
            fn_802913B0();
        }
        if (mModel.GetMotionFrame(0) >= 20.0f && mModel.GetMotionFrame(0) <= 32.0f) {
            float speed = -190.0f / 12.0f;
            if (mPosition.y > 30.0f) {
                mPosition.y += speed;
            } else {
                mPosition.y = 30.0f;
            }
        }
        if (mModel.GetMotionFrame(0) >= 40.0f && mModel.GetMotionFrame(0) <= 55.0f) {
            float speed = 190.0f / 15.0f;
            if (mPosition.y < 220.0f) {
                mPosition.y += speed;
            } else {
                mPosition.y = 220.0f;
            }
        }
    }
}

void Em203GreaterDaemon::fn_8028D5C8() {
    bool end = true;
    if (mUnk162C < mAbsorbNum) {
        end = false;
        if (mUnk14B8 > mAbsorbTime * 30) {
            mUnk14B8 = 0;
            AttackInfo::Unk64 result;
            result.mUnk04 = mAbsorbValue;
            result.mUnk00 = 1;
            CharaStatusBase status(mArganan->mStatus);
            status.mHP = status.mHP - mAbsorbValue;
            memcpy(&mArganan->mStatus, &status, sizeof(status));
            fn_80108C10(BattleTask::GetInstance(), result, mArganan->mPosition + atn::Vector3(0.0f, 15.0f, 0.0f), this,
                        mArganan, 0, 0);
            atn::Vector3 position(mArganan->GetModel()->GetNodeMatrix("spine")->GetTranslation());
            atn::Vector3 target(GetModel()->GetNodeMatrix("spine")->GetTranslation());
            atn::Vector3 direction(target - position);
            direction.fn_80011410(atn::RotMatrixZ(PI / 4.0f));
            HomingParam param;
            param.mTarget = this;
            param.mUnk18 = 5.0f;
            param.mUnk04 = 0.3f;
            param.mUnk0C = mBulletSpeed;
            param.mUnk14 = mLaserID->mUnk5C;
            param.mUnk10 = atn::math::DegreeToRadian(mLimitAngle);
            BattleTask::GetInstance()->Throw(mArganan, mAbsorbSkill, position, direction, &param, 4, 0, 0.0f, 1.0f);
            fn_80232B7C(0, 0);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk1634, &mArganan->mModel, 1.0f);
            mUnk162C++;
        }
    }
    if (mModel.mMotionSets[0].mMotionNo == 0x13F) {
        end = false;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
        }
        if (mModel.GetMotionFrame(0) > 38.0f && mModel.GetMotionFrame(0) <= 39.0f) {
            GameTask::GetInstance()->GetCamera().SetShake(10, 3.0f, 3.0f);
        }
    }
    if (end && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 2.0f) {
        mUnk162C = 0;
        fn_8028F4AC();
    }
}

void Em203GreaterDaemon::fn_8028DF34() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartGroundWait();
        return;
    }
    if (mModel.GetMotionFrame(0) <= 42.0f) {
        float rate = 1.0f / 42.0f;
        mPosition += mUnk151C * rate;
    }
    if (mTackleID != 0) {
        if (mModel.GetMotionFrame(0) < 41.0f && mTackleID != 0 && mModel.GetMotionFrame(0) >= 40.0f) {
            GameTask::GetInstance()->GetCamera().SetShake(10, 1.0f, 2.0f);
            if (GameTask::GetInstance()->GetLocalFlag(160) == 0) {
                GameTask::GetInstance()->SetLocalFlag(160, 1);
            }
        }
    }
    if (mTackleID != 0 && mModel.GetMotionFrame(0) < 44.0f) {
        atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
        BattleTask::GetInstance()->Explode(this, mTackleID, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em203GreaterDaemon::fn_8028E1A0() {
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 direction(target - mPosition);
    LengthXZ(direction);
    direction.fn_800F7FF0();
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartGroundWait();
        return;
    }
    if (mModel.GetMotionFrame(0) <= 20.0f) {
        mRotation.y += atn::NormalizeAngle(mUnk1538 - mUnk1534) / 20.0f;
    }
    if ((mModel.GetMotionFrame(0) > 36.0f && mModel.GetMotionFrame(0) < 40.0f) ||
        (mModel.GetMotionFrame(0) > 56.0f && mModel.GetMotionFrame(0) < 60.0f)) {
        atn::Vector3 position(mModel.GetNodeMatrix("spine")->GetTranslation());
        position += fn_8014052C() * 20.0f;
        BattleTask::GetInstance()->Attack(0, 0, this, mClawID, mUnk590, 0.0f, 30, -1);
    } else {
        mUnk590 = BattleTask::GetInstance()->GetHitId();
    }
}

void Em203GreaterDaemon::fn_8028E488() {
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    float length = direction.fn_8000D3A4();
    direction.fn_800F7FF0();
    float frame = mModel.GetMotionFrame(0);
    if (frame > 21.0f && frame <= 38.0f) {
        mRotation.y += atn::NormalizeAngle(mUnk1538 - mUnk1534) / 17.0f;
        if (length > 50.0f) {
            mPosition += direction * 50.0f * 0.2f;
        }
    } else {
        mUnk1538 = GetRotation(direction).y;
    }
    if (frame >= mModel.GetMotionEndFrame(0)) {
        fn_8028B75C(0);
    }
}

void Em203GreaterDaemon::fn_8028E800() {
    if (mUnk14B4 == 0) {
        GameTask* game = GameTask::GetInstance();
        if (mModel.GetMotionFrame(0) < 24.0f) {
            atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
            if (mUnk1540 == 0) {
                game->mCamera.StartAttention(this, position);
                mUnk1540 = 1;
            } else {
                game->mCamera.mTarget = this;
                game->mCamera.mAttention.mPosition = position;
            }
        } else if (mUnk1540 != 0) {
            game->mCamera.EndAttention();
            mUnk1540 = 0;
        }
        if (mTackleID != 0 && mModel.GetMotionFrame(0) < 36.0f && mTackleID != 0 && mModel.GetMotionFrame(0) >= 35.0f) {
            GameTask::GetInstance()->GetCamera().SetShake(10, 1.0f, 2.0f);
        }
        mPosition += mUnk151C / mModel.GetMotionEndFrame(0);
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x1E2, 0.0f, 1, 0, 0.1f, 1);
            mUnk14B8 = 0;
            mUnk14B4 = 1;
        }
    } else if (mUnk14B4 == 1) {
        if (mUnk14B8 > mStunTime * 30) {
            mUnk14C0 = 2;
            mUnk1974 = 0;
            StartTakeOff();
        }
    }
}

void Em203GreaterDaemon::fn_8028EDC4() {
    GameTask* game = GameTask::GetInstance();
    if (mModel.GetMotionFrame(0) < 20.0f) {
        atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
        if (mUnk1540 == 0) {
            game->mCamera.StartAttention(this, position);
            mUnk1540 = 1;
        } else {
            game->mCamera.mTarget = this;
            game->mCamera.mAttention.mPosition = position;
        }
    } else if (mUnk1540 != 0) {
        game->mCamera.EndAttention();
        mUnk1540 = 0;
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk1974 = 0;
        fn_8028FC28();
    }
}

void Em203GreaterDaemon::fn_8028EF20() {
    GameTask* game = GameTask::GetInstance();
    if (mModel.GetMotionFrame(0) < 30.0f) {
        atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
        if (mUnk1540 == 0) {
            game->mCamera.StartAttention(this, position);
            mUnk1540 = 1;
        } else {
            game->mCamera.mTarget = this;
            game->mCamera.mAttention.mPosition = position;
        }
    } else if (mUnk1540 != 0) {
        game->mCamera.EndAttention();
        mUnk1540 = 0;
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8028F4AC();
    }
    if (mModel.GetMotionFrame(0) <= 20.0f) {
        mPosition += mUnk151C / (20.0f / mModel.GetMotionSpeed(0));
    } else if (20.0f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 40.0f) {
        mPosition -= mUnk151C / (20.0f / mModel.GetMotionSpeed(0));
    }
}

void Em203GreaterDaemon::fn_8028F1D0() {
    if (mUnk14B4 == 0) {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0)) {
            mUnk14B4 = 1;
            mModel.SetUnk34C(1);
            mModel.SetUnk20(0, 1.0f);
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x14F, 0.0f, 0, 0, 0.1f, 1);
            fn_80232B7C(this, 1000);
            atn::EffectManager::GetInstance()->PlayEfp(mUnk155C, &mModel, 1.0f);
        }
    } else {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0)) {
            fn_8028F4AC();
        }
        if (80.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) < 150.0f) {
            mModel.SetMotionSpeed(0, 1.0f);
            if (mUnk154C == 0) {
                mUnk154C = 1;
                mUnk1548 = 0;
                atn::EffectManager::GetInstance()->GroupClear(this, 1000, 1);
                mUnk15B4 = 0.0f;
                mUnk15B0 = PlayerManager::GetInstance()->GetHead();
            }
        } else if (mUnk154C != 0) {
            mUnk154C = 0;
            mUnk1548 = 0;
        }
        if (mUnk154C != 0) {
            mUnk1548++;
            if (mUnk1548 % 4 == 0 && mUnk15B0 != 0) {
                fn_8029101C(mUnk15B0, mUnk15B4);
                mUnk15B0 = mUnk15B0->GetNext();
                if (mUnk15B0 == 0) {
                    mUnk15B0 = PlayerManager::GetInstance()->GetHead();
                }
                mUnk15B4 += PI * 0.6f;
            }
            GameTask::GetInstance()->GetCamera().SetShake(1, 0.1f, 0.1f);
        }
    }
}

void Em203GreaterDaemon::fn_8028F4AC() {
    ResetAction();
    mActionMode = 6;
    SetControlMode(3);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
    atn::EffectManager::GetInstance()->GroupClear(this, -2, 1);
}

void Em203GreaterDaemon::fn_8028F560() {
    ResetAction();
    mActionMode = 7;
    SetControlMode(3);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x142, 0.0f, 0, 0, 0.1f, 1);
    mUnk1504 = GameTask::GetInstance()->GetScene()->fn_803C1560(mUnk152C->mPosition, fn_80179D44(), 0, 2, -1.0f, 1);
    mUnk1508 = GameTask::GetInstance()->GetScene()->fn_803C1560(mUnk152C->mPosition, fn_80179D44(), 0, 2, -1.0f, 1);
    mUnk151C = mUnk152C->mPosition - mPosition;
    mRotation.y = GetRotation((mUnk1978 - mPosition).GetNormalize()).y;
    mUnk1528 = -PI / 2.0f;
}

void Em203GreaterDaemon::fn_8028F8E4() {
    mActionMode = 9;
    ResetAction();
    SetControlMode(6);
    SetUnk560(0x1D);
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
}

void Em203GreaterDaemon::fn_8028F998() {
    mActionMode = 10;
    ResetAction();
    SetControlMode(6);
    SetUnk560(0x1D);
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
    fn_80291390(mBreathID);
}

void Em203GreaterDaemon::fn_8028FA60() {
    mActionMode = 11;
    ResetAction();
    SetControlMode(6);
    SetUnk560(0x1D);
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    mUnk14B4 = 0;
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x14A, 1.0f, 0, 0, 0.1f, 1);
    fn_80292DB4();
    fn_80291390(mLaserID);
}

void Em203GreaterDaemon::fn_8028FB30() {
    if (mArganan != 0) {
        mActionMode = 12;
        ResetAction();
        SetControlMode(6);
        SetUnk560(4);
        mUnk590 = BattleTask::GetInstance()->GetHitId();
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
        wchar_t text[256];
        atn::swprintf(text, lbl_8087F1E4->GetText(102), mUnk60->mName);
        BattleTask::GetInstance()->fn_80109828((const char*)text);
    }
}

void Em203GreaterDaemon::fn_8028FC28() {
    mActionMode = 13;
    ResetAction();
    mUnk153C = 0;
    SetControlMode(6);
    SetUnk560(4);
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x15E, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 target(mUnk1978);
    target.y = 200.0f;
    mUnk151C = target - mPosition;
    atn::Vector3 direction(mUnk151C.x, 0.0f, mUnk151C.z);
    direction.fn_800F7FF0();
    mUnk151C -= direction * 55.0f;
}

void Em203GreaterDaemon::fn_8028FDB0() {
    mActionMode = 15;
    ResetAction();
    SetControlMode(6);
    SetUnk560(4);
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x15F, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    mUnk1534 = mRotation.y;
    mUnk1538 = GetRotation(direction).y;
}

void Em203GreaterDaemon::fn_80290088() {
    mActionMode = 16;
    ResetAction();
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    float angle = atn::NormalizeAngle(GetRotation(direction).y - mRotation.y);
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 1.0f);
    if (angle < 0.0f) {
        mModel.SetMotion(0, 0x158, 0.0f, 0, 1, 0.1f, 1);
    } else {
        mModel.SetMotion(0, 0x159, 0.0f, 0, 1, 0.1f, 1);
    }
    mUnk1534 = mRotation.y;
    mUnk1538 = GetRotation(direction).y;
}

void Em203GreaterDaemon::fn_8029055C() {
    mActionMode = 21;
    ResetAction();
    SetControlMode(6);
    SetUnk560(4);
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    mUnk14B8 = 0;
    mUnk14B4 = 0;
    mModel.SetUnk34C(1);
    mModel.SetUnk20(0, 1.0f);
    mModel.SetMotionSpeed(0, 0.8f);
    mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
    fn_80232B7C(0, 0);
    atn::EffectManager::GetInstance()->PlayEfp(mUnk1574, mPosition, mRotation, 1.0f);
}

void Em203GreaterDaemon::fn_80290674() {
    atn::Vector3 position;
    atn::Vector3 offset(0.0f, 0.0f, 10.0f);
    atn::Vector3 rotation;
    offset.fn_80011410(atn::EulerMatrix(mRotation));
    position = mPosition + offset;
    rotation = GetRotation(mUnk14B0->GetPosition() - position);
}

void Em203GreaterDaemon::fn_80290AB4() {
    if (mLaserID == 0) {
        return;
    }
    int no = 0;
    for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
        atn::Vector3 position(GetModel()->GetNodeMatrix("spine")->GetTranslation());
        atn::Vector3 offset(0.0f, 0.0f, 30.0f);
        offset.fn_80011410(atn::GetRotationMatrix(*GetModel()->GetNodeMatrix("spine")));
        position += offset;
        float step = 360.0f / PlayerManager::GetInstance()->GetCount();
        atn::Vector3 direction(10.0f, 0.0f, 2.0f);
        direction.fn_80011410(atn::RotMatrixZ(atn::math::DegreeToRadian(step * no)));
        direction.fn_80011410(atn::EulerMatrix(mRotation));
        HomingParam param;
        if (PlayerManager::GetInstance()->GetHead()->GetUnk12A4_10()) {
            if (player != PlayerManager::GetInstance()->GetHead()) {
                continue;
            }
            param.mTarget = PlayerManager::GetInstance()->GetHead();
        } else {
            param.mTarget = player->IsUnkD() ? player : PlayerManager::GetInstance()->GetHead();
        }
        param.mUnk18 = 10.0f;
        param.mUnk04 = 0.3f;
        param.mUnk0C = mBulletSpeed;
        param.mUnk14 = mLaserID->mUnk5C;
        param.mUnk10 = atn::math::DegreeToRadian(mLimitAngle);
        BattleTask::GetInstance()->Throw(this, mLaserID, position, direction, &param, 0x504, 0, 0.0f, 1.0f);
        no++;
    }
}

void Em203GreaterDaemon::fn_8029101C(CharaTask* target, float angle) {
    if (mSpecialBreathID == 0) {
        return;
    }
    atn::Matrix3x4 matrix(atn::GetRotationMatrix(*GetModel()->GetNodeMatrix("chin")));
    atn::Vector3 position(GetModel()->GetNodeMatrix("chin")->GetTranslation());
    atn::Vector3 direction(2.0f, 0.0f, 2.0f);
    direction.fn_80011410(atn::RotMatrixZ(angle));
    direction.fn_80011410(atn::EulerMatrix(mRotation));
    HomingParam param;
    param.mTarget = target;
    param.mUnk18 = 10.0f;
    param.mUnk04 = 0.6f;
    param.mUnk0C = mBulletSpeed;
    param.mUnk14 = mLaserID->mUnk5C;
    param.mUnk10 = atn::math::DegreeToRadian(mLimitAngle);
    BattleTask::GetInstance()->Throw(this, mSpecialBreathID, position, direction, &param, 4, 0, 0.0f, 1.0f);
}

bool Em203GreaterDaemon::fn_80291390(const db::Skill* skill) {
    mUnk15D0 = skill;
    if (mUnk15D0 != 0) {
        mSkill = mUnk15D0;
        return true;
    }
    return false;
}

bool Em203GreaterDaemon::fn_802913B0() {
    mUnkFB8 = 0.0f;
    mUnkFBC = 0.0f;
    if (mUnk15D0 == 0) {
        return true;
    }
    if (mUnk15D4 > mUnk15D0->mUnkC0) {
        return true;
    }
    mUnk15D4++;
    mUnkFB8 = mUnk15D4;
    mUnkFBC = mUnk15D0->mUnkC0;
    return false;
}

atn::Vector3 Em203GreaterDaemon::vfunc20() {
    return mModel.GetNodeMatrix("neck")->GetTranslation() + atn::Vector3(0.0f, 5.0f, 0.0f);
}

void Em203GreaterDaemon::fn_802914F8() {
    for (int i = 0; i < 6; i++) {
        mUnk1674[i].Clear();
    }
}

void Em203GreaterDaemon::fn_802915F4(CharaTask* chara, int no, bool attack) {
    atn::Vector3 position(mModel.GetNodeMatrix("head")->GetTranslation());
    atn::Vector3 target(chara->GetModel()->GetNodeMatrix("spine1")->GetTranslation());
    mUnk1674[no].mUnk70 = chara;
    mUnk1674[no].mUnk00 = target - position;
    mUnk1674[no].mUnk00.fn_800F7FF0();
    mUnk1674[no].mUnk00 *= 30.0f;
    mUnk1674[no].mUnk0C.SetIdentity();
    mUnk1674[no].mUnk0C.Rotate(GetRotation(mUnk1674[no].mUnk00));
    mUnk1674[no].mUnk0C.SetTranslation(target);
    atn::Vector3 distance(target - position);
    atn::Vector3 rotation(GetRotation(distance));
    float length = distance.fn_8000D3A4();
    mUnk1674[no].mUnk3C.SetIdentity();
    mUnk1674[no].mUnk3C.SetTranslation(position);
    mUnk1674[no].mUnk3C.Rotate(rotation);
    mUnk1674[no].mUnk3C.Scale(1.0f, 1.0f, length);
    // The key is not a task here, any address is taken.
    fn_80232B7C((const atn::Task*)mUnk1674, 0);
    if (attack) {
        atn::EffectManager::GetInstance()->PlayEx(&mUnk1944.mUnk0C, -1, 5, &mUnk1674[no].mUnk0C, 0, 0, 1.0f, 0, 0, -1, 1);
    } else {
        atn::EffectManager::GetInstance()->PlayEx(&mUnk192C.mUnk0C, -1, 5, &mUnk1674[no].mUnk0C, 0, 0, 1.0f, 0, 0, -1, 1);
    }
    atn::EffectManager::GetInstance()->PlayEx(&mUnk192C.mUnk00, -1, 5, &mUnk1674[no].mUnk3C, 0, 0, 1.0f, 0, 0, -1, 1);
}

void Em203GreaterDaemon::fn_8029207C() {
    if (mUnk1640 == 0) {
        mUnk14A8_04 = 1;
    } else if (mUnk1640 == 1 || mUnk1640 == 3) {
        mUnk14A8_04 = 0;
        fn_802915F4(mUnk14B0, 0, mUnk1640 == 3);
    } else if (mUnk1640 == 2) {
        mUnk14A8_04 = 0;
        int no = 0;
        for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
            if (player->IsUnkD() && (player->mStatus.mUnk0C & 0x100) != 0x100 && player != mArganan) {
                fn_802915F4(player, no, true);
                no++;
            }
        }
    }
}

void Em203GreaterDaemon::fn_802921F8() {
    for (unsigned int i = 0; i < 6; i++) {
        if (mUnk1674[i].mUnk70 == 0) {
            continue;
        }
        atn::Vector3 position(mModel.GetNodeMatrix("head")->GetTranslation());
        atn::Vector3 target(mUnk1674[i].mUnk70->GetModel()->GetNodeMatrix("spine1")->GetTranslation());
        mUnk1674[i].mUnk00 = target - position;
        atn::Vector3 distance(target - position);
        atn::Vector3 rotation(GetRotation(distance));
        float length = distance.fn_8000D3A4() / 50.0f;
        mUnk1674[i].mUnk0C.SetIdentity();
        mUnk1674[i].mUnk0C.Rotate(GetRotation(mUnk1674[i].mUnk00));
        mUnk1674[i].mUnk0C.SetTranslation(target);
        mUnk1674[i].mUnk3C.SetIdentity();
        mUnk1674[i].mUnk3C.SetTranslation(position);
        mUnk1674[i].mUnk3C.Rotate(rotation);
        mUnk1674[i].mUnk3C.Scale(3.0f, 3.0f, length);
        if (vfunc55()) {
            if (mUnk1674[i].mUnk6C == 0) {
                atn::EffectManager::GetInstance()->mUnkD0 = 1;
                fn_80232B7C((const atn::Task*)&mUnk1674[i], 0);
                atn::EffectManager::GetInstance()->PlayEx(&mUnk195C.mUnk00, -1, 5, &mUnk1674[i].mUnk3C, 0, 0, 1.0f, 0, 0, -1,
                                                      1);
                atn::EffectManager::GetInstance()->PlayEx(&mUnk195C.mUnk0C, -1, 5, &mUnk1674[i].mUnk0C, 0, 0, 2.0f, 0, 0, -1,
                                                      1);
                atn::EffectManager::GetInstance()->PlayEx(&mUnk195C.mUnk00, -1, 5, &mUnk1674[i].mUnk3C, 0, 0, 1.0f, 0, 0, -1,
                                                      1);
                atn::EffectManager::GetInstance()->mUnkD0 = 0;
            }
            mUnk1674[i].mUnk6C = 1;
        } else {
            mUnk1674[i].mUnk6C = 0;
        }
    }
}

bool Em203GreaterDaemon::fn_80292C9C() {
    if (mFlyPoint.empty()) {
        return false;
    }
    float minLength = 1e16f;
    int index = -1;
    for (unsigned int i = 0; i < mFlyPoint.size(); i++) {
        float length = LengthXZ(mFlyPoint[i]->mPosition - mPosition);
        if (length < minLength) {
            minLength = length;
            index = i;
        }
    }
    int end = index + 2;
    if (end >= mFlyPoint.size()) {
        end -= mFlyPoint.size() - 1;
    }
    mUnk152C = mFlyPoint[index];
    mUnk1530 = mFlyPoint[end];
    return true;
}

bool Em203GreaterDaemon::fn_80292DB4() {
    if (mHoverPoint.empty()) {
        return false;
    }
    atn::Vector3 target(lbl_807C7030);
    target = PlayerManager::GetInstance()->GetHead()->GetPosition();
    float maxLength = 0.0f;
    int index = -1;
    for (unsigned int i = 0; i < mHoverPoint.size(); i++) {
        float length = LengthXZ(mHoverPoint[i]->mPosition - mPosition);
        if (length > maxLength) {
            maxLength = length;
            index = i;
        }
    }
    atn::NormalizeAngle(GetRotation(mUnk1978 - mHoverPoint[index]->mPosition).y);
    atn::NormalizeAngle(GetRotation(mUnk1978 - mPosition).y);
    mUnk1530 = mHoverPoint[index];
    mUnk151C = mUnk1530->mPosition - mPosition;
    mUnk151C.y = 0.0f;
    return true;
}

void Em203GreaterDaemon::GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const {
    positions[0] = mModel.GetNodeMatrix("rightshoulder")->GetTranslation();
    positions[1] = mModel.GetNodeMatrix("spine1")->GetTranslation();
    positions[2] = mModel.GetNodeMatrix("leftshoulder")->GetTranslation();
    positions[3] = mModel.GetNodeMatrix("spine")->GetTranslation();
}

atn::Vector3 Em203GreaterDaemon::GetMeteorCameraTargetOffset(float a) const {
    return mModel.GetNodeMatrix("neck")->GetTranslation();
}

atn::Vector3 Em203GreaterDaemon::GetKagenuiTargetPosition(const CharaTask* a) const {
    atn::Vector3 position(mModel.GetNodeMatrix("head")->GetTranslation());
    position.y += 5.0f;
    position += fn_8014052C() * 7.0f;
    return position;
}

float Em203GreaterDaemon::GetKagenuiTargetRotate(const atn::Vector3& a) const {
    return 0.9424779f + mRotation.y;
}

float Em203GreaterDaemon::GetKagenuiCameraAddScale() const {
    return 0.4f;
}

float Em203GreaterDaemon::GetMeteorCameraAddScale() const {
    return -6.0f;
}

float Em203GreaterDaemon::GetConditionEffScale() const {
    return 5.0f;
}
