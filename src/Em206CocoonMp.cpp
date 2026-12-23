#include "Em206CocoonMp.h"

#include <float.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "GameBgm.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "MP/Manager2.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "boost/tokenizer.h"
#include "chr/ControlBase.h"
#include "chr/ControlExtern.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"
#include "std/vector.h"

extern const atn::Vector3 lbl_807C6B90;

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_8003EA3C(AttackInfo::Unk64* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target, int a,
                 const atn::Vector3& b, int c, int d);  // applies the damage of a skill
int fn_8004D388(atn::ColliList* list, atn::ColliEntry* result, const atn::Vector3* start, const atn::Vector3* move,
                float radius, unsigned int mask, const atn::ColliBase* ignore, int flag);
void fn_80063D3C(atn::DrawHelper* helper, const atn::Vector3& position, float radius, unsigned int color, float a);
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
void fn_80094958(atn::ModelBase* model, const char* material, const atn::Color* a, const atn::Color* b,
                 const atn::Color* c);  // colours of a material
float fn_8012DB04(const CharaStatus* status);  // speed of the motions
void fn_8037D4C0(GameBgm* bgm, int number, int frames, int a, int b, float volume);
void fn_804DA490(MP::Manager2* manager, int a);
}

// Nodes and radius of one damage sphere. The names are descriptive.
struct DamageSphereNode {
    const char* mStart;
    const char* mEnd;
    const char* mMaterial;
    int mUnk0C;
    int mUnk10;
    float mRadius;
    int mUnk18;
};

static const DamageSphereNode sDamageSphereNodes[3] = {
    {"reference", "", "", -1, -1, 17.5f, 0},
    {"head", "", "em206_body_l", 100, 200, 8.4f, 1000},
    {"spine1", "", "", -1, -1, 21.0f, 1000},
};

// Nodes and radius of one capsule. The names are descriptive.
struct CapsuleNode {
    const char* mStart;
    const char* mEnd;
    float mRadius;
};

static const CapsuleNode sCapsuleNodes[11] = {
    {"neck", "ef_eye", 5.6f},
    {"spine", "neck", 14.0f},
    {"rightleg", "rightfoot", 7.0f},
    {"rightupleg", "rightleg", 7.0f},
    {"leftleg", "leftfoot", 7.0f},
    {"leftupleg", "leftleg", 7.0f},
    {"righthand", "rightmiddle3", 7.0f},
    {"rightarm", "righthand", 7.0f},
    {"lefthand", "leftmiddle1", 7.0f},
    {"leftarm", "lefthand", 7.0f},
    {"tail1", "tail3", 10.5f},
};

// The next functions are inlined; their names are descriptive.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation = direction;
    atn::DirectionToRotation(rotation);
    return rotation;
}

static inline void Transform(const atn::Matrix3x4& matrix, atn::Vector3& v) {
    PSMTXMultVec(matrix.m, (const Vec*)&v, (Vec*)&v);
}

static inline atn::Vector3 GetFront(const atn::Vector3& rotation) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    Transform(atn::RotMatrix('y', rotation.y), front);
    return front;
}

void Em206CocoonMp::ResetAction(int action) {
    mUnk14DC = 0;
    mUnk14E0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = action;
}

void Em206CocoonMp::EndAction() {
    ResetAction(0);
    SetControlMode(3);
}

void Em206CocoonMp::StartDead() {
    ResetAction(2);
    SetControlMode(6);
    mUnk560 = 0x17;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 0.5f);
    mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.025f, 1);
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk191C, &mModel, 1.0f);
    mUnk574 = lbl_807C7030;
    GameTask::instance_->SetLocalFlag(0x65, 1);
    BattleTask* battle = BattleTask::GetInstance();
    battle->Explode(PlayerManager::instance_->GetHead(), db::GetSkill(0x5C3), battle->GetHitId(), mPosition, mRotation,
                    0.0f, 0, 30, -1, -1, 1.0f);
    mUnk1914 = 1;
}

void Em206CocoonMp::StartAction6() {
    ResetAction(6);
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x33, 1.0f, 0, 1, 0.025f, 1);
}

void Em206CocoonMp::StartAction7() {
    ResetAction(7);
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x33, 0.0f, 0, 1, 0.025f, 1);
}

void Em206CocoonMp::StartAction8(atn::Vector3 direction) {
    ResetAction(8);
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x156, 0.0f, 0, 1, 0.025f, 1);
    mUnk152C = direction;
}

void Em206CocoonMp::StartAction9(atn::Vector3 direction) {
    ResetAction(9);
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x14D, 0.0f, 0, 1, 0.025f, 1);
    mUnk152C = direction;
}

void Em206CocoonMp::StartThrow() {
    ResetAction(10);
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x13F, 0.0f, 0, 1, 0.025f, 1);
}

void Em206CocoonMp::StartCall() {
    ResetAction(11);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x145, 0.0f, 0, 0, 0.025f, 1);
}

void Em206CocoonMp::ApplyRage() {
    AttackInfo::Unk64 damage;
    fn_8003EA3C(&damage, db::GetSkill(0x5C2), this, this, 0, lbl_807C6B90, 0, 0);
}

void Em206CocoonMp::StartRage() {
    ResetAction(18);
    mUnk1908 = 1;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 0x142, 0.0f, 0, 0, 0.025f, 1);
    ApplyRage();
    if (lbl_8087F610 != 0) {
        fn_804DA490(lbl_8087F610, 5);
    }
    if (GameBgm::instance_ != 0) {
        fn_8037D4C0(GameBgm::instance_, 0x8B8, 15, 1, 0, 1.0f);
    }
}

void Em206CocoonMp::StartRoll() {
    ResetAction(12);
    mUnk14F0 = 1;
    mUnk14F4 = 0;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x165, 0.0f, 0, 0, 0.025f, 1);
    mModel.SetMotionSpeed(0, -2.0f);
    mModel.mMotionSets[0].mFrame = mModel.GetMotionEndFrame(0);
    if (lbl_8087F610 != 0) {
        fn_804DA490(lbl_8087F610, 2);
    }
}

void Em206CocoonMp::StartDash() {
    ResetAction(13);
    mUnk1504 = 0;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x167, 0.0f, 1, 0, 0.025f, 1);
    mModel.SetMotionSpeed(0, 1.8f);
    CharaTask* target = mAIData.mTarget;
    mUnk14F8 = target->mPosition - mPosition;
    mUnk14F8.y = 0.0f;
    if (mUnk14F8.GetSquareLength() > 0.0001f) {
        mUnk14F8.fn_800F7FF0();
    } else {
        mUnk14F8.Set(0.0f, 0.0f, 1.0f);
    }
    mRotation = GetRotation(mUnk14F8);
}

void Em206CocoonMp::StartTurn() {
    ResetAction(14);
    mUnk1504 = 0;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x166, 0.0f, 1, 0, 0.025f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
}

void Em206CocoonMp::StartDown() {
    ResetAction(15);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x16A, 0.0f, 0, 0, 0.025f, 1);
    mModel.SetMotionSpeed(0, 0.1f);
    BattleTask::GetInstance()->fn_80108F38(vfunc41(), 0x4000);
}

void Em206CocoonMp::StartJump() {
    ResetAction(16);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x168, 0.0f, 0, 0, 0.025f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
    mUnk1508 = mPosition;
    mUnk1514 = GameTask::instance_->GetScene()->FindPoint(500)->mPosition;
}

void Em206CocoonMp::StartRollEnd() {
    ResetAction(17);
    mUnk14F0 = 0;
    mUnk14F4 = 0;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 0x165, 0.0f, 0, 0, 0.025f, 1);
    mModel.SetMotionSpeed(0, 1.0f);
    if (lbl_8087F610 != 0) {
        fn_804DA490(lbl_8087F610, 2);
    }
}

Em206CocoonMp::Em206CocoonMp(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14DC(0), mUnk14E0(0), mUnk14E4(0), mUnk14EC(0), mUnk14F0(0), mUnk14F4(0),
      mUnk1520(0), mUnk1524(0), mUnk1528(5), mUnk1900(0), mUnk1904(900), mUnk1908(0), mUnk190C(1.0f), mUnk1910(18000),
      mUnk1914(0), mUnk1918(0), mDebugDisp(0), mUnk1930(40.0f) {
    mUnk12A5_40 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_last_cocoon.csv");
    Event::String text(point->mUserData);
    Tokenizer tokens(text, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp((*it).c_str(), "db_name=", 8) == 0) {
            name = (*it).c_str() + 8;
        }
    }
    Event::String fileName(fn_8006AFF8(path, name));
    mUnk191C.LoadRequest("/effect/ef_uc015.efp");
    mUnk14D4.VFunc01(fileName.c_str());
    mUnk14A8_80 = 1;
}

bool Em206CocoonMp::Query() {
    if (!fn_8013655C() && !mUnk14D4.IsLoading() && !mUnk191C.IsLoading()) {
        mStatus.mUnk18 |= 0xC1D1;
        mStatus.mUnk18 |= 0x1010000;
        mStatus.mUnk18 |= 0x208;
        mStatus.mUnk18 |= 0x2800000;
        mStatus.mUnk18 |= 0x4;
        atn::MindowsFolder* folder = mUnk1928.CreateFolder("Em206CocoonMp");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        mUnk56C = 0.05f;
        mUnk5B0 = 17.5f;
        mUnk5B4 = 84.0f;
        for (int i = 0; i < 11; i++) {
            mUnk1538[i].SetFlags(3);
            mUnk1538[i].SetOwner(this);
            mUnk1538[i].ClearFlags(0x80000000);
        }
        UpdateCollision();
        return true;
    }
    return false;
}

void Em206CocoonMp::LoopExecute() {
    if (mUnk1520 != mUnk1524) {
        GameTask::instance_->SetLocalFlag(10, 1);
        mUnk1524 = mUnk1520;
    }
    if (!mUnk12A7_04 || !IsUnkD()) {
        if (mUnk1904 > 0) {
            mUnk1904--;
        }
        if (IsUnkD() && mActionMode != 0 && !vfunc60()) {
            SetActionMode(0);
        }
        mUnk14F4++;
        mUnk1910--;
        vfunc63();
    }
    fn_8014C540();
    fn_80145334();
    fn_802BDA04();
}

void Em206CocoonMp::Damaged(AttackInfo& info, int a) {
    info.mUnk10 *= 0.0f;
    if (!mStatus.fn_80267B30() && (info.mSkill->mUnk90 & 0x80000) != 0x80000) {
        info.mUnk0C |= 8;
    }
    if (info.mUnk40 == 1) {
        if (info.mUnk44 == 0) {
            info.mUnk40 = 0;
        } else {
            info.mUnk0C |= 0x80000000;
            info.mUnk0C &= ~8;
        }
    }
    if (mUnk14F0 != 0 && mActionMode == 15) {
        info.mUnk0C &= ~8;
    }
    fn_80151448(info);
    if (!mUnk12A7_04) {
        DamagedSub(info);
    } else {
        vfunc68(info);
    }
}

void Em206CocoonMp::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        if (mUnk1914 == 0) {
            StartDead();
        }
    } else if (mUnk14F0 != 0 && (mActionMode == 13 || mActionMode == 14) && (info.mSkill->mUnk90 & 0x4000u) == 0x4000) {
        StartDown();
    }
}

atn::Vector3 Em206CocoonMp::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mPosition;
    } else if (mUnk1900 != 0) {
        position = mDamageSpheres[1].mPosition;
    }
    return position;
}

void Em206CocoonMp::vfunc61() {
    EndAction();
}

void Em206CocoonMp::SetActionMode(int mode) {
    if (mAIData.mTarget == 0) {
        return;
    }
    atn::Vector3 target = mAIData.mTarget->mPosition;
    atn::Vector3 direction = target - mPosition;
    direction.fn_800F7FF0();
    switch (mActionMode) {
    case 6:
        StartAction6();
        break;
    case 7:
        StartAction7();
        break;
    case 8:
        StartAction8(direction);
        break;
    case 9:
        StartAction9(direction);
        break;
    case 10:
        StartThrow();
        break;
    case 11:
        StartCall();
        break;
    case 2:
        StartDead();
        break;
    default:
        EndAction();
        if (mCtrlMode != 6) {
            fn_802BD480();
        }
        break;
    }
}

void Em206CocoonMp::vfunc63() {
    mUnk14E0++;
    if (mAIData.mTarget == 0) {
        mAIData.mTarget = PlayerManager::GetInstance()->GetHead();
    }
    if (mAIData.mUnkC0 == 0 || mAIData.mTarget == 0) {
        if (mActionMode == 2) {
            vfunc57();
        } else {
            SetControlMode(3);
        }
        return;
    }
    if (mAIData.mTarget != 0) {
        switch (mActionMode) {
        case 6:
            fn_802BE0FC();
            break;
        case 8:
            fn_802BE180();
            break;
        case 9:
            fn_802BE2A0();
            break;
        case 10:
            fn_802BE7EC();
            break;
        case 11:
            fn_802BE9C8();
            break;
        case 12:
            fn_802BEAEC();
            break;
        case 13:
            fn_802BEE44();
            break;
        case 14:
            fn_802BF5C0();
            break;
        case 15:
            fn_802C0058();
            break;
        case 16:
            fn_802C0458();
            break;
        case 17:
            fn_802C06B4();
            break;
        case 18:
            fn_802C0738();
            break;
        case 2:
            vfunc57();
            break;
        case 0:
        default:
            fn_802BDFA0();
            if (mCtrlMode != 6) {
                fn_802BD480();
            }
            break;
        }
    }
    if (mActionMode == 13 || mActionMode == 14) {
        mUnk1918++;
        if (mUnk1918 > 120) {
            mUnk1918 = 0;
            BattleTask::HateStruct* hate = BattleTask::GetInstance()->GetHateStruct(this);
            std::vector<CharaTask*> targets;
            for (CharaTask* chara = PlayerManager::GetInstance()->GetHead(); chara != 0;
                 chara = static_cast<PlayerTask*>(chara)->GetNext()) {
                if (chara != mAIData.mTarget) {
                    targets.push_back(chara);
                }
                hate->mUnk128[hate->fn_80108378(chara)] = 0.2f;
            }
            for (CharaTask* chara = EnemyManager::GetInstance()->GetHead(); chara != 0;
                 chara = static_cast<EnemyTask*>(chara)->GetNext()) {
                if (!chara->IsUnkG()) {
                    if (chara != mAIData.mTarget) {
                        targets.push_back(chara);
                    }
                    hate->mUnk128[hate->fn_80108378(chara)] = 0.2f;
                }
            }
            if (!targets.empty()) {
                int index = hate->fn_80108378(targets[rand() % targets.size()]);
                hate->mUnk128[index] = 1.0f;
            }
        }
    } else {
        mUnk1918 = 0;
        BattleTask::HateStruct* hate = BattleTask::GetInstance()->GetHateStruct(this);
        for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
            hate->mUnk128[hate->fn_80108378(player)] = 1.0f;
        }
        for (EnemyTask* enemy = EnemyManager::GetInstance()->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if (!enemy->IsUnkG()) {
                hate->mUnk128[hate->fn_80108378(enemy)] = 1.0f;
            }
        }
    }
}

void Em206CocoonMp::vfunc64() {}

void Em206CocoonMp::InitDamageSphere() {
    DamageSphere sphere;
    for (int i = 0; i < 3; i++) {
        const atn::Matrix3x4* start = mModel.GetNodeMatrix(sDamageSphereNodes[i].mStart);
        const atn::Matrix3x4* end = mModel.GetNodeMatrix(sDamageSphereNodes[i].mEnd);
        if (start != 0) {
            if (end != 0) {
                sphere.mPosition = atn::Lerp(start->GetTranslation(), end->GetTranslation(), 0.6f);
            } else {
                sphere.mPosition = start->GetTranslation();
            }
            sphere.mRadius = sDamageSphereNodes[i].mRadius;
            mDamageSpheres.push_back(sphere);
        }
    }
    mUnk12A8_20 = 0;
}

void Em206CocoonMp::UpdateDamageSphere() {
    if (mDamageSpheres.empty()) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        if (i == 0) {
            mDamageSpheres[i].mPosition = mPosition - GetFront(mRotation) * 3.0f;
            mDamageSpheres[i].mPosition.y += 0.5f * sDamageSphereNodes[i].mRadius;
        } else {
            const atn::Matrix3x4* start = mModel.GetNodeMatrix(sDamageSphereNodes[i].mStart);
            const atn::Matrix3x4* end = mModel.GetNodeMatrix(sDamageSphereNodes[i].mEnd);
            if (start != 0) {
                if (end != 0) {
                    mDamageSpheres[i].mPosition = atn::Lerp(start->GetTranslation(), end->GetTranslation(), 0.6f);
                } else {
                    mDamageSpheres[i].mPosition = start->GetTranslation();
                }
            }
        }
    }
}

void Em206CocoonMp::fn_802BC4EC(float power, const atn::Vector3& rotation, float speed) {
    atn::Vector3 position = mPosition;
    atn::Vector3 newRotation = mRotation;
    mUnk14E8 = 0;
    float turn = atn::NormalizeAngle(rotation.y - newRotation.y);
    float time = atn::RenderConfig::instance_->mFrameStep;
    float turnRate = mUnk56C;
    float angleRate = 0.75f;
    angleRate *= (float)__fabs(turn / (float)M_PI);
    turnRate *= 1.0f + angleRate;
    turn *= turnRate;
    float newAngle = newRotation.y + turn;
    if (turn < (float)M_PI / 180.0f * 2.0f) {
        mUnk14E8 = 1;
    }
    newRotation.y = newAngle;
    atn::Vector3 move(0.0f, 0.0f, 1.0f);
    Transform(atn::RotMatrix('y', newRotation.y), move);
    if (power > 1.0f / 3.0f) {
        move *= 1.0f / 3.0f * speed;
        mUnk14E8 = 1;
    } else {
        move *= 0.0f;
    }
    if (mActionMode != 6 && mActionMode != 9 && mActionMode != 7) {
        ControlMotion();
    }
    move.y += 2.0f * (time * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030)));
    move.x += mUnk6B8.x * MIN(1.0f, time);
    move.z += mUnk6B8.z * MIN(1.0f, time);
    move.y += mUnk6B8.y;
    mUnk6B8 -= atn::Vector3(mUnk6B8.x * MIN(1.0f, (1.0f - 0.8f) * time), mUnk6B8.y * MIN(1.0f, (1.0f - 0.8f) * time),
                            mUnk6B8.z * MIN(1.0f, (1.0f - 0.8f) * time));
    mUnk6B8.y = 0.0f;
    if (mUnk6B8.fn_8000D3A4() < 0.1f) {
        mUnk6B8.Set(0.0f, 0.0f, 0.0f);
    }
    if (move.y < -12.0f) {
        move.y = -12.0f;
    }
    atn::ColliEntry entry;
    atn::Vector3 oldPosition = position;
    atn::Sphere shape;
    shape.mCenter = mUnk614;
    shape.mRadius = mUnk620;
    unsigned int mask = 0x80000000;
    mask |= fn_80179D44();
    fn_8004D388(lbl_8087EE98, &entry, &shape.mCenter, &move, shape.mRadius, mask, &mColliCapsule,
                0);
    position = entry.mPosition;
    position -= mUnk5A4;
    position.y -= shape.mRadius;
    mUnk634 = entry.mTransform != 0 ? entry.mTransform->mField00 : -1;
    atn::Vector3 moved = move + (position - oldPosition);
    float angle = 0.0f;
    if (moved.GetSquareLength() > 0.001f && power > 0.001f) {
        angle = atn::NormalizeAngle(GetRotation(moved.GetNormalize()).y - mRotation.y);
    }
    angle *= 2.0f;
    mUnk584 = MAX(MIN(mUnk584 - 0.5f * angle, (float)M_PI / 3.0f), -(float)M_PI / 3.0f);
    mPosition = position;
    mRotation = newRotation;
    mUnk584 *= 0.9f;
    mRotation.x = atn::NormalizeAngle(mRotation.x);
    mRotation.y = atn::NormalizeAngle(mRotation.y);
    mRotation.z = atn::NormalizeAngle(mRotation.z);
    mUnk574 = atn::Vector3(0.0f, 0.0f, 0.0f);
    mUnk630 = 0;
    mUnk610 = 0;
}

void Em206CocoonMp::ControlMotion() {
    if (mCtrlMode == 6 && mControl && !mControl->VFunc13()) {
        return;
    }
    if (mUnk14E8 != 0) {
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.5f);
        mModel.SetMotion(0, 0x14, 0.0f, 1, 0, 0.025f, 1);
    } else {
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.5f);
        mModel.SetMotion(0, 2, 0.0f, 1, 0, 0.025f, 1);
    }
}

void Em206CocoonMp::UpdateCollision() {
    int attribute = mUnk14F0 != 0 ? 0xE0 : 0;
    float radius = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += radius;
    mUnk620 = radius;
    atn::Vector3 start = mUnk614;
    atn::Vector3 end = start;
    end.y += 15.0f;
    mColliCapsule.Set(start, end, radius);
    if (mActionMode == 10) {
        attribute |= 4;
    }
    mColliCapsule.SetAttribute(attribute);
    for (int i = 0; i < 11; i++) {
        float capsuleRadius = sCapsuleNodes[i].mRadius;
        start = mModel.GetNodeMatrix(sCapsuleNodes[i].mStart)->GetTranslation();
        end = mModel.GetNodeMatrix(sCapsuleNodes[i].mEnd)->GetTranslation();
        mUnk1538[i].Set(start, end, capsuleRadius);
        mUnk1538[i].SetAttribute(attribute);
    }
    mUnk148C = mModel.GetNodeMatrix("head")->GetTranslation();
    mUnk1498 = 13.0f;
}

void Em206CocoonMp::fn_802BD118() {
    float power = 0.0f;
    float speed = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (!mStatus.fn_80316F74()) {
        speed *= 2.0f;
    }
    if (mCtrlMode == 7) {
        CharaTask* target = mAIData.mTarget;
        atn::Vector3 direction = (target->mPosition - mPosition).GetNormalize();
        if ((mAIData.mTarget->mPosition - mPosition).fn_8000D3A4() < 50.0f) {
            power = 0.0f;
        } else {
            power = direction.fn_8000D3A4();
        }
        rotation = GetRotation(direction);
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_802BC4EC(power, rotation, mMoveSpeed * speed);
}

void Em206CocoonMp::fn_802BD480() {
    if (mAIData.mTarget == 0) {
        return;
    }
    if (mUnk1904 == 0) {
        StartCall();
        return;
    }
    int time = !mStatus.fn_80316F74() ? 60 : 120;
    if (mUnk14E0 <= time) {
        return;
    }
    if (mUnk1908 == 0 && (mStatus.GetHPRate() < 0.4f || mUnk1910 <= 0)) {
        StartRage();
    } else if (mUnk14F4 > 1800) {
        StartRoll();
    } else if (mUnk1528 >= 5 || mUnk14E0 > time * 2) {
        StartThrow();
        mUnk1528 = 0;
    } else {
        atn::Vector3 target = mAIData.mTarget->mPosition;
        atn::Vector3 direction = target - mPosition;
        float distance = direction.fn_8000D3A4();
        direction.fn_800F7FF0();
        // The angle is not converted to radians.
        if (GetFront(mRotation).fn_801A03E8(direction) >= (float)cos(60.0)) {
            if (distance < 50.0f) {
                StartAction8(direction);
                mUnk1528++;
            } else if (distance < 100.0f) {
                StartAction9(direction);
                mUnk1528++;
            }
        }
    }
}

void Em206CocoonMp::fn_802BDA04() {
    float body;
    float rightArm;
    float leftArm;
    leftArm = rightArm = body = 0.6f * MIN(1.0f, 0.5f * sinf((float)M_PI / 180.0f * (4.0f * mUnk14EC)) + 0.5f) + 0.2f;
    switch (mActionMode) {
    case 8:
        if (mModel.GetMotionFrame(0) < 20.0f) {
            float rate = 1.0f - mModel.GetMotionFrame(0) / 20.0f;
            body *= rate;
            rightArm *= rate;
            leftArm *= rate;
        } else if (mModel.GetMotionFrame(0) < 86.0f) {
            if (mModel.GetMotionFrame(0) < 71.0f) {
                rightArm = MIN(1.0f, MAX(0.0f, (mModel.GetMotionFrame(0) - 30.0f) / 20.0f));
            } else {
                rightArm = MIN(1.0f, MAX(0.0f, 1.0f - (mModel.GetMotionFrame(0) - 71.0f) / 15.0f));
            }
            body = rightArm;
            leftArm = 0.0f;
            mUnk14EC = 67;
        } else {
            float rate = MIN(1.0f, (mModel.GetMotionFrame(0) - 76.0f) / 30.0f);
            body *= rate;
            rightArm *= rate;
            leftArm *= rate;
            mUnk14EC = 67;
        }
        break;
    case 9:
        if (mModel.GetMotionFrame(0) < 20.0f) {
            float rate = 1.0f - mModel.GetMotionFrame(0) / 20.0f;
            body *= rate;
            rightArm *= rate;
            leftArm *= rate;
        } else if (mModel.GetMotionFrame(0) < 65.0f) {
            if (mModel.GetMotionFrame(0) < 50.0f) {
                rightArm = MIN(1.0f, MAX(0.0f, (mModel.GetMotionFrame(0) - 20.0f) / 20.0f));
            } else {
                rightArm = MIN(1.0f, MAX(0.0f, 1.0f - (mModel.GetMotionFrame(0) - 50.0f) / 15.0f));
            }
            body = rightArm;
            leftArm = rightArm;
            mUnk14EC = 67;
        } else {
            float rate = MIN(1.0f, (mModel.GetMotionFrame(0) - 65.0f) / 15.0f);
            body *= rate;
            rightArm *= rate;
            leftArm *= rate;
            mUnk14EC = 67;
        }
        break;
    case 6:
    case 7:
        leftArm = rightArm = body =
            0.6f * MIN(1.0f, 0.5f * sinf((float)M_PI / 180.0f * (16.0f * mUnk14EC)) + 0.5f) + 0.2f;
        break;
    }
    atn::Color bodyColor(body, body, body, 1.0f);
    atn::Color rightArmColor(rightArm, rightArm, rightArm, 1.0f);
    atn::Color leftArmColor(leftArm, leftArm, leftArm, 1.0f);
    if (mUnk1908 != 0) {
        mUnk190C = MAX(mUnk190C - 0.01f, 0.2f);
        bodyColor.Set(body, body * mUnk190C, body * mUnk190C, 1.0f);
        rightArmColor.Set(rightArm, rightArm * mUnk190C, rightArm * mUnk190C, 1.0f);
        leftArmColor.Set(leftArm, leftArm * mUnk190C, leftArm * mUnk190C, 1.0f);
    }
    atn::Color white(1.0f, 1.0f, 1.0f, 1.0f);
    fn_80094958(&mModel, "em206_body_l", &bodyColor, &white, &white);
    fn_80094958(&mModel, "em206_tail_l", &bodyColor, &white, &white);
    fn_80094958(&mModel, "em206_rarm_l", &rightArmColor, &white, &white);
    fn_80094958(&mModel, "em206_larm_l", &leftArmColor, &white, &white);
    mUnk14EC++;
}

void Em206CocoonMp::SetEnableExtraColli(int enable) {
    for (int i = 0; i < 11; i++) {
        if (enable != 0) {
            mUnk1538[i].SetFlags(1);
        } else {
            mUnk1538[i].ClearFlags(1);
        }
    }
}

void Em206CocoonMp::fn_802BDFA0() {
    if (mCtrlMode != 6) {
        SetControlMode(3);
        fn_80170A20(mAIData.mTarget, -1.0f, 0);
    }
    fn_802BD118();
}

void Em206CocoonMp::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        for (int i = 0; i < 11; i++) {
            mUnk1538[i].ClearFlags(1);
        }
        mUnk12A6_80 = 1;
        fn_801765D8();
    }
}

void Em206CocoonMp::fn_802BE0FC() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    }
}

void Em206CocoonMp::fn_802BE180() {
    mModel.SetMotionSpeed(0, fn_8012DB04(&mStatus));
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    } else if (mModel.GetMotionFrame(0) >= 57.0f && mModel.GetMotionFrame(0) <= 65.0f) {
        const db::Skill* skill = db::GetSkill(0x5BF);
        fn_80144710();
        BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, -1);
        if (mDebugDisp != 0) {
            fn_80063D3C(atn::DrawHelper::instance_, mPosition, mStatus.mUnkE8.mUnk28 + skill->mUnk40, 0xFFFF0000, 0.0f);
        }
    }
}

void Em206CocoonMp::fn_802BE2A0() {
    mModel.SetMotionSpeed(0, fn_8012DB04(&mStatus));
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    }
    if (mModel.GetMotionFrame(0) >= 28.0f && mModel.GetMotionFrame(0) <= 58.0f) {
        float time = mModel.mMotionSets[0].mSpeed * atn::RenderConfig::instance_->mFrameStep;
        atn::Vector3 front(0.0f, 0.0f, 1.0f);
        Transform(atn::RotMatrix('y', mRotation.y), front);
        atn::Vector3 rotation = GetRotation(mUnk152C);
        float turn = time * (0.15f * (rotation.y - mRotation.y));
        mRotation.y = atn::NormalizeAngle(mRotation.y + turn);
        if (mModel.GetMotionFrame(0) >= 35.0f && mModel.GetMotionFrame(0) <= 46.0f) {
            const db::Skill* skill = db::GetSkill(0x5BE);
            fn_80144710();
            int hitId = mUnk590;
            BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
        }
        fn_802BC4EC(1.0f, GetRotation(front), 1.5f * (3.75f * time));
    }
}

void Em206CocoonMp::fn_802BE7EC() {
    if (mUnk14DC == 0) {
        if (mModel.GetMotionFrame(0) >= 104.0f) {
            mUnk14DC = 1;
            mUnk12CC = 0.4f;
            atn::Vector3 position = mModel.GetNodeMatrix("righthand")->GetTranslation();
            atn::Vector3 target = mAIData.mTarget->mModel.GetNodeMatrix("hips")->GetTranslation();
            atn::Vector3 direction = (target - position).GetNormalize();
            BattleTask::GetInstance()->Throw(this, db::GetSkill(0x5C5), position, direction, 0, 0, 0, 0.0f, 1.0f);
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    }
}

void Em206CocoonMp::fn_802BE9C8() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    }
    if (mModel.GetMotionFrame(0) >= 55.1f && mUnk1904 == 0) {
        if (GameTask::instance_->GetLocalFlag(150) == 0) {
            GameTask::instance_->SetLocalFlag(150, 1);
        }
        mUnk1520 = !mUnk1520;
        BattleTask::GetInstance()->Explode(this, db::GetSkill(0x57C), mUnk590, mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        mUnk1904 = 900;
    }
}

void Em206CocoonMp::fn_802BEAEC() {
    if (mModel.mMotionSets[0].mMotionNo == 0x169) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            StartDash();
        }
    } else if (mModel.GetMotionFrame(0) <= 2.0f) {
        mModel.SetMotion(0, 0x169, 0.0f, 0, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
    }
}

void Em206CocoonMp::fn_802BEE44() {
    atn::Vector3 dashRotation = GetRotation(mUnk14F8);
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    float time = atn::RenderConfig::instance_->mFrameStep * mModel.mUnk350;
    float speed = 2.0f * time;
    mUnk570 *= 0.85f;
    float rate = 1.0f;
    if (mUnk570 < 0.001f) {
        mUnk570 = 0.0f;
    }
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    if (rate > 0.4f) {
        rate = rate - 0.4f;
        rate /= 0.6f;
        rate *= speed;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
    } else {
        rate = 0.0f;
    }
    mUnk570 += 0.26f * rate - 0.125f * mUnk570;
    mUnk574.GetSquareLength();
    mUnk574.x -= mUnk574.x * MIN(1.0f, 0.7f * time);
    mUnk574.z -= mUnk574.z * MIN(1.0f, 0.7f * time);
    atn::Vector3 move;
    move.x = mUnk570 * sinf(rotation.y);
    move.y = 0.0f;
    move.z = mUnk570 * cosf(rotation.y);
    move.x *= MIN(1.0f, time);
    move.y *= MIN(1.0f, time);
    move.z *= MIN(1.0f, time);
    mUnk574.y += time * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
    if (mUnk574.y < 0.0f) {
        mUnk574.y = MIN(mUnk574.y, -0.4f);
    }
    move += mUnk574 * time;
    if (move.y < -6.0f) {
        move.y = -6.0f;
    }
    atn::ColliEntry entry;
    atn::Sphere shape = fn_80176548(position);
    unsigned int mask = 0x80000000;
    mask |= fn_80179D44();
    fn_8004D388(lbl_8087EE98, &entry, &shape.mCenter, &move, shape.mRadius, mask, &mColliCapsule,
                0);
    position = entry.mPosition;
    position -= mUnk5A4;
    position.y -= shape.mRadius;
    mUnk634 = entry.mTransform != 0 ? entry.mTransform->mField00 : -1;
    mPosition = position;
    mRotation = rotation;
    mUnk574 = move;
    atn::Vector3 oldPosition = mPosition;
    mPosition -= GetFront(mRotation) * 5.0f;
    int hitId = mUnk590;
    BattleTask::instance_->Attack(0, 0, this, db::GetSkill(0x5C0), hitId, 0.0f, 60, -1);
    mPosition = oldPosition;
    mUnk1504++;
    if (mUnk1504 > 60) {
        atn::Vector3 direction(mAIData.mTarget->mPosition.x - mPosition.x, 0.0f,
                               mAIData.mTarget->mPosition.z - mPosition.z);
        if (direction.GetSquareLength() < 0.0001f) {
            direction.Set(0.0f, 0.0f, 1.0f);
        } else {
            direction.fn_800F7FF0();
        }
        if (direction.fn_801A03E8(GetFront(mRotation)) < 0.70710677f || mUnk1504 > 180) {
            StartTurn();
        }
    }
}

void Em206CocoonMp::fn_802BF5C0() {
    atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
    direction.y = 0.0f;
    if (direction.GetSquareLength() < 0.0001f) {
        direction.Set(0.0f, 0.0f, 1.0f);
    } else {
        direction.fn_800F7FF0();
    }
    atn::Vector3 targetRotation = GetRotation(direction);
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    float rate = 1.0f;
    float speed = 0.01f;
    float angle = atn::NormalizeAngle(targetRotation.y - rotation.y);
    float time = atn::RenderConfig::instance_->mFrameStep * mModel.mUnk350;
    speed *= time;
    mUnk570 *= 0.0085f;
    float turnRate = 0.1f;
    float angleRate = 0.75f * (float)__fabs(angle / (float)M_PI);
    turnRate *= 1.0f + angleRate;
    float turn = angle * turnRate;
    rotation.y += turn;
    if (mUnk570 < 0.001f) {
        mUnk570 = 0.0f;
    }
    if (rate > 1.0f) {
        rate = 1.0f;
    }
    rate *= speed;
    float limit = 0.25f;
    if (mUnk570 < 0.5f) {
        limit = 0.0f;
    }
    float over = (float)__fabs(angle / (float)M_PI) - limit;
    if (over < 0.0f) {
        over = 0.0f;
    }
    over /= 1.0f - limit;
    rate *= 1.0f - 1.5f * over;
    if (rate < 0.0f) {
        rate = 0.0f;
    }
    mUnk570 += 0.26f * rate - 0.125f * mUnk570;
    mUnk574.GetSquareLength();
    mUnk574.x -= mUnk574.x * MIN(1.0f, 0.04f * time);
    mUnk574.z -= mUnk574.z * MIN(1.0f, 0.04f * time);
    atn::Vector3 move;
    move.x = mUnk570 * sinf(rotation.y);
    move.y = 0.0f;
    move.z = mUnk570 * cosf(rotation.y);
    move.x *= MIN(1.0f, time);
    move.y *= MIN(1.0f, time);
    move.z *= MIN(1.0f, time);
    mUnk574.y += time * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
    if (mUnk574.y < 0.0f) {
        mUnk574.y = MIN(mUnk574.y, -0.4f);
    }
    move += mUnk574 * time;
    if (move.y < -6.0f) {
        move.y = -6.0f;
    }
    atn::Vector3 oldPosition = position;
    atn::ColliEntry entry;
    atn::Sphere shape = fn_80176548(position);
    unsigned int mask = 0x80000000;
    mask |= fn_80179D44();
    fn_8004D388(lbl_8087EE98, &entry, &shape.mCenter, &move, shape.mRadius, mask, &mColliCapsule,
                0);
    position = entry.mPosition;
    position -= mUnk5A4;
    position.y -= shape.mRadius;
    mUnk634 = entry.mTransform != 0 ? entry.mTransform->mField00 : -1;
    mPosition = position;
    mRotation = rotation;
    mUnk574 = move;
    mUnk1504++;
    if (mUnk1504 > 30 && (direction.fn_801A03E8(GetFront(mRotation)) > 0.9659258f || mUnk1504 > 90)) {
        if (mUnk14F4 > 1200) {
            StartJump();
        } else {
            StartDash();
        }
    }
}

void Em206CocoonMp::fn_802C0058() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mStatus.ClearCondition(0x4000);
        fn_80107A68(BattleTask::instance_, &mModel);
        if (mUnk14F4 > 1200) {
            StartJump();
        } else {
            StartDash();
        }
    }
}

void Em206CocoonMp::fn_802C0458() {
    if (mModel.mMotionSets[0].mMotionNo == 0x168) {
        float rate = MIN(1.0f, mModel.GetMotionFrame(0) / 22.0f);
        mPosition = atn::Lerp(mUnk1508, mUnk1514, rate);
        mPosition.y += -160.0f * ((rate - 0.5f) * (rate - 0.5f)) + 40.0f;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.SetMotion(0, 0x169, 0.0f, 0, 0, 0.1f, 1);
        }
        if (mUnk14DC == 0 && mModel.GetMotionFrame(0) >= 21.0f) {
            BattleTask* battle = BattleTask::GetInstance();
            battle->Explode(this, db::GetSkill(0x5C1), battle->GetHitId(), mUnk1514, mRotation, 0.0f, 0, 30, -1, -1,
                            1.0f);
            mUnk14DC++;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartRollEnd();
    }
}

void Em206CocoonMp::fn_802C06B4() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    }
}

void Em206CocoonMp::fn_802C0738() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    }
}

void Em206CocoonMp::GetSyncState(SyncState* state) {
    CocoonSyncState* cocoonState = static_cast<CocoonSyncState*>(state);
    cocoonState->mActionMode = mActionMode;
    cocoonState->mActionState = mActionState;
    cocoonState->mUnk08 = mUnk1900;
    cocoonState->mUnk0A = mUnk1904;
    cocoonState->mUnk0C = mUnk14F0;
    cocoonState->mUnk0D = mUnk1908;
    cocoonState->mUnk0E = mUnk1520;
}

void Em206CocoonMp::SetSyncState(const SyncState* state) {
    const CocoonSyncState* cocoonState = static_cast<const CocoonSyncState*>(state);
    if (cocoonState->mActionMode == 2 && mUnk1914 == 0) {
        SetDead();
        StartDead();
        return;
    }
    if (lbl_8087F610 != 0) {
        if ((cocoonState->mActionMode == 12 && mActionMode != 12) ||
            (cocoonState->mActionMode == 17 && mActionMode != 17)) {
            fn_804DA490(lbl_8087F610, 2);
        }
        if (cocoonState->mUnk0D != 0 && mUnk1908 == 0) {
            fn_804DA490(lbl_8087F610, 5);
            ApplyRage();
            if (GameBgm::instance_ != 0) {
                fn_8037D4C0(GameBgm::instance_, 0x8B8, 15, 1, 0, 1.0f);
            }
        }
        if (cocoonState->mActionMode == 15 && mActionMode != 15) {
            BattleTask::GetInstance()->fn_80108F38(vfunc41(), 0x4000);
        }
    }
    mActionMode = cocoonState->mActionMode;
    mActionState = cocoonState->mActionState;
    mUnk1900 = cocoonState->mUnk08;
    mUnk1904 = cocoonState->mUnk0A;
    mUnk14F0 = cocoonState->mUnk0C;
    mUnk1908 = cocoonState->mUnk0D;
    mUnk1520 = cocoonState->mUnk0E;
}

bool Em206CocoonMp::vfunc55() {
    if (mActionMode == 10 && 80.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 105.0f) {
        return true;
    }
    return false;
}

float Em206CocoonMp::GetConditionEffScale() const {
    return 5.0f;
}

Em206CocoonMp::~Em206CocoonMp() {}
