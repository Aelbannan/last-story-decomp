#include "Em206EggMonster.h"

#include <float.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "BattleTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "TeamAIManager.h"
#include "atn/ColliBase.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "db/CharaParam.h"
#include "db/Database.h"
#include "db/Skill.h"

// Argument of 0x805B40F8, an order for one team. The names are descriptive.
struct TeamOrder {
    int mUnk00[2];  // +0x00
    int mSide;      // +0x08, compared with TeamAIManager::Team::mSide
    int mTeamId;    // +0x0C
    int mUnk10;     // +0x10
    int mUnk14;     // +0x14
    int mUnk18;     // +0x18
};

// Built at 0x802C5FD0, sizeof up to 0xDC. Only the line at the end is used; the other members are only known from their
// start values.
struct ColliLineQuery {
    ColliLineQuery() : mUnk00(-1), mUnk20(-1), mUnk40(0), mUnk60(0), mUnk80(0), mUnkA0(0), mUnkBC(-1) {}

    int mUnk00;              // +0x00
    int mUnk04[7];           // +0x04
    int mUnk20;              // +0x20
    int mUnk24[7];           // +0x24
    int mUnk40;              // +0x40
    int mUnk44[7];           // +0x44
    int mUnk60;              // +0x60
    int mUnk64[7];           // +0x64
    int mUnk80;              // +0x80
    int mUnk84[7];           // +0x84
    int mUnkA0;              // +0xA0
    atn::Vector3 mStart;     // +0xA4
    atn::Vector3 mEnd;       // +0xB0
    int mUnkBC;              // +0xBC
    int mUnkC0[7];           // +0xC0
};

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
int fn_8004D388(atn::ColliList* list, atn::ColliEntry* result, const atn::Vector3* start, const atn::Vector3* move,
                float radius, unsigned int mask, const atn::ColliBase* ignore, int flag);
int fn_8004ECC0(atn::ColliList* list, atn::Vector3* hit, const atn::Vector3* from, const atn::Vector3* to,
                unsigned int mask, int, int);
bool fn_80051B70(const atn::Vector3* line, const atn::Sphere* sphere);
void fn_80094958(atn::ModelBase* model, const char* material, const atn::Color* a, const atn::Color* b,
                 const atn::Color* c);  // colours of a material
int fn_800FDB20(BattleTask* battle, CharaTask* attacker, CharaTask* target, int a, const db::Skill* skill, int hitId,
                float b, const atn::Vector3& position, const atn::Vector3& direction, int c);
void fn_80101434(BattleTask* battle, const atn::Vector3& position, const atn::Vector3& rotation, int type, int size);
void fn_80126214(CharaPointMove* pointMove);
void fn_8016F824(CharaTask* chara, int point, int a);  // walks to a point of the scene
void fn_8037F6D8(GameCamera* camera, const atn::Vector3& position);
void fn_8037F724(GameCamera* camera, const atn::Vector3& position);
bool fn_803ABE54(const atn::Vector3& start, const atn::Vector3& end, float radius);
GameTask::Unk54F4::Entry* fn_803B3B38(GameTask::Unk54F4* table, int id);
void fn_803E3050(GameUI* ui, atn::Vector3 position, atn::Vector3 screenPosition, const atn::Vector2& size, float distance);
void fn_803E6ADC(GameUI* ui, const atn::Vector3& a, const atn::Vector3& b);
void fn_805B40F8(TeamAIManager* manager, const TeamOrder& order);
}

// Written out for each component by the constructor, which has four temporaries for it. The name is descriptive.
#define COLOR_BLACK atn::Color(0.0f, 0.0f, 0.0f, 1.0f)

// The enemies of a team, called one team at a time. The names are descriptive.
struct EnemyGroup {
    int mTeamId;     // +0x00
    int mEnemyId[3]; // +0x04, also the numbers of their points in the scene
};

static const EnemyGroup sEnemyGroups[3] = {
    {101, {101, 102, 103}},
    {102, {104, 105, 106}},
    {103, {107, 108, 109}},
};

static atn::Vector3 sWebScale(1.2f, 1.2f, 1.2f);

// The next functions are inlined; their names are descriptive.
static inline atn::Vector3 GetDirectionRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation = direction;
    atn::DirectionToRotation(rotation);
    return rotation;
}

static inline void Transform(const atn::Matrix3x4& matrix, atn::Vector3& v) {
    PSMTXMultVec(matrix.m, (const Vec*)&v, (Vec*)&v);
}

static inline float GetDistance(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).fn_8000D3A4();
}

static inline float GetRate(float value, float max) {
    return value / max;
}

static inline atn::Matrix3x4 ScaleMatrix(const atn::Vector3& scale) {
    atn::Matrix3x4 matrix;
    PSMTXScale(matrix.m, scale.x, scale.y, scale.z);
    return matrix;
}

static inline void RotateY(atn::Matrix3x4& matrix, float angle) {
    matrix = matrix * atn::RotMatrix('y', angle);
}

static inline void Scale(atn::Matrix3x4& matrix, const atn::Vector3& scale) {
    matrix = matrix * ScaleMatrix(scale);
}

static inline void Rotate(atn::Matrix3x4& matrix, const atn::Vector3& rotation) {
    matrix = matrix * atn::EulerMatrix(rotation);
}

static inline void SetTranslation(atn::Matrix3x4& matrix, const atn::Vector3& v) {
    matrix.m[0][3] = v.x;
    matrix.m[1][3] = v.y;
    matrix.m[2][3] = v.z;
}

static inline float Cross(const atn::Vector2& a, const atn::Vector2& b) {
    return a.x * b.y - a.y * b.x;
}

// Which side of the line from a to b is a point on.
static inline float GetSide(const atn::Vector2& a, const atn::Vector2& b, const atn::Vector2& point) {
    atn::Vector2 offset = point - a;
    atn::Vector2 line = b - a;
    return Cross(line, offset);
}

void Em206EggMonster::EndAction() {
    mUnk1590 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 0;
    SetControlMode(3);
    atn::EffectManager::instance_->GroupClear(this, 1000, 0);
}

inline void Em206EggMonster::StartWeakPoint() {
    if (mUnk15B0 != 0) {
        GameTask::instance_->SetLocalFlag(0xFC, 1);
    } else {
        GameTask::instance_->SetLocalFlag(0xFC, 3);
    }
    mUnk1594 = 1;
    mUnk16BC = 1;
    fn_80232B7C(this, 200);
    atn::EffectManager* manager = atn::EffectManager::instance_;
    manager->PlayEx(&mUnk16F4, -1, 5, &mUnk16C4, 0, 0, 1.0f, 0, 0, -1, 1);
}

Em206EggMonster::Em206EggMonster(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId), mUnk14D0(0), mUnk14D4(0), mUnk14D8(0), mUnk1524(0), mUnk1584(0), mUnk1588(0),
      mUnk158C(0), mUnk1590(0), mUnk1594(0), mUnk15C8(0), mUnk15CC(-1), mUnk15F0(0), mUnk15F4(0), mUnk15F8(0),
      mUnk15FC(0), mUnk1700(0), mDebugDisp(0) {
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    atn::Color ambient(COLOR_BLACK.r, COLOR_BLACK.g, COLOR_BLACK.b, COLOR_BLACK.a);
    atn::Color diffuse(1.0f, 1.0f, 1.0f, 1.0f);
    atn::Color specular(1.0f, 1.0f, 1.0f, 1.0f);
    fn_80094958(&mModel, "em206_body_l", &ambient, &diffuse, &specular);
    fn_80094958(&mModel, "em206_larm_l", &ambient, &diffuse, &specular);
    fn_80094958(&mModel, "em206_rarm_l", &ambient, &diffuse, &specular);
    fn_80094958(&mModel, "em206_tail_l", &ambient, &diffuse, &specular);
    mUnk156C.LoadRequest("/effect/ef_bs046b_01.eff");
    mUnk1578.LoadRequest("/effect/ef_sk023a.efp");
    mUnk16A4.LoadRequest("/effect/ef_uc015.efp");
    mUnk16B0.LoadRequest("/effect/ef_sk016a.efp");
    mUnk16BC = 0;
    mUnk16C0 = -1.0f;
    atn::SetIdentity(mUnk16C4);
    mUnk16F4.LoadRequest("/effect/ef_ui010b.eff");
    mUnk14BC.x = 1772.0f;
    mUnk14BC.y = 1835.0f;
    mUnk15D0.x = 1330.76f;
    mUnk15D0.y = 1448.36f;
    mUnk15D8.x = 1358.57f;
    mUnk15D8.y = 1415.52f;
    mUnk15E0.x = 1227.72f;
    mUnk15E0.y = 1343.85f;
    mUnk15E8.x = 1252.02f;
    mUnk15E8.y = 1314.57f;
    mUnk15B0 = 0;
    mUnk15B4 = 1;
    mUnk15B8 = 0;
    mUnk15BC = 0;
    mUnk15C0 = 0;
    mUnk15C4 = 0;
    GameTask::instance_->SetLocalFlag(0xFF, 0);
    mMoveSpeed = 0.15f;
    mUnk1704 = mParam;
    mUnk1708 = db::GetCharaParam("em_dg004Boss_B");
    mUnk14A8_80 = 1;
}

bool Em206EggMonster::Query() {
    if (!fn_8013655C() && !mUnk156C.IsLoading() && !mUnk1578.IsLoading() && !mUnk16B0.IsLoading() &&
        !mUnk16A4.IsLoading() && !mUnk16F4.IsLoading()) {
        atn::MindowsFolder* folder = mUnk170C.CreateFolder("em305");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC218;
        mStatus.mUnk18 |= 0x3800000;
        mStatus.mUnk18 |= 0x401;
        mUnkC10 &= ~0x2000;
        mUnk1600.SetFlags(3);
        mUnk1600.SetOwner(this);
        mUnk164C.SetOwner(this);
        mUnk164C.SetFlags(3);
        mUnk164C.ClearFlags(0x80000000);
        UpdateParts();
        mPointMove.mUnkA0 = 1;
        mUnk56C = 0.03f;
        return true;
    }
    return false;
}

void Em206EggMonster::UpdateParts() {
    atn::Vector3 neck = mModel.GetNodeMatrix("neck")->GetTranslation();
    mUnk1600.Set(neck, 20.0f);
    atn::Vector3 tail1 = mModel.GetNodeMatrix("tail1")->GetTranslation();
    atn::Vector3 tail3 = mModel.GetNodeMatrix("tail3")->GetTranslation();
    mUnk164C.Set(tail1, tail3, 15.0f);
    mUnk148C = mModel.GetNodeMatrix("ef_eye")->GetTranslation();
    mUnk1498 = 0.01f;
}

void Em206EggMonster::LoopExecute() {
    mUnk500.x = 0.03f;
    if (mUnk15F0 == 0) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                EnemyTask* enemy = EnemyManager::instance_->FindByField58(sEnemyGroups[i].mEnemyId[j]);
                if (enemy != 0) {
                    enemy->fn_801765D8();
                }
            }
        }
        mUnk15F0++;
    }
    if (mAIData.mUnkC0 != 0) {
        fn_802C5F5C();
    }
    bool isAttack = false;
    mUnk1588 = mUnk1584;
    mUnk1584 = mAIData.mTarget;
    mUnk1590++;
    mUnk15BC--;
    if (mAIData.mUnkC0 == 0 || mUnk1584 == 0) {
        SetControlMode(3);
    } else if (mUnk1584 != 0) {
        switch (mActionMode) {
        case 1:
            fn_802C3EDC();
            isAttack = true;
            break;
        case 2:
            fn_802C42D4();
            isAttack = true;
            break;
        case 3:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                EndAction();
            } else if (90.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 95.0f) {
                mUnk14C4 = mUnk1528->mColliCapsule.mShape.mStart;
            } else if (mModel.GetMotionFrame(0) >= 102.1f && mModel.GetMotionFrame(0) <= 103.0f) {
                mUnk14D0 = 1;
                CharaTask* target = mUnk1528;
                atn::Vector3 position = mUnk14C4;
                atn::EffectManager::instance_->GroupClear(this, 101, 1);
                mUnk14D4 = 0;
                mUnk14D8 = 150;
                atn::Vector3 start = mModel.GetNodeMatrix("righthand")->GetTranslation();
                mUnk14DC = position - start;
                mUnk14DC *= 0.15f;
                mUnk1524 = target;
                atn::SetIdentity(mUnk14F4);
                Rotate(mUnk14F4, GetDirectionRotation(mUnk14DC));
                Scale(mUnk14F4, sWebScale);
                SetTranslation(mUnk14F4, start);
                fn_80232B7C(this, 101);
                atn::EffectManager::instance_->PlayEx(&mUnk156C, -1, 5, &mUnk14F4, 0, 0, 1.0f, 0, 0, -1, 1);
            }
            break;
        case 4:
            fn_802C4480();
            isAttack = true;
            break;
        case 5:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                EndAction();
            } else if (mModel.GetMotionFrame(0) >= 55.1f && mModel.GetMotionFrame(0) <= 56.0f) {
                fn_802C653C();
                if (GameTask::instance_->GetLocalFlag(0xF8) == 0) {
                    GameTask::instance_->SetLocalFlag(0xF8, 1);
                }
                BattleTask::GetInstance()->Explode(this, db::GetSkill(0x57C), mUnk590, mPosition, mRotation, 0.0f, 0, 30,
                                               -1, -1, 1.0f);
            }
            if (mModel.GetMotionFrame(0) >= 50.1f && mModel.GetMotionFrame(0) <= 51.0f &&
                mModel.mMotionSets[0].mMotionNo == 0x145) {
                isAttack = true;
            }
            break;
        case 6:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                EndAction();
            }
            break;
        case 7:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                EndAction();
            }
            break;
        case 8:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                EndAction();
            }
            break;
        case 9:
            vfunc57();
            break;
        case 10:
            fn_802C3EDC();
            isAttack = true;
            break;
        case 11: {
            atn::Vector3 direction = mUnk1584->mPosition - mPosition;
            if (direction.GetNormalize().fn_8000D3A4() < 70.0f || mUnk1584 == PlayerManager::instance_->GetHead()) {
                mActionMode = 0;
                if (mCtrlMode == 6 && mUnk560 == 4) {
                    SetControlMode(3);
                }
            }
            break;
        }
        case 0:
        default:
            if (mCtrlMode != 6) {
                if (mCtrlMode == 7) {
                    if (mUnk1594 != 2 && mAIData.mTarget != mAIData.mPrevTarget) {
                        SetControlMode(3);
                        fn_80170A20(mUnk1584, -1.0f, 0);
                    }
                } else {
                    SetControlMode(3);
                    fn_80170A20(mUnk1584, -1.0f, 0);
                }
            }
            fn_802C2BCC();
            fn_802C3154();
            break;
        }
    }
    if (PlayerManager::instance_->GetHead()->mUnk12A4_10) {
        if (GameTask::instance_->GetLocalFlag(0xFD) == 0) {
            GameTask::instance_->SetLocalFlag(0xFD, 1);
        }
    } else if (GameTask::instance_->GetLocalFlag(0xFD) != 0) {
        GameTask::instance_->SetLocalFlag(0xFD, 0);
    }
    if (isAttack) {
        float distance = 20.0f;
        float angle = M_PI;
        if (mActionMode == 10) {
            distance *= 1.5f;
        }
        if (mActionMode == 5) {
            distance = 120.0f;
            angle = M_PI * 1.5;
        }
        fn_802C4E80(100, distance, angle);
    }
    fn_8014C540();
    fn_80145334();
    fn_802C1FEC();
    UpdateParts();
    fn_802C6DF4();
    if (fn_802C69BC() && mUnk1594 != 2) {
        mUnk16BC = 0;
        atn::EffectManager::instance_->GroupClear(this, 200, 0);
        mUnk1594 = 2;
        GameTask::instance_->SetLocalFlag(0xFA, 1);
        mActionMode = 0;
    }
}

void Em206EggMonster::fn_802C1FEC() {
    float body;
    float rightArm;
    float leftArm;
    if (mUnk1700 != 0) {
        leftArm = rightArm = body = 0.2f * MIN(1.0f, 0.2f * sinf((float)M_PI / 180.0f * (4.0f * mUnk15FC)) + 0.8f) + 0.8f;
    } else {
        if (mUnk15F4 != 0) {
            leftArm = rightArm = body = 0.6f * MIN(1.0f, 0.5f * sinf((float)M_PI / 180.0f * (16.0f * mUnk15FC)) + 0.5f) + 0.2f;
        } else {
            leftArm = rightArm = body = 0.6f * MIN(1.0f, 0.5f * sinf((float)M_PI / 180.0f * (4.0f * mUnk15FC)) + 0.5f) + 0.2f;
        }
        switch (mActionMode) {
        case 2:
            if (mModel.GetMotionFrame(0) < 20.0f) {
                float rate = 1.0f - mModel.GetMotionFrame(0) / 20.0f;
                body *= rate;
                rightArm *= rate;
                leftArm *= rate;
            } else if (mModel.GetMotionFrame(0) < 76.0f) {
                if (mModel.GetMotionFrame(0) < 71.0f) {
                    rightArm = MIN(1.0f, MAX(0.0f, (mModel.GetMotionFrame(0) - 30.0f) / 20.0f));
                } else {
                    rightArm = MIN(1.0f, MAX(0.0f, 1.0f - (mModel.GetMotionFrame(0) - 71.0f) / 5.0f));
                }
                body = rightArm;
                leftArm = 0.0f;
                int time = 67;
                if (mUnk15F4 != 0) {
                    time = 16;
                }
                mUnk15FC = time;
            } else {
                float rate = MIN(1.0f, (mModel.GetMotionFrame(0) - 76.0f) / 10.0f);
                body *= rate;
                rightArm *= rate;
                leftArm *= rate;
                int time = 67;
                if (mUnk15F4 != 0) {
                    time = 16;
                }
                mUnk15FC = time;
            }
            break;
        case 4:
            if (mModel.GetMotionFrame(0) < 20.0f) {
                float rate = 1.0f - mModel.GetMotionFrame(0) / 20.0f;
                body *= rate;
                rightArm *= rate;
                leftArm *= rate;
            } else if (mModel.GetMotionFrame(0) < 76.0f) {
                if (mModel.GetMotionFrame(0) < 70.0f) {
                    rightArm = MIN(1.0f, MAX(0.0f, (mModel.GetMotionFrame(0) - 20.0f) / 20.0f));
                } else {
                    rightArm = MIN(1.0f, MAX(0.0f, 1.0f - (mModel.GetMotionFrame(0) - 70.0f) / 5.0f));
                }
                body = rightArm;
                leftArm = rightArm;
                int time = 67;
                if (mUnk15F4 != 0) {
                    time = 16;
                }
                mUnk15FC = time;
            } else {
                float rate = MIN(1.0f, (mModel.GetMotionFrame(0) - 76.0f) / 10.0f);
                body *= rate;
                rightArm *= rate;
                leftArm *= rate;
                int time = 67;
                if (mUnk15F4 != 0) {
                    time = 16;
                }
                mUnk15FC = time;
            }
            break;
        }
    }
    atn::Color bodyColor(body, body, body, 1.0f);
    atn::Color rightArmColor(rightArm, rightArm, rightArm, 1.0f);
    atn::Color leftArmColor(leftArm, leftArm, leftArm, 1.0f);
    atn::Color white(1.0f, 1.0f, 1.0f, 1.0f);
    fn_80094958(&mModel, "em206_body_l", &bodyColor, &white, &white);
    fn_80094958(&mModel, "em206_tail_l", &bodyColor, &white, &white);
    fn_80094958(&mModel, "em206_rarm_l", &rightArmColor, &white, &white);
    fn_80094958(&mModel, "em206_larm_l", &leftArmColor, &white, &white);
    mUnk15FC++;
}

void Em206EggMonster::Damaged(AttackInfo& info, int a) {
    if (info.mAttacker == this) {
        info.mUnk90 = 0;
        info.mUnk84 = 2;
        info.mUnk64.mUnk04 = 0;
        info.mUnk8C = 1;
        return;
    }
    info.mUnk10 *= 0.0f;
    if (info.mSkill->mType == 1 && info.mUnk40 == 1 && info.mSkill->mId != 20104) {
        fn_8017A300(mUnk1708);
        if (GameTask::instance_->GetLocalFlag(0xFC) == 0 && mUnk15F4 == 0) {
            info.mUnk0C |= 0x200000;
            mUnk15F8++;
            if ((GetRate(mStatus.mHP, mStatus.mUnkE8.mUnk84) < 0.85f || mUnk15F8 >= 3) &&
                GameTask::instance_->mUnk5694 == 0) {
                mUnk1590 = 0;
                mUnk590 = BattleTask::instance_->GetHitId();
                mActionMode = 7;
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 0.5f);
                mModel.SetMotion(0, 0x37, 0.0f, 0, 0, 0.025f, 1);
                mUnk15B0 = 1;
                mUnk15B4 = 1;
                mUnk15F4 = 1;
                StartWeakPoint();
            } else {
                mUnk1590 = 0;
                mUnk590 = BattleTask::instance_->GetHitId();
                mActionMode = 6;
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 0x35, 0.0f, 0, 0, 0.025f, 1);
                mUnk15B4 = 1;
            }
            if (mUnk15F8 <= 3) {
                mUnk15B8 = 1;
            } else {
                mUnk15B8 = 0;
            }
            mUnk1700 = 0;
            mUnk15C4 = 0;
        }
    }
    if (info.mUnk40 == 1) {
        info.mUnk0C = 0x80000000;
        info.mUnk94 = 0x80000000;
    }
    info.mUnk1C = mDamageSpheres[info.mUnk40].mPosition;
    info.mUnk1C += info.mUnk28 * mDamageSpheres[info.mUnk40].mRadius;
    info.mUnk1C.y += mDamageSpheres[info.mUnk40].mRadius;
    fn_80151448(info);
    DamagedSub(info);
    fn_8017A300(mUnk1704);
}

void Em206EggMonster::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_802C4B70();
        return;
    }
    if (GameTask::instance_->GetLocalFlag(0xFC) == 0) {
        float rate = GetRate(mStatus.mHP, mStatus.mUnkE8.mUnk84);
        if (rate < 0.5f && GameTask::instance_->mUnk5694 == 0) {
            mUnk1590 = 0;
            mUnk590 = BattleTask::instance_->GetHitId();
            mActionMode = 8;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x33, 0.0f, 0, 0, 0.025f, 1);
            StartWeakPoint();
            mUnk15B8 = 1;
        } else if (mUnk15C8 == 0 && rate < 0.7f) {
            mUnk15B8 = 1;
        }
    }
}

bool Em206EggMonster::HasWeakPoint(wchar_t* name) const {
    if (GameTask::instance_->mUnk5694 == 0 && mParam != 0 && mParam->mUnkC4 > 0 && GameTask::instance_ != 0) {
        GameTask::Unk54F4::Entry* entry = fn_803B3B38(&GameTask::instance_->mUnk54F4, mParam->mUnkC4);
        if (entry != 0) {
            wcscpy(name, entry->mText);
            return true;
        }
    }
    return false;
}

void Em206EggMonster::ControlMotion() {
    if (mCtrlMode != 6) {
        if (mUnk15B0 != 0) {
            mModel.SetMotion(0, 0x14A, 0.0f, 1, 0, 0.025f, 1);
        } else {
            mModel.SetMotion(0, 0x14, 0.0f, 1, 0, 0.025f, 1);
        }
    }
}

void Em206EggMonster::fn_802C2BCC() {
    float speed = 0.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 velocity = mPointMove.mUnk58;
        speed = velocity.fn_8000D3A4();
        if (speed > 0.0001f) {
            rotation = GetDirectionRotation(velocity.GetNormalize());
        }
        if (mUnk1594 == 0) {
            atn::Vector2 position(mPosition.x, mPosition.z);
            atn::Vector2 diff = position - mUnk14BC;
            atn::Vector2 direction(velocity.x, velocity.z);
            if ((float)sqrt(diff.x * diff.x + diff.y * diff.y) > 90.0f && diff.x * direction.x + diff.y * direction.y > 0.0f) {
                speed = 0.0f;
                fn_80170A20(mUnk1584, -1.0f, 0);
            }
            if (speed < 0.0001f && mUnk1584 != 0) {
                atn::Vector3 direction = mUnk1584->mPosition - mPosition;
                direction.y = 0.0f;
                direction.fn_800F7FF0();
                speed = 0.1f;
                rotation = GetDirectionRotation(direction);
            }
        }
    } else if (mCtrlMode == 6) {
        if (mUnk560 == 4) {
            mUnk580 = 0.0f;
            mUnk584 = 0.0f;
        } else {
            fn_8013A258();
            return;
        }
    }
    fn_8013CB68(speed, rotation, mMoveSpeed, 1);
}

void Em206EggMonster::StartWalk() {
    mUnk1590 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 1;
    SetControlMode(3);
    mUnk158C = -1;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    if (mUnk1594 == 2) {
        mModel.SetMotion(0, 0x14A, 0.0f, 1, 0, 0.025f, 1);
    } else {
        mModel.SetMotion(0, 0x14, 0.0f, 1, 0, 0.025f, 1);
    }
    mUnk15B4 = 1;
}

void Em206EggMonster::StartSwing() {
    mUnk1590 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 2;
    SetControlMode(6);
    mUnk560 = 4;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x156, 0.0f, 0, 0, 0.025f, 1);
    mUnk15B4 = 0;
}

void Em206EggMonster::StartJump() {
    mUnk1590 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 4;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.5f);
    mModel.SetMotion(0, 0x14D, 0.0f, 0, 0, 0.025f, 1);
    CharaTask* target = mUnk1584;
    atn::Vector3 direction = target->mPosition - mPosition;
    mRotation.y = GetDirectionRotation(direction).y;
    mUnk15B4 = 0;
}

void Em206EggMonster::SetGoal() {
    atn::Vector3 position = mUnk14B0;
    mUnk158C = -1;
    atn::Vector3 direction = position - mPosition;
    mUnk15A4 = direction.fn_8000D3A4();
    atn::Vector3 rotation = GetDirectionRotation(direction.GetNormalize());
    mUnk15A8 = rotation.y - mRotation.y;
    mUnk15A8 = atn::NormalizeDegree(180.0f / (float)M_PI * mUnk15A8);
    mUnk15B4 = 1;
    mUnk1590 = 0;
}

void Em206EggMonster::StartRun() {
    mUnk1590 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 10;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x14A, 0.0f, 1, 0, 0.025f, 1);
}

void Em206EggMonster::StartCall() {
    mUnk1590 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 5;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.025f, 1);
    mUnk15B4 = 1;
    mUnk15BC = 30;
    mUnk15C0++;
    mUnk15B8 = 0;
}

void Em206EggMonster::fn_802C3154() {
    if (mUnk1584 == 0) {
        return;
    }
    switch (fn_802C38E4()) {
    case 1:
        StartWalk();
        break;
    case 2:
        StartSwing();
        mUnk15C4++;
        break;
    case 3:
        fn_802C4858();
        mUnk15C4++;
        break;
    case 4:
        StartJump();
        mUnk15C4++;
        break;
    case 10:
        StartRun();
        SetGoal();
        break;
    case 5:
        StartCall();
        break;
    }
    if (mUnk15C4 >= 10) {
        mUnk1700 = 1;
    }
}

int Em206EggMonster::fn_802C38E4() {
    int action = -1;
    if (mUnk15B8 != 0 && mUnk15BC < 0 && mUnk1594 != 2 && mUnk15C0 < 2) {
        action = 5;
    } else if (mUnk1584 != 0) {
        atn::Vector3 target = mUnk1584->mPosition;
        atn::Vector3 direction = target - mPosition;
        float distance = direction.fn_8000D3A4();
        float angle = atn::NormalizeDegree(180.0f / (float)M_PI *
                                      (GetDirectionRotation(direction.GetNormalize()).y - mRotation.y));
        atn::Vector3 start = mPosition;
        atn::Vector3 end = mUnk1584->mPosition;
        start.y += 20.0f;
        end.y += 20.0f;
        bool isVisible = !fn_8004ECC0(lbl_8087EE98, 0, &start, &end, 0x80000000, 0, 0);
        switch (mUnk1594) {
        case 0:
            if (distance < 60.0f && mUnk15B4 != 0) {
                if (mUnk1700 != 0) {
                    action = rand() % 2 == 0 ? 2 : 4;
                } else {
                    action = 2;
                }
            } else if (mUnk1700 != 0 && distance < 60.0f && mUnk15B4 != 0) {
                action = 4;
            } else if (mUnk15B4 != 0) {
                if (isVisible) {
                    action = 3;
                } else {
                    action = 2;
                }
            } else {
                action = 1;
            }
            break;
        case 1:
            if (distance < 60.0f && mUnk15B4 != 0) {
                action = 4;
            } else if (distance < 120.0f && isVisible && mUnk15B4 != 0) {
                action = 3;
            } else {
                action = 10;
            }
            break;
        case 2:
            action = 10;
            break;
        }
    }
    if (action == 4) {
        GameScene* scene = GameTask::instance_->GetScene();
        int point = scene->fn_803C17FC(19);
        if (point != 0) {
            atn::Vector3 diff = scene->mUnk98[point - 1].mPosition - mPosition;
            if (diff.fn_8000D3A4() < 150.0f) {
                action = 3;
            }
        }
    }
    return action;
}

atn::Vector3 Em206EggMonster::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mPosition;
    } else if (GameTask::instance_->GetLocalFlag(0xF5) == 0) {
        position = mPosition;
    } else {
        position = mModel.GetNodeMatrix("neck")->GetTranslation();
    }
    return position;
}

void Em206EggMonster::fn_802C3EDC() {
    if (mCtrlMode == 7) {
        if (mUnk1594 != 2 && mAIData.mTarget != mAIData.mPrevTarget) {
            SetControlMode(3);
            fn_80170A20(mUnk1584, -1.0f, 0);
        }
    } else if (mUnk1594 == 2) {
        SetControlMode(3);
        mPointMove.mUnkA0 = 0;
        fn_8016F824(this, 172, 0);
    } else {
        SetControlMode(3);
        fn_80170A20(mUnk1584, -1.0f, 0);
    }
    if (mUnk1594 == 1) {
        mMoveSpeed = 0.85f;
        mModel.SetMotionSpeed(0, 3.0f);
    } else {
        mMoveSpeed = 0.15f;
        mModel.SetMotionSpeed(0, 1.0f);
    }
    fn_802C2BCC();
    if (mUnk1594 != 2) {
        CharaTask* target = mUnk1584;
        atn::Vector3 direction = target->mPosition - mPosition;
        atn::Vector3 rotation = GetDirectionRotation(direction.GetNormalize());
        float angle = atn::NormalizeAngle(rotation.y - mRotation.y);
        float distance = direction.GetNormalize().fn_8000D3A4();
        int time;
        if (mUnk1594 == 1) {
            time = 300;
        } else {
            time = MAX(15, 150 - mUnk15C4 * 10);
        }
        if (mUnk1590 > time && mActionMode != fn_802C38E4()) {
            mActionMode = 0;
            SetControlMode(3);
        }
    }
}

void Em206EggMonster::fn_802C42D4() {
    if (fn_80158BB4()) {
        EndAction();
    }
    if (mModel.GetMotionFrame(0) >= 57.0f && mModel.GetMotionFrame(0) <= 63.0f) {
        const db::Skill* skill = mUnk1700 != 0 ? db::GetSkill(0x582) : db::GetSkill(0x578);
        fn_80144710();
        BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, -1);
    } else if (mModel.GetMotionFrame(0) >= 71.0f && mModel.GetMotionFrame(0) <= 76.0f) {
        mModel.SetMotionSpeed(0, 0.3f);
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 1.0f) < FLT_EPSILON) {
        atn::EffectManager::instance_->PlayEfp(mUnk16B0, &mModel, 1.0f);
    } else {
        mModel.SetMotionSpeed(0, 1.0f);
    }
}

void Em206EggMonster::fn_802C4480() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    } else if (mModel.GetMotionFrame(0) >= 28.0f && mModel.GetMotionFrame(0) <= 60.0f) {
        atn::Vector3 move(0.0f, -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030), 1.5f);
        Transform(atn::RotMatrix('y', mRotation.y), move);
        atn::ColliEntry entry;
        atn::Sphere shape = fn_80176548(mPosition);
        fn_8004D388(lbl_8087EE98, &entry, &shape.mCenter, &move, shape.mRadius, 0x80000000, &mColliCapsule, 0);
        atn::Vector3 position;
        position = entry.mPosition;
        position -= mUnk5A4;
        position.y -= shape.mRadius;
        mPosition = position;
    }
    if (mModel.GetMotionFrame(0) >= 36.0f && mModel.GetMotionFrame(0) <= 60.0f) {
        const db::Skill* skill = mUnk1700 != 0 ? db::GetSkill(0x584) : db::GetSkill(0x57A);
        fn_80144710();
        BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, -1);
    }
}

void Em206EggMonster::vfunc57() {
    GameTask* game = GameTask::instance_;
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        bool isEnd = true;
        if (Config::instance_->mUnk194 != 0) {
            if (GameTask::instance_->mUnk5744 < 21600) {
                GameTask::instance_->mUnk5744 = 21600;
            }
            isEnd = mModel.GetMotionFrame(0) >= 2.0f * mModel.GetMotionEndFrame(0);
        }
        if (isEnd) {
            mColliCapsule.ClearFlags(1);
            mUnk1600.ClearFlags(1);
            mUnk164C.ClearFlags(1);
            mUnk12A4_02 = 1;
            mUnk12A6_80 = 1;
            fn_801765D8();
            GameTask::instance_->SetLocalFlag(0xF9, 1);
            game->mCamera.mTarget = 0;
            game->mCamera.mUnk46C.mState = 0;
            game->mCamera.mAttention.mEnable = false;
        }
    } else {
        atn::Vector3 position = mModel.GetNodeMatrix("neck")->GetTranslation();
        if (position.y < mPosition.y + 5.0f) {
            position.y = mPosition.y + 5.0f;
        }
        game->mCamera.mTarget = this;
        game->mCamera.mAttention.mPosition = position;
    }
}

void Em206EggMonster::fn_802C4858() {
    mUnk1590 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = 3;
    SetControlMode(6);
    mUnk560 = 4;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x13F, 0.0f, 0, 0, 0.025f, 1);
    fn_80232B7C(this, 1000);
    atn::EffectManager::instance_->PlayEfp(mUnk1578, &mModel, 1.0f);
    mUnk1528 = mUnk1584;
    atn::Vector3 direction = mUnk1528->mPosition - mPosition;
    mRotation.y = GetDirectionRotation(direction).y;
    mUnk15B4 = 0;
}

void Em206EggMonster::fn_802C4B70() {
    mUnk1590 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 9;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.025f, 1);
    mUnk15B4 = 1;
    mUnk16BC = 0;
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk16A4, &mModel, 1.0f);
    GameCamera* camera = &GameTask::GetInstance()->mCamera;
    atn::Vector3 position = mModel.GetNodeMatrix("neck")->GetTranslation();
    GameCamera::Param param = camera->mDefaultParam;
    camera->mTarget = this;
    param.mPitch = 0.0f;
    param.mAngleOfView = (float)M_PI / 180.0f * 35.0f;
    param.mLength = 15.0f;
    param.mOffsetY = 12.0f;
    camera->StartParamChange(param, 0.05f);
    camera->StartAttention(position);
}

void Em206EggMonster::fn_802C4E80(int damage, float distance, float angle) {
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (gimmick->mId == 0x40F || gimmick->mId == 0x410 || gimmick->mId == 0x412) {
            atn::Vector3 target = gimmick->Slot19();
            atn::Vector3 diff(target.x - mPosition.x, 0.0f, target.z - mPosition.z);
            float length = diff.fn_8000D3A4();
            atn::ColliSphere* colli = static_cast<atn::ColliSphere*>(gimmick->Slot18());
            if (colli != 0) {
                length -= colli->GetRadius();
            }
            if (length <= distance) {
                diff.fn_800F7FF0();
                atn::Vector3 front(0.0f, 0.0f, 1.0f);
                Transform(atn::RotMatrix('y', mRotation.y), front);
                front.y = 0.0f;
                if ((float)acos(diff.fn_801A03E8(front)) <= angle * 0.5f) {
                    GimmickDamageParam param;
                    memset(&param, 0, sizeof(param));
                    param.mUnk00 = damage;
                    gimmick->Slot15(&param);
                }
            }
        }
    }
}

void Em206EggMonster::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mPosition.y += 5.0f;
    sphere.mRadius = mUnk5B0;
    mDamageSpheres.push_back(sphere);
    sphere.mPosition = mModel.GetNodeMatrix("head")->GetTranslation() + mUnk5A4;
    sphere.mPosition.y += 3.0f;
    sphere.mRadius = mUnk5B0;
    sphere.mUnk00 = 4;
    sphere.mUnk00 |= 8;
    mDamageSpheres.push_back(sphere);
    sphere.mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation() + mUnk5A4;
    sphere.mRadius = mUnk5B0;
    sphere.mUnk00 = 4;
    sphere.mUnk00 |= 10;
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em206EggMonster::UpdateDamageSphere() {
    if (mDamageSpheres.empty()) {
        return;
    }
    mDamageSpheres[0].mPosition = mPosition + mUnk5A4;
    mDamageSpheres[0].mPosition.y += mDamageSpheres[0].mRadius;
    mDamageSpheres[1].mPosition = mModel.GetNodeMatrix("head")->GetTranslation() + mUnk5A4;
    mDamageSpheres[1].mPosition.y -= 3.0f;
    atn::Vector3 offset(0.0f, 0.0f, 7.0f);
    Transform(atn::RotMatrix('y', mRotation.y), offset);
    mDamageSpheres[2].mPosition = mModel.GetNodeMatrix("spine1")->GetTranslation() + mUnk5A4;
    mDamageSpheres[2].mPosition += offset;
}

void Em206EggMonster::fn_802C5F5C() {
    if (GameTask::instance_->GetLocalFlag(0xFF) == 0 && mUnk15B0 == 0) {
        GameTask* game = GameTask::instance_;
        atn::Sphere target;
        target.mCenter = mDamageSpheres[1].mPosition;
        target.mRadius = mDamageSpheres[1].mRadius;
        ColliLineQuery line;
        if (game->mCamera.mMode == game->mCamera.mPrevMode &&
            (game->mCamera.mMode == 3 || game->mCamera.mMode == 1 || game->mCamera.mMode == 4)) {
            line.mStart = game->mCamera.mCamera.GetPosition();
            line.mEnd = game->mCamera.mCamera.GetTarget();
            line.mEnd -= line.mStart;
            line.mEnd.fn_800F7FF0();
            line.mEnd *= 800.0f;
            line.mEnd += line.mStart;
            atn::Sphere sphere = target;
            sphere.mRadius *= 1.4f;
            float distance = GetDistance(sphere.mCenter, game->mCamera.mCamera.GetPosition());
            atn::Vector3 corner0(-target.mRadius, -target.mRadius, 0.0f);
            atn::Vector3 corner1(target.mRadius, target.mRadius, 0.0f);
            atn::Matrix3x4 matrix = game->mCamera.mCamera.mInverseViewMtx;
            matrix.m[0][3] = 0.0f;
            matrix.m[1][3] = 0.0f;
            matrix.m[2][3] = 0.0f;
            Transform(matrix, corner0);
            Transform(matrix, corner1);
            atn::Vector3 screen0 = target.mCenter + corner0;
            screen0 = atn::RenderManager::instance_->GetScreenPosition(screen0);
            atn::Vector3 screen1 = target.mCenter + corner1;
            screen1 = atn::RenderManager::instance_->GetScreenPosition(screen1);
            atn::Vector2 center((screen0.x + screen1.x) * 0.5f, (screen0.y + screen1.y) * 0.5f);
            atn::Vector2 size((float)__fabs(screen0.x - screen1.x) * 0.5f, (float)__fabs(screen0.y - screen1.y) * 0.5f);
            bool isLockOn = false;
            if (fn_80051B70(&line.mStart, &sphere) && fn_803ABE54(line.mStart, sphere.mCenter, sphere.mRadius)) {
                isLockOn = true;
                fn_803E6ADC(GameUI::instance_, target.mCenter + corner0, target.mCenter + corner1);
                GameTask::instance_->SetLocalFlag(0xFF, 1);
                mUnk15CC = 45;
                GameCamera* camera = &GameTask::GetInstance()->mCamera;
                atn::Vector3 position = mModel.GetNodeMatrix("neck")->GetTranslation();
                fn_8037F6D8(camera, position);
                atn::SE::Play("SE_UICOM_011", 1.0f, 0, -1);
            }
            if (!isLockOn && distance < 800.0f) {
                atn::Vector3 screen(center.x, center.y, screen0.z);
                fn_803E3050(GameUI::instance_, target.mCenter, screen, size, distance);
            }
        }
    }
    if (mUnk15CC >= 0) {
        mUnk15CC--;
        GameCamera* camera = &GameTask::GetInstance()->mCamera;
        if (mUnk15CC < 0) {
            camera->mUnk858 = 0;
            camera->mUnk838 = 0;
        } else {
            atn::Vector3 position = mModel.GetNodeMatrix("neck")->GetTranslation();
            fn_8037F724(camera, position);
        }
    }
}

int Em206EggMonster::vfunc59() {
    if (GameTask::instance_ != 0 && GameTask::instance_->GetLocalFlag(0xFF) == 0 && mUnk15B0 == 0) {
        return 1;
    }
    return 0;
}

void Em206EggMonster::fn_802C653C() {
    if (mUnk15C8 >= 3) {
        return;
    }
    atn::Vector3 position;
    atn::Vector3 offset(0.0f, 80.0f, 0.0f);
    const GameScene::Point* point = GameTask::instance_->FindPoint(sEnemyGroups[mUnk15C8].mEnemyId[0]);
    if (point != 0) {
        position = point->mPosition + offset;
        fn_802C6878(EnemyManager::instance_->FindByField58(sEnemyGroups[mUnk15C8].mEnemyId[0]), position);
    }
    point = GameTask::instance_->FindPoint(sEnemyGroups[mUnk15C8].mEnemyId[1]);
    if (point != 0) {
        position = point->mPosition + offset;
        fn_802C6878(EnemyManager::instance_->FindByField58(sEnemyGroups[mUnk15C8].mEnemyId[1]), position);
    }
    point = GameTask::instance_->FindPoint(sEnemyGroups[mUnk15C8].mEnemyId[2]);
    if (point != 0) {
        position = point->mPosition + offset;
        fn_802C6878(EnemyManager::instance_->FindByField58(sEnemyGroups[mUnk15C8].mEnemyId[2]), position);
    }
    TeamOrder order;
    order.mSide = 2;
    order.mTeamId = sEnemyGroups[mUnk15C8].mTeamId;
    order.mUnk10 = 4;
    order.mUnk18 = 1;
    order.mUnk14 = 0;
    fn_805B40F8(TeamAIManager::instance_, order);
    mUnk15C8++;
}

void Em206EggMonster::fn_802C6878(CharaTask* chara, const atn::Vector3& position) {
    if (chara != 0 && ((chara->mStatus.mUnk0C & 0x20) == 0x20 || chara->mAIData.mUnkC0 == 0)) {
        chara->mUnk12A6_80 = 0;
        chara->MeltTask();
        chara->fn_80176ACC();
        chara->SetTaskPause(0);
        if (chara->GetUnk12A4_02()) {
            chara->mUnk12A4_02 = 0;
        }
        chara->mStatus.fn_8012D8B8();
        chara->mActionMode = 0;
        chara->fn_8015495C(0, 1, 1, 1);
        chara->SetPosition(position);
        chara->SetRotation(atn::Vector3(0.0f, 0.0f, 0.0f));
        chara->mUnk574 = atn::Vector3(0.0f, -0.1f, 0.0f);
        chara->fn_80145334();
        chara->mAIData.mUnkC0 = 1;
        chara->StartDropDown(lbl_807C7030);
    }
}

bool Em206EggMonster::fn_802C69BC() {
    if (mDebugDisp != 0) {
        atn::Vector3 points[4];
        points[0].Set(mUnk15D0.x, -90.0f, mUnk15D0.y);
        points[1].Set(mUnk15D8.x, -90.0f, mUnk15D8.y);
        points[2].Set(mUnk15E0.x, -90.0f, mUnk15E0.y);
        points[3].Set(mUnk15E8.x, -90.0f, mUnk15E8.y);
        atn::Color yellow(255.0f, 255.0f, 0.0f, 255.0f);
        atn::DrawHelper::instance_->DrawLine(points[0], points[1], 1000.0f, yellow.ToArgb());
        atn::Color magenta(255.0f, 0.0f, 255.0f, 255.0f);
        atn::DrawHelper::instance_->DrawLine(points[2], points[3], 1000.0f, magenta.ToArgb());
    }
    atn::Vector2 position(mPosition.x, mPosition.z);
    if (GetSide(mUnk15D0, mUnk15D8, position) * GetSide(mUnk15D0, mUnk15D8, mUnk14BC) < 0.0f &&
        GetSide(mUnk15E0, mUnk15E8, position) * GetSide(mUnk15E0, mUnk15E8, mUnk14BC) > 0.0f) {
        return true;
    }
    return false;
}

void Em206EggMonster::fn_802C6DF4() {
    if (mUnk14D0 == 0) {
        return;
    }
    mUnk14D8--;
    if (mUnk14D8 < 0) {
        atn::Vector3 position = mUnk14F4.GetTranslation();
        if (mUnk1524 != 0) {
            position = mUnk1524->mPosition;
            atn::Vector3 front(0.0f, 0.0f, 1.0f);
            Transform(atn::RotMatrix('y', mUnk1524->mRotation.y), front);
            position += front;
        }
        const db::Skill* skill = mUnk1700 != 0 ? db::GetSkill(0x583) : db::GetSkill(0x579);
        BattleTask::instance_->Explode(this, skill, 2000, position, lbl_807C7030, 0.0f, 0, 30, -1, -1, 1.0f);
        atn::SE::Play("SE_EM206_035", 1.0f, 0, -1);
        GameTask::instance_->SetShake(10, 1.5f, 1.5f);
        mUnk14D0 = 0;
        atn::EffectManager::instance_->GroupClear(this, 101, 1);
        mUnk14D4 = 0;
    } else if (mUnk14D4 != 0) {
        if (mUnk1524 != 0) {
            atn::SetIdentity(mUnk14F4);
            RotateY(mUnk14F4, M_PI);
            Scale(mUnk14F4, sWebScale);
            SetTranslation(mUnk14F4, atn::Vector3(3.0f, 0.0f, 0.0f));
            atn::Matrix3x4 matrix = *mUnk1524->mModel.GetNodeMatrix("spine");
            PSMTXConcat(matrix.m, mUnk14F4.m, mUnk14F4.m);
        } else {
            atn::Vector3 rotation = GetDirectionRotation(mUnk14DC);
            atn::SetIdentity(mUnk14F4);
            Scale(mUnk14F4, sWebScale);
            SetTranslation(mUnk14F4, atn::Vector3(3.0f, 0.0f, 0.0f));
            atn::Matrix3x4 matrix;
            atn::SetIdentity(matrix);
            Rotate(matrix, rotation);
            SetTranslation(matrix, mUnk14E8);
            PSMTXConcat(matrix.m, mUnk14F4.m, mUnk14F4.m);
        }
    } else {
        atn::Vector3 start = mUnk14F4.GetTranslation();
        atn::Vector3 end = start + mUnk14DC;
        atn::ColliEntry entry;
        if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 6, &mColliCapsule, 0)) {
            CharaTask* chara = 0;
            if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) == 2) {
                chara = static_cast<CharaTask*>(entry.mOwner->GetOwner());
            }
            if (chara == this) {
                SetTranslation(mUnk14F4, end);
            } else if (chara != 0) {
                atn::Vector3 direction = mUnk14DC;
                direction.fn_800F7FF0();
                direction *= 2.0f;
                mUnk14D4 = 1;
                mUnk14D8 = 60;
                mUnk1524 = static_cast<CharaTask*>(entry.mOwner->GetOwner());
                atn::SE::Play("SE_SP015_001", entry.mPosition, 1.0f, 0, -1);
                if (chara->mCtrlMode != 5) {
                    const db::Skill* skill = mUnk1700 != 0 ? db::GetSkill(0x583) : db::GetSkill(0x579);
                    fn_800FDB20(BattleTask::instance_, this, mUnk1524, 0, skill, 10000, 0.0f, mUnk14F4.GetTranslation(),
                                mUnk14DC, 30);
                    if ((mUnk1524->mStatus.mUnk0C & 0x20) != 0x20) {
                        mUnk1524->fn_8015E4B0(direction, 0x33);
                    }
                }
            } else {
                mUnk14D4 = 1;
                mUnk14D8 = 10;
                mUnk1524 = 0;
                mUnk14E8 = entry.mPosition;
                atn::Vector3 rotation = GetDirectionRotation(-mUnk14DC);
                fn_80101434(BattleTask::instance_, entry.mPosition, rotation, 1, 2);
            }
        } else {
            SetTranslation(mUnk14F4, end);
        }
    }
}

bool Em206EggMonster::vfunc55() {
    if (mActionMode == 3 && 80.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 105.0f) {
        return true;
    }
    return false;
}

float Em206EggMonster::GetConditionEffScale() const {
    return 4.0f;
}

Em206EggMonster::~Em206EggMonster() {}
