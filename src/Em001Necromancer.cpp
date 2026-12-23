#include "Em001Necromancer.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>

#include "BattleTask.h"
#include "EnemyManager.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "SkillEffectManager.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/D2A_Task.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "atn/static_string.h"
#include "chr/ControlMagic.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
void fn_80105BD8(BattleTask* battle, atn::Model* model);
float fn_8010CB2C(BattleTask* battle, const CharaTask* chara, float a);
void fn_80126214(CharaPointMove* pointMove);
void fn_8012D8B8(CharaStatus* status);
void fn_801603CC(CharaTask* chara, int a, float b);
void fn_8059B670(SkillEffectManager* manager, const db::Skill* skill, CharaTask* owner, CharaTask* target,
                 const atn::Vector3& position, const atn::Vector3& rotation, float scale,
                 const boost::function<void()>& callback);
}

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

// Turns a vector around the y axis.
static inline void RotateY(atn::Vector3& v, float angle) {
    atn::Matrix3x4 matrix = atn::RotMatrix('y', angle);
    PSMTXMultVec(matrix.m, (const Vec*)&v, (Vec*)&v);
}

inline void Em001Necromancer::ChangeAction(int action) {
    mUnk1514 = 0;
    mUnk1518 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = action;
    SetControlMode(3);
}

inline void Em001Necromancer::StartMotion(int motionNo, int loop, float blend) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, blend, 1);
}

inline void Em001Necromancer::StartDead() {
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    if (mUnk14B8 == 2) {
        SetDead();
        mModel.SetMotion(0, 51, 0.0f, 0, 0, 0.1f, 1);
    } else {
        mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
        fn_800EB7A0();
    }
}

inline int Em001Necromancer::CountNearPlayers(float distance) const {
    if (mUnk1570 == 0 && mUnk14B8 != 0) {
        return 0;
    }
    atn::Vector3 position = mPosition;
    int count = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if ((player->mStatus.mUnk0C & 0x20) != 0x20 &&
            (player->mPosition - position).GetSquareLength() < distance * distance) {
            count++;
        }
    }
    return count;
}

inline bool Em001Necromancer::IsEnableReinforce() {
    if (mUnk14DC.empty()) {
        return false;
    }
    unsigned int count = 0;
    for (unsigned int i = 0; i < mUnk14DC.size(); i++) {
        CharaTask* chara = mUnk14DC[i];
        if (chara != 0 && (chara->mStatus.mUnk0C & 0x20) != 0x20 && chara->mAIData.mUnkC0 != 0) {
            count++;
        }
    }
    return count <= 1;
}

Em001Necromancer::Em001Necromancer(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mUnk150C(0), mUnk1510(0), mUnk1514(0), mUnk1518(0), mUnk151C(0),
      mUnk152C(1), mUnk1530(0), mUnk154C(0), mUnk1550(0), mUnk1554(0), mUnk1570(0) {
    mStatus.mUnk18 |= 0x40;
    mStatus.mUnk18 |= 0x100;
    mStatus.mUnk18 |= 0x10000;
    mStatus.mUnk18 |= 0x1;
    mStatus.mUnk18 |= 0x4;
    mStatus.mUnk18 |= 0x4000;
    mStatus.mUnk18 |= 0x8000;
    mStatus.mUnk18 |= 0x1000000;
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mUnk14C0 = 1e16f;
    mUnk14C4.clear();
    mUnk14D0.clear();
    mUnk15A8 = 0;
    mUnk15AC = 0;
    mUnk15C4 = 0;
    mUnk14BC = 0;
    Event::String path("database/chara/special/");
    Event::String name("db_em001_04_00.csv");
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
    mUnk1578.LoadRequest("/effect/cm002/cm002_00.efp");
    mUnk1584.LoadRequest("/effect/ef_sk026a.efp");
    mUnk1590.LoadRequest("/effect/ef_bs007a.efp");
    mUnk121C.reset(new (MEMORY_TAG_1, "", "", 0) atn::EfpFile);
    mUnk121C->LoadRequest("/effect/ef_bu013.efp");
    mUnk15BC = atn::D2A_Task::SetTask(this, "ui_point_slash.d2a", 0);
    mUnk15BC->SetTaskPause(1);
    mUnk1520[0] = db::GetSkill(101);
    mUnk1520[1] = db::GetSkill(101);
    mUnk1520[2] = db::GetSkill(101);
}

Em001Necromancer::~Em001Necromancer() {}

bool Em001Necromancer::Query() {
    if (mUnk15A8 == 0) {
        if (!mUnk14B0.IsLoading()) {
            atn::static_string<256, char> effectName("/effect/ef_sk036e.efp");
            if (mUnk14B0.GetBuffer() != 0 && GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetScene() != 0) {
                unsigned int size = mUnk14B0.GetSize();
                atn::Csv csv((const char*)mUnk14B0.GetBuffer(), size);
                do {
                    const char* cell = csv.GetNextCell();
                    if (strcmp(cell, "warp_count") == 0) {
                        mUnk14BC = atn::atoi(csv.GetNextCell());
                    } else if (strcmp(cell, "warp_count_dist") == 0) {
                        mUnk14C0 = atn::atof(csv.GetNextCell());
                    } else if (strcmp(cell, "warp_point") == 0) {
                        int id;
                        do {
                            id = atn::atoi(csv.GetNextCell());
                            const GameScene::Point* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
                            if (point != 0) {
                                mUnk14C4.push_back(point);
                            }
                        } while (id != 0);
                    } else if (strcmp(cell, "reinforce_point") == 0) {
                        int id;
                        do {
                            id = atn::atoi(csv.GetNextCell());
                            const GameScene::Point* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
                            if (point != 0) {
                                mUnk14D0.push_back(point);
                            }
                        } while (id != 0);
                    } else if (strcmp(cell, "reinforce_chara") == 0) {
                        int id;
                        do {
                            id = atn::atoi(csv.GetNextCell());
                            CharaTask* chara = EnemyManager::GetInstance()->FindByField58(id);
                            if (chara != 0) {
                                mUnk14DC.push_back(chara);
                            }
                        } while (id != 0);
                    } else if (strcmp(cell, "appear_effect") == 0) {
                        effectName = csv.GetNextCell();
                    } else if (strcmp(cell, "necro_type") == 0) {
                        mUnk14B8 = ::atoi(csv.GetNextCell());
                        if (mUnk14B8 == 2) {
                            mUnk12A5_40 = 0;
                        }
                    } else if (strcmp(cell, "alter") == 0) {
                        int id;
                        do {
                            id = atn::atoi(csv.GetNextCell());
                            Em001Necromancer* chara =
                                static_cast<Em001Necromancer*>(EnemyManager::GetInstance()->FindByField58(id));
                            if (chara != 0) {
                                mUnk14E8.push_back(chara);
                            }
                        } while (id != 0);
                    } else if (strcmp(cell, "magic_skill") == 0) {
                        for (int i = 0; i < 3; i++) {
                            mUnk1520[i] = db::GetSkill(atn::atoi(csv.GetNextCell()));
                        }
                    }
                } while (csv.NextLine());
            }
            mUnk15A8 = 1;
            mUnk159C.LoadRequest(effectName.c_str());
        }
    } else if (mUnk15A8 == 1) {
        if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1578.IsLoading() &&
            !mUnk1590.IsLoading() && !mUnk159C.IsLoading() && mUnk15BC->IsQueriedTask()) {
            mUnk15BC->SetTaskPause(0);
            mUnk15BC->FreezeTask();
            mUnk15BC->SetLoop(0);
            if (mUnk1438 != 0) {
                mUnk1438->SetTaskPause(0);
                mUnk1438->FreezeTask();
            }
            return true;
        }
    }
    return false;
}

void Em001Necromancer::LoopExecute() {
    mUnk1510 = mAIData.mTarget;
    mUnk1518++;
    if (mUnk1550 >= 0) {
        mUnk1550--;
    }
    if (mActionMode != 10 && mActionMode != 11) {
        mUnk1554 += CountNearPlayers(mUnk14C0);
    }
    if (mAIData.mUnkC0 == 0) {
        if (mActionMode != 0 && mActionMode != 2) {
            return;
        }
    } else if (mUnk1510 != 0) {
        switch (mActionMode) {
        case 2:
            vfunc57();
            break;
        case 14:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk12A4_02 = 1;
                mColliCapsule.ClearFlags(1);
                if (mUnk1434 > 0) {
                    mUnk1434--;
                    if (mUnk1434 == 40) {
                        fn_80105BD8(BattleTask::instance_, &mModel);
                    }
                } else {
                    SetDead();
                    mUnk12A6_80 = 1;
                    fn_801765D8();
                    if (mUnk14B8 != 2) {
                        fn_800EE360();
                    }
                }
            }
            break;
        case 7:
            fn_80246594();
            break;
        case 8:
            mSkill = mUnk1520[mUnk152C];
            if ((float)__fabs(mModel.GetMotionFrame(0) - 30.0f) < FLT_EPSILON) {
                fn_8059B670(SkillEffectManager::instance_, mSkill, this, 0, mUnk1534, mRotation, 1.0f,
                            boost::function<void()>());
                if (mUnk152C == 1) {
                    mUnk1550 = 900;
                }
            } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnkFB8 = 0.0f;
                ChangeAction(0);
                SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMagicEnd(this));
            }
            break;
        case 9:
            if (mUnk1574 == 0 && mModel.GetMotionFrame(0) >= 0.0f) {
                fn_80247258();
                mUnk1574 = 1;
            } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeAction(0);
            }
            break;
        case 10:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                fn_80246E48();
            }
            break;
        case 11:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                ChangeAction(0);
            }
            break;
        case 12:
            mUnk156C += atn::RenderConfig::instance_->GetFrameStep();
            if (mUnk156C > 0.0f) {
                mPosition.y += 30.0f / mModel.GetMotionEndFrame(0);
                mRotation.y += 2 * (float)M_PI / mModel.GetMotionEndFrame(0);
                if (mUnk156C >= mModel.GetMotionEndFrame(0)) {
                    fn_80246C30(0);
                }
            }
            break;
        case 13:
            break;
        default:
            if (mCtrlMode != 6) {
                SetControlMode(3);
            }
            fn_80245F14();
            if (mCtrlMode == 3) {
                fn_80246244();
            }
            break;
        }
    }
    fn_8014C540();
    fn_80145334();
}

void Em001Necromancer::Draw() {
    fn_80149A30();
    if (mUnk15BC->IsFreezeTask()) {
        mUnk15BC->SetTimer(0.0f);
    }
    mUnk15BC->FreezeTask();
    if ((mStatus.mUnk0C & 0x20) != 0x20 && mUnk15AC != 0 && mActionMode != 14) {
        atn::Vector3 position = mModel.GetNodeMatrix("head")->GetTranslation();
        position.y += 2.0f;
        atn::Vector3 screenPosition = atn::RenderManager::instance_->GetScreenPosition(position);
        if (0.0f <= screenPosition.z && screenPosition.z <= 1.0f) {
            mUnk15BC->MeltTask();
            mUnk15BC->mData.mVars.SetVariablePos("base_point", screenPosition.x, 0);
            mUnk15BC->mData.mVars.SetVariablePos("base_point", screenPosition.y, 1);
            const wchar_t* text = lbl_8087F1E4->GetText(364);
            if (text != 0) {
                mUnk15BC->mData.mVars.SetVariableString("string0001(1)", text);
                mUnk15BC->mData.mVars.SetVariableString("string0005(1)", text);
                mUnk15BC->mData.mVars.SetVariableString("string0006(1)", text);
            }
        }
    }
}

void Em001Necromancer::Damaged(AttackInfo& info, int a) {
    if (mUnk15AC != 0 || (mActionMode >= 9 && mActionMode <= 12)) {
        info.mUnk90 = 0;
        info.mUnk84 = 0;
        info.mUnk64.mUnk04 = 0;
        info.mUnk8C = 0;
        return;
    }
    if (mActionMode == 0 && mCtrlMode == 6 && (mUnk560 == 0x17 || mUnk560 == 0x1B)) {
        info.mUnk10 *= 0.0f;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em001Necromancer::DamagedSub(AttackInfo& info) {
    if (mActionMode != 14 && mCtrlMode == 6 && (mUnk560 == 0x16 || mUnk560 == 0x17)) {
        mActionMode = 0;
        mUnk1514 = 0;
        mUnk1518 = 0;
    }
    mUnk1570 = 1;
    if (mUnk14B8 == 2) {
        if (info.mAttacker != 0 && (info.mAttacker->mPosition - mPosition).fn_8000D3A4() < 30.0f) {
            atn::Vector3 position = mPosition;
            position.y += 8.0f;
            BattleTask* battle = BattleTask::instance_;
            battle->Explode(this, db::GetSkill(0x69D), battle->GetHitId(), mPosition, mRotation, 0.0f, 0, 30, -1, -1,
                            1.0f);
            StartDead();
        }
    } else {
        for (int i = 0; i < mUnk14E8.size(); i++) {
            Em001Necromancer* chara = mUnk14E8[i];
            if (chara != 0 && (chara->mStatus.mUnk0C & 0x20) != 0x20 && chara->mAIData.mUnkC0 != 0) {
                chara->StartDead();
            }
        }
        if ((mStatus.mUnk0C & 0x20) == 0x20) {
            mStatus.mHP = 1.0f;
            mStatus.ClearCondition(0x20);
            mUnk15AC = 1;
        }
    }
}

void Em001Necromancer::fn_80245F14() {
    float speed = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation = mRotation;
    atn::Vector3 target = mUnk1510->mPosition;
    float distance = (target - mPosition).fn_8000D3A4();
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move = mPointMove.mUnk58;
        speed = move.fn_8000D3A4();
        if (speed > 0.0001f) {
            rotation = GetRotation(move.GetNormalize());
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(speed, rotation, mMoveSpeed * rate, 1);
}

void Em001Necromancer::fn_80246244() {
    if (mUnk15AC != 0) {
        ChangeAction(13);
        StartMotion(40, 1, 0.05f);
    } else if (mUnk1554 >= mUnk14BC && mUnk14B8 != 2) {
        mUnk1554 = 0;
        mUnk1570 = 0;
        fn_80246C30(1);
    } else if (IsEnableReinforce()) {
        ChangeAction(9);
        StartMotion(107, 0, 0.1f);
        mUnk1574 = 0;
    } else if (mUnk1510 != 0) {
        if (mUnk1530 >= 2) {
            fn_8024675C(2);
            mUnk1530 = 0;
        } else {
            fn_8024675C(0);
            mUnk1530++;
        }
    }
}

int Em001Necromancer::GetAttackedSpecialType(CharaTask* attacker) {
    if (mUnk15AC != 0 && mActionMode != 14) {
        return 9;
    }
    return 0;
}

void Em001Necromancer::StartAttackedSpecialType(int type, CharaTask* attacker) {
    atn::Vector3 direction = mPosition - attacker->mPosition;
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    if (type == 9) {
        fn_80246914(direction);
    }
}

void Em001Necromancer::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        mUnk12A6_80 = 1;
        fn_801765D8();
        if (mUnk14B8 != 2) {
            fn_800EE360();
        }
    }
}

void Em001Necromancer::fn_80246594() {
    int finished = 0;
    mSkill = mUnk1520[mUnk152C];
    mUnkFBC = mSkill->mUnkC0;
    if (mUnkFB8 < (float)mSkill->mUnkC0) {
        float rate = fn_8010CB2C(BattleTask::instance_, this, 1.0f);
        mUnkFB8 += rate * rate * atn::RenderConfig::instance_->GetFrameStep();
        if (mUnkFB8 >= (float)mSkill->mUnkC0) {
            finished = 1;
        }
    } else {
        finished = 1;
    }
    if (mPosition.y - mUnk1540.y < 12.0f) {
        mPosition.y += 0.08f;
    }
    if (finished) {
        ChangeAction(0);
        mUnkFB8 = 0.0f;
        mSkill = mUnk1520[mUnk152C];
        mUnkF7C = mUnk1510;
        mUnkF6C = mUnk1510->mPosition;
        fn_801603CC(this, 0, 1.0f);
        if (mUnk152C == 1) {
            mUnk1550 = 900;
        }
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
    }
}

void Em001Necromancer::fn_8024675C(int skillNo) {
    mUnk1514 = 0;
    mUnk1518 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 7;
    SetControlMode(6);
    mUnk560 = 0x1D;
    mUnk590 = BattleTask::instance_->GetHitId();
    mUnk152C = skillNo;
    mSkill = mUnk1520[mUnk152C];
    mUnk1540 = mPosition;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 102, 0.0f, 1, 0, 0.1f, 1);
    mUnkFB8 = 0.0f;
    fn_80232B7C(this, 0);
    if (mUnk152C == 2) {
        atn::EffectManager::instance_->PlayEfp(mUnk1584, &mModel, 1.0f);
    } else {
        atn::EffectManager::instance_->PlayEfp(mUnk1578, &mModel, 1.0f);
    }
}

void Em001Necromancer::fn_80246914(atn::Vector3 direction) {
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 14;
    SetControlMode(6);
    mUnk560 = 0x8E;
    mUnk1434 = 65;
    StartMotion(369, 0, 0.05f);
    atn::Vector3 normal = direction.GetNormalize();
    atn::Vector3 speed = direction;
    speed.y *= 0.3f;
    mUnk6B8 = speed;
    mUnk15B0 = GetRotation(atn::Vector3(-normal.x, -normal.y, -normal.z));
    fn_800EB7A0();
}

void Em001Necromancer::fn_80246C30(int a) {
    ChangeAction(10);
    StartMotion(490, 0, 0.1f);
    fn_80232B7C(this, 101);
    atn::EffectManager::instance_->PlayEfp(mUnk1590, &mModel, 1.0f);
    if (mStatus.GetHPRate() < 0.5f) {
        for (unsigned int i = 0; i < mUnk14E8.size(); i++) {
            Em001Necromancer* chara = mUnk14E8[i];
            chara->mUnk12A6_80 = 0;
            chara->fn_80176ACC();
            chara->SetTaskPause(0);
            if (chara->GetUnk12A4_02()) {
                chara->mUnk12A4_02 = 0;
            }
            fn_8012D8B8(&chara->mStatus);
            chara->mActionMode = 0;
            chara->fn_8015495C(0, 1, 1, 1);
            chara->mPosition = mPosition;
            chara->mRotation = mRotation;
            chara->fn_80145334();
            chara->mAIData.mUnkC0 = 1;
            chara->mUnk150C = this;
            chara->fn_80246C30(0);
            chara->mUnk1558 = -1;
        }
    }
}

void Em001Necromancer::fn_80246E48() {
    if (mUnk150C != 0 && mUnk1558 == -1) {
        return;
    }
    ChangeAction(11);
    StartMotion(490, 0, 0.1f);
    if (mUnk150C == 0) {
        fn_802470CC(&mUnk1558, &mUnk155C, &mUnk1568);
        for (unsigned int i = 0; i < mUnk14E8.size(); i++) {
            Em001Necromancer* chara = mUnk14E8[i];
            chara->mUnk1558 = (chara->mUnk1558 + 1) % mUnk14C4.size();
            chara->mUnk155C = mUnk14C4[chara->mUnk1558]->mPosition;
            chara->mUnk1568 = mUnk14C4[chara->mUnk1558]->mRotationY;
        }
    }
    atn::SE::Play("SE_SP014_001", mPosition, 1.0f, 0, -1);
    atn::ColliEntry entry;
    mPosition = mUnk155C;
    atn::Vector3 end = atn::Vector3(0.0f, -100.0f, 0.0f) + mUnk155C;
    if (fn_8004ED34(lbl_8087EE98, &entry, &mUnk155C, &end, 0x80000000, &mColliCapsule, 0)) {
        mPosition = entry.mPosition;
    }
    mRotation.y = mUnk1568;
    fn_80232B7C(this, 101);
    atn::EffectManager::instance_->PlayEfp(mUnk1590, &mModel, 1.0f);
}

bool Em001Necromancer::fn_802470CC(int* pointNo, atn::Vector3* position, float* rotationY) {
    if (mUnk14C4.empty()) {
        return false;
    }
    for (unsigned int i = 0; i < mUnk14C4.size() - 1; i++) {
        for (unsigned int j = mUnk14C4.size() - 1; j > i; j--) {
            unsigned int previous = j - 1;
            float distance = (mUnk14C4[j]->mPosition - mPosition).GetSquareLength();
            float previousDistance = (mUnk14C4[previous]->mPosition - mPosition).GetSquareLength();
            if (distance > previousDistance) {
                std::swap(mUnk14C4[j], mUnk14C4[previous]);
            }
        }
    }
    int count = mUnk14C4.size() > 3 ? 3 : mUnk14C4.size();
    int no = rand() % count;
    *position = mUnk14C4[no]->mPosition;
    *rotationY = mUnk14C4[no]->mRotationY;
    *pointNo = no;
    return true;
}

void Em001Necromancer::fn_80247258() {
    unsigned int nameCount = 1;
    CharaTask* first = 0;
    int count = 0;
    for (unsigned int i = 0; i < mUnk14DC.size(); i++) {
        CharaTask* chara = mUnk14DC[i];
        if (chara != 0 && ((chara->mStatus.mUnk0C & 0x20) == 0x20 || chara->mAIData.mUnkC0 == 0)) {
            count++;
        }
    }
    for (int i = 0; i < count; i++) {
        CharaTask* chara = mUnk14DC[i];
        if (chara != 0 && ((chara->mStatus.mUnk0C & 0x20) == 0x20 || chara->mAIData.mUnkC0 == 0)) {
            atn::Vector3 position = mPosition;
            atn::Vector3 rotation = mRotation;
            atn::Vector3 offset(0.0f, 0.0f, 14.0f);
            if (count > 1) {
                RotateY(offset, mRotation.y - 0.4f * (float)M_PI + i * (0.8f * (float)M_PI / (count - 1)));
            }
            position += offset;
            atn::ColliEntry entry;
            atn::Vector3 start = position;
            start.y += 10.0f;
            atn::Vector3 end = position;
            end.y -= 10.0f;
            if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 0x80000000, 0, 0)) {
                position = entry.mUnk04;
            }
            chara->mUnk12A6_80 = 0;
            chara->fn_80176ACC();
            chara->SetTaskPause(0);
            if (chara->GetUnk12A4_02()) {
                chara->mUnk12A4_02 = 0;
            }
            fn_8012D8B8(&chara->mStatus);
            chara->mStatus.mUnk224 = 0;
            chara->mActionMode = 0;
            chara->fn_8015495C(0, 1, 1, 1);
            chara->mPosition = position;
            chara->mRotation = rotation;
            chara->fn_80145334();
            chara->mAIData.mUnkC0 = 1;
            chara->StartAppear(position, rotation);
            fn_80232B7C(0, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk159C, &chara->mModel, 1.0f);
            if (first == 0) {
                first = chara;
            }
            nameCount++;
        }
    }
    if (nameCount > 1) {
        wchar_t text[32];
        const CharaIdTable* firstTable = first->mUnk60;
        atn::swprintf(text, lbl_8087F1E4->GetText(73), mUnk60->mName, firstTable->mName);
        BattleTask::instance_->fn_80109828((const char*)text);
    }
}
