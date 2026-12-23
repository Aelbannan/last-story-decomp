#include "Em308ParmCrab.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Material.h"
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
void fn_80126214(CharaPointMove* pointMove);
float fn_8012DB04(const CharaStatus* status);
void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float speed, float a);
float fn_8016E864(const CharaTask* chara);
atn::Vector3 fn_801781B0(const CharaTask* chara);  // center of the capsule
void fn_8059B670(SkillEffectManager* manager, const db::Skill* skill, CharaTask* owner, CharaTask* target,
                 const atn::Vector3& position, const atn::Vector3& rotation, float scale,
                 const boost::function<void()>& callback);

extern const atn::Vector3 lbl_807C7030;  // zero vector
extern const Unk807C6B90 lbl_807C6B90;
extern const atn::Color lbl_807C8398;
}

// The place of the empty callback on the stack at 0x802F8330 shows an inline function. The name is descriptive.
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

static inline bool IsHelpless(const CharaStatus& status) {
    return (status.mUnk0C & 0x80000) == 0x80000 || (status.mUnk0C & 0x1000000) == 0x1000000;
}

// Inlined in Draw; the name is descriptive.
static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

int Em308ParmCrab::GetWaitTime() const {
    return mNeedleSkill != 0 ? mNeedleSkill->mUnk68 : 90;
}

void Em308ParmCrab::ResetAction() {
    mUnk14B0 = 0;
    mUnk15CC = 0;
    mUnk15D4 = GetWaitTime();
    mUnk590 = BattleTask::instance_->GetHitId();
    mUnk151C.Stop(15, 0);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
}

void Em308ParmCrab::ChangeActionMode(int mode) {
    ResetAction();
    mActionMode = mode;
}

void Em308ParmCrab::StartWait() {
    ChangeActionMode(6);
    SetControlMode(3);
}

void Em308ParmCrab::StartApproach(CharaTask* target) {
    if (!fn_802FBE00(target, 10)) {
        ChangeActionMode(10);
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
    }
}

void Em308ParmCrab::StartKeepDistance(CharaTask* target) {
    if (!fn_802FBE00(target, 11)) {
        ChangeActionMode(11);
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
        mUnk15D0 = mTackleSkill != 0 ? mTackleSkill->mUnk68 : 60;
    }
}

void Em308ParmCrab::UpdateJump() {
    if (mUnk15CC == 0) {
        mUnk15D0++;
        if (mUnk15D0 >= mUnk15DC) {
            StartWait();
            mColliCapsule.SetFlags(1);
        } else {
            atn::Vector3 prevPosition = mPosition;
            mPosition += mUnk154C;
            mUnk154C.y += -98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030);
        }
    }
}

// Cannot move for some time.
void Em308ParmCrab::StartFreeze() {
    ChangeActionMode(14);
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 0.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 1, 0.1f, 1);
    fn_80232B7C(this, 200);
    atn::EffectManager::instance_->PlayEfp(mUnk1600, &mModel, 1.0f);
    BattleTask::GetInstance()->fn_80108F38(fn_801781B0(this), 0x80);
}

Em308ParmCrab::Em308ParmCrab(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B0(0), mUnk14B4(0), mNeedleChargeTime(60), mNeedleChargeTime2(15),
      mNeedleDist(70.0f), mNeedleTheta(180.0f), mAttackDist(30.0f), mGuardTheta(179.0f), mUnk1538(0), mUnk1540(0),
      mUnk1544(0.0f), mUnk1548(0.0f), mBuildUpTime(300), mRecoverInterval(45), mUnk1580(45), mRecoverRate(25.0f),
      mRecoverStartRate(50.0f), mRecoverEndRate(90.0f), mUnk1590(0), mEscapeHpRate(0.5f), mUnk15B8(0), mUnk15BC(0),
      mUnk15C8(0), mUnk15CC(0), mUnk15D0(90), mUnk15D4(90), mUnk15DC(0), mEffectCharaScale(1.0f),
      mUnk15E4(1.0f, 1.0f, 1.0f, 1.0f), mDebugDisp(0) {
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
    mUnk160C.VFunc01(fileName.c_str());
    mMoveSpeed = 0.5f;
    mTackleSkill = db::GetSkill(1016);
    mNeedleSkill = db::GetSkill(1015);
    mBuildUpSkill = db::GetSkill(1024);
    mUnk15F4.LoadRequest("/effect/ef_uc001.efp");
    mUnk1520.LoadRequest("/effect/ef_sk002d.efp");
    mUnk14DC.LoadRequest("/effect/ef_uc007.efp");
    mUnk1600.LoadRequest("/effect/ef_sc003_01b.efp");
}

Em308ParmCrab::~Em308ParmCrab() {}

bool Em308ParmCrab::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk15F4.IsLoading() &&
        !mUnk1520.IsLoading() && !mUnk14DC.IsLoading() && !mUnk1600.IsLoading() && !mUnk160C.IsLoading()) {
        if (mUnk160C.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            unsigned int size = mUnk160C.GetSize();
            atn::Csv csv((const char*)mUnk160C.GetBuffer(), size);
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "NormalAttack") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mUnk15B8 |= 2;
                    }
                } else if (strcmp(cell, "Needle") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mUnk15B8 |= 4;
                    }
                } else if (strcmp(cell, "Move") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mUnk15B8 |= 1;
                    }
                } else if (strcmp(cell, "Recover") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mUnk15B8 |= 8;
                    }
                } else if (strcmp(cell, "RecoverMove") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mUnk15B8 |= 0x10;
                    }
                } else if (strcmp(cell, "AutoLockon") == 0) {
                    if (strcmp(csv.GetNextCell(), "off") == 0) {
                        mUnk12AB_40 = 1;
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
                } else if (strcmp(cell, "NeedleChargeTime2") == 0) {
                    mNeedleChargeTime2 = ::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackDist") == 0) {
                    mAttackDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleDist") == 0) {
                    mNeedleDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "EscapeHpRate") == 0) {
                    mEscapeHpRate = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "EscapeSpeed") == 0) {
                    mEscapeSpeed = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "GuardTheta") == 0) {
                    mGuardTheta = atn::atof(csv.GetNextCell());
                    if (atn::fn_80011220(mGuardTheta - 180.0f) < FLT_EPSILON) {
                        mGuardTheta = 179.0f;
                    }
                } else if (strcmp(cell, "NeedleTheta") == 0) {
                    mNeedleTheta = (float)M_PI / 180.0f * atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "BuildUpTime") == 0) {
                    mBuildUpTime = ::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "RecoverInterval") == 0) {
                    mUnk1580 = mRecoverInterval = ::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "RecoverRate") == 0) {
                    mRecoverRate = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "RecoverStartRate") == 0) {
                    mRecoverStartRate = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "RecoverEndRate") == 0) {
                    mRecoverEndRate = atn::atof(csv.GetNextCell());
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
                    mEffectCharaScale = atn::atof(csv.GetNextCell());
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C1;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x4010;
        mStatus.mUnk18 |= 0x3000000;
        mUnk15D0 += rand() % 60;
        mUnk1258 = mEffectCharaScale;
        atn::MindowsFolder* folder = mUnk1614.CreateFolder("em308_ParmCrab");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em308ParmCrab::LoopExecute() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mActionMode == 9) {
        mUnk1454 = 0;
    } else {
        mUnk1454 = 1;
        mUnk15BC = mAIData.mTarget;
    }
    if (mUnk15BC == 0) {
        mUnk15BC = PlayerManager::instance_->GetHead();
    }
    mAIData.mTarget = mUnk15BC;
    mUnk14B0++;
    mUnk1538 = 0;
    if (mAIData.mUnkC0 == 0 || mUnk15BC == 0) {
        SetControlMode(3);
        if (mActionMode == 2) {
            vfunc57();
        } else {
            fn_802F8EBC();
        }
    } else {
        switch (mActionMode) {
        case 7:
            if (fn_80158BB4()) {
                StartWait();
            } else if (mModel.GetMotionFrame(0) >= 12.0f && mModel.GetMotionFrame(0) <= 17.0f) {
                BattleTask::instance_->Attack(this, mTackleSkill, mUnk590, 0.0f, 30, -1);
            }
            break;
        case 8:
            fn_802F97B8();
            break;
        case 2:
            vfunc57();
            break;
        case 9:
            fn_802F9F3C();
            break;
        case 10:
            fn_802FA2F4();
            break;
        case 11:
            fn_802FA764();
            break;
        case 12:
            fn_802FB0C4();
            break;
        case 13:
            UpdateJump();
            break;
        case 14:
            if (mUnk14B0 >= 450) {
                StartWait();
            }
            break;
        default:
            if (mCtrlMode < 6 || mCtrlMode > 7) {
                mCtrlMode = 3;
                if (mActionMode == 12) {
                    fn_8017039C(mUnk1564->mId, 8);
                } else {
                    fn_80170A20(mUnk15BC, 30.0f < 0.8f * mAttackDist ? 30.0f : 0.8f * mAttackDist, 0);
                }
            }
            fn_802F8EBC();
            fn_802F93F0();
            break;
        }
    }
    bool isOverWater = false;
    if ((mUnk15B8 & 8) == 8 && !IsUnkI()) {
        atn::Vector3 end;
        atn::Vector3 start;
        start = mPosition;
        start.y += 5.0f;
        end = mPosition;
        end.y -= 5.0f;
        atn::ColliEntry entry;
        if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 0x80000000, 0, 0) && entry.mTransform != 0) {
            unsigned int attribute = entry.mTransform->mField00;
            if (attribute == 20 || attribute == 21 || (attribute >= 26 && attribute <= 29)) {
                isOverWater = true;
            }
        }
        if (isOverWater) {
            AttackInfo::Unk64 result;
            if (mBuildUpSkill->mType >= 4 && mBuildUpSkill->mType <= 6) {
                PlaySkill(SkillEffectManager::instance_, mBuildUpSkill, this, this, mPosition, mRotation, 1.0f);
            } else {
                fn_80040B40(result, mBuildUpSkill, &mStatus, &mStatus, 0, lbl_807C6B90);
            }
        }
    }
    fn_8014C540();
    fn_80145334();
}

void Em308ParmCrab::Draw() {
    if (mModel.fn_80092954("em202_body") != 0 && mModel.fn_80092954("em202_tail") != 0) {
        atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);
        if (IsHelpless(mStatus)) {
            color = lbl_807C8398;
        }
        mUnk15E4 = Lerp(mUnk15E4, color, 0.15f);
        mModel.fn_80092954("em202_body")->SetUnk18(ToGXColor(mUnk15E4));
        mModel.fn_80092954("em202_tail")->SetUnk18(ToGXColor(mUnk15E4));
    }
    fn_80149A30();
}

void Em308ParmCrab::UpdateCollision() {
    atn::Vector3 position = mPosition;
    position.y -= 2.0f;
    atn::Vector3 offset(0.0f, 0.0f, 0.0f);
    if (mActionMode == 8) {
        offset = fn_8014052C() * 10.0f;
    }
    position += offset;
    mUnk614 = position;
    mUnk620 = 0.7f * mUnk5B0;
    mUnk614.y += 0.7f * mUnk5B0;
    atn::Vector3 end = position;
    end.y = mPosition.y + 0.7f * mUnk5B0;
    mColliCapsule.Set(position, end, mUnk620);
}

void Em308ParmCrab::Damaged(AttackInfo& info, int a) {
    bool isHelpless = IsHelpless(mStatus);
    if (!isHelpless) {
        if (mActionMode == 8) {
            info.mUnk10 = lbl_807C7030;
        }
        if (!(atn::fn_80011220(mGuardTheta) < FLT_EPSILON) && info.mSkill->mId != 209) {
            atn::Vector3 direction = (info.mUnk1C - mPosition).GetNormalize();
            if (mUnk1538 != 0) {
                direction *= -1.0f;
            }
            if (info.mSkill->mType != 1) {
                float cosine = direction.fn_801A03E8(fn_8014052C());
                if (cosine > (float)cos((float)M_PI / 180.0f * (mGuardTheta / 2.0f))) {
                    info.mUnk48 = 1;
                    info.mUnk10 = lbl_807C7030;
                }
            }
        }
    }
    if (info.mUnk48 == 0 && mActionMode == 8 && mUnk15CC == 1) {
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
        mUnk151C.Stop(0, 0);
    }
    if (mActionMode == 14) {
        info.mUnk10 *= 0.0f;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em308ParmCrab::DamagedSub(AttackInfo& info) {
    mUnk1590++;
    if (mCtrlMode == 6 && (mUnk560 == 22 || mUnk560 == 23)) {
        mActionMode = 6;
        ResetAction();
        mUnk151C.Stop(15, 0);
        atn::EffectManager::instance_->GroupClear(this, 200, 0);
    }
    if (IsUnkI()) {
        fn_802FC188();
        return;
    }
    if (info.mSkill != 0 && info.mSkill->mId == 6033) {
        StartFreeze();
    }
}

// Jumps from a by b; the jump takes as long as the motion.
void Em308ParmCrab::StartJump(const atn::Vector3& a, const atn::Vector3& b) {
    ChangeActionMode(13);
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 104, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 end = a + b;
    mUnk15DC = mModel.GetMotionEndFrame(0);
    mUnk154C = (end - mPosition) / (float)mUnk15DC;
    float gravity = -98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030);
    mUnk154C.y -= 0.5f * (mUnk15DC * gravity);
    mUnk15D0 = 0;
    mColliCapsule.ClearFlags(1);
}

void Em308ParmCrab::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    StartJump(a, b);
}

void Em308ParmCrab::fn_802F8EBC() {
    float power = 0.0f;
    float speed = 1.0f;
    if ((mStatus.mUnk0C & 0x8000) == 0x8000) {
        speed *= 0.5f;
    }
    speed *= fn_8012DB04(&mStatus);
    atn::Vector3 rotation;
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move = mPointMove.mUnk58;
        power = move.fn_8000D3A4();
        if (power > 0.0001f) {
            rotation = GetRotation(move.GetNormalize());
        }
        move = mUnk15BC->GetPosition() - mPosition;
        move.y = 0.0f;
        move.fn_800F7FF0();
        atn::DirectionToRotation(move);
        mRotation.y = move.y;
        if (mActionMode == 12) {
            speed *= mEscapeSpeed;
        }
        speed *= fn_8012DB04(&mStatus);
        fn_801426A4(this, rotation, power, mMoveSpeed * speed);
        return;
    }
    if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    rotation = mRotation;
    fn_8013CB68(power, rotation, mMoveSpeed * speed, 0);
}

void Em308ParmCrab::fn_802F93F0() {
    mUnk15D4--;
    if (mBasePoints.size() != 0 && mStatus.mHP / mStatus.mUnkE8.mUnk84 < mEscapeHpRate && mUnk15BC != 0 &&
        !mUnk15BC->GetUnk12A4_10()) {
        fn_802FC2E0(mUnk15BC);
    }
    if (mUnk15BC != mAIData.mPrevTarget) {
        SetControlMode(3);
        mUnk15D4 = GetWaitTime();
        if (fn_802FBE00(mUnk15BC, 6)) {
            return;
        }
    }
    atn::Vector3 diff = mUnk15BC->mPosition - mPosition;
    float distance = GetXZLength(diff);
    if (mUnk15D4 < 0) {
        SetControlMode(3);
        if (distance <= mNeedleDist) {
            if (!fn_802FBE00(mUnk15BC, 8)) {
                fn_802FBA30(mUnk15BC);
            }
        } else {
            mUnk15D4 = GetWaitTime();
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
                StartKeepDistance(mUnk15BC);
            } else if (distance < mAttackDist) {
                SetControlMode(3);
                StartApproach(mUnk15BC);
            }
        }
    }
}

void Em308ParmCrab::fn_802F97B8() {
    switch (mUnk15CC) {
    case 0:
        if (mModel.GetMotionFrame(0) >= 20.0f) {
            mUnk1538 = 1;
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk15CC = 1;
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
        mUnk15D8++;
        mUnk1538 = 1;
        if (mUnk15D8 >= mNeedleChargeTime) {
            mUnk15CC = 2;
            mUnk15D8 = 0;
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
    case 2:
        if (fn_80158BB4()) {
            StartWait();
        } else if (12.5f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) < 13.5f) {
            mUnk15D8++;
            if (mUnk15D8 < mNeedleChargeTime2) {
                mModel.mMotionSets[0].mFrame = 12.0f;
            }
        } else if (mModel.GetMotionFrame(0) >= 7.0f && mModel.GetMotionFrame(0) < 8.0f) {
            atn::Vector3 rotation = GetRotation(mUnk15BC->fn_80148B0C(0)->mPosition - mPosition);
            float angle = rotation.y - mRotation.y;
            if (angle >= mNeedleTheta / 2.0f) {
                rotation.y = mNeedleTheta / 2.0f;
            } else if (angle <= -mNeedleTheta / 2.0f) {
                rotation.y = -mNeedleTheta / 2.0f;
            }
            atn::Matrix3x4 matrix = atn::EulerMatrix(rotation);
            atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
            atn::Vector3 direction(0.0f, 0.0f, 3.0f);
            PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
            if (mNeedleSkill != 0) {
                BattleTask::instance_->Throw(this, mNeedleSkill, position, direction, 0, 0, 0, 0.0f, 1.0f);
            }
        }
        if (mModel.GetMotionFrame(0) < 15.0f) {
            mUnk1538 = 1;
        }
        break;
    }
}

void Em308ParmCrab::fn_802F9F3C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        switch (mUnk153C) {
        case 6:
            StartWait();
            break;
        case 7:
            fn_802FB6AC(mUnk15C4);
            break;
        case 8:
            fn_802FBA30(mUnk15C4);
            break;
        case 10:
            StartApproach(mUnk15C4);
            break;
        case 11:
            StartKeepDistance(mUnk15BC);
            break;
        case 12:
            fn_802FC2E0(mUnk15BC);
            break;
        }
    } else if (5.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 16.0f) {
        mUnk1540 += 2;
        float angle = atn::NormalizeAngle(mUnk1548 - mUnk1544);
        mRotation.y = atn::NormalizeAngle(mUnk1544 + mUnk1540 * angle / 12.0f);
    }
}

void Em308ParmCrab::fn_802FA2F4() {
    atn::Vector3 rotation;
    atn::Vector3 diff = mUnk15BC->mPosition - mPosition;
    float distance = GetXZLength(diff);
    rotation = GetRotation(diff);
    float range = 30.0f;
    if (mTackleSkill != 0) {
        range = mTackleSkill->mUnk40;
    }
    if (mBasePoints.size() != 0 && mStatus.mHP / mStatus.mUnkE8.mUnk84 < mEscapeHpRate && mUnk15BC != 0 &&
        !mUnk15BC->GetUnk12A4_10()) {
        fn_802FC2E0(mUnk15BC);
    }
    if (distance < range) {
        SetControlMode(3);
        if (!fn_802FBE00(mUnk15BC, 11)) {
            StartKeepDistance(mUnk15BC);
        }
    } else if (distance > mAttackDist) {
        SetControlMode(3);
        if (!fn_802FBE00(mUnk15BC, 8)) {
            fn_802FBA30(mUnk15BC);
        }
    } else {
        if (mCtrlMode < 6 || mCtrlMode > 7) {
            mCtrlMode = 3;
            fn_80170A20(mUnk15BC, 30.0f < 0.8f * mAttackDist ? 30.0f : 0.8f * mAttackDist, 0);
        }
        fn_802F8EBC();
    }
}

void Em308ParmCrab::fn_802FA764() {
    float distance;
    float speed = 1.0f;
    atn::Vector3 rotation;
    atn::Vector3 diff = mUnk15BC->mPosition - mPosition;
    distance = GetXZLength(diff);
    rotation = GetRotation(diff);
    if (mBasePoints.size() != 0 && mStatus.mHP / mStatus.mUnkE8.mUnk84 < mEscapeHpRate && mUnk15BC != 0 &&
        !mUnk15BC->GetUnk12A4_10()) {
        fn_802FC2E0(mUnk15BC);
    }
    if (distance > mAttackDist) {
        SetControlMode(3);
        if (!fn_802FBE00(mUnk15BC, 8)) {
            fn_802FBA30(mUnk15BC);
        }
    } else if (distance > 0.8f * mAttackDist) {
        SetControlMode(3);
        if (!fn_802FBE00(mUnk15BC, 10)) {
            StartApproach(mUnk15BC);
        }
    } else if (mUnk15D0 < 0) {
        SetControlMode(3);
        if (!fn_802FBE00(mUnk15BC, 7)) {
            fn_802FB6AC(mUnk15BC);
        }
    } else {
        float range = 30.0f;
        if (mTackleSkill != 0) {
            range = mTackleSkill->mUnk40;
        }
        if (distance >= 0.8f * range && distance <= 1.2f * range) {
            mUnk15CC = 1;
        } else if (distance < 0.8f * range) {
            mUnk15CC = 0;
        } else if (distance > 1.2f * range) {
            mUnk15CC = 2;
        }
        if (mUnk15CC == 0) {
            distance = range * (1.0f - distance / range);
            rotation = distance <= 0.0f ? mRotation : GetRotation(diff.GetNormalize());
            rotation.y -= (float)M_PI;
        } else if (mUnk15CC == 1) {
            distance = 0.0f;
        } else if (mUnk15CC == 2) {
            distance *= distance / range;
        }
        mRotation.y = GetRotation(mUnk15BC->GetPosition() - mPosition).y;
        if ((mStatus.mUnk0C & 0x2000000) == 0x2000000 || (mStatus.mUnk0C & 0x8000) == 0x8000) {
            speed *= 0.5f;
        }
        speed *= fn_8012DB04(&mStatus);
        fn_801426A4(this, rotation, distance, mMoveSpeed * speed);
        mUnk15D0--;
    }
}

void Em308ParmCrab::fn_802FB0C4() {
    atn::Vector3 rotation;
    atn::Vector3 diff = mUnk15A0 - mPosition;
    float distance = GetXZLength(diff);
    rotation = GetRotation(diff);
    if (distance < 20.0f) {
        SetControlMode(3);
        mUnk1590 = 0;
        if (!fn_802FBE00(mUnk15BC, 8)) {
            fn_802FBA30(mUnk15BC);
        }
    } else {
        if (mCtrlMode < 6 || mCtrlMode > 7) {
            mCtrlMode = 3;
            fn_8017039C(mUnk159C->mId, 0);
        }
        fn_802F8EBC();
    }
}

void Em308ParmCrab::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 29) {
                fn_80232B7C(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk15F4, &mModel, 1.0f);
                StopModelEfp(1);
            }
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else {
        fn_8013CB68(0.0f, GetRotation(mUnk6B8), 1.0f, 0);
        mUnk1434 = 30;
    }
}

void Em308ParmCrab::fn_802FB6AC(CharaTask* target) {
    if ((mUnk15B8 & 2) != 2) {
        if (!fn_802FBE00(target, 8)) {
            fn_802FBA30(mUnk15BC);
        }
        return;
    }
    if (!fn_802FBE00(target, 7)) {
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
        mModel.SetMotionSpeed(0, fn_8016E864(this));
        mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em308ParmCrab::fn_802FBA30(CharaTask* target) {
    if ((mUnk15B8 & 4) != 4) {
        if (!fn_802FBE00(target, 6)) {
            StartWait();
        }
        return;
    }
    if (!fn_802FBE00(target, 8)) {
        mActionMode = 8;
        SetControlMode(3);
        ResetAction();
        atn::Vector3 position = target->mPosition;
        mRotation = GetRotation((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mUnk15D8 = 0;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
    }
}

bool Em308ParmCrab::fn_802FBE00(CharaTask* target, int nextMode) {
    if (mActionMode == 9) {
        return false;
    }
    mUnk1544 = mRotation.y;
    mUnk1548 = GetRotation(target->mPosition - mPosition).y;
    float angle = atn::NormalizeAngle(mUnk1548 - mUnk1544);
    if (-(float)M_PI / 8.0f < angle && angle < (float)M_PI / 8.0f) {
        return false;
    }
    mUnk1540 = 0;
    mUnk153C = nextMode;
    mUnk15C4 = target;
    ResetAction();
    mActionMode = 9;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
    return true;
}

void Em308ParmCrab::fn_802FC188() {
    atn::EffectManager::instance_->GroupClear(this, 0, 0);
    mUnk151C.Stop(0, 0);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    ChangeActionMode(2);
    SetControlMode(9);
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
    fn_800EB7A0();
}

void Em308ParmCrab::fn_802FC2E0(CharaTask* target) {
    if (!fn_802FBE00(target, 12)) {
        ChangeActionMode(12);
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 20, 0.0f, 1, 0, 0.1f, 1);
        mUnk159C = 0;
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
                mUnk15A0 = mBasePoints[i]->mPosition;
                mUnk159C = mBasePoints[i];
            }
        }
        if (mUnk159C != 0) {
            fn_8017039C(id, 8);
        } else {
            StartWait();
        }
    }
}

float Em308ParmCrab::GetConditionEffScale() const {
    return 3.5f;
}

float Em308ParmCrab::vfunc22() {
    return 8.0f;
}
