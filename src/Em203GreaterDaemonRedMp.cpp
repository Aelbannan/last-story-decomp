#include "Em203GreaterDaemonRedMp.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "ApplySkill.h"
#include "BattleTask.h"
#include "EnemyManager.h"
#include "GameBgm.h"
#include "HomingBullet.h"
#include "MapTask.h"
#include "PlayerManager.h"
#include "Random.h"
#include "Event/CommonData.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Keyboard.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

static const float PI = 3.1415927f;
static const float HOVER_HEIGHT = 60.0f;

static inline float Abs(float value) {
    return value < 0.0f ? -value : value;
}

inline void Em203GreaterDaemonRedMp::ResetAction() {
    mUnk14D8 = 0;
    mUnk14DC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mUnk155C = 0.0f;
    mUnk15FC = 0;
}

inline void Em203GreaterDaemonRedMp::StartWait() {
    ResetAction();
    mActionMode = 6;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.5f);
    mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
    atn::EffectManager::instance_->GroupClear(this, -2, 1);
}

inline void Em203GreaterDaemonRedMp::StartGroundWait() {
    mActionMode = 13;
    ResetAction();
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x153, 0.0f, 1, 0, 0.1f, 1);
}

inline void Em203GreaterDaemonRedMp::StartArrival() {
    mActionMode = 19;
    ResetAction();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x14A, 0.0f, 0, 0, 0.1f, 1);
    mUnk157C = mPosition;
    mUnk1588 = mHighInsideHoverPoint[0]->GetPosition();
}

inline void Em203GreaterDaemonRedMp::StartLaser() {
    mActionMode = 10;
    ResetAction();
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.5f);
    mModel.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
    mUnk14D8 = 0;
    mUnk15F8 = mLaserID;
}

inline void Em203GreaterDaemonRedMp::StartDeath() {
    mUnk1674 = 1;
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    ResetAction();
    SetControlMode(6);
    mUnk560 = 0x17;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x1E1, 0.0f, 0, 0, 0.1f, 1);
    mUnk1560 = mCenterPoint - mPosition;
}

inline bool Em203GreaterDaemonRedMp::IsChargeEnd() {
    if (mUnk15F8 == 0) {
        return true;
    }
    if (mUnk15FC > mUnk15F8->mCastTime) {
        return true;
    }
    mUnk15FC++;
    mUnkFB8 = mUnk15FC;
    mUnkFBC = mUnk15F8->mCastTime;
    return false;
}

inline bool Em203GreaterDaemonRedMp::IsMotionEnd(float rest) const {
    return mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - rest;
}

Em203GreaterDaemonRedMp::Em203GreaterDaemonRedMp(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14D4(0), mUnk14D8(0), mUnk14DC(0), mUnk14E0(0), mUnk14E4(2), mLaserID(0),
      mTackleID(0), mClawID(0), mDamageCircleID(0), mThunderBoltID(0), mThunderBoltPreID(0), mUnk1550(0), mUnk1554(0),
      mUnk155C(0.0f), mUnk156C(0), mUnk1570(0), mUnk15C0(0), mUnk15C4(0), mUnk15C8(0), mUnk15FC(0), mUnk160C(0),
      mUnk1610(0), mUnk1614(0), mUnk1618(0), mUnk161C(0), mUnk1620(0), mUnk1630(0), mUnk1634(0), mUnk1644(0),
      mOwnerDaemon(0), mSubDaemon(0), mUnk1650(0), mUnk1654(90), mUnk1658(0), mUnk165C(0), mUnk1660(0), mUnk1664(0),
      mUnk1674(0), mUnk1678(0), mDebugDisp(0), mBulletSpeed(3.0f), mGrandTime(10), mGrandAttackTime(35),
      mGrandBreathTime(35) {
    mUnk12A5_40 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_em203_02_00.csv");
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
    mUnk167C.VFunc01(fileName.c_str());
    mUnk1668.LoadRequest("/effect/ef_uc015.efp");
    mUnk1560.Set(0.0f, 0.0f, 0.0f);
    mColliCapsule.ClearFlags(0x80000000);
}

bool Em203GreaterDaemonRedMp::Query() {
    if (!IsLoading() && !mUnk167C.IsLoading() && !mUnk1668.IsLoading()) {
        fn_80288E30(1.0f);
        mStatus.mImmuneCondition |= 0x10000;
        mStatus.mImmuneCondition |= 0x2C9;
        mStatus.mImmuneCondition |= 0x3800000;
        mStatus.mImmuneCondition |= 0x8410;
        mStatus.mImmuneCondition |= 0x80004;
        GameScene* scene = GameTask::Order() != 0 ? GameTask::Order()->GetScene() : 0;
        const gs::WarpPoint* center = 0;
        if (mUnk167C.GetBuffer() != 0 && scene != 0) {
            atn::Csv csv(mUnk167C.GetBuffer(), mUnk167C.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "HoverSpeed") == 0) {
                    mHoverSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "BulletSpeed") == 0) {
                    mBulletSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "LimitAngle") == 0) {
                    mLimitAngle = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "AtackedMax") == 0) {
                    mAtackedMax = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GunPerAttac") == 0) {
                    mGunPerAttac = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "MagicPerAttack") == 0) {
                    mMagicPerAttack = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "StunTime") == 0) {
                    mStunTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GrandTime") == 0) {
                    mGrandTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GrandAttackTime") == 0) {
                    mGrandAttackTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "GrandBreathTime") == 0) {
                    mGrandBreathTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderBoltAreaRadius") == 0) {
                    mThunderBoltAreaRadius = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderBoltNum") == 0) {
                    mThunderBoltNum = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderBoltMax") == 0) {
                    mThunderBoltMax = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderBrankTime") == 0) {
                    mThunderBrankTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderChargeTime") == 0) {
                    mThunderChargeTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThunderTimeLag") == 0) {
                    mThunderTimeLag = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "1stHoverSkill") == 0) {
                    int skill = 0;
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mSkillList[0][0].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "2ndHoverSkill") == 0) {
                    int skill = 0;
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mSkillList[0][1].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "3rdHoverSkill") == 0) {
                    int skill = 0;
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mSkillList[0][2].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "1stFlySkill") == 0) {
                    int skill = 0;
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mSkillList[1][0].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "2ndFlySkill") == 0) {
                    int skill = 0;
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mSkillList[1][1].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "3rdFlySkill") == 0) {
                    int skill = 0;
                    do {
                        skill = atn::atoi(csv.GetNextCell());
                        mSkillList[1][2].push_back(skill);
                    } while (skill != 0);
                } else if (strcmp(cell, "StunHPRate") == 0) {
                    float rate = 0.0f;
                    for (int i = 0; i < 3; i++) {
                        rate = atn::atof(csv.GetNextCell());
                        mStunHPRate.push_back(rate);
                    }
                } else if (strcmp(cell, "CenterPoint") == 0) {
                    center = scene->FindPoint(atn::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "HighInsideHoverPoint") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const gs::WarpPoint* hoverPoint = scene->FindPoint(id);
                        if (hoverPoint != 0) {
                            mHighInsideHoverPoint.push_back(hoverPoint);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "HoverDirection") == 0) {
                    int direction = 0;
                    do {
                        direction = atn::atoi(csv.GetNextCell());
                        mHoverDirection.push_back(direction);
                    } while (direction != 0);
                } else if (strcmp(cell, "LaserID") == 0) {
                    const db::Skill* skill = db::GetSkill(::atoi(csv.GetNextCell()));
                    if (skill != 0) {
                        mLaserID = skill;
                    }
                } else if (strcmp(cell, "TackleID") == 0) {
                    const db::Skill* skill = db::GetSkill(::atoi(csv.GetNextCell()));
                    if (skill != 0) {
                        mTackleID = skill;
                    }
                } else if (strcmp(cell, "ClawID") == 0) {
                    const db::Skill* skill = db::GetSkill(::atoi(csv.GetNextCell()));
                    if (skill != 0) {
                        mClawID = skill;
                    }
                } else if (strcmp(cell, "BreathID") == 0) {
                    const db::Skill* skill = db::GetSkill(::atoi(csv.GetNextCell()));
                    if (skill != 0) {
                        mBreathID = skill;
                    }
                } else if (strcmp(cell, "FlareID") == 0) {
                    const db::Skill* skill = db::GetSkill(::atoi(csv.GetNextCell()));
                    if (skill != 0) {
                        mFlareID = skill;
                    }
                } else if (strcmp(cell, "ThunderBoltID") == 0) {
                    const db::Skill* skill = db::GetSkill(::atoi(csv.GetNextCell()));
                    if (skill != 0) {
                        mThunderBoltID = skill;
                    }
                } else if (strcmp(cell, "ThunderBoltPreID") == 0) {
                    const db::Skill* skill = db::GetSkill(::atoi(csv.GetNextCell()));
                    if (skill != 0) {
                        mThunderBoltPreID = skill;
                    }
                } else if (strcmp(cell, "DamageCircleID") == 0) {
                    const db::Skill* skill = db::GetSkill(::atoi(csv.GetNextCell()));
                    if (skill != 0) {
                        mDamageCircleID = skill;
                    }
                } else if (strcmp(cell, "OwnerDaemon") == 0) {
                    mUnk1644 = 1;
                    mOwnerDaemon = static_cast<Em203GreaterDaemonRedMp*>(
                        EnemyManager::Order()->FindByField58(::atoi(csv.GetNextCell())));
                } else if (strcmp(cell, "SubDaemon") == 0) {
                    mSubDaemon = static_cast<Em203GreaterDaemonRedMp*>(
                        EnemyManager::Order()->FindByField58(::atoi(csv.GetNextCell())));
                }
            } while (csv.NextLine());
        }
        if (center != 0) {
            mCenterPoint = center->mPosition;
        } else {
            mCenterPoint.Set(0.0f, 0.0f, 0.0f);
        }
        vfunc69();
        return true;
    }
    return false;
}

void Em203GreaterDaemonRedMp::LoopExecute() {
    if (!mUnk12A7_04) {
        vfunc63();
    } else {
        if (mActionMode == 2) {
            mUnk14DC++;
            fn_802A2070();
        }
        if (mUnk1664 != mUnk1660) {
            fn_802A3D80(1);
            mUnk1664 = mUnk1660;
        }
    }
    if (mUnk1650 != 0) {
        mUnk1654--;
        if (GameTask::instance_->GetLocalFlag(100) == 0) {
            GameTask::instance_->SetLocalFlag(100, 1);
        }
    }
    if (mActionMode == 2) {
        GameTask* game = GameTask::instance_;
        mUnk1678++;
        if (mUnk1678 < 60) {
            atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
            if (mUnk1554 == 0) {
                game->mCamera.StartAttention(this, position);
                mUnk1554 = 1;
            } else {
                game->mCamera.mTarget = this;
                game->mCamera.mAttention.mPosition = position;
            }
        } else if (mUnk1554 != 0) {
            game->mCamera.EndAttention();
            mUnk1554 = 0;
        }
    }
    if (mUnk1644 == 0 && mUnk1650 != 0 && mUnk1658 == 0 && mSubDaemon != 0) {
        GameTask* game = GameTask::instance_;
        if (mUnk1654 > 0) {
            atn::Vector3 position(mSubDaemon->mModel.GetNodeMatrix("head")->GetTranslation());
            if (mUnk1554 == 0) {
                game->mCamera.StartAttention(this, position);
                mUnk1554 = 1;
            } else {
                game->mCamera.mTarget = this;
                game->mCamera.mAttention.mPosition = position;
            }
        } else {
            mUnk1658 = 1;
            if (mUnk1554 != 0) {
                game->mCamera.EndAttention();
                mUnk1554 = 0;
            }
        }
    }
    fn_8014C540();
    Update();
    vfunc69();
    MapTask* map = GameTask::instance_ != 0 ? GameTask::instance_->GetCurrentMap() : 0;
    if (map != 0 && mUnk1644 == 0) {
        int level = fabsf(mUnk14D4->mPosition.y - mPosition.y) < 20.0f ? 1 : 2;
        if (level != map->mUnk0E0) {
            map->SetCameraLevel(level, 15, -1, 0);
            map->mUnk0E8 = level;
        }
    }
}

void Em203GreaterDaemonRedMp::fn_8029DB54() {}

void Em203GreaterDaemonRedMp::fn_8029DB58() {
    float distance = HOVER_HEIGHT - mPosition.y;
    if (mPosition.y > HOVER_HEIGHT) {
        if (Abs(distance) < 1.635f) {
            mPosition.y = HOVER_HEIGHT;
        } else {
            mPosition.y -= 1.635f;
        }
    } else if (mPosition.y < HOVER_HEIGHT) {
        if (Abs(distance) < 2.0f / 3.0f) {
            mPosition.y = HOVER_HEIGHT;
        } else {
            mPosition.y += 2.0f / 3.0f;
        }
    }
}

void Em203GreaterDaemonRedMp::fn_8029DBE0(float speed) {
    atn::Vector3 rotation(atn::GetRotationFromDirection(mUnk14D4->GetPosition() - mPosition));
    float targetAngle = rotation.y;
    float angle = atn::NormalizeAngle(targetAngle - mRotation.y);
    float step = speed * atn::math::DegreeToRadian(3.0f);
    if (Abs(angle) <= step) {
        mRotation.y = targetAngle;
    } else if (angle <= 0.0f) {
        mRotation.y -= step;
    } else {
        mRotation.y += step;
    }
}

int Em203GreaterDaemonRedMp::vfunc65(AttackInfo& info) {
    info.mUnk10 = atn::constant::VEC3_ZERO;
    info.mUnk50 |= 0x10;
    return true;
}

void Em203GreaterDaemonRedMp::DamagedSub(AttackInfo& info) {
    if (!mUnk12A7_04) {
        if ((mStatus.mCondition & 0x20) == 0x20) {
            if (mUnk1674 == 0) {
                StartDeath();
            }
        } else if (mStatus.mHP < mStatus.mBaseParam.mMaxHP * mStunHPRate[mUnk1614]) {
            mUnk1614 = mUnk1614 + 1 < (int)mStunHPRate.size() - 1 ? mUnk1614 + 1 : (int)mStunHPRate.size() - 1;
        }
    }
}

void Em203GreaterDaemonRedMp::vfunc69() {
    mUnk614.mRadius = mUnk5B0;
    mUnk614.mCenter = mPosition + mUnk5A4;
    mUnk614.mCenter.y += mUnk614.mRadius;
    atn::Vector3 start;
    atn::Vector3 end;
    start = (mModel.GetNodeMatrix("leftfoot")->GetTranslation() + mModel.GetNodeMatrix("rightfoot")->GetTranslation()) * 0.5f;
    end = mModel.GetNodeMatrix("head")->GetTranslation();
    mColliCapsule.Set(start, end, mUnk614.mRadius);
}

void Em203GreaterDaemonRedMp::InitDamageSphere() {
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

void Em203GreaterDaemonRedMp::UpdateDamageSphere() {
    if (mDamageSpheres.empty()) {
        return;
    }
    int i = 0;
    mDamageSpheres[i].mRadius = 28.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("tail")->GetTranslation();
    mDamageSpheres[i].mPosition.y -= 2.0f;
    i++;
    mDamageSpheres[i].mRadius = 12.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("head")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 10.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("rightmiddle1")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 10.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("leftmiddle1")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 25.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 15.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("leftfoot")->GetTranslation();
    i++;
    mDamageSpheres[i].mRadius = 15.0f;
    mDamageSpheres[i].mPosition = mModel.GetNodeMatrix("rightfoot")->GetTranslation();
}

atn::Vector3 Em203GreaterDaemonRedMp::GetTargetPosition(int a) const {
    atn::Vector3 position(mPosition);
    if (a == 0) {
        position = mModel.GetNodeMatrix("head")->GetTranslation();
    } else {
        position = mModel.GetNodeMatrix("tail")->GetTranslation();
    }
    return position;
}

void Em203GreaterDaemonRedMp::fn_8029E950() {
    if (mUnk165C == 0 && mUnk1644 != 0) {
        StartArrival();
        return;
    }
    if (mUnk14D4 == 0) {
        return;
    }
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 distance(target - mPosition);
    distance.GetLength();
    if (mUnk14E4 == 0) {
        if (fn_802A42CC()) {
            fn_802A239C(0);
        }
        mUnk14E4 = 2;
        mUnk14E0 = 0;
    } else if (mUnk14E4 == 1) {
        if (fn_802A42CC()) {
            fn_802A239C(1);
        }
        mUnk14E4 = 2;
        mUnk14E0 = 1;
    } else if (mUnk14E4 == 2) {
        int next = 0;
        if (!mSkillList[mUnk14E0][mUnk1614].empty()) {
            int skill = mSkillList[mUnk14E0][mUnk1614][mUnk1550];
            if (mOwnerDaemon != 0 && mOwnerDaemon->IsUnkD()) {
                if (mOwnerDaemon->fn_802A49C8()) {
                    skill = 6;
                }
                if (skill == 6 && !mOwnerDaemon->fn_802A49C8()) {
                    skill = 0;
                }
            }
            switch (skill) {
            case 2:
                if (fn_802A3D6C(mFlareID)) {
                    fn_802A2494();
                }
                break;
            case 4:
                StartLaser();
                break;
            case 6:
                if (!IsMotionEnd(2.0f)) {
                    return;
                }
                fn_802A2600();
                break;
            case 1:
                if (fn_802A3D6C(mDamageCircleID)) {
                    fn_802A2494();
                }
                break;
            case 5:
                if (!IsMotionEnd(2.0f)) {
                    return;
                }
                fn_802A254C();
                break;
            }
            mUnk1550++;
            if (mUnk1550 >= (int)mSkillList[mUnk14E0][mUnk1614].size() - 1) {
                mUnk1550 = 0;
            }
            next = mSkillList[mUnk14E0][mUnk1614][mUnk1550];
        }
        if (mUnk14E0 == 0) {
            if (next != 6) {
                mUnk14E4 = 0;
            }
        } else if (mUnk14E0 == 1) {
            if (next != 6) {
                mUnk14E4 = 1;
            }
        }
    } else if (mUnk14E4 == 4) {
        StartGroundWait();
    } else if (mUnk14E4 == 5) {
        fn_802A35B0(5);
    }
}

void Em203GreaterDaemonRedMp::fn_8029F148(int force) {
    if (mUnk1650 == 0 && mUnk1644 == 0 && mStatus.GetHPRate() < 0.6f) {
        fn_802A3520();
        return;
    }
    if (mOwnerDaemon != 0 && mOwnerDaemon->IsUnkD() && !mOwnerDaemon->fn_802A49C8()) {
        mUnk14E4 = 5;
        fn_802A35B0(5);
        return;
    }
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 position(mModel.GetNodeMatrix("spine")->GetTranslation());
    atn::Vector3 direction(target - position);
    direction.y = 0.0f;
    float length = direction.GetLength();
    if (length < 0.00001f) {
        direction.Set(0.0f, 0.0f, 1.0f);
        length = 0.1f;
    } else {
        direction.Normalize();
    }
    float limit = mActionMode == 16 ? 0.0f : 0.5f;
    atn::Vector3 front(GetFront());
    if (direction.Dot(front) > limit) {
        if (length <= 40.0f + mClawID->mEffect.mRange) {
            if (force == 0 || mUnk14DC > mGrandAttackTime) {
                if (mUnk1630 >= 3) {
                    fn_802A2F48();
                    mUnk1630 = 0;
                } else {
                    fn_802A2790();
                    mUnk1630++;
                }
                mUnk1634 = 0;
            }
        } else if (force == 0 || mUnk14DC > mGrandBreathTime) {
            fn_802A325C();
            mUnk1630 = 0;
            mUnk1634 = 0;
        }
    } else if (mUnk1634 >= 1) {
        fn_802A2F48();
        mUnk1634 = 0;
    } else {
        fn_802A2A68();
        mUnk1634++;
    }
}

bool Em203GreaterDaemonRedMp::fn_8029F3F4() {
    return true;
}

inline void Em203GreaterDaemonRedMp::MoveToPoint() {
    mUnk155C += 1.0f / mHoverSpeed;
    float rate = 0.5f * (1.0f + (float)sin(PI * mUnk155C - PI / 2.0f));
    mPosition = atn::Lerp(mUnk159C, mUnk1570->mPosition, rate);
}

void Em203GreaterDaemonRedMp::fn_8029F3FC() {
    if (mUnk14D8 == 0) {
        atn::Vector3 point(mUnk1570->GetPosition());
        (point - mPosition).GetLengthXZ();
        if (mUnk1558 == mUnk1570->GetUnk10()) {
            mUnk1560 = point - mPosition;
            StartWait();
        } else {
            MoveToPoint();
            if (mUnk155C >= 1.0f) {
                mUnk1558 = mUnk1570->mUnk10;
            }
        }
    } else if (mUnk14D8 == 1) {
        if (mUnk14DC <= (int)mHoverSpeed) {
            mPosition += mUnk1560 / mHoverSpeed;
        } else {
            StartWait();
        }
    }
}

void Em203GreaterDaemonRedMp::fn_8029F738() {
    if (mUnk14D8 == 0) {
        SetControlMode(6);
        mUnk560 = 0x1D;
        if (IsChargeEnd() && mModel.GetMotionFrame(0) >= 28.0f) {
            SetControlMode(3);
            mUnk14D8 = 1;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.1f, 1);
        }
    } else if (mUnk14D8 == 1) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            StartWait();
        }
        if (mModel.GetMotionFrame(0) >= 31.0f && mModel.GetMotionFrame(0) < 32.0f) {
            if (mUnk15F8 == mFlareID) {
                atn::Vector3 position(mModel.GetNodeMatrix("chin")->GetTranslation());
                atn::Vector3 target(mUnk14D4->GetPosition());
                if (mUnk15F8 == mDamageCircleID) {
                    target = mCenterPoint;
                }
                atn::Vector3 direction(target - position);
                direction.GetNormalize();
                mStatus.mBaseParam.mSpread = 7.0f;
                mUnk12CC = 0.0f;
                BattleTask::instance_->Throw(this, mUnk15F8, position, direction, 0, 0, 0, 0.0f, 1.0f);
            } else if (mUnk15F8 == mDamageCircleID) {
                Battle::ApplyResult result;
                Battle::ApplySkillChara(&result, mDamageCircleID, this, this, 0, Battle::gNullFactor, 0, 0);
            }
        }
    }
}

void Em203GreaterDaemonRedMp::fn_8029FAC0() {
    if (mUnk14D8 == 0) {
        SetControlMode(6);
        mUnk560 = 0x1D;
        if (IsChargeEnd() && mModel.GetMotionFrame(0) >= 28.0f) {
            SetControlMode(3);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
            mUnk14D8 = 1;
        }
    } else if (mUnk14D8 == 1) {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0)) {
            mUnk14D8 = 2;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.5f);
            mModel.SetMotion(0, 2, 1.0f, 1, 0, 0.1f, 1);
            mUnk14DC = 0;
        } else if (mModel.GetMotionFrame(0) >= 47.0f && mModel.GetMotionFrame(0) < 48.0f) {
            fn_802A3D80(0);
            mUnk1660++;
        }
    } else if (mUnk14D8 == 2) {
        StartWait();
    }
}

void Em203GreaterDaemonRedMp::fn_8029FD34() {
    if (mUnk14D8 == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14D8 = 1;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.5f);
            mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
            mUnk14DC = 0;
            mUnk1600.clear();
        }
    } else if (mUnk14D8 == 1) {
        if (mUnk14DC >= mThunderBrankTime) {
            mUnk14D8 = 2;
            mUnk14DC = 0;
        }
    } else if (mUnk14D8 == 2) {
        if (mThunderBoltMax * mThunderBoltNum >= (int)mUnk1600.size() && mUnk14DC % mThunderTimeLag == 0) {
            ThunderBolt bolt;
            if (mUnk1600.empty()) {
                bolt.mPosition = mUnk14D4->mPosition;
                bolt.mTime = mUnk160C;
            } else {
                float step = 2.0f * mThunderBoltAreaRadius / 6.0f;
                int x = rand() % (int)(2.0f * mThunderBoltAreaRadius / step);
                int z = rand() % (int)(2.0f * mThunderBoltAreaRadius / step);
                atn::Vector3 center(mUnk14D4->GetPosition());
                atn::Vector3 difference = GameTask::Order()->mCamera.mCamera.GetTarget() - center;
                center += difference * 0.5f;
                atn::Vector3 pos(center.x - mThunderBoltAreaRadius, 0.0f, center.z - mThunderBoltAreaRadius);
                pos.x += step * x;
                pos.z += step * z;
                bolt.mPosition = pos;
                bolt.mTime = mUnk160C;
            }
            BattleTask* battle = BattleTask::instance_;
            battle->Explode(this, mThunderBoltPreID, battle->GetHitId(), bolt.mPosition, mRotation, 0.0f, 0, 30, -1, -1,
                            1.0f);
            mUnk1600.push_back(bolt);
        }
        if (!mUnk1600.empty() && mThunderBoltMax % mUnk1600.size() == 0 && mUnk14DC > mThunderTimeLag) {
            mUnk14DC = 0;
            mUnk14D8 = 1;
        }
    }
    for (unsigned int i = 0; i < mUnk1600.size(); i++) {
        if (mUnk160C == mUnk1600[i].mTime + mThunderChargeTime) {
            BattleTask* battle = BattleTask::instance_;
            battle->Explode(this, mThunderBoltID, battle->GetHitId(), mUnk1600[i].mPosition, mRotation, 0.0f, 0, 30, -1, -1,
                            1.0f);
            if (i % 2 == 0) {
                GameTask::instance_->mCamera.SetShake(5, 1.0f, 3.0f);
            }
        }
    }
    int num = mThunderBoltMax * mThunderBoltNum;
    if ((int)mUnk1600.size() >= num && mUnk160C >= mUnk1600[num - 1].mTime + mThunderChargeTime + 30) {
        mUnk1600.clear();
        StartWait();
        mUnk160C = 0;
    }
    mUnk160C++;
}

void Em203GreaterDaemonRedMp::fn_802A057C() {
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 distance(target - mPosition);
    distance.GetLengthXZ();
    switch (mUnk14D8) {
    case 0:
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            StartGroundWait();
            return;
        }
        if (mUnk14DC <= 42) {
            float rate = 1.0f / 42.0f;
            mPosition += mUnk1560 * rate;
        }
        if (mTackleID != 0 && mModel.GetMotionFrame(0) < 41.0f) {
            if (mTackleID != 0 && mModel.GetMotionFrame(0) >= 40.0f) {
                GameTask::instance_->SetShake(10, 1.0f, 2.0f);
            }
        }
        if (mTackleID != 0 && mModel.GetMotionFrame(0) < 44.0f) {
            atn::Vector3 position(mModel.GetNodeMatrix("neck")->GetTranslation());
            BattleTask::instance_->Explode(this, mTackleID, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        }
        break;
    }
}

void Em203GreaterDaemonRedMp::fn_802A0818() {
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 distance(target - mPosition);
    distance.GetLengthXZ();
    distance.Normalize();
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartGroundWait();
        return;
    }
    if (mModel.GetMotionFrame(0) <= 20.0f) {
        mRotation.y += atn::NormalizeAngle(mUnk1578 - mUnk1574) / 20.0f;
    }
    if ((mModel.GetMotionFrame(0) > 36.0f && mModel.GetMotionFrame(0) < 40.0f) ||
        (mModel.GetMotionFrame(0) > 56.0f && mModel.GetMotionFrame(0) < 60.0f)) {
        atn::Vector3 position(mModel.GetNodeMatrix("spine")->GetTranslation());
        position += GetFront() * 35.0f;
        BattleTask::instance_->Attack(0, 0, this, mClawID, mUnk590, 0.0f, 30, -1);
    } else {
        mUnk590 = BattleTask::instance_->GetHitId();
    }
}

void Em203GreaterDaemonRedMp::fn_802A0B00() {
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    float length = direction.GetLength();
    direction.Normalize();
    float frame = mModel.GetMotionFrame(0);
    if (frame > 21.0f && frame <= 38.0f) {
        mRotation.y += atn::NormalizeAngle(mUnk1578 - mUnk1574) / 17.0f;
        if (mUnk1594 != 0) {
            mPosition = atn::Lerp(mUnk157C, mUnk1588, (frame - 21.0f) / 17.0f);
        } else if (length < 85.0f) {
            mPosition += direction * -85.0f * 0.2f;
        }
    } else {
        mUnk1578 = atn::GetRotationFromDirection(direction).y;
    }
    if (frame >= mModel.GetMotionEndFrame(0)) {
        if (mUnk1598 != 0) {
            fn_802A325C();
        } else {
            fn_8029F148(0);
        }
    }
}

void Em203GreaterDaemonRedMp::fn_802A118C() {
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    direction.Normalize();
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartGroundWait();
        return;
    }
    if (mModel.GetMotionFrame(0) <= 28.0001f) {
        fn_8029DBE0(1.0f);
    }
    if (mUnk15C8 == 0 && mModel.GetMotionFrame(0) > 42.0f) {
        mUnk15C8 = 1;
        mUnk15C4 = 33;
        mUnk15CC = BattleTask::instance_->GetHitId();
        atn::Vector3 position(mModel.GetNodeMatrix("chin")->GetTranslation());
        position += GetFront() * 20.0f;
        position.y = 0.0f;
        mUnk15D0 = position;
        mUnk15DC = mRotation;
    }
}

void Em203GreaterDaemonRedMp::fn_802A16A4() {
    if (mUnk1650 == 0 && mModel.GetMotionFrame(0) > 30.0f) {
        mUnk1650 = 1;
        if (GameBgm::instance_ != 0) {
            GameBgm::instance_->ChangeBgm(0x8B8, 1.0f, 15, 1, 0);
        }
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartGroundWait();
    }
}

void Em203GreaterDaemonRedMp::fn_802A17CC() {
    float rate = mModel.GetMotionFrame(0) / 54.0f;
    mPosition = atn::Lerp(mUnk157C, mUnk1588, 1.0f < rate ? 1.0f : rate);
    if (mModel.GetMotionFrame(0) > 70.0f && mModel.GetMotionFrame(0) < 80.0f) {
        mModel.SetMotionFrame(0, 190.0f);
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk165C = 1;
        StartWait();
    }
}

void Em203GreaterDaemonRedMp::fn_802A19B0() {
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 distance(target - mPosition);
    distance.GetLengthXZ();
    if (mUnk1610 > mGrandTime * 30 && !(mOwnerDaemon != 0 && mOwnerDaemon->fn_802A49C8() && mOwnerDaemon->IsUnkD())) {
        mUnk14E4 = 5;
        fn_802A35B0(5);
    } else {
        fn_8029F148(1);
    }
}

void Em203GreaterDaemonRedMp::fn_802A1BFC() {
    if (mUnk14D8 == 0) {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0)) {
            mUnk14D8 = 1;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
        } else {
            if (mUnk14DC > 25) {
                float rate = 1.0f / 35.0f;
                mPosition += mUnk1560 * rate;
                fn_8029DBE0(3.0f);
            }
            if (mTackleID != 0 && mModel.GetMotionFrame(0) < 22.0f) {
                if (mTackleID != 0 && mModel.GetMotionFrame(0) >= 21.0f) {
                    // The tests are left over from 0x802A057C; the body is empty in the game.
                }
            }
        }
    } else if (mUnk14D8 == 1) {
        if (mModel.GetMotionFrame(0) > mModel.GetMotionEndFrame(0)) {
            mUnk14E4 = 1;
            StartWait();
        }
    }
}

void Em203GreaterDaemonRedMp::fn_802A2070() {
    if (mUnk14D8 == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            if (mActionMode == 2) {
                mUnk14D8 = 2;
                mPosition.y = 0.0f;
                atn::eff::nbEffGroup(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk1668, mPosition, mRotation, 2.5f);
            } else {
                mUnk14D8 = 1;
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 0x1E2, 0.0f, 1, 0, 0.1f, 1);
            }
            mUnk14DC = 0;
        }
        if (mActionMode == 2) {
            if (mModel.GetMotionFrame(0) >= 25.0f) {
                float speed = 0.05f + mModel.GetMotionSpeed(0);
                mModel.SetMotionSpeed(0, 1.0f < speed ? 1.0f : speed);
            } else if (mModel.GetMotionFrame(0) >= 8.0f) {
                float speed = mModel.GetMotionSpeed(0) - 0.05f;
                mModel.SetMotionSpeed(0, 0.2f > speed ? 0.2f : speed);
            }
        }
        if (mModel.GetMotionFrame(0) < 36.0f && mModel.GetMotionFrame(0) >= 35.0f) {
            GameTask::instance_->SetShake(10, 1.0f, 2.0f);
        }
        mPosition.y += mUnk1560.y / mModel.GetMotionEndFrame(0);
        if (mPosition.y < 0.0f) {
            mPosition.y = 0.0f;
        }
    } else if (mUnk14D8 == 1) {
        if (mUnk14DC > mStunTime * 30) {
            StartGroundWait();
        }
    } else if (mUnk14D8 == 2) {
        if (mUnk14DC >= 120) {
            mColliCapsule.ClearFlags(1);
            mUnk12A4_02 = 1;
            mUnk12A6_80 = 1;
            SetTaskPause(1);
            Deactivate();
            GameTask* game = GameTask::instance_;
            if (mUnk1554 != 0) {
                game->mCamera.EndAttention();
                mUnk1554 = 0;
            }
        }
    }
}

void Em203GreaterDaemonRedMp::fn_802A239C(int type) {
    if (type == 0) {
        mActionMode = 7;
        mUnk14E0 = 0;
    } else if (type == 1) {
        mActionMode = 8;
        mUnk14E0 = 1;
    }
    ResetAction();
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.5f);
    mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.1f, 1);
    mUnk159C = mPosition;
}

void Em203GreaterDaemonRedMp::fn_802A2494() {
    mActionMode = 9;
    ResetAction();
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.5f);
    mModel.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
}

void Em203GreaterDaemonRedMp::fn_802A254C() {
    mActionMode = 11;
    ResetAction();
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
}

void Em203GreaterDaemonRedMp::fn_802A2600() {
    mActionMode = 12;
    ResetAction();
    mUnk1618 = 0;
    mUnk1610 = 0;
    mUnk1630 = 0;
    mUnk1634 = 0;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x15E, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 target(mUnk14D4->GetPosition());
    target.y = 0.0f;
    mUnk1560 = target - mPosition;
    atn::Vector3 direction(mUnk1560.x, 0.0f, mUnk1560.z);
    direction.Normalize();
    mUnk1560 -= direction * 85.0f;
}

void Em203GreaterDaemonRedMp::fn_802A2790() {
    mActionMode = 15;
    ResetAction();
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x15F, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    direction.Normalize();
    mUnk1574 = mRotation.y;
    mUnk1578 = atn::GetRotationFromDirection(direction).y;
}

void Em203GreaterDaemonRedMp::fn_802A2A68() {
    mActionMode = 16;
    ResetAction();
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    direction.Normalize();
    float angle = atn::NormalizeAngle(atn::GetRotationFromDirection(direction).y - mRotation.y);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    if (angle < 0.0f) {
        mModel.SetMotion(0, 0x158, 0.0f, 0, 1, 0.1f, 1);
    } else {
        mModel.SetMotion(0, 0x159, 0.0f, 0, 1, 0.1f, 1);
    }
    mUnk1574 = mRotation.y;
    mUnk1578 = atn::GetRotationFromDirection(direction).y;
    mUnk1594 = 0;
    mUnk1598 = 0;
}

void Em203GreaterDaemonRedMp::fn_802A2F48() {
    fn_802A2A68();
    mUnk157C = mPosition;
    atn::Vector3 direction(mUnk14D4->GetPosition() - mCenterPoint);
    direction.y = 0.0f;
    if (direction.GetSquareLength() > 0.000001f) {
        direction.Normalize();
    } else {
        direction.Set(0.0f, 0.0f, 1.0f);
    }
    mUnk1588 = mCenterPoint - direction * 200.0f;
    mUnk1578 = atn::GetRotationFromDirection(-direction).y;
    mUnk1594 = 1;
    mUnk1598 = 1;
}

void Em203GreaterDaemonRedMp::fn_802A325C() {
    mActionMode = 17;
    ResetAction();
    mUnk590 = BattleTask::instance_->GetHitId();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x160, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 direction(target - mPosition);
    direction.y = 0.0f;
    direction.Normalize();
    mUnk1574 = mRotation.y;
    mUnk1578 = atn::GetRotationFromDirection(direction).y;
}

void Em203GreaterDaemonRedMp::fn_802A3520() {
    mActionMode = 18;
    ResetAction();
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x14D, 0.0f, 0, 0, 0.1f, 1);
}

void Em203GreaterDaemonRedMp::fn_802A35B0(int next) {
    ResetAction();
    mActionMode = 14;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 10, 0.0f, 0, 0, 0.1f, 1);
    SetControlMode(6);
    mUnk560 = 4;
    fn_802A42CC();
    mUnk1560 = mUnk1570->mPosition - mPosition;
    mUnk1610 = 0;
    mUnk1630 = 0;
    mUnk1634 = 0;
}

// Removed by the linker. Reconstructed from the place of the weak CharaManager<PlayerTask>::GetHead (0x802A36B0) before
// its first use and from Em203GreaterDaemon::fn_80290674; the name and body are not proven.
void Em203GreaterDaemonRedMp::AimBreath() {
    atn::Vector3 offset(0.0f, 0.0f, 10.0f);
    offset.Transform(atn::EulerMatrix(mRotation));
    mUnk15D0 = mPosition + offset;
    mUnk15DC = atn::GetRotationFromDirection(PlayerManager::Order()->GetCharaTop()->GetPosition() - mUnk15D0);
}

int Em203GreaterDaemonRedMp::fn_802A36B8() {
    if (mBreathID == 0) {
        return 1;
    }
    if (mUnk15C4 >= 120) {
        return 1;
    }
    if (mUnk15C4 >= 33) {
        atn::Vector3 direction(0.0f, 0.0f, 30.0f);
        atn::Matrix3x4 matrix = atn::EulerMatrix(mUnk15DC);
        direction.Transform(matrix);
        atn::Vector3 position(mUnk15D0 + direction * (mUnk15C4 - 33));
        BattleTask::Order()->Explode(this, mBreathID, mUnk15CC, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        BreathHit hit;
        hit.mTime = mUnk15C4 + 1;
        hit.mPosition = position;
        mUnk15EC.push_back(hit);
        if (mUnk15C4 % 4 == 0) {
            atn::SE::Play("SE_MB003_003", position, 1.0f, 0, -1);
        }
    }
    for (unsigned int i = 0; i < mUnk15EC.size(); i++) {
        if (mUnk15C4 == mUnk15EC[i].mTime) {
            GameTask::instance_->SetShake(1, 0.2f, 0.1f);
        }
    }
    mUnk15C4++;
    return 0;
}

// Removed by the linker. Reconstructed from the place of the weak atn::RotMatrixZ (0x802A3D60) before its first use and
// from Em203GreaterDaemon::fn_8029101C, which stands at the same place; the name and body are not proven.
void Em203GreaterDaemonRedMp::ShootFlare(float angle) {
    if (mFlareID == 0) {
        return;
    }
    atn::Vector3 position(GetModel()->GetNodeMatrix("chin")->GetTranslation());
    atn::Vector3 direction(2.0f, 0.0f, 2.0f);
    direction.Transform(atn::RotMatrixZ(angle));
    direction.Transform(atn::EulerMatrix(mRotation));
    BattleTask::Order()->Throw(this, mFlareID, position, direction, 0, 0, 0, 0.0f, 1.0f);
}

bool Em203GreaterDaemonRedMp::fn_802A3D6C(const db::Skill* skill) {
    mUnk15F8 = skill;
    return skill != 0;
}

void Em203GreaterDaemonRedMp::fn_802A3D80(int leaderOnly) {
    if (mLaserID == 0) {
        return;
    }
    int count = PlayerManager::Order()->GetCount();
    std::vector<CharaTask*> targets;
    if (leaderOnly) {
        targets.push_back(PlayerManager::Order()->GetLeader());
    } else {
        for (CharaTask* chara = PlayerManager::Order()->GetCharaTop(); chara != 0;
             chara = static_cast<PlayerTask*>(chara)->GetNext()) {
            if (chara->IsUnkD()) {
                targets.push_back(chara);
            }
        }
        for (CharaTask* chara = EnemyManager::Order()->GetCharaTop(); chara != 0;
             chara = static_cast<EnemyTask*>(chara)->GetNext()) {
            if (chara->IsUnkD() && !chara->IsSameSide(this, 1) && static_cast<EnemyTask*>(chara)->GetUnk14A8_02()) {
                targets.push_back(chara);
            }
        }
    }
    float step = 360.0f / targets.size();
    for (unsigned int i = 0; i < targets.size(); i++) {
        CharaTask* target = targets[i];
        atn::Vector3 position(GetModel()->GetNodeMatrix("spine")->GetTranslation());
        atn::Vector3 offset(0.0f, 0.0f, 30.0f);
        offset.Transform(atn::EulerMatrix(mRotation));
        offset.Transform(atn::GetRotationMatrix(*GetModel()->GetNodeMatrix("spine")));
        position += offset;
        float angle = GetRandomFloat(0.0f, 180.0f);
        atn::Vector3 direction(0.0f, 0.0f, 10.0f);
        direction.Transform(atn::RotMatrixY(atn::math::DegreeToRadian(90.0f)));
        direction.Transform(atn::RotMatrixZ(atn::math::DegreeToRadian(angle)));
        direction.Transform(atn::EulerMatrix(mRotation));
        HomingParam param;
        param.mTarget = target;
        param.mUnk18 = 10.0f;
        param.mUnk04 = 0.3f;
        param.mUnk0C = mBulletSpeed;
        param.mUnk14 = mLaserID->mEffect.mDuration;
        param.mUnk10 = atn::math::DegreeToRadian(mLimitAngle);
        BattleTask::Order()->Throw(this, mLaserID, position, direction, &param, 0x104, 0, 0.0f, 1.0f);
    }
}

int Em203GreaterDaemonRedMp::fn_802A4194(int arg0) {
    if (mHighInsideHoverPoint.empty()) {
        return 0;
    }
    float minLength = 1e16f;
    int index = -1;
    for (unsigned int i = 0; i < mHighInsideHoverPoint.size(); i++) {
        float length = (mHighInsideHoverPoint[i]->mPosition - mPosition).GetLengthXZ();
        if (length < minLength) {
            minLength = length;
            index = i;
        }
    }
    GameScene* scene = GameTask::instance_->GetScene();
    int no = scene->FindMovePoint(mHighInsideHoverPoint[index]->mPosition, GetColliMask(), 0, 1, -1.0f, 1);
    mUnk156C = &scene->mMovePointList[no - 1];
    return 1;
}

int Em203GreaterDaemonRedMp::fn_802A42CC() {
    if (mHighInsideHoverPoint.empty()) {
        return 0;
    }
    float maxLength = 0.0f;
    int index = -1;
    for (int i = 0; i < mHighInsideHoverPoint.size(); i++) {
        atn::Vector3 target(mUnk14D4->GetPosition());
        float length = (mHighInsideHoverPoint[i]->mPosition - target).GetLengthXZ();
        if (length > maxLength) {
            maxLength = length;
            index = i;
        }
    }
    if (index < 0 || index >= (int)mHighInsideHoverPoint.size()) {
        return 0;
    }
    fn_802A4194(1);
    GameScene* scene = GameTask::instance_->GetScene();
    int no = scene->FindMovePoint(mHighInsideHoverPoint[index]->mPosition, GetColliMask(), 0, 1, -1.0f, 1);
    mUnk1570 = &scene->mMovePointList[no - 1];
    if (mUnk156C == 0 || mUnk1570 == 0) {
        return 0;
    }
    return mUnk156C != mUnk1570;
}

void Em203GreaterDaemonRedMp::GetSyncState(SyncState* state) {
    DaemonSyncState* daemon = static_cast<DaemonSyncState*>(state);
    daemon->mActionMode = mActionMode;
    daemon->mActionState = mAction.mState;
    daemon->mUnk08 = mUnk1650;
    daemon->mUnk0C = mUnk1660;
}

void Em203GreaterDaemonRedMp::SetSyncState(const SyncState* state) {
    const DaemonSyncState* daemon = static_cast<const DaemonSyncState*>(state);
    if (daemon->mActionMode == 2 && mUnk1674 == 0) {
        StartDeath();
    }
    if (mUnk1650 == 0 && daemon->mUnk08 != 0 && GameBgm::instance_ != 0) {
        GameBgm::instance_->ChangeBgm(0x8B8, 1.0f, 15, 1, 0);
    }
    mActionMode = daemon->mActionMode;
    mAction.mState = daemon->mActionState;
    mUnk1650 = daemon->mUnk08;
    mUnk1660 = daemon->mUnk0C;
}

void Em203GreaterDaemonRedMp::vfunc61() {
    StartWait();
}

void Em203GreaterDaemonRedMp::SetActionMode(int mode) {}

void Em203GreaterDaemonRedMp::vfunc63() {
    PlayerTask* player = PlayerManager::Order()->GetCharaTop();
    if (mUnk15C8 != 0 && fn_802A36B8() != 0) {
        mUnk15C8 = 0;
        mUnk15C4 = 0;
    }
    mUnk14D4 = mAIData.mTarget;
    if (mUnk14D4 == 0) {
        mUnk14D4 = player;
    }
    mUnk14DC++;
    if (mAIData.mUnkC0 == 0 || mUnk14D4 == 0) {
        SetControlMode(3);
    } else if (mUnk14D4 != 0) {
        switch (mActionMode) {
        case 7:
        case 8:
            fn_8029DBE0(2.0f);
            fn_8029F3FC();
            break;
        case 10:
            fn_8029FAC0();
            break;
        case 9:
            fn_8029DBE0(1.0f);
            fn_8029F738();
            break;
        case 11:
            fn_8029DBE0(1.0f);
            fn_8029FD34();
            break;
        case 12:
            fn_802A057C();
            break;
        case 15:
            fn_802A0818();
            mUnk1610++;
            break;
        case 16:
            fn_802A0B00();
            mUnk1610++;
            break;
        case 17:
            fn_802A118C();
            mUnk1610++;
            break;
        case 18:
            fn_802A16A4();
            break;
        case 19:
            fn_802A17CC();
            break;
        case 13:
            fn_802A19B0();
            mUnk1610++;
            break;
        case 14:
            fn_802A1BFC();
            break;
        case 2:
            fn_802A2070();
            mUnk1610++;
            break;
        default:
            fn_8029DBE0(1.0f);
            fn_8029DB58();
            if (fn_8029F3F4()) {
                fn_8029E950();
            }
            break;
        }
    }
    fn_8029DB54();
    if (mDebugDisp != 0) {
        if (atn::Keyboard::Order()->Press(atn::Keyboard::PORT_0, 'T')) {
            fn_802A2600();
        }
        if (atn::Keyboard::Order()->Press(atn::Keyboard::PORT_0, 'L')) {
            fn_802A254C();
        }
        if (atn::Keyboard::Order()->Press(atn::Keyboard::PORT_0, 'M')) {
            if (fn_802A3D6C(mDamageCircleID)) {
                fn_802A2494();
            }
        }
    }
}

void Em203GreaterDaemonRedMp::vfunc64() {}

bool Em203GreaterDaemonRedMp::fn_802A49C8() {
    if (mActionMode == 12) {
        return false;
    }
    if (mActionMode == 14) {
        return true;
    }
    return mPosition.y > 30.0f;
}

// Removed by the linker. Reconstructed from the texts from "em203_GreaterDaemon" at 0x80745EFF to "GroundBreathTime",
// behind those of all other functions, from the members with these names and from Em302KrakenMp::fn_802E1A0C; the name
// and body are not proven.
void Em203GreaterDaemonRedMp::InitMindows() {
    atn::MindowsFolder* folder = mUnk1684.CreateFolder("em203_GreaterDaemon");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddInt("AttackedMax", &mAtackedMax, 0, 1000, 1, 0, 0);
    folder->AddInt("GunPerAttack", &mGunPerAttac, 0, 1000, 1, 0, 0);
    folder->AddInt("GroundWaitTime", &mGrandTime, 0, 1000, 1, 0, 0);
    folder->AddInt("GroundAttackTime", &mGrandAttackTime, 0, 1000, 1, 0, 0);
    folder->AddInt("GroundBreathTime", &mGrandBreathTime, 0, 1000, 1, 0, 0);
}
