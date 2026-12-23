#include "Em101LittleZesyaSecond.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "HomingBullet.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "chr/ControlAttack.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
void fn_80134674(CharaStatus* status, int a);
void fn_801561E4(CharaTask* chara, const db::Skill* skill);  // attacks straight ahead
}

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

inline void Em101LittleZesyaSecond::ResetAction() {
    mUnk14BC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mUnk14C4 = 0;
    mUnk12A7_20 = 0;
    atn::EffectManager::instance_->GroupClear(this, 0x66, 1);
}

inline void Em101LittleZesyaSecond::EndCamera(GameTask* game) {
    game->mCamera.mTarget = 0;
    game->mCamera.mUnk46C.mState = 0;
    game->mCamera.mAttention.mEnable = false;
    mUnk154C = 0;
}

inline void Em101LittleZesyaSecond::UpdateDash() {
    const db::Skill* skill = db::GetSkill(1507);
    float rate = (mModel.GetMotionFrame(0) - 17.0f) / 8.0f;
    atn::Vector3 position = mPosition + fn_8014052C() * 120.0f * rate;
    BattleTask::instance_->Explode(this, skill, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    if (mUnk14C4 == 0) {
        fn_80232B7C(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk1538, position, mRotation, 1.0f);
        mUnk14C4 = 1;
    }
}

inline void Em101LittleZesyaSecond::StartAttack() {
    ResetAction();
    mActionMode = 1;
    fn_801561E4(this, db::GetSkill(200));
    if (!mStatus.fn_80316F74()) {
        mModel.SetMotionSpeed(0, 1.5f);
    } else {
        mModel.SetMotionSpeed(0, 0.9f);
    }
    mUnk598 = 0;
    atn::Vector3 direction = mUnk14B8->mPosition - mPosition;
    direction.fn_800F7FF0();
    mRotation.y = GetRotation(direction).y;
}

inline void Em101LittleZesyaSecond::PlayEfp(const atn::EfpFile& efp, int group) {
    fn_80232B7C(this, group);
    atn::EffectManager::instance_->PlayEfp(efp, &mModel, 1.0f);
}

inline void Em101LittleZesyaSecond::UpdateDead() {
    mPosition = mUnk1514;
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mModel.SetMotionSpeed(0, 0.0f);
        SetTaskPause(1);
        fn_800EE360();
    }
}

Em101LittleZesyaSecond::Em101LittleZesyaSecond(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0), mUnk14C8(0), mUnk14CC(0), mUnk14D0(2),
      mUnk14D4(20), mUnk14D8(90), mUnk14E8(0), mUnk14EC(0.0f, 0.0f, 0.0f), mUnk14F8(0.0f), mUnk14FC(0.0f, 0.0f, 0.0f),
      mUnk1508(0.0f, 0.0f, 0.0f), mUnk1514(0.0f, 0.0f, 0.0f), mUnk1548(0), mUnk154C(0), mDebugDisp(0) {
    mUnk12A5_40 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_em101_02_00.csv");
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
    atn::MindowsFolder* folder = mUnk1550.CreateFolder("LittleZesyaSecond");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    mUnk1520.LoadRequest("ef_bs007a.efp");
    mUnk152C.LoadRequest("ef_sc019a.efp");
    mUnk1538.LoadRequest("ef_sk030b2.efp");
    mUnk12AA_08 = 1;
    mUnk12AB_20 = 1;
}

bool Em101LittleZesyaSecond::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1520.IsLoading() &&
        !mUnk152C.IsLoading() && !mUnk1538.IsLoading() && !mUnk14B0.IsLoading()) {
        mActionMode = 0;
        SetControlMode(2);
        fn_80260324();
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC21D;
        mStatus.mUnk18 |= 0x3800000;
        fn_80134674(&mStatus, 2);
        fn_80134674(&mStatus, 3);
        return true;
    }
    return false;
}

void Em101LittleZesyaSecond::fn_80260324() {
    atn::Csv csv(mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] != ';' && cell[0] != '\0') {
            if (strcmp(cell, "NormalAttackID") == 0) {
                mUnk14C8 = db::GetSkill(::atoi(csv.GetNextCell()));
            } else if (strcmp(cell, "WarpCenterPoint") == 0) {
                if (GameTask::instance_ != 0) {
                    const GameScene::Point* point = GameTask::instance_->FindPoint(::atoi(csv.GetNextCell()));
                    if (point != 0) {
                        mUnk14FC = point->mPosition;
                    }
                }
            }
        }
    } while (csv.NextLine());
}

void Em101LittleZesyaSecond::LoopExecute() {
    mUnk14B8 = mAIData.mTarget;
    mUnk14BC++;
    if (GameTask::instance_->GetLocalFlag(250) == 1) {
        if (mUnk154C != 0) {
            EndCamera(GameTask::instance_);
        }
        ResetAction();
        mActionMode = 0;
        SetControlMode(3);
        GameTask::instance_->SetLocalFlag(250, 0);
    }
    if (mAIData.mUnkC0 == 0 || mUnk14B8 == 0) {
        if (mActionMode == 2) {
            UpdateDead();
        } else {
            SetControlMode(3);
            mActionMode = 0;
        }
    } else {
        switch (mActionMode) {
            case 1:
                if (fn_80158BB4()) {
                    ResetAction();
                    mActionMode = 0;
                    SetControlMode(3);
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
                break;
            case 6:
                fn_80261A50();
                break;
            case 7: {
                float frame = mModel.GetMotionFrame(0);
                if ((float)__fabs(frame - 24.0f) < FLT_EPSILON) {
                    BattleTask::instance_->Explode(this, db::GetSkill(1513), mUnk590, mPosition, mRotation, 0.0f, 0, 30,
                                                   -1, -1, 1.0f);
                } else if (frame >= mModel.GetMotionEndFrame(0)) {
                    ResetAction();
                    mActionMode = 0;
                    SetControlMode(3);
                }
                break;
            }
            case 11:
                fn_80261DC0();
                break;
            case 12:
                if (mModel.GetMotionFrame(0) >= 17.0f && mModel.GetMotionFrame(0) < 25.0f) {
                    UpdateDash();
                } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    ResetAction();
                    mActionMode = 0;
                    SetControlMode(3);
                }
                break;
            case 8:
                if (mUnk14BC > 10) {
                    if (mUnk14E8 == 1) {
                        ResetAction();
                        mActionMode = 10;
                        SetControlMode(3);
                        mModel.mUnk34C = 1;
                        mModel.mMotionSets[0].mUnk20 = 1.0f;
                        mModel.SetMotionSpeed(0, 1.0f);
                        mModel.SetMotion(0, 0x142, 1.0f, 0, 0, 0.1f, 1);
                        mModel.SetMotionFrame(0, 0.0f);
                        fn_802621D4(mUnk14EC, mUnk14F8);
                        mPosition = mUnk14EC;
                        mRotation.y = mUnk14F8;
                        mUnk1544 = 0.0f;
                    } else {
                        ResetAction();
                        mActionMode = 9;
                        SetControlMode(3);
                        mModel.mUnk34C = 1;
                        mModel.mMotionSets[0].mUnk20 = 1.0f;
                        mModel.SetMotionSpeed(0, 1.0f);
                        mModel.SetMotion(0, 0x1C4, 0.0f, 1, 0, 0.1f, 1);
                        fn_802621D4(mUnk14EC, mUnk14F8);
                        mPosition = mUnk14EC;
                        mRotation.y = mUnk14F8;
                    }
                }
                break;
            case 9:
                if (mUnk14BC > 10) {
                    ResetAction();
                    mActionMode = 0;
                    SetControlMode(3);
                    mUnk14BC = mUnk14D4;
                    GameTask* game = GameTask::instance_;
                    game->SetLocalFlag(241, game->GetLocalFlag(241) + 1);
                }
                break;
            case 10:
                if (17.0f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 19.0f) {
                    BattleTask::instance_->Attack(0, 0, this, db::GetSkill(1512), mUnk590, 0.0f, 30, -1);
                } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    ResetAction();
                    mActionMode = 0;
                    SetControlMode(3);
                    GameTask* game = GameTask::instance_;
                    game->SetLocalFlag(241, game->GetLocalFlag(241) + 1);
                }
                mUnk1544 = mModel.GetMotionFrame(0);
                break;
            case 2:
                UpdateDead();
                break;
            default:
                fn_80261948();
                if (mCtrlMode != 6) {
                    fn_80261078();
                }
                break;
        }
        if (mStatus.fn_80267B30()) {
            fn_8014C0B4(25, mUnk484[0]);
        } else {
            fn_8014C0B4(25, 0x1C4);
        }
        if (mActionMode != 11) {
            GameTask* game = GameTask::instance_;
            if (mUnk154C != 0) {
                EndCamera(game);
            }
        }
    }
    fn_8014C540();
    fn_80145334();
}

void Em101LittleZesyaSecond::Damaged(AttackInfo& info, int a) {
    switch (mActionMode) {
        case 1:
        case 6:
        case 7:
        case 11:
            info.mUnk10 *= 0.0f;
            break;
        case 8:
            return;
    }
    fn_80134674(&mStatus, 2);
    fn_80134674(&mStatus, 3);
    fn_80151448(info);
    DamagedSub(info);
}

void Em101LittleZesyaSecond::DamagedSub(AttackInfo& info) {
    if (mCtrlMode == 6) {
        if (mUnk560 == 22 || mUnk560 == 23 || mUnk560 == 20) {
            if (mUnk560 == 23) {
                fn_8015E4B0(mUnk6B8 * 0.5f, -1);
            }
            mActionMode = 0;
            ResetAction();
        }
    }
    mUnk1548++;
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_802620A8();
    }
}

void Em101LittleZesyaSecond::fn_80261078() {
    atn::Vector3 target(mUnk14B8->GetPosition());
    float length = (target - mPosition).fn_8000D3A4();
    float range = mUnk14C8->mUnk40 + mStatus.mUnkE8.mUnk28 - 8.0f;
    mUnk14D4 = mStatus.fn_80316F74() ? 40 : 20;
    mUnk14D8 = 90;
    float hpRate = mStatus.mUnkE8.mUnk84 > 0 ? mStatus.mHP / mStatus.mUnkE8.mUnk84 : 0.0f;
    if (hpRate < 0.5f) {
        mUnk14D4 /= 2;
        mUnk14D8 /= 4;
    }
    if (mUnk1548 > 5) {
        ResetAction();
        mActionMode = 8;
        SetControlMode(3);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 0x1C4, 0.0f, 1, 0, 0.1f, 1);
        PlayEfp(mUnk1520, 0x65);
        mUnk14E8 = 0;
        mUnk14CC = mUnk14D0 + 1;
        mUnk1548 = 0;
    } else if (mUnk14CC > mUnk14D0) {
        if (mUnk14BC > mUnk14D4) {
            if (rand() % 2 == 1) {
                ResetAction();
                mActionMode = 11;
                SetControlMode(3);
                mUnk590 = BattleTask::instance_->GetHitId();
                mUnk594 = 1;
                mUnk598 = 0;
                mUnk1508 = mPosition;
                mUnk12A7_20 = 0;
                StartCharge(db::GetSkill(1506), 0, 0);
            } else {
                ResetAction();
                mActionMode = 6;
                SetControlMode(3);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.1f, 1);
                mModel.SetMotionSpeed(0, 2.0f);
                PlayEfp(mUnk152C, 0x66);
            }
            mUnk14CC = 0;
        }
    } else if (length <= range) {
        if (mUnk14BC > mUnk14D4) {
            mUnk14CC++;
            StartAttack();
        }
    } else if (mUnk14BC > mUnk14D8) {
        if (rand() % 2 == 1 && length < 120.0f) {
            ResetAction();
            mActionMode = 12;
            SetControlMode(3);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 0.6f);
            mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.1f, 1);
        } else {
            ResetAction();
            mActionMode = 8;
            SetControlMode(3);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x1C4, 0.0f, 1, 0, 0.1f, 1);
            PlayEfp(mUnk1520, 0x65);
            mUnk14E8 = 1;
        }
    }
}

void Em101LittleZesyaSecond::fn_80261948() {
    switch (mCtrlMode) {
        case 6:
            if (mUnk560 == 10) {
                mUnk598 = 0;
                mUnk59D = 0;
                mUnk59C = 0;
                mUnk59F = 1;
                mUnk590 = BattleTask::instance_->GetHitId();
                const db::Skill* skill = db::GetSkill(229);
                mPrevSkill = mSkill;
                mSkill = skill;
                static_cast<chr::ControlGuardCounter*>(mControl.get())->SetUnk1C(1);
                mActionMode = 1;
                GameTask* game = GameTask::instance_;
                game->SetLocalFlag(241, game->GetLocalFlag(240) + 1);
            }
            break;
        case 7:
            mUnkFC0 = 0;
            mUnk12A7_20 = 0;
            break;
        default:
            SetControlMode(3);
            if (mActionMode == 0) {
                mUnk12A7_20 = 1;
            }
            mUnkFC0 = mUnk14B8;
            break;
    }
    fn_80139560();
}

void Em101LittleZesyaSecond::fn_80261A50() {
    if (mUnk14C4 == 0) {
        if (mModel.GetMotionFrame(0) > 60.0f) {
            mUnk12CC = 1.0f;
            atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
            for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
                if (player->IsUnkD()) {
                    atn::Vector3 target = player->GetModel()->GetNodeMatrix("hips")->GetTranslation();
                    atn::Vector3 direction;
                    direction = target - position;
                    direction.fn_800F7FF0();
                    atn::Vector3 start = position + direction * 15.0f;
                    HomingParam homing;
                    homing.mTarget = player;
                    homing.mUnk18 = 3.0f;
                    homing.mUnk10 = 1.2566371f;
                    BattleTask* battle = BattleTask::instance_;
                    battle->Throw(this, db::GetSkill(1511), start, direction, &homing, 0x24, 0, 0.0f, 1.0f);
                }
            }
            mUnk14C4 = 1;
        }
    } else if (mModel.GetMotionFrame(0) >= 100.0f) {
        ResetAction();
        mActionMode = 0;
        SetControlMode(3);
    }
}

void Em101LittleZesyaSecond::fn_80261DC0() {
    GameTask* game = GameTask::instance_;
    GameCamera* camera = &game->mCamera;
    if (mCtrlMode == 6) {
        switch (mUnk560) {
            case 13:
                fn_80139560();
                break;
            case 14: {
                fn_80139560();
                atn::Vector3 position = mPosition;
                position.y += 15.0f;
                if (mUnk154C == 0) {
                    GameCamera::Param param = camera->mDefaultParam;
                    param.mPitch = -0.43633232f;
                    param.mAngleOfView = (float)M_PI / 4;
                    param.mLength = 15.0f;
                    param.mOffsetY = 8.0f;
                    camera->mTarget = this;
                    camera->StartParamChange(param, 0.05f);
                    atn::Vector3 attention = mPosition;
                    attention.y += 25.0f;
                    camera->StartAttention(attention);
                    mUnk154C = 1;
                } else {
                    camera->mTarget = this;
                    camera->mAttention.mPosition = position;
                }
                break;
            }
            default:
                if (mUnk154C != 0) {
                    EndCamera(game);
                }
                ResetAction();
                mActionMode = 0;
                SetControlMode(3);
                break;
        }
    } else {
        ResetAction();
        mActionMode = 0;
        SetControlMode(3);
    }
}

void Em101LittleZesyaSecond::fn_802620A8() {
    if (mActionMode == 11) {
        mUnk1514 = mUnk1508;
    } else {
        mUnk1514 = mPosition;
    }
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    ResetAction();
    mActionMode = 2;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
}

void Em101LittleZesyaSecond::fn_802621D4(atn::Vector3& position, float& angle) {
    if (mUnk14B8 == 0) {
        return;
    }
    atn::Vector3 direction = mUnk14B8->mPosition - mUnk14FC;
    direction.fn_800F7FF0();
    if (mUnk14E8 == 1) {
        position = mUnk14B8->mPosition + -direction * (mUnk14C8->mUnk40 + mStatus.mUnkE8.mUnk28) * 0.75f;
        position.y += 100.0f;
    } else {
        direction = mPosition - mUnk14FC;
        direction.fn_800F7FF0();
        position = mUnk14FC + -direction * 60.0f;
        position.y += 100.0f;
    }
    atn::ColliEntry entry;
    atn::Vector3 end = atn::Vector3(0.0f, -200.0f, 0.0f) + position;
    if (fn_8004ED34(lbl_8087EE98, &entry, &position, &end, 0x80000000, &mColliCapsule, 0)) {
        position = entry.mPosition;
    }
    int no = GameTask::instance_->mUnk10D8->fn_803C1560(position, 0, 0, 0, -1.0f, 1);
    position = GameTask::instance_->mUnk10D8->mUnk98[no - 1].mPosition;
    angle = GetRotation(mUnk14B8->mPosition - position).y;
}

int Em101LittleZesyaSecond::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& a,
                                              const atn::Vector3& b) const {
    if (mUnk12A7_20 && !mStatus.fn_80267B30()) {
        if (b.fn_801A03E8(-fn_8014052C()) > -0.5f) {
            return mCtrlMode != 6 ? 2 : 1;
        }
    }
    return 0;
}

int Em101LittleZesyaSecond::GetOverrideAttackBonus(int a, const CharaTask* b) const {
    if (a == 1 && mUnk12A7_20 && !mStatus.fn_80267B30()) {
        return 3;
    }
    return -1;
}

Em101LittleZesyaSecond::~Em101LittleZesyaSecond() {}
