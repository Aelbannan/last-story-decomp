#include "Em308InvertCrab.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Arms.h"
#include "BattleTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "Event/CommonData.h"
#include "gs/NpcSetPoint.h"

struct Unk807C6B90;  // type unknown

// Functions and data without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
void fn_80040B40(AttackInfo::Unk64& result, const db::Skill* skill, CharaStatus* status, CharaStatus* target, int a,
                 const Unk807C6B90& b);  // empty in this version
int fn_8004D314(atn::ColliList* list, atn::ColliEntry* result, const atn::Vector3* position, const atn::Vector3* move,
                unsigned int mask, const atn::ColliBase* ignore, int flag, float radius, float a);
void fn_80063D3C(atn::DrawHelper* helper, const atn::Vector3* center, unsigned int color, float radius, float a);
void fn_80126214(CharaPointMove* pointMove);
void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float speed, float a);
void fn_8016C1E0(CharaTask* player, CharaTask* enemy);  // finishing blow
void fn_8059B670(SkillEffectManager* manager, const db::Skill* skill, CharaTask* owner, CharaTask* target,
                 const atn::Vector3& position, const atn::Vector3& rotation, float scale,
                 const boost::function<void()>& callback);
int fn_8059C6E0(SkillEffectManager* manager, const db::Skill* skill, const CharaTask* owner);

extern const atn::Vector3 lbl_807C7030;  // zero vector
extern const Unk807C6B90 lbl_807C6B90;
}

// The place of the empty callback on the stack at 0x802F2864 shows an inline function. The name is descriptive.
static inline void PlaySkill(SkillEffectManager* manager, const db::Skill* skill, CharaTask* owner, CharaTask* target,
                             const atn::Vector3& position, const atn::Vector3& rotation, float scale) {
    fn_8059B670(manager, skill, owner, target, position, rotation, scale, boost::function<void()>());
}

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

// Length without the height.
static inline float GetXZLength(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}

int Em308InvertCrab::GetWaitTime() const {
    return mNeedleSkill != 0 ? mNeedleSkill->mUnk68 : 90;
}

void Em308InvertCrab::ResetAction() {
    mUnk1590 = 0;
    mUnk15A0 = GetWaitTime();
    mUnk590 = BattleTask::instance_->GetHitId();
}

void Em308InvertCrab::ChangeActionMode(int mode) {
    ResetAction();
    mActionMode = mode;
}

void Em308InvertCrab::StartWait() {
    ChangeActionMode(6);
    SetControlMode(3);
}

void Em308InvertCrab::StartApproach(CharaTask* target) {
    if (!fn_802F62A0(target, 10)) {
        ChangeActionMode(10);
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
        mUnk1584 = mUnk1580;
    }
}

void Em308InvertCrab::StartKeepDistance(CharaTask* target) {
    if (!fn_802F62A0(target, 11)) {
        ChangeActionMode(11);
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
        mUnk159C = mTackleSkill != 0 ? mTackleSkill->mUnk68 : 60;
        mUnk1584 = mUnk1580;
    }
}

void Em308InvertCrab::UpdateJump() {
    if (mUnk1590 == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mColliCapsule.SetFlags(1);
            StartWait();
        } else {
            atn::Vector3 prevPosition = mPosition;
            mPosition += mUnk1540;
            mUnk1540.y += -98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030);
        }
    }
}

// Comes back to life and walks to the water.
void Em308InvertCrab::StartRecover() {
    mStatus.ClearCondition(0x20);
    mStatus.mHP = 1.0f;
    ChangeActionMode(14);
    mUnk54C |= 0x2000;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 0.5f);
    mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
}

// Lies on its back.
void Em308InvertCrab::StartDown() {
    ChangeActionMode(17);
    mUnk54C &= ~0x2000;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 332, 0.0f, 1, 0, 0.1f, 1);
    mUnk1594 = 1;
    mUnk1598 = 0;
}

Em308InvertCrab::Em308InvertCrab(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B0(0), mNeedleChargeTime(60), mNeedleDist(70.0f), mNeedleTheta(180.0f),
      mAttackDist(30.0f), mGuardTheta(180.0f), mUnk1534(0), mUnk1538(0.0f), mUnk153C(0.0f), mUnk1554(0), mUnk157C(0),
      mUnk1580(0), mUnk1584(0), mUnk158C(0), mUnk1590(0), mUnk1594(0), mUnk1598(0), mUnk159C(90), mUnk15A0(90),
      mDebugDisp(0) {
    Event::String path("database/chara/special/");
    Event::String name("db_em308_00_00.csv");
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
    mUnk15C4.VFunc01(fileName.c_str());
    mColliCapsule.ClearFlags(0x80000000);
    mMoveSpeed = 0.5f;
    mTackleSkill = db::GetSkill(1016);
    mNeedleSkill = db::GetSkill(1015);
    mBuildUpSkill = db::GetSkill(1024);
    mUnk15A8 = 10;
    mUnk15AC.LoadRequest("/effect/ef_uc001.efp");
    mUnk1518.LoadRequest("/effect/ef_sk002d.efp");
    mUnk14D8.LoadRequest("/effect/ef_uc007.efp");
    mUnk15B8.LoadRequest("/effect/ef_sp008_01.eff");
}

Em308InvertCrab::~Em308InvertCrab() {}

bool Em308InvertCrab::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk15AC.IsLoading() &&
        !mUnk1518.IsLoading() && !mUnk14D8.IsLoading() && !mUnk15B8.IsLoading() && !mUnk15C4.IsLoading()) {
        if (mUnk15C4.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            unsigned int size = mUnk15C4.GetSize();
            atn::Csv csv((const char*)mUnk15C4.GetBuffer(), size);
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
                } else if (strcmp(cell, "Recover") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mUnk157C |= 8;
                    }
                } else if (strcmp(cell, "BasePoints") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* point = GameTask::instance_->FindPoint(id);
                        if (point != 0) {
                            mBasePoints.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "NeedleChargeTime") == 0) {
                    mNeedleChargeTime = ::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackDist") == 0) {
                    mAttackDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleDist") == 0) {
                    mNeedleDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "EscapeCount") == 0) {
                    mEscapeCount = ::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "EscapeSpeed") == 0) {
                    mEscapeSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "GuardTheta") == 0) {
                    mGuardTheta = atn::atof(csv.GetNextCell());
                    if (atn::fn_80011220(mGuardTheta - 180.0f) < FLT_EPSILON) {
                        mGuardTheta = 179.0f;
                    }
                } else if (strcmp(cell, "NeedleTheta") == 0) {
                    mNeedleTheta = (float)M_PI / 180.0f * atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "TackleID") == 0) {
                    mTackleSkill = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "NeedleID") == 0) {
                    mNeedleSkill = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "BuildUpSkillId") == 0) {
                    mBuildUpSkill = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "NeedleChargeSE") == 0) {
                    sprintf(mNeedleChargeSE, "%s", csv.GetNextCell());
                } else if (strcmp(cell, "MoveSE") == 0) {
                    sprintf(mMoveSE, "%s", csv.GetNextCell());
                } else if (strcmp(cell, "EffectCharaScale") == 0) {
                    mUnk1258 = atn::atof(csv.GetNextCell());
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x4218;
        mStatus.mUnk18 |= 0x3800000;
        mPointMove.mUnkA0 = 2;
        mUnk159C += rand() % 60;
        atn::MindowsFolder* folder = mUnk15CC.CreateFolder("em308_ParmCrab");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em308InvertCrab::LoopExecute() {
    mUnk1580 = mAIData.mTarget;
    if (mUnk1580 == 0) {
        mUnk1580 = PlayerManager::instance_->GetHead();
    }
    if (mUnk1584 == 0) {
        mUnk1584 = mUnk1580;
    }
    if (mAIData.mUnkC0 == 0 || mUnk1580 == 0) {
        SetControlMode(3);
        if (mActionMode == 2) {
            vfunc57();
        } else {
            fn_802F33A0();
        }
    } else {
        switch (mActionMode) {
        case 7:
            if (fn_80158BB4()) {
                StartWait();
            }
            if (mModel.GetMotionFrame(0) >= 12.0f && mModel.GetMotionFrame(0) <= 17.0f) {
                fn_80144710();
                BattleTask::instance_->Attack(0, 0, this, mTackleSkill, mUnk590, 0.0f, 30, -1);
            }
            break;
        case 8:
            fn_802F3BE8();
            break;
        case 2:
            vfunc57();
            break;
        case 9:
            fn_802F42CC();
            break;
        case 10:
            fn_802F469C();
            break;
        case 11:
            fn_802F4A98();
            break;
        case 12:
            fn_802F5370();
            break;
        case 13:
            UpdateJump();
            break;
        case 14:
            if (fn_802F2C50()) {
                if (GameTask::instance_->FindPoint(601) != 0) {
                    if (mCtrlMode != 7) {
                        mCtrlMode = 3;
                        fn_8017039C(601, mUnk15A8);
                    }
                    fn_802F33A0();
                } else {
                    StartWait();
                }
            } else {
                ChangeActionMode(15);
                mUnk574 = lbl_807C7030;
                mModel.ClearMotion(0, 0.0f);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 330, 0.0f, 1, 0, 0.1f, 1);
            }
            break;
        case 15:
            fn_802F566C();
            break;
        case 16:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                StartDown();
            }
            break;
        case 17:
            mUnk1598++;
            if (mUnk1598 > 600) {
                fn_802F66CC();
            }
            break;
        case 18:
            fn_802F58A0();
            break;
        default:
            if (mCtrlMode < 6 || mCtrlMode > 7) {
                mCtrlMode = 3;
                fn_80170A20(mUnk1580, -1.0f, mUnk15A8);
            }
            fn_802F33A0();
            fn_802F389C();
            break;
        }
    }
    if ((mUnk157C & 8) == 8 && !IsUnkI() && fn_802F2C50() &&
        !fn_8059C6E0(SkillEffectManager::instance_, mBuildUpSkill, this)) {
        if (mBuildUpSkill->mType >= 4 && mBuildUpSkill->mType <= 6) {
            PlaySkill(SkillEffectManager::instance_, mBuildUpSkill, this, this, mPosition, mRotation, 1.0f);
        } else {
            AttackInfo::Unk64 result;
            fn_80040B40(result, mBuildUpSkill, &mStatus, &mStatus, 0, lbl_807C6B90);
        }
    }
    fn_8014C540();
    fn_80145334();
    if (mActionMode == 17) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if ((mPosition - player->mPosition).fn_8000D3A4() < 40.0f && !player->GetUnk12A7_40() &&
            !player->GetUnk12A4_80() && (player->mCtrlMode != 6 || player->mUnk560 == 4)) {
            if (GameUI::instance_ != 0) {
                GameUI::instance_->mUnk764 = GameUI::Unk764(6, 17);
            }
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                fn_8016C1E0(player, this);
                ChangeActionMode(18);
                mModel.ClearMotion(0, 0.0f);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 0.5f);
                mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
                atn::SE::Play("SE_UICOM_011", 1.0f, 0, -1);
            }
        }
    }
}

void Em308InvertCrab::Draw() {
    fn_80149A30();
}

void Em308InvertCrab::UpdateCollision() {
    atn::Vector3 position = mPosition;
    atn::Vector3 offset(0.0f, 0.0f, 0.0f);
    if (mActionMode == 8) {
        offset = fn_8014052C() * 10.0f;
    }
    position += offset;
    mUnk614 = position;
    mUnk620 = 0.7f * mUnk5B0;
    mUnk614.y -= 0.7f * mUnk5B0;
    atn::Vector3 end = position;
    end.y = mPosition.y - 0.7f * mUnk5B0;
    mColliCapsule.Set(position, end, mUnk620);
}

bool Em308InvertCrab::fn_802F2C50() {
    bool result = false;
    atn::Vector3 end;
    atn::Vector3 start;
    start = mPosition;
    start.y += 5.0f;
    end = mPosition;
    end.y -= 100.0f;
    atn::ColliEntry entry;
    if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 0x20000000, 0, 0) && entry.mTransform != 0) {
        unsigned int attribute = entry.mTransform->mField00;
        if (attribute == 20 || attribute == 21 || (attribute >= 26 && attribute <= 29)) {
            result = true;
        }
    }
    return result;
}

void Em308InvertCrab::Damaged(AttackInfo& info, int a) {
    if (info.mSkill->mId != 209 && mActionMode >= 14 && mActionMode <= 18) {
        info.mUnk64.mUnk04 = 0;
        info.mUnk8C = 0;
        info.mUnk84 = 1;
        info.mUnk90 = 0;
        return;
    }
    bool isHelpless = (mStatus.mUnk0C & 0x80000) == 0x80000 || (mStatus.mUnk0C & 0x1000000) == 0x1000000;
    if (!isHelpless) {
        if (mActionMode == 8) {
            info.mUnk10 = lbl_807C7030;
        }
        if (!(atn::fn_80011220(mGuardTheta) < FLT_EPSILON) && info.mSkill->mId != 209) {
            atn::Vector3 direction = (info.mUnk1C - mPosition).GetNormalize();
            if (mActionMode == 8) {
                direction *= -1.0f;
            }
            if (info.mSkill->mType != 1) {
                float cosine = direction.fn_801A03E8(fn_8014052C());
                if (cosine < (float)cos((float)M_PI / 180.0f * (mGuardTheta / 2.0f))) {
                    info.mUnk48 = 1;
                    info.mUnk10 = lbl_807C7030;
                }
            }
        }
    }
    if (info.mUnk48 == 0 && mActionMode == 8 && mUnk1590 == 1) {
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
        mUnk1514.Stop(0, 0);
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em308InvertCrab::DamagedSub(AttackInfo& info) {
    mUnk1554++;
    if (mCtrlMode == 6 && (mUnk560 == 22 || mUnk560 == 23)) {
        mActionMode = 6;
        ResetAction();
        mUnk1514.Stop(15, 0);
    }
    if (IsUnkI()) {
        if (info.mSkill->mId != 209) {
            StartRecover();
        } else if (mDebugDisp != 0) {
            mStatus.ClearCondition(0x20);
            mStatus.mHP = 1.0f;
            StartDown();
        } else {
            fn_802F66CC();
        }
    }
}

// Jumps from a by b; the jump takes as long as the motion.
void Em308InvertCrab::StartJump(const atn::Vector3& a, const atn::Vector3& b) {
    ChangeActionMode(13);
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 104, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 end = a + b;
    float time = mModel.GetMotionEndFrame(0);
    mUnk1540 = (end - mPosition) / time;
    mUnk1540.y -= 0.5f * (time * (-98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030)));
    mUnk159C = 0;
    mColliCapsule.ClearFlags(1);
}

void Em308InvertCrab::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    StartJump(a, b);
}

int Em308InvertCrab::GetAttackedSpecialType(CharaTask* attacker) {
    return false;
}

void Em308InvertCrab::StartAttackedSpecialType(int type, CharaTask* attacker) {}

void Em308InvertCrab::fn_802F33A0() {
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
        move = mUnk1580->GetPosition() - mPosition;
        move.y = 0.0f;
        move.fn_800F7FF0();
        atn::DirectionToRotation(move);
        mRotation.y = move.y;
        if (mActionMode == 12) {
            speed *= mEscapeSpeed;
        }
        fn_801426A4(this, rotation, power, mMoveSpeed * speed);
        return;
    }
    if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(power, rotation, mMoveSpeed * speed, 0);
}

void Em308InvertCrab::fn_802F389C() {
    mUnk15A0--;
    if (mUnk1554 >= mEscapeCount && mBasePoints.size() != 0) {
        fn_802F693C(mUnk1580);
    }
    if (mUnk1580 != mUnk1584) {
        SetControlMode(3);
        mUnk15A0 = GetWaitTime();
        if (fn_802F62A0(mUnk1580, 6)) {
            return;
        }
    }
    atn::Vector3 diff = mUnk1580->mPosition - mPosition;
    float distance = GetXZLength(diff);
    if (mUnk15A0 < 0) {
        SetControlMode(3);
        if (distance <= mNeedleDist) {
            if (!fn_802F62A0(mUnk1580, 8)) {
                fn_802F5F20(mUnk1580);
            }
        } else {
            mUnk15A0 = GetWaitTime();
        }
    } else {
        atn::Vector3 move(0.0f, -3.0f, 0.0f);
        if (fn_8004D314(lbl_8087EE98, 0, &mPosition, &move, 0x80000000, 0, 0, 3.0f, 0.0f)) {
            float range = 30.0f;
            if (mTackleSkill != 0) {
                range = mTackleSkill->mUnk40;
            }
            if (distance < range) {
                SetControlMode(3);
                StartKeepDistance(mUnk1580);
            } else if (distance < mAttackDist) {
                SetControlMode(3);
                StartApproach(mUnk1580);
            }
        }
    }
}

void Em308InvertCrab::fn_802F3BE8() {
    switch (mUnk1590) {
    case 0:
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk1590 = 1;
            fn_80232B7C(this, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk1518, &mModel, 1.0f);
            mUnk1514 = atn::SE::Play(mNeedleChargeSE, mPosition, 1.0f, 0, -1);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 323, 0.0f, 1, 0, 0.1f, 1);
        }
        break;
    case 1:
        mUnk15A4++;
        if (mUnk15A4 >= mNeedleChargeTime) {
            mUnk1590 = 2;
            mUnk15A4 = 0;
            SetControlMode(6);
            mUnk560 = 4;
            atn::EffectManager::instance_->GroupClear(this, 0, 1);
            mUnk1514.Stop(15, 0);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 324, 0.0f, 0, 0, 0.1f, 1);
        }
        break;
    case 2:
        if (fn_80158BB4()) {
            StartWait();
        } else if (mModel.GetMotionFrame(0) >= 7.0f && mModel.GetMotionFrame(0) < 8.0f) {
            atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
            atn::Vector3 rotation = GetRotation(mUnk1580->fn_80148B0C(0)->mPosition - position);
            float angle = rotation.y - mRotation.y;
            if (angle >= mNeedleTheta / 2.0f) {
                rotation.y = mNeedleTheta / 2.0f;
            } else if (angle <= -mNeedleTheta / 2.0f) {
                rotation.y = -mNeedleTheta / 2.0f;
            }
            atn::Matrix3x4 matrix = atn::EulerMatrix(rotation);
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
            if (mNeedleSkill != 0) {
                BattleTask::instance_->Throw(this, mNeedleSkill, position, direction, 0, 0, 0, 0.0f, 1.0f);
            }
        }
        break;
    }
}

void Em308InvertCrab::fn_802F42CC() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        switch (mUnk1530) {
        case 6:
            StartWait();
            break;
        case 7:
            fn_802F5BCC(mUnk1588);
            break;
        case 8:
            fn_802F5F20(mUnk1588);
            break;
        case 10:
            StartApproach(mUnk1588);
            break;
        case 11:
            StartKeepDistance(mUnk1580);
            break;
        case 12:
            fn_802F693C(mUnk1580);
            break;
        }
        BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(this);
        for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
            hate->mUnk128[i] = 1.0f;
        }
    } else if (5.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 16.0f) {
        mUnk1534 += 2;
        float angle = atn::NormalizeAngle(mUnk153C - mUnk1538);
        mRotation.y = atn::NormalizeAngle(mUnk1538 + mUnk1534 * angle / 12.0f);
    }
}

void Em308InvertCrab::fn_802F469C() {
    atn::Vector3 rotation;
    atn::Vector3 diff = mUnk1580->mPosition - mPosition;
    float distance = GetXZLength(diff);
    rotation = GetRotation(diff);
    float range = 30.0f;
    if (mTackleSkill != 0) {
        range = mTackleSkill->mUnk40;
    }
    if (mUnk1554 >= mEscapeCount && mBasePoints.size() != 0) {
        fn_802F693C(mUnk1580);
    }
    if (distance < range) {
        SetControlMode(3);
        if (!fn_802F62A0(mUnk1580, 11)) {
            StartKeepDistance(mUnk1580);
        }
    } else if (distance > mAttackDist) {
        SetControlMode(3);
        if (!fn_802F62A0(mUnk1580, 8)) {
            fn_802F5F20(mUnk1580);
        }
    } else {
        if (mCtrlMode < 6 || mCtrlMode > 7) {
            mCtrlMode = 3;
            fn_80170A20(mUnk1580, -1.0f, mUnk15A8);
        }
        fn_802F33A0();
    }
}

void Em308InvertCrab::fn_802F4A98() {
    float distance;
    float speed = 1.0f;
    atn::Vector3 rotation;
    atn::Vector3 diff = mUnk1580->mPosition - mPosition;
    distance = GetXZLength(diff);
    rotation = GetRotation(diff);
    if (mUnk1554 >= mEscapeCount && mBasePoints.size() != 0) {
        fn_802F693C(mUnk1580);
        return;
    }
    if (distance > mAttackDist) {
        SetControlMode(3);
        if (!fn_802F62A0(mUnk1580, 8)) {
            fn_802F5F20(mUnk1580);
        }
    } else if (distance > 0.8f * mAttackDist) {
        SetControlMode(3);
        if (!fn_802F62A0(mUnk1580, 10)) {
            StartApproach(mUnk1580);
        }
    } else if (mUnk159C < 0) {
        SetControlMode(3);
        if (!fn_802F62A0(mUnk1580, 7)) {
            fn_802F5BCC(mUnk1580);
        }
    } else {
        float range = 30.0f;
        if (mTackleSkill != 0) {
            range = mTackleSkill->mUnk40;
        }
        if (distance >= 0.8f * range && distance <= 1.2f * range) {
            mUnk1590 = 1;
        } else if (distance < 0.8f * range) {
            mUnk1590 = 0;
        } else if (distance > 1.2f * range) {
            mUnk1590 = 2;
        }
        if (mUnk1590 == 0) {
            distance = range * (1.0f - distance / range);
            rotation = distance <= 0.0f ? mRotation : GetRotation(diff.GetNormalize());
            rotation.y -= (float)M_PI;
        } else if (mUnk1590 == 1) {
            distance = 0.0f;
        } else if (mUnk1590 == 2) {
            distance *= distance / range;
        }
        mRotation.y = GetRotation(mUnk1580->GetPosition() - mPosition).y;
        fn_801426A4(this, rotation, distance, mMoveSpeed * speed);
        mUnk159C--;
    }
}

void Em308InvertCrab::fn_802F5370() {
    atn::Vector3 rotation;
    atn::Vector3 diff = mUnk1564 - mPosition;
    float distance = GetXZLength(diff);
    rotation = GetRotation(diff);
    if (distance < 20.0f) {
        SetControlMode(3);
        mUnk1554 = 0;
        if (!fn_802F62A0(mUnk1580, 8)) {
            fn_802F5F20(mUnk1580);
        }
    } else {
        if (mCtrlMode < 6 || mCtrlMode > 7) {
            mCtrlMode = 3;
            fn_8017039C(mUnk1560->mId, mUnk15A8);
        }
        fn_802F33A0();
        if (mDebugDisp != 0) {
            fn_80063D3C(atn::DrawHelper::instance_, &mUnk1564, 0xFFFF0000, 20.0f, 100000.0f);
        }
    }
}

void Em308InvertCrab::fn_802F566C() {
    bool isHit = false;
    atn::Vector3 velocity = mUnk574;
    atn::ColliEntry entry;
    velocity.y += -98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030);
    atn::Sphere shape = fn_80176548(mPosition);
    atn::Vector3 next = mPosition + velocity;
    if (next.y <= shape.mRadius) {
        isHit = true;
        entry.mPosition = atn::Vector3(next.x, next.y, next.z);
        entry.mPosition.y = shape.mRadius;
    }
    if (isHit) {
        mPosition = entry.mPosition;
        mPosition.y += shape.mRadius;
        ChangeActionMode(16);
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 331, 0.0f, 0, 0, 0.1f, 1);
        atn::SE::Play("SE_EM308_005", mPosition, 1.0f, 0, -1);
    } else {
        mPosition += velocity;
        mUnk574 = velocity;
    }
}

void Em308InvertCrab::fn_802F58A0() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 29) {
                fn_80232B7C(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk15AC, &mModel, 1.0f);
                StopModelEfp(1);
                fn_800EB7A0();
            }
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
        }
    } else {
        mUnk1434 = 30;
    }
}

void Em308InvertCrab::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 29) {
                fn_80232B7C(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk15AC, &mModel, 1.0f);
                StopModelEfp(1);
                fn_800EB7A0();
            }
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else if (mUnk1594 == 0) {
        StartRecover();
    } else {
        mUnk1434 = 30;
    }
}

void Em308InvertCrab::fn_802F5BCC(CharaTask* target) {
    if ((mUnk157C & 2) != 2) {
        if (!fn_802F62A0(target, 8)) {
            fn_802F5F20(mUnk1580);
        }
        return;
    }
    if (!fn_802F62A0(target, 7)) {
        ChangeActionMode(7);
        SetControlMode(6);
        mUnk560 = 4;
        mUnk590 = BattleTask::instance_->GetHitId();
        atn::Vector3 position = target->mPosition;
        mRotation = GetRotation((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em308InvertCrab::fn_802F5F20(CharaTask* target) {
    if ((mUnk157C & 4) != 4) {
        if (!fn_802F62A0(target, 6)) {
            StartWait();
        }
        return;
    }
    if (!fn_802F62A0(target, 8)) {
        mActionMode = 8;
        SetControlMode(3);
        ResetAction();
        atn::Vector3 position = target->mPosition;
        mRotation = GetRotation((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mUnk15A4 = 0;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
    }
}

bool Em308InvertCrab::fn_802F62A0(CharaTask* target, int nextMode) {
    if (mActionMode == 9) {
        return false;
    }
    mUnk1538 = mRotation.y;
    mUnk153C = GetRotation(target->mPosition - mPosition).y;
    float angle = atn::NormalizeAngle(mUnk153C - mUnk1538);
    if (-(float)M_PI / 8.0f < angle && angle < (float)M_PI / 8.0f) {
        return false;
    }
    mUnk1534 = 0;
    mUnk1530 = nextMode;
    mUnk1588 = target;
    BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(this);
    if (hate != 0) {
        int index = hate->fn_80108378(target);
        for (int i = 0; i < BattleTask::CHARA_MAX; i++) {
            if (i != index) {
                hate->mUnk128[i] = 0.0f;
            }
        }
    }
    ResetAction();
    mActionMode = 9;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
    return true;
}

void Em308InvertCrab::fn_802F66CC() {
    atn::EffectManager::instance_->GroupClear(this, 0, 0);
    mUnk1514.Stop(0, 0);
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
    PlayerTask* player = PlayerManager::instance_->GetHead();
    const atn::ModelBase* model = (const atn::ModelBase*)&player->mUnk648->mField10;
    const atn::Matrix3x4* node = model->GetNodeMatrix("hit_top");
    atn::Vector3 position(0.0f, 0.0f, 0.0f);
    if (node != 0) {
        position = model->GetNodeMatrix("hit_top")->GetTranslation();
        position.y += 6.0f;
    } else {
        position = mPosition;
        position.y -= 5.0f;
    }
    fn_80232B7C(this, 0);
    atn::EffectManager::instance_->PlayEx(&mUnk15B8, &position, &player->mRotation, 1.0f);
    mUnk6B8 = lbl_807C7030;
}

void Em308InvertCrab::fn_802F693C(CharaTask* target) {
    if (!fn_802F62A0(target, 12)) {
        ChangeActionMode(12);
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
        mUnk1584 = mUnk1580;
        mUnk1560 = 0;
        int id = -1;
        float maxDistance = 0.0f;
        for (unsigned int i = 0; i < mBasePoints.size(); i++) {
            float distance = GetXZLength(mBasePoints[i]->mPosition - mPosition);
            atn::Vector3 direction = mBasePoints[i]->mPosition - mPosition;
            float angle = atn::NormalizeAngle(GetRotation(direction.GetNormalize()).y - mRotation.y);
            if (angle > (float)M_PI / 2.0f || angle < -(float)M_PI / 2.0f) {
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
            fn_8017039C(id, mUnk15A8);
        } else {
            StartWait();
        }
    }
}

float Em308InvertCrab::GetConditionEffScale() const {
    return 3.5f;
}

float Em308InvertCrab::vfunc22() {
    return 8.0f;
}
