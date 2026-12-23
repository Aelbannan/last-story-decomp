#include "Em209SmallGolem.h"

#include <float.h>
#include <math.h>
#include <string.h>

#include <boost/tokenizer.hpp>

#include "Arms.h"
#include "BattleTask.h"
#include "Config.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/NodeChunk.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_80063D3C(atn::DrawHelper* helper, const atn::Vector3* position, unsigned int color, float size, float arg4);
// Sets three colors of a material.
void fn_80094958(atn::ModelBase* model, const char* materialName, const atn::Color& a, const atn::Color& b,
                 const atn::Color& c);
int fn_801231D0(ConfigKeyInput* input, int button);
void ResetHpMp(CharaStatus* status);
void fn_803E3384(GameUI* ui);  // takes over the button help and clears it
}

// Colors of the core. The names are descriptive.
static atn::Color sDeadColor(0.03f, 0.08f, 0.04f, 1.0f);
static atn::Color sFriendColor(0.14f, 0.56f, 0.7f, 1.0f);
static atn::Color sEnemyColor(0.8f, 0.28f, 0.085f, 1.0f);

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

static inline atn::Color ToColor(GXColor color) {
    atn::Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

static inline bool IsZero(const atn::Vector3& v) {
    return 0.0f == v.x && 0.0f == v.y && 0.0f == v.z;
}

void Em209SmallGolem::StartMotion(int motionNo, int loop) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
}

void Em209SmallGolem::StartWait() {
    fn_802CFAE4();
    mActionMode = 0;
    SetControlMode(3);
}

void Em209SmallGolem::StartRevive(CharaTask* chara) {
    fn_802CFAE4();
    mActionMode = 7;
    SetControlMode(3);
    StartMotion(333, 0);
    PlayModelEfp();
    mColliCapsule.SetFlags(1);
    SetEnableExtraColli(1);
    mUnk154C = chara;
}

void Em209SmallGolem::StartDead() {
    fn_802CFAE4();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    SetControlMode(3);
    StartMotion(46, 0);
    mUnk574 = lbl_807C7030;
    mUnk1434 = 30;
    StopModelEfp(1);
}

void Em209SmallGolem::StartAttack() {
    fn_802CFAE4();
    mActionMode = 8;
    SetControlMode(3);
    StartMotion(319, 0);
    atn::Vector3 direction = mUnk14B8->mPosition - mPosition;
    direction.y = 0.0f;
    if (!IsZero(direction)) {
        direction.fn_800F7FF0();
    }
    mRotation = GetRotation(direction);
}

void Em209SmallGolem::ControlNeedle() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartWait();
    }
    if ((float)__fabs(mModel.GetMotionFrame(0) - 28.0f) < FLT_EPSILON) {
        atn::Vector3 position = mModel.GetNodeMatrix("rightwepoint")->GetTranslation();
        mUnk14CC = (mUnk14D8 - position).GetNormalize();
        BattleTask* battle = BattleTask::instance_;
        battle->Throw(this, db::GetSkill(mUnk1514), position, mUnk14CC, 0, 0, 0, 0.0f, 1.0f);
    }
}

void Em209SmallGolem::ControlAppear() {
    if (mUnk14C0 >= 60) {
        mPosition = mUnk14F0;
        StartWait();
    } else {
        mPosition = atn::Lerp(mUnk14E4, mUnk14F0, mUnk14C0 / 60.0f);
    }
}

Em209SmallGolem::Em209SmallGolem(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0), mUnk14C8(0),
      mStoneColor(sDeadColor),
      mUnk150C(0), mUnk1510(0x407), mUnk1514(0x406), mUnk1518(10.0f), mUnk151C(30.0f), mUnk1520(60), mUnk1524(150),
      mUnk1540(0), mUnk1544(0), mUnk1548(false), mUnk1549(false), mUnk154C(0),
      mDebugDisp(0) {
    GetStatus()->mUnkE8.fn_802660FC(0x10);
    GetStatus()->mUnkE8.fn_802660FC(2);
    GetStatus()->mUnkE8.fn_802660FC(8);
    GetStatus()->mUnkE8.fn_802660FC(0x20);
    mStatus.mUnk18 |= 0x40;
    Event::String path("database/chara/special/");
    Event::String name("db_last_cocoon.csv");
    Event::String data(point->mUserData);
    boost::char_separator<char> separator(";");
    boost::tokenizer<boost::char_separator<char> > tokens(data, separator);
    for (boost::tokenizer<boost::char_separator<char> >::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "db_name=", 8) == 0) {
            name = it->c_str() + 8;
        } else if (strcmp(it->c_str(), "enemy_reboot") == 0) {
            mUnk1549 = true;
        }
    }
    mUnk14B0.VFunc01((path + name).c_str());
    mUnk1528.LoadRequest("/effect/ef_uc058.efp");
    mUnk1534.LoadRequest("/effect/ef_uc051a.efp");
}

Em209SmallGolem::~Em209SmallGolem() {}

bool Em209SmallGolem::Query() {
    if (!IsLoading() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk14B0.IsLoading() &&
        !mUnk1528.IsLoading() && !mUnk1534.IsLoading()) {
        atn::MindowsFolder* folder = mUnk1550.CreateFolder("Em209SmallGolem");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        folder->AddColorRGB("StoneColor", &mStoneColor, 0.0f, 1.0f, 0.01f, 0, 0);
        mUnk1540 = mParam;
        mStatus.mUnk18 |= 0xC2D8;
        mStatus.mUnk18 |= 0x3800000;
        if (mUnk14B0.GetBuffer() != 0) {
            atn::Csv csv(mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "AttackSkill") == 0) {
                    mUnk1510 = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleSkill") == 0) {
                    mUnk1514 = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackDistance") == 0) {
                    mUnk1518 = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleDistance") == 0) {
                    mUnk151C = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "AttackInterval") == 0) {
                    mUnk1520 = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleInterval") == 0) {
                    mUnk1524 = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AIType") == 0) {
                    mUnk150C = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "FriendsParam") == 0) {
                    mUnk1544 = db::GetCharaParam(csv.GetNextCell());
                } else if (strcmp(cell, "NoneRevive") == 0) {
                    mUnk1548 = atn::atoi(csv.GetNextCell()) == 0;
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

void Em209SmallGolem::LoopExecute() {
    mUnk14B8 = mAIData.mTarget;
    if (IsUnkI() && mUnk1548 && mActionMode == 2 && GameTask::instance_->GetLocalFlag(201) == 1) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        float distance = (mPosition - player->mPosition).fn_8000D3A4();
        if (mUnk1549 && GameTask::instance_->GetLocalFlag(200) == 1) {
            StartRevive(0);
        } else if (distance < 50.0f && player->fn_8016DDB0(0) && player->mCtrlMode != 6) {
            if (GameUI::instance_ != 0) {
                GameUI::instance_->mUnk764 = GameUI::Unk764(6, 20);
            }
            if (fn_801231D0(&Config::instance_->mUnk48C, 2)) {
                StartRevive(player);
                atn::SE::Play("SE_UICOM_011", 1.0f, 0, -1);
                if (GameUI::instance_ != 0) {
                    fn_803E3384(GameUI::instance_);
                }
            }
        }
    }
    mUnk14C0++;
    if (mAIData.mUnkC0 == 0 || mUnk14B8 == 0) {
        SetControlMode(3);
        if (mActionMode == 7) {
            fn_802CF728();
        } else if (mActionMode == 6) {
            ControlNeedle();
        } else if (mActionMode == 2) {
            vfunc57();
        } else if (mActionMode == 8) {
            mActionMode = 0;
        } else {
            fn_802CF054();
        }
    } else if (mUnk14B8 != 0) {
        switch (mActionMode) {
        case 6:
            ControlNeedle();
            break;
        case 7:
            fn_802CF728();
            break;
        case 8:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                StartWait();
            }
            if (mModel.GetMotionFrame(0) >= 17.0f && mModel.GetMotionFrame(0) <= 19.0f) {
                fn_80144710();
                const db::Skill* skill = db::GetSkill(mUnk1510);
                int hitId = mUnk590;
                BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
            }
            if (mDebugDisp) {
                const db::Skill* skill = db::GetSkill(mUnk1510);
                float radius = mStatus.mUnkE8.mUnk28 + skill->mUnk40;
                fn_80063D3C(atn::DrawHelper::instance_, &mPosition, 0xFFFF0000, radius, 0.0f);
            }
            break;
        case 9:
            ControlAppear();
            break;
        case 10:
            if (mUnk14C0 > 1) {
                StartWait();
            }
            break;
        case 2:
            vfunc57();
            break;
        default:
            if (mCtrlMode != 6) {
                if (mUnk150C == 0) {
                    SetControlMode(3);
                    fn_80170A20(mUnk14B8, -1.0f, 0);
                } else if (mUnk150C == 1) {
                    SetControlMode(9);
                }
            }
            fn_802CF054();
            if (mCtrlMode != 6) {
                fn_802CF3AC();
            }
            break;
        }
    }
    fn_8014C540();
    Update();
    const atn::Material* core = mModel.fn_80092954("em209_core");
    if (core != 0) {
        fn_80094958(&mModel, "em209_core", mStoneColor, ToColor(core->mUnk20), ToColor(core->mUnk1C));
    }
    const atn::Material* light = mModel.fn_80092954("em209_core_light");
    if (light != 0) {
        fn_80094958(&mModel, "em209_core_light", mStoneColor, ToColor(light->mUnk20), ToColor(light->mUnk1C));
    }
    if (IsUnkD() && !IsUnkJ() && mAIData.mUnkC0 != 0) {
        const PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (player != 0) {
            // It fell down.
            atn::Vector3 difference = mPosition - player->mPosition;
            if (difference.y < -400.0f) {
                SetDead();
                StartDead();
            }
        }
    }
}

void Em209SmallGolem::Draw() {
    DrawRegister();
}

void Em209SmallGolem::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 7) {
        info.mUnk64.mKind = 0;
        info.mUnk64.mAmount = 0;
        info.mUnk64.mUnk08 = 0;
        info.mUnk64.mUnk0C = 0;
        info.mUnk64.mUnk10 = 0;
        info.mUnk64.mUnk14 = -1;
        info.mUnk64.mUnk1C_80 = 0;
        info.mUnk64.mUnk1C_40 = 0;
        info.mUnk64.mUnk1C_20 = 0;
        info.mUnk64.mUnk1C_10 = 0;
        info.mUnk64.mUnk18 = -1;
        info.mUnk64.mKind = 3;
        info.mUnk90 = 0;
        return;
    }
    if (mUnk150C == 1) {
        info.mUnk10 *= 0.0f;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em209SmallGolem::DamagedSub(AttackInfo& info) {
    if (mCtrlMode == 6 && (mUnk560 == 0x16 || mUnk560 == 0x17)) {
        mActionMode = 0;
    }
    if (IsUnkI()) {
        StartDead();
    }
}

void Em209SmallGolem::PlayModelEfp() {
    if (!mUnk12A5_04) {
        if (mUnk121C) {
            fn_80232B7C(mUnk121C.get(), 0);
            atn::EffectManager::instance_->mUnkB8 = 2;
            atn::EffectManager::instance_->PlayEfp(*mUnk121C, &mModel, 1.0f);
            atn::EffectManager::instance_->mUnkB8 = 0;
        }
        if (mUnk648 != 0) {
            fn_80232B7C(&mUnk1534, 0);
            atn::EffectManager::instance_->mUnkB8 = 2;
            atn::EffectManager::instance_->PlayEfp(mUnk1534, &mUnk648->mModel, 1.0f);
            atn::EffectManager::instance_->mUnkB8 = 0;
        }
        mUnk12A5_04 = 1;
    }
}

void Em209SmallGolem::StopModelEfp(unsigned int a) {
    if (mUnk12A5_04) {
        if (mUnk121C) {
            atn::EffectManager::instance_->GroupClear(mUnk121C.get(), 0, a);
        }
        atn::EffectManager::instance_->GroupClear(&mUnk1534, 0, a);
        mUnk12A5_04 = 0;
    }
}

void Em209SmallGolem::InitDamageSphere() {
    mDamageSpheres.clear();
    DamageSphere sphere;
    sphere.mRadius = mUnk5B0;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mPosition.y += sphere.mRadius;
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 1;
}

void Em209SmallGolem::UpdateDamageSphere() {
    if (mDamageSpheres.size() != 0) {
        mDamageSpheres[0].mRadius = mUnk5B0;
        mDamageSpheres[0].mPosition = mPosition + mUnk5A4;
        mDamageSpheres[0].mPosition.y += mDamageSpheres[0].mRadius;
    }
}

void Em209SmallGolem::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    fn_802CFAE4();
    mActionMode = 9;
    SetControlMode(3);
    StartMotion(20, 1);
    mUnk14E4 = a;
    mUnk14F0 = atn::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
    mPosition = a;
}

void Em209SmallGolem::StartAppearEnd(int a, float b) {
    fn_802CFAE4();
    mActionMode = 10;
    SetControlMode(3);
}

void Em209SmallGolem::UpdateCollision() {
    mUnk614 = mPosition + mUnk5A4;
    mUnk620 = mUnk5B0 / 2.0f;
    mUnk614.y += mUnk620;
    float radius = mUnk5B0;
    atn::Vector3 start;
    atn::Vector3 end;
    end = start = mPosition + mUnk5A4;
    float height = mUnk5B4 - 2.0f * radius;
    end.y += height > 1.0f ? height : 1.0f;
    mColliCapsule.Set(start, end, radius);
}

void Em209SmallGolem::fn_802CF054() {
    float speed = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 7) {
        atn::Vector3 distance = mUnk14B8->mPosition - mPosition;
        atn::Vector3 direction = distance.GetNormalize();
        distance.y = 0.0f;
        if (distance.fn_8000D3A4() < 0.8f * mUnk1518) {
            speed = 0.0f;
        } else {
            speed = direction.fn_8000D3A4();
        }
        rotation = GetRotation(direction);
    } else if (mCtrlMode == 9) {
        StartMotion(2, 1);
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(speed, rotation, mMoveSpeed * rate, 0);
}

void Em209SmallGolem::fn_802CF3AC() {
    if (mUnk14B8 != 0) {
        if (mUnk150C == 0) {
            if (mUnk14C0 > mUnk1520) {
                atn::Vector3 direction = mUnk14B8->mPosition - mPosition;
                direction.y = 0.0f;
                float distance = direction.fn_8000D3A4();
                if (distance < mUnk1518) {
                    StartAttack();
                } else if (distance > mUnk151C && mUnk14C0 > mUnk1524) {
                    fn_802CFB24();
                }
            }
        } else if (mUnk150C == 1 && mUnk14C0 > mUnk1524) {
            fn_802CFB24();
        }
    }
}

void Em209SmallGolem::fn_802CF728() {
    bool enemy = true;
    if (mUnk154C != 0 && mUnk154C->mType != 2) {
        enemy = false;
    }
    float rate = mModel.GetMotionFrame(0) / mModel.GetMotionEndFrame(0);
    if (enemy) {
        mStoneColor = atn::Lerp(sDeadColor, sEnemyColor, rate);
    } else {
        mStoneColor = atn::Lerp(sDeadColor, sFriendColor, rate);
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        BattleTask::instance_->fn_801028E4(0, this, 0);
        fn_8015495C(0, 1, 1, 1);
        mAIData.mTarget = 0;
        if (enemy) {
            mUnkF18 = mUnkF14;
            mUnkF14 = 1;
        } else {
            mUnkF18 = mUnkF14;
            mUnkF14 = 0;
            if (mUnk1544 != 0) {
                fn_8017A300(mUnk1544);
            }
        }
        ResetHpMp(&mStatus);
        mStatus.mUnk224 = mStatus.mUnkE8.mUnk98;
        StartWait();
    }
}

void Em209SmallGolem::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        if (mUnk1434 > 0) {
            if (mUnk1434 == 30) {
                fn_800EB7A0();
            } else if (mUnk1434 == 15) {
                atn::EffectManager::instance_->mUnkC4 = 1;
                atn::EffectManager::instance_->PlayEfp(mUnk1528, &mModel, 1.0f);
                atn::EffectManager::instance_->mUnkC4 = 0;
                StopModelEfp(1);
            }
            mUnk1434--;
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    }
}

void Em209SmallGolem::fn_802CFAE4() {
    mUnk14BC = 0;
    mUnk14C0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

void Em209SmallGolem::fn_802CFB24() {
    fn_802CFAE4();
    mActionMode = 6;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 direction = mUnk14B8->mPosition - mPosition;
    direction.y = 0.0f;
    if (!IsZero(direction)) {
        direction.fn_800F7FF0();
    }
    mRotation = GetRotation(direction);
    const atn::Matrix3x4* hips = mUnk14B8->mModel.GetNodeMatrix("hips");
    mUnk14D8 = mUnk14B8->mPosition;
    if (hips != 0) {
        mUnk14D8 = hips->GetTranslation();
    }
}

int Em209SmallGolem::CalcMatrixStackCallbackSub(atn::Matrix3x4* matrix, const atn::NodeChunk& node,
                                                const atn::ModelNodeCallbackContext& context) {
    if (mUnk14C8 == 1 && strcmp(node.mName, "head") == 0) {
        atn::Matrix3x4 rotation;
        rotation = atn::RotMatrix('y', -0.87266463f);
        PSMTXConcat(atn::RotMatrix('z', 3.1415927f).m, rotation.m, rotation.m);
        atn::Vector3 position = matrix->GetTranslation();
        matrix->fn_8010F668();
        *matrix = *matrix * rotation;
        matrix->m[0][3] = position.x;
        matrix->m[1][3] = position.y;
        matrix->m[2][3] = position.z;
        return 1;
    }
    return 0;
}
