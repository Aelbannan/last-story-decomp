#include "Em302KrakenMp.h"

#include <math.h>
#include <string.h>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "Em303KrakenFootMp.h"
#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MP/Manager2.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "boost/bind.hpp"
#include "chr/ControlWall.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gmk/ScriptParam.h"
#include "gs/NpcSetPoint.h"

struct SkillOption;

extern "C" {
GimmickCommon* fn_803EEE10(GimmickManager* manager, int id, int no);  // finds a gimmick
int fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                unsigned int flags, const SkillOption* option, int, int);
extern const SkillOption lbl_807C6B90;  // default options
}

// Names of the orders in the "act_command" lines.
struct FootActionName {
    char mName[0x40];  // +0x00
    int mActionMode;   // +0x40
};

static const FootActionName sFootActionNames[] = {
    {"swing", 8}, {"pound", 9}, {"wait", 10}, {0, -1},
};

// Offsets of the effects of action 8 from the place of the attack.
static const atn::Vector3 sEffectOffsets[] = {atn::Vector3(0.0f, 6.0f, 0.0f)};
static const int EFFECT_OFFSET_COUNT = sizeof(sEffectOffsets) / sizeof(sEffectOffsets[0]);

// Action mode of a foot for a name, -1 if there is none.
static int GetFootActionMode(const char* name) {
    for (int i = 0; sFootActionNames[i].mActionMode >= 0; i++) {
        if (strcmp(name, sFootActionNames[i].mName) == 0) {
            return sFootActionNames[i].mActionMode;
        }
    }
    return -1;
}

inline void Em302KrakenMp::ResetAction() {
    mUnk14EC = 0;
    mUnk14E8 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

inline void Em302KrakenMp::SetAction(int mode) {
    ResetAction();
    mActionMode = mode;
    SetControlMode(3);
}

inline void Em302KrakenMp::StopCharge() {
    mUnk1560.Stop(0, 0);
    atn::EffectManager::instance_->GroupClear(this, 100, 1);
    atn::EffectManager::instance_->GroupClear(this, 101, 1);
}

inline void Em302KrakenMp::EndAction() {
    SetAction(0);
    StopCharge();
}

inline void Em302KrakenMp::SetState(int state) {
    mUnk14E0 = mUnk14DC;
    mUnk14DC = state;
    mUnk14E4 = 0;
}

// Chooses the enemies to call.
inline void Em302KrakenMp::SelectReinforce() {
    mUnk1540 = mUnk1548;
    if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.4f) {
        mUnk1548 = 4;
    } else {
        int next = 1;
        if (mUnk1548 == 1) {
            next = 2;
        }
        mUnk1548 = next;
    }
}

inline void Em302KrakenMp::UpdatePosition() {
    if (mUnk15E0 != 0) {
        mPosition = mUnk15E0->mPosition;
        mRotation.y = (float)M_PI + mUnk15E0->mRotationY;
    } else {
        mPosition = atn::Vector3(0.0f, -1000.0f, 0.0f);
    }
    mPosition += mUnk15A0;
    mPosition.y += mPosYOffset;
    if (mUnk14DC == 3 && mActionMode != 7) {
        mPosition.y -= 1000.0f;
    }
}

inline void Em302KrakenMp::UpdateWait() {
    SetControlMode(3);
    atn::Vector3 rotation = mRotation;
    float speed = 0.0f;
    float rate = 1.0f;
    if (mCtrlMode == 6) {
        fn_8013A258();
    } else {
        fn_8013CB68(speed, rotation, mMoveSpeed * rate, 0);
    }
    fn_802E03F0();
}

inline void Em302KrakenMp::UpdateDisappear() {
    if (mModel.GetMotionFrame(0) <= 0.0f) {
        StopModelEfp(1);
        mUnk151C = 1;
        EndAction();
    }
}

// Number of feet that are not hidden.
inline int Em302KrakenMp::GetFootCount() const {
    int count = 0;
    for (unsigned int i = 0; i < mFootChara.size(); i++) {
        if (mFootChara[i]->mActionMode != 12) {
            count++;
        }
    }
    return count;
}

// Breaks a pillar. The number is an index in mPillarId.
inline GimmickCommon* Em302KrakenMp::BreakPillar(int no) {
    if (mPillarId.empty()) {
        return 0;
    }
    GimmickCommon* gimmick = fn_803EEE10(GimmickManager::instance_, 28118, mPillarId[no]);
    if (gimmick != 0) {
        gmk::ScriptParam param(1);
        gimmick->ScriptTrigger(&param);
        return gimmick;
    }
    return 0;
}

// Repairs all pillars but one.
inline void Em302KrakenMp::RepairPillars(int no) {
    for (unsigned int i = 0; i < mPillarId.size(); i++) {
        GimmickCommon* gimmick = fn_803EEE10(GimmickManager::instance_, 28118, mPillarId[i]);
        if (gimmick != 0) {
            int state = gimmick->mState;
            if (i != no && state == 1) {
                gmk::ScriptParam param(2);
                gimmick->ScriptTrigger(&param);
            }
        }
    }
}

Em302KrakenMp::Em302KrakenMp(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point),
      mUnk14D4(0),
      mUnk14DC(2),
      mUnk14E0(2),
      mUnk14E4(0),
      mUnk14E8(0),
      mUnk14EC(0),
      mPosYOffset(-70.0f),
      mUnk14F4(0),
      mUnk14F8(0),
      mUnk14FC(0),
      mShadesSkillId(1104),
      mUnk151C(0),
      mUnk1538(0),
      mUnk153C(0),
      mUnk1540(0),
      mUnk1544(0),
      mUnk1548(1),
      mUnk154C(0),
      mUnk1550(0),
      mUnk1554(0),
      mUnk1558(0),
      mLaserSkillId(1810),
      mUnk15A0(0.0f, 0.0f, 0.0f),
      mChargePoint(0),
      mUnk15B0(-1),
      mExplodeCenter(1420.0f, 20.0f, -1720.0f),
      mUnk15D8(0),
      mUnk15DC(0),
      mUnk15E0(0),
      mUnk15E4(0),
      mUnk1608(0),
      mUnk1648(0),
      mUnk164C(0),
      mUnk1650(false),
      mDebugDisp(0) {
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x210;
    Event::String path("database/chara/special/");
    Event::String name("db_em302_00_00.csv");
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
    mUnk1630.VFunc01(fileName.c_str());
    mUnk1510.LoadRequest("/effect/ef_bs030c.efp");
    mUnk1520.LoadRequest("/effect/ef_bu022.efp");
    mUnk152C.LoadRequest("/effect/ef_bu023.efp");
    mUnk1564.LoadRequest("/effect/ef_bs028.efp");
    mUnk1570.LoadRequest("/effect/ef_bs029a.efp");
    mUnk157C.LoadRequest("/effect/ef_bs029c.efp");
    mUnk15CC.LoadRequest("/effect/ef_bd005.efp");
    mAppearPoint.clear();
    mPillarId.clear();
    mFootChara.clear();
    mReinforceChara.clear();
    mReinforcePoint.clear();
    mActCommand.clear();
    mUnk1644 = 0;
}

bool Em302KrakenMp::Query() {
    if (mUnk14D4 == 0) {
        if (!(IsLoading() || mUnk1510.IsLoading() || mUnk1520.IsLoading() || mUnk152C.IsLoading() ||
              mUnk15CC.IsLoading() || mUnk1564.IsLoading() || mUnk1570.IsLoading() || mUnk157C.IsLoading() ||
              mUnk1630.IsLoading())) {
            if (mUnk1630.GetBuffer() != 0 && GameTask::GetInstance() != 0 &&
                GameTask::GetInstance()->GetScene() != 0) {
                atn::Csv csv((const char*)mUnk1630.GetBuffer(), mUnk1630.GetSize());
                do {
                    const char* cell = csv.GetNextCell();
                    if (strcmp(cell, "appear_point") == 0) {
                        int id;
                        do {
                            id = atn::atoi(csv.GetNextCell());
                            const gs::WarpPoint* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
                            if (point != 0) {
                                mAppearPoint.push_back(point);
                            }
                        } while (id != 0);
                        if (!mAppearPoint.empty()) {
                            mUnk15E0 = mAppearPoint[mUnk15E4];
                        }
                    } else if (strcmp(cell, "pillar_id") == 0) {
                        int id = 0;
                        do {
                            id = atn::atoi(csv.GetNextCell());
                            if (id != 0) {
                                mPillarId.push_back(id);
                            }
                        } while (id != 0);
                    } else if (strcmp(cell, "foot_chara") == 0) {
                        int id;
                        do {
                            id = atn::atoi(csv.GetNextCell());
                            Em303KrakenFootMp* foot =
                                static_cast<Em303KrakenFootMp*>(EnemyManager::GetInstance()->FindByField58(id));
                            if (id != 0 && foot != 0) {
                                mFootChara.push_back(foot);
                            }
                        } while (id != 0);
                    } else if (strcmp(cell, "reinforce_chara") == 0) {
                        int id;
                        do {
                            id = atn::atoi(csv.GetNextCell());
                            CharaTask* chara = EnemyManager::GetInstance()->FindByField58(id);
                            if (id != 0 && chara != 0) {
                                mReinforceChara.push_back(chara);
                            }
                        } while (id != 0);
                    } else if (strcmp(cell, "reinforce_point") == 0) {
                        int id;
                        do {
                            id = atn::atoi(csv.GetNextCell());
                            const gs::WarpPoint* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
                            if (id != 0 && point != 0) {
                                mReinforcePoint.push_back(point);
                            }
                        } while (id != 0);
                    } else if (strcmp(cell, "act_command") == 0) {
                        while (csv.NextLine()) {
                            cell = csv.GetNextCell();
                            if (cell[0] == ';' || cell[0] == '#') {
                                continue;
                            }
                            if (strcmp(cell, "/act_command") == 0) {
                                break;
                            }
                            KrakenFootMpOrder order;
                            order.mActionMode = GetFootActionMode(cell);
                            if (order.mActionMode > 0) {
                                order.mTime = atn::atoi(csv.GetNextCell());
                                mActCommand.push_back(order);
                            }
                        }
                    } else if (strcmp(cell, "charge_point") == 0) {
                        int id = atn::atoi(csv.GetNextCell());
                        const gs::WarpPoint* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
                        if (point != 0) {
                            mChargePoint = point;
                        }
                    } else if (strcmp(cell, "shades_skill_id") == 0) {
                        mShadesSkillId = atn::atoi(csv.GetNextCell());
                    } else if (strcmp(cell, "laser_skill_id") == 0) {
                        mLaserSkillId = atn::atoi(csv.GetNextCell());
                    } else if (strcmp(cell, "pos_y_offset") == 0) {
                        mPosYOffset = atn::atof(csv.GetNextCell());
                    } else if (strcmp(cell, "explode_center") == 0) {
                        mExplodeCenter.x = atn::atof(csv.GetNextCell());
                        mExplodeCenter.y = atn::atof(csv.GetNextCell());
                        mExplodeCenter.z = atn::atof(csv.GetNextCell());
                    } else if (strcmp(cell, "anger_efp") == 0) {
                        mAngerEfp.LoadRequest(csv.GetNextCell());
                    }
                } while (csv.NextLine());
            }
            mStatus.mUnk18 |= 0x1C0;
            mStatus.mUnk18 |= 0x10000;
            mStatus.mUnk18 |= 0xC21D;
            mStatus.mUnk18 |= 0x3800000;
            for (unsigned int i = 0; i < mFootChara.size(); i++) {
                mFootChara[i]->fn_802E5B30(this);
            }
            fn_802E1A0C();
            mUnk14D4 = 1;
            mModel.fn_802D8540(4);
        }
    } else if (mUnk14D4 == 1) {
        if (!mAngerEfp.IsLoading()) {
            mUnk14D4 = 2;
            return true;
        }
    } else if (mUnk14D4 == 2) {
        return true;
    }
    return false;
}

void Em302KrakenMp::LoopExecute() {
    if (mUnk1540 != mUnk1544) {
        if (mUnk1540 == 1) {
            GameTask::instance_->SetLocalFlag(11, 1);
            mUnk1648++;
        } else if (mUnk1540 == 2) {
            GameTask::instance_->SetLocalFlag(10, 1);
            mUnk1648++;
        } else if (mUnk1540 == 3) {
            GameTask::instance_->SetLocalFlag(11, 1);
            mUnk1648++;
        } else if (mUnk1540 == 4) {
            GameTask::instance_->SetLocalFlag(10, 1);
            mUnk1648++;
        }
        mUnk1544 = mUnk1540;
    }
    if (mUnk154C != mUnk1550) {
        for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
            if (gimmick->mId == 1092) {
                gmk::ScriptParam param;
                gimmick->ScriptTrigger(&param);
            }
        }
        mUnk1550 = mUnk154C;
    }
    if (mUnk1554 != mUnk1558) {
        if (mUnk1554 == 1) {
            BreakPillar(mUnk15E4);
        } else if (mUnk1554 == 2) {
            RepairPillars(mUnk15E4);
        }
        mUnk1558 = mUnk1554;
    }
    if (!mUnk12A7_04) {
        if (mAIData.mTarget == 0) {
            mAIData.mTarget = PlayerManager::instance_->GetHead();
        }
        if (IsUnkD() && mActionMode != 0 && mUnk14DC != 3 && !vfunc60()) {
            SetActionMode(0);
        }
        if (mUnk164C == 0 && mUnk1648 > 3) {
            mUnk164C = 1;
            DamageResult result;
            fn_8003EA3C(&result, db::GetSkill(625), this, this, 0, &lbl_807C6B90, 0, 0);
        }
        vfunc63();
        UpdatePosition();
    } else if (mActionMode == 2) {
        vfunc57();
    }
    mAIData.mUnkC0 = mUnk14DC != 3;
    if (mUnk14DC == 3) {
        mUnk54C |= 0x2000;
    } else {
        mUnk54C &= ~0x2000;
    }
    mUnk14FC++;
    fn_8014C540();
    Update();
}

void Em302KrakenMp::Draw() {
    if (mUnk151C == 0) {
        DrawRegister();
    }
}

void Em302KrakenMp::vfunc61() {
    EndAction();
}

void Em302KrakenMp::StartShades() {
    SetAction(8);
    atn::SE::Play("SE_EM302_013", mUnk614.mCenter, 1.0f, 0, -1);
}

void Em302KrakenMp::SetActionMode(int mode) {
    if (mAIData.mTarget == 0) {
        return;
    }
    switch (mode) {
    case 7:
        fn_802E1290();
        break;
    case 8:
        StartShades();
        break;
    case 9:
        fn_802E1414();
        break;
    case 10:
        fn_802E1624();
        break;
    case 2:
        fn_802E177C();
        break;
    default:
        EndAction();
        break;
    }
}

void Em302KrakenMp::vfunc63() {
    if (mAIData.mUnkC0 == 0 || mAIData.mTarget == 0) {
        SetControlMode(3);
        if (!IsUnkI() && mUnk14DC != 1) {
            fn_802E03F0();
        }
        if (mActionMode == 7) {
            UpdateDisappear();
        } else if (mActionMode == 2) {
            vfunc57();
        }
    } else {
        if (mUnk15B0 > 0) {
            mUnk15B0--;
            if (mUnk15B0 == 0) {
                mUnk154C = !mUnk154C;
            }
        }
        mUnk14E8++;
        switch (mActionMode) {
        case 6:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                EndAction();
            }
            break;
        case 7:
            UpdateDisappear();
            break;
        case 8:
            fn_802E094C();
            break;
        case 9:
            if (mModel.GetMotionNo(0) == 0x145) {
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 0x146, 0.0f, 1, 0, 0.1f, 1);
            } else if (mUnk14E8 < 20) {
                float rate = mUnk14E8 / 20.0f;  // the game computes this value and does not use it
            } else if (mUnk14E8 >= 45) {
                fn_802E1624();
            }
            break;
        case 10:
            fn_802E0C60();
            break;
        case 11:
            fn_802E0EC8();
            break;
        case 2:
            vfunc57();
            break;
        default:
            UpdateWait();
            break;
        }
    }
    mUnk14F8++;
}

void Em302KrakenMp::vfunc64() {}

void Em302KrakenMp::Damaged(AttackInfo& info, int a) {
    if (mUnk14DC == 3) {
        info.mUnk64.mAmount = 0;
        info.mUnk88 = info.mSkill->mUnkC4;
        info.mUnk84 = 1;
        info.mUnk90 = 0;
        if (!mUnk12A7_04) {
            DamagedSub(info);
        } else {
            vfunc68(info);
        }
        return;
    }
    info.mUnk50 |= 0x10;
    info.mUnk10 *= 0.0f;
    fn_80151448(info);
    if (!mUnk12A7_04) {
        DamagedSub(info);
    } else {
        vfunc68(info);
    }
}

void Em302KrakenMp::DamagedSub(AttackInfo& info) {
    if (IsUnkI() && !mUnk1650) {
        fn_802E177C();
    }
}

void Em302KrakenMp::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mRadius = mUnk5B0 - 5.0f;
    sphere.mPosition = mModel.GetNodeMatrix("head")->GetTranslation() + mUnk5A4;
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em302KrakenMp::UpdateDamageSphere() {
    if (!mDamageSpheres.empty()) {
        mDamageSpheres[0].mPosition = mModel.GetNodeMatrix("head")->GetTranslation() + mUnk5A4;
    }
}

void Em302KrakenMp::UpdateCollision() {
    mUnk614.mRadius = mUnk5B0 - 3.0f;
    mUnk614.mCenter = mModel.GetNodeMatrix("head")->GetTranslation() + mUnk5A4;
    atn::Vector3 start = mUnk614.mCenter;
    atn::Vector3 end = start;
    end.y += mUnk5B4;
    mColliCapsule.Set(start, end, mUnk614.mRadius);
}

bool Em302KrakenMp::GetWallSlashTarget(atn::Vector3& target) const {
    if (mUnk14DC != 1) {
        return false;
    }
    target = mDamageSpheres[0].mPosition + atn::Vector3(0.0f, 1.0f, 0.0f) * mColliCapsule.mShape.mRadius * 0.6f;
    return true;
}

boost::function<void()> Em302KrakenMp::GetSpecialWallSlashFunc(CharaTask* chara) {
    atn::Vector3 target =
        mDamageSpheres[0].mPosition + atn::Vector3(0.0f, 1.0f, 0.0f) * mColliCapsule.mShape.mRadius * 0.6f;
    return boost::bind(&CharaTask::SetProgramControl, chara,
                       new (MEMORY_TAG_0, "", "", 0) chr::ControlWallSlash(chara, target, 0));
}

// Chooses the next attack; 0 when the state ends.
int Em302KrakenMp::UpdateFight() {
    if (mUnk14E4 > 300) {
        SetState(3);
        return 0;
    }
    if (mUnk14F8 > 0) {
        StartShades();
        mUnk14F8 = 0;
        mUnk14F4++;
    }
    return 1;
}

void Em302KrakenMp::fn_802E03F0() {
    switch (mUnk14DC) {
    case 0:
        if (mUnk14E4 == 0) {
            if (!mAppearPoint.empty()) {
                mUnk15E4++;
                if ((int)mAppearPoint.size() <= mUnk15E4) {
                    mUnk15E4 = 0;
                }
                mUnk15E0 = mAppearPoint[mUnk15E4];
                UpdatePosition();
            }
            fn_802E10D8(0);
        }
        if (mUnk14E4 == 1) {
            SetState(4);
            mUnk14F8 = 0;
            return;
        }
        break;
    case 1:
        if (mUnk153C != 0 || mUnk14F4 >= 5) {
            SetState(3);
            SelectReinforce();
            return;
        }
        if (!UpdateFight()) {
            return;
        }
        break;
    case 2:
        if (mUnk14E4 == 0) {
            fn_802E1290();
        }
        if (mUnk14E4 == 1) {
            SelectReinforce();
            SetState(3);
            return;
        }
        break;
    case 3:
        if (GetFootCount() <= 0) {
            mUnk15E0 = 0;
            SetState(0);
            return;
        }
        if (!fn_802E0890()) {
            return;
        }
        break;
    case 4:
        if (mUnk14E4 == 0 && mUnk14E0 == 3) {
            fn_802E10D8(1);
        }
        if (mUnk14E4 == 1) {
            GameTask::instance_->SetLocalFlag(204, 1);
            fn_802E1414();
        }
        if (mUnk14E4 == 2) {
            if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.4f) {
                mUnk1540 = mUnk1548;
                mUnk1548 = 3;
            }
            SetState(1);
            mUnk14F8 = 0;
            mUnk14F4 = 0;
            mUnk153C = 0;
            return;
        }
        break;
    }
    mUnk14E4++;
}

int Em302KrakenMp::fn_802E0890() {
    if (mUnk14E4 == 0) {
        fn_802E1290();
        return 1;
    }
    int count = 0;
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (enemy->mType == 2 && enemy != this && !enemy->IsFreezeTask()) {
            count++;
        }
    }
    if (count <= 0) {
        mUnk14E4 += 4;
    }
    if (mUnk14E4 > 900) {
        mUnk15E0 = 0;
        SetState(0);
        return 0;
    }
    return 1;
}

void Em302KrakenMp::fn_802E094C() {
    const db::Skill* skill = db::GetSkill(mShadesSkillId);
    if (mUnk14E8 > 120) {
        EndAction();
    }
    if (mUnk14E8 == 15) {
        mUnk1504 = mAIData.mTarget->mPosition;
        mUnk1504.y += 0.1f;
        atn::Vector3 end = mUnk1504;
        end.y -= 100.0f;
        atn::ColliEntry entry;
        if (lbl_8087EE98->fn_8004ED34(&entry, mUnk1504, end, 0, &mAIData.mTarget->mColliCapsule, 0)) {
            mUnk1504 = entry.mPosition;
        }
        mUnk1504.x += 0.3f;
        mUnk1504.z += 0.3f;
        for (int i = 0; i < EFFECT_OFFSET_COUNT; i++) {
            BattleTask::GetInstance()->Explode(this, db::GetSkill(1814), 0, mUnk1504 + sEffectOffsets[i], mRotation, 0.0f, 0,
                                           30, -1, -1, 1.0f);
            atn::eff::nbEffGroup(this, 500);
            atn::EffectManager::instance_->PlayEfp(mUnk152C, mUnk1504, lbl_807C7030, 1.0f);
        }
    }
    if (mUnk14E8 == 30) {
        atn::EffectManager::instance_->GroupClear(this, 500, 1);
    }
    if (mUnk14E8 == 65) {
        for (int i = 0; i < EFFECT_OFFSET_COUNT; i++) {
            BattleTask::instance_->Explode(this, skill, mUnk590, mUnk1504 + sEffectOffsets[i], mRotation, 0.0f, 0, 30, -1,
                                           -1, 1.0f);
        }
        atn::SE::Play("SE_EM301_002", mUnk1504, 1.0f, 0, -1);
    }
}

void Em302KrakenMp::fn_802E0C60() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) && mUnk14E8 > 180) {
        EndAction();
    }
    if (mUnk14E8 == 20) {
        GameTask::instance_->SetShake(120, 1.0f, 1.0f);
        for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
            if (gimmick->mId == 1092) {
                gmk::ScriptParam param(2);
                gimmick->ScriptTrigger(&param);
                mUnk15B0 = 300;
            }
        }
    }
    if (mUnk14E8 >= 100 && mUnk14E8 < 115) {
        const db::Skill* skill = db::GetSkill(mLaserSkillId);
        BattleTask::instance_->Explode(this, skill, mUnk590, mExplodeCenter, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        atn::Vector3 position(1530.0f, 20.0f, -1760.0f);
        BattleTask::instance_->Explode(this, skill, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        position.Set(1400.0f, 20.0f, -1810.0f);
        BattleTask::instance_->Explode(this, skill, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        mUnk1554 = 2;
    }
}

void Em302KrakenMp::fn_802E0EC8() {
    if (mUnk14E8 == 50) {
        atn::SE::Play("SE_EM302_019", mUnk614.mCenter, 1.0f, 0, -1);
    }
    if (mModel.GetMotionNo(0) == 0x14D) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk153C = 1;
            EndAction();
        }
    } else if (mUnk14E8 > 45) {
        StopCharge();
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 0x14D, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em302KrakenMp::vfunc57() {
    mUnk1654--;
    if (mModel.GetMotionFrame(0) <= 0.0f || mUnk1654 < 0) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        fn_800EE360();
        mUnk12A6_80 = 1;
        fn_801765D8();
    }
}

void Em302KrakenMp::fn_802E10D8(int type) {
    ResetAction();
    mActionMode = 6;
    SetControlMode(3);
    mUnk1538 = type;
    PlayModelEfp();
    mUnk151C = 0;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    switch (mUnk1538) {
    case 0:
        mModel.SetMotion(0, 0x2B, 0.0f, 0, 0, 0.1f, 1);
        break;
    case 1:
        mModel.SetMotion(0, 0x2D, 0.0f, 0, 0, 0.1f, 1);
        break;
    }
    mUnk15A0 = lbl_807C7030;
    atn::Vector3 position = mPosition + atn::Vector3(0.0f, 70.0f, 0.0f);
    atn::eff::nbEffGroup(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1520, position, lbl_807C7030, 1.0f);
    if (lbl_8087F610 != 0) {
        lbl_8087F610->fn_804DA490(0);
    }
}

void Em302KrakenMp::fn_802E1290() {
    ResetAction();
    mActionMode = 7;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, -2.0f);
    mModel.SetMotion(0, 0x2D, 0.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionFrame(0, mModel.GetMotionEndFrame(0));
    atn::SE::Play("SE_EM302_014", mUnk614.mCenter, 1.0f, 0, -1);
    atn::Vector3 position = mPosition + atn::Vector3(0.0f, 70.0f, 0.0f);
    atn::eff::nbEffGroup(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk152C, position, lbl_807C7030, 1.0f);
    if (mUnk14FC >= 150 && lbl_8087F610 != 0) {
        lbl_8087F610->fn_804DA490(1);
    }
}

void Em302KrakenMp::fn_802E1414() {
    ResetAction();
    mActionMode = 9;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.1f, 1);
    mUnk1560 = atn::SE::Play("SE_EM302_011", mUnk614.mCenter, 1.0f, 0, -1);
    atn::eff::nbEffGroup(this, 100);
    atn::EffectManager::instance_->PlayEfp(mUnk1564, &mModel, 1.0f);
    atn::eff::nbEffGroup(this, 101);
    atn::EffectManager::instance_->PlayEfp(mAngerEfp, &mModel, 1.0f);
    mUnk15A0 = lbl_807C7030;
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    const wchar_t* format = lbl_8087F1E4->GetText(155);
    atn::swprintf(text, format, mUnk60->mName);
    BattleTask::instance_->fn_80109828(text);
}

void Em302KrakenMp::fn_802E1624() {
    ResetAction();
    mActionMode = 10;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x147, 0.0f, 0, 0, 0.1f, 1);
    atn::SE::Play("SE_EM302_012", mUnk614.mCenter, 1.0f, 0, -1);
    mUnk1560.Stop(0, 0);
    atn::EffectManager::instance_->GroupClear(this, 100, 1);
    atn::eff::nbEffGroup(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1570, &mModel, 1.0f);
    mUnk1554 = 1;
}

void Em302KrakenMp::fn_802E177C() {
    mUnk1650 = true;
    ResetAction();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    SetControlMode(6);
    mUnk560 = 23;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, -0.5f);
    mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionFrame(0, mModel.GetMotionEndFrame(0));
    mUnk1654 = (int)mModel.GetMotionEndFrame(0) + 30;
    for (unsigned int i = 0; i < mFootChara.size(); i++) {
        Em303KrakenFootMp* foot = mFootChara[i];
        foot->SetDead();
        foot->fn_802E8084(3);
    }
    atn::eff::nbEffGroup(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk15CC, &mModel, 1.0f);
    StopCharge();
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_80375184() && mType == 2) {
        BattleTask::instance_->fn_801092C8(6, this, 0, 0);
    }
    atn::SE::Play("SE_EM302_020", 1.0f, 0, -1);
    fn_800EB7A0();
}

void Em302KrakenMp::fn_802E1A0C() {
    atn::MindowsFolder* folder = mUnk1658.CreateFolder("Em302KrakenMp");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
}

void Em302KrakenMp::GetSyncState(SyncState* state) {
    KrakenSyncState* kraken = static_cast<KrakenSyncState*>(state);
    kraken->mActionMode = mActionMode;
    kraken->mActionState = mActionState;
    kraken->mUnk08 = mUnk151C;
    kraken->mUnk0C = mUnk14DC;
    kraken->mUnk0D = mUnk1540;
    kraken->mUnk0E = mUnk154C;
    kraken->mUnk0F = mUnk1554;
    kraken->mUnk0A = mUnk15E4;
}

void Em302KrakenMp::SetSyncState(const SyncState* state) {
    const KrakenSyncState* kraken = static_cast<const KrakenSyncState*>(state);
    if (kraken->mActionMode == 10 && mActionMode != 10) {
        atn::eff::nbEffGroup(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk1570, &mModel, 1.0f);
        GameTask::instance_->SetShake(140, 1.0f, 1.0f);
    }
    if (kraken->mActionMode == 2 && !mUnk1650) {
        SetDead();
        fn_802E177C();
        return;
    }
    if (kraken->mActionMode == 6 && mActionMode != 6 && lbl_8087F610 != 0) {
        lbl_8087F610->fn_804DA490(0);
    }
    if (kraken->mActionMode == 7 && mActionMode != 7 && mUnk14FC >= 150 && lbl_8087F610 != 0) {
        lbl_8087F610->fn_804DA490(1);
    }
    mActionMode = kraken->mActionMode;
    mActionState = kraken->mActionState;
    mUnk151C = kraken->mUnk08;
    mUnk14DC = kraken->mUnk0C;
    mUnk1540 = kraken->mUnk0D;
    mUnk154C = kraken->mUnk0E;
    mUnk1554 = kraken->mUnk0F;
    mUnk15E4 = kraken->mUnk0A;
}
