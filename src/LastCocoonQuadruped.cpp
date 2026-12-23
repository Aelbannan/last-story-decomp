#include "LastCocoonQuadruped.h"

#include <float.h>
#include <macros.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <boost/bind.hpp>
#include <boost/tokenizer.hpp>

#include "BattleTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MapTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/Motion.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "chr/ControlBase.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gmk/ScriptParam.h"
#include "gs/NpcSetPoint.h"
#include "std/vector.h"

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_80091CFC(atn::ModelBase* model, const char* nodeName);  // the node callback is called for this node
// Does an attack hit the target; below 0 if not.
int fn_800FBA9C(BattleTask* battle, CharaTask* attacker, CharaTask* target, const db::Skill* skill, int a, float b);
int fn_800FBE70(BattleTask* battle, CharaTask* attacker, CharaTask* target, const db::Skill* skill, int a,
                const atn::Vector3* direction, int b, int c);
int fn_8012A288(CharaSightControl* sight, atn::Matrix3x4* matrix, const atn::NodeChunk& node);
void fn_801495E8(atn::Matrix3x4* matrix, const atn::Matrix3x4& other);  // multiplies it from the left
GimmickCommon* fn_803EEE10(GimmickManager* manager, int id, int no);  // finds a gimmick
}

// Point of the scene for the jumps. The names are descriptive.
struct JumpPoint {
    int mId;
    int mUnk04;
    int mUnk08;
};

static const char* const sDamageSphereNodes[3] = {"head", "waist", "spine"};

// Nodes and radius of one capsule. The names are descriptive.
struct CapsuleNode {
    const char* mStart;
    const char* mEnd;
    float mRadius;
};

static const CapsuleNode sCapsuleNodes[5] = {
    {"neck", "ef_eye", 8.0f},
    {"rightleg", "rightfoot", 8.0f},
    {"leftleg", "leftfoot", 8.0f},
    {"rightmiddle1", "rightforearm", 8.0f},
    {"lefthand", "leftforearm", 8.0f},
};

static const JumpPoint sJumpPoints[10] = {
    {601, 1, 0}, {606, 0, 1}, {602, 1, 0}, {607, 0, 1}, {603, 1, 0},
    {608, 0, 1}, {604, 1, 0}, {609, 0, 1}, {605, 1, 0}, {610, 0, 1},
};

static float sTurnMax = atn::math::DegreeToRadian(50.0f);

static inline atn::Vector3 GetFront(const atn::Vector3& rotation) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    front.fn_80011410(atn::RotMatrixY(rotation.y));
    return front;
}

inline void LastCocoonQuadruped::ResetAction(int action) {
    mUnk14BC = 0;
    mUnk14C0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    if (GameTask::instance_ != 0) {
        GameTask::instance_->SetLocalFlag(140, 0);
    }
    mActionMode = action;
    SetControlMode(3);
}

inline void LastCocoonQuadruped::SetMotion(int motionNo, float frame, int loop) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, frame, loop, 0, 0.1f, 1);
}

inline void LastCocoonQuadruped::StartAction9() {
    ResetAction(9);
    SetMotion(0x140, 1.0f, 0);
}

inline void LastCocoonQuadruped::StartAction13() {
    ResetAction(13);
    SetMotion(0x146, 0.0f, 1);
    mUnk15A8 = 0;
    fn_80232B7C(this, 1000);
    atn::EffectManager::instance_->PlayEfp(mUnk179C, &mModel, 1.0f);
}

inline void LastCocoonQuadruped::StartAction14() {
    ResetAction(14);
    SetMotion(0x148, 0.0f, 0);
    if (mUnk1574 != 0) {
        mUnk1574->fn_8015B238();
        mUnk1574 = 0;
    }
    atn::EffectManager::instance_->GroupClear(this, 1000, 0);
}

inline void LastCocoonQuadruped::StartAction16() {
    ResetAction(16);
    SetMotion(0x143, 0.0f, 1);
    if (GameTask::instance_ != 0) {
        GameTask::instance_->SetLocalFlag(140, mUnk15AC);
    }
    mUnk18E8 = 0;
}

inline void LastCocoonQuadruped::StartAction17(CharaTask* target) {
    ResetAction(17);
    SetMotion(0x144, 0.0f, 0);
    if (GameTask::instance_ != 0) {
        GameTask::instance_->SetLocalFlag(140, 0);
    }
    mUnk15C8 = target;
    float rate = 1.0f / 20.0f;
    mUnk15BC = target->mPosition - mPosition;
    mUnk15BC.y = -140.0f;
    mUnk15BC *= rate;
}

inline void LastCocoonQuadruped::StartAction18() {
    ResetAction(18);
    SetMotion(0x141, 0.0f, 0);
    atn::Vector3 direction(0.0f, -140.0f, 40.0f);
    direction.fn_80011410(atn::RotMatrixY(mRotation.y));
    mUnk15BC = direction / 45.0f;
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    mRotation = atn::fn_80011034(direction);
    mUnk1800 = 0;
}

LastCocoonQuadruped::LastCocoonQuadruped(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0), mUnk14C8(0), mUnk14CC(0),
      mUnk14D4(0.0f, 0.0f, 0.0f), mUnk14E0(0.0f, 0.0f, 0.0f), mUnk14EC(0), mUnk1554(0), mUnk1558(1), mUnk1574(0),
      mUnk15A8(0), mUnk15B0(0.0f, 0.0f, 0.0f), mUnk15BC(0.0f, 0.0f, 0.0f), mUnk15C8(0), mUnk15CC(0.0f, 0.0f, 0.0f),
      mUnk1800(0), mUnk18EC(0), mDebugDisp(0) {
    mUnk12A5_40 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_last_cocoon.csv");
    Event::String text(point->mUserData);
    Tokenizer tokens(text, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "db_name=", 8) == 0) {
            name = it->c_str() + 8;
        }
    }
    Event::String fileName(path + name);
    mParamFile.VFunc01(fileName.c_str());
    mUnk1790.LoadRequest("ef_bs042a.efp");
    mUnk179C.LoadRequest("ef_bs043a.efp");
    mUnk1824.LoadRequest("ef_sk043c_01.eff");
    mUnk1830.LoadRequest("ef_sk043a.efp");
    mUnk183C.LoadRequest("ef_sk043g_01.eff");
    mUnk1848.LoadRequest("ef_sk043g_02.eff");
    mUnk14A8_80 = 1;
}

bool LastCocoonQuadruped::Query() {
    if (!IsLoading() && !mParamFile.IsLoading() && !mUnk1790.IsLoading() && !mUnk179C.IsLoading() &&
        !mUnk1824.IsLoading() && !mUnk1830.IsLoading() && !mUnk183C.IsLoading() && !mUnk1848.IsLoading()) {
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        atn::MindowsFolder* folder = mMindows.CreateFolder("LastCocoonQuadruped");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        if (mParamFile.GetBuffer() != 0 && GameTask::instance_ != 0) {
            if (GameTask::instance_->GetScene() != 0) {
                // Nothing is read from the file.
                atn::Csv csv(mParamFile.GetBuffer(), mParamFile.GetSize());
                do {
                    csv.GetNextCell();
                } while (csv.NextLine());
            }
        }
        mUnk56C = 0.125f;
        mColliCapsule.ClearFlags(0x80000000);
        for (int i = 0; i < 5; i++) {
            mCapsules[i].SetOwner(this);
            mCapsules[i].SetFlags(3);
            mCapsules[i].ClearFlags(0x80000000);
        }
        mUnk54C |= 0x200;
        mUnk17A8.SetOwner(this);
        mUnk17A8.SetAttribute(0x98);
        mUnk17A8.ClearFlags(1);
        mUnk17A8.SetFlags(2);
        mModel.fn_800F29D0(boost::bind(&LastCocoonQuadruped::fn_80462CCC, this, _1, _2));
        fn_80091CFC(&mModel, "neck");
        fn_80091CFC(&mModel, "waist");
        fn_80091CFC(&mModel, "spine");
        atn::Vector3 range((float)M_PI / 4, (float)M_PI / 5, 0.0f);
        mSightControl.mUnk24 = range;
        return true;
    }
    return false;
}

void LastCocoonQuadruped::LoopExecute() {
    fn_804617A4();
    atn::Vector3 position = mPosition;
    atn::Vector3 rotation = mRotation;
    mUnk14C0++;
    if (mAIData.mUnkC0 == 0 || mUnk14B8 == 0) {
        SetControlMode(3);
    } else {
        if (mUnk14C4 == 0 && mActionMode != 6 && mActionMode != 8) {
            int count = 0;
            atn::Vector3 escapePosition;
            float escapeRotation;
            if (fn_80468038(&count, &escapePosition, &escapeRotation)) {
                mUnk14C8++;
                if (mUnk14C8 > 5) {
                    mUnk14D4 = fn_804687B0(&mUnk14F4, 0, 1);
                    atn::Vector3 next = fn_80468A08(mUnk14F4, 0);
                    mUnk14E0 = atn::fn_80011034(next - mUnk14D4);
                    mUnk14C4 = 1;
                    mUnk14EC = 0;
                    mUnk14F0 = (rand() % 3) * 2 + 4;
                    mUnk14C8 = 0;
                } else {
                    mUnk14D4 = escapePosition;
                    mUnk14E0 = mRotation;
                    mUnk14E0.y = escapeRotation;
                }
                fn_80466B8C();
            }
        }
        if (mUnk14B8 != 0) {
            bool isSightOff = false;
            switch (mActionMode) {
                case 6:
                    fn_80463610();
                    isSightOff = true;
                    break;
                case 7:
                    fn_804638A4();
                    break;
                case 8:
                    fn_80463C58();
                    break;
                case 9:
                    fn_80463DCC();
                    break;
                case 10:
                    fn_80463F20();
                    break;
                case 11:
                    fn_80464608();
                    break;
                case 12:
                    fn_80464CF0();
                    break;
                case 13:
                    fn_80465294();
                    break;
                case 14:
                    fn_804654F0();
                    break;
                case 15:
                    fn_804655AC();
                    break;
                case 16:
                    fn_80465B88();
                    break;
                case 17:
                    fn_80466370();
                    break;
                case 18:
                    fn_804666D8();
                    isSightOff = true;
                    break;
                case 19:
                    fn_80466868();
                    break;
                default:
                    if (mCtrlMode != 6) {
                        fn_80463174();
                    }
                    if (mActionMode == 0) {
                        fn_804635B4();
                    }
                    break;
            }
            mUnk12A4_01 = 0;
            if (isSightOff) {
                mSightControl.fn_80129A48(0.3f);
            } else {
                mSightControl.fn_80129978(mUnk14B8->GetModel(), "neck", lbl_807C7030, 0.3f);
            }
            MapTask* map = GameTask::GetInstance()->GetCurrentMap();
            GameCamera& camera = GameTask::GetInstance()->GetCamera();
            switch (mActionMode) {
                case 6:
                    if (mModel.GetMotionNo(0) == 0x14A) {
                        if (map->GetUnk0E0() != 0) {
                            map->fn_804A04AC(0, 15, -1, 0);
                            map->SetUnk0E8(0);
                        }
                    } else {
                        atn::Vector3 target = mModel.GetNodeMatrix("spine1")->GetTranslation();
                        if (mUnk18EC == 0) {
                            camera.fn_8026616C(this);
                            camera.fn_8026610C(target, false, 0.0f);
                            mUnk18EC = 1;
                        } else {
                            camera.fn_8026616C(this);
                            camera.fn_80266164().mPosition = target;
                        }
                        if (map->GetUnk0E0() != 2) {
                            map->fn_804A04AC(2, 150, -1, 0);
                            map->SetUnk0E8(2);
                        }
                    }
                    break;
                case 15:
                case 16:
                    if (map->GetUnk0E0() != 2) {
                        map->fn_804A04AC(2, 30, -1, 0);
                        map->SetUnk0E8(2);
                    }
                    break;
                case 17:
                    if (map->GetUnk0E0() != 0) {
                        map->fn_804A04AC(0, 30, -1, 0);
                        map->SetUnk0E8(0);
                    }
                    break;
                case 18:
                    if (map->GetUnk0E0() != 0) {
                        map->fn_804A04AC(0, 60, -1, 0);
                        map->SetUnk0E8(0);
                    }
                    break;
                default:
                    if (map->GetUnk0E0() != 0) {
                        map->fn_804A04AC(0, 15, -1, 0);
                        map->SetUnk0E8(0);
                    }
                    break;
            }
        }
    }
    mUnk15CC.y *= 0.8f;
    float angle = rotation.y + mUnk15CC.y - mRotation.y;
    if (atn::fn_80011220(angle) > sTurnMax) {
        angle = sTurnMax * (angle / atn::fn_80011220(angle));
    }
    mUnk15CC.y = angle;
    fn_8014C540();
    Update();
    atn::Vector3 center(0.0f, 0.0f, 0.0f);
    mUnk1578 = mModel.fn_80266154();
    center += mUnk1578.GetTranslation();
    mUnk1578.fn_8010F668();
    fn_801495E8(&mUnk1578, atn::RotMatrixY((float)M_PI));
    mUnk1578.SetTranslation(center);
    mUnk148C = mModel.GetNodeMatrix("neck")->GetTranslation();
    mUnk1498 = 5.0f;
}

void LastCocoonQuadruped::Draw() {
    DrawRegister();
}

void LastCocoonQuadruped::Damaged(AttackInfo& info, int a) {
    if (mUnk14C4 == 7) {
        return;
    }
    if (mActionMode == 8) {
        return;
    }
    if (mUnk14C4 == 6 || mUnk14C4 == 1 || mActionMode == 17 || mActionMode == 18 || mActionMode == 19) {
        info.mUnk10 *= 0.0f;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void LastCocoonQuadruped::DamagedSub(AttackInfo& info) {
    bool isReleased = false;
    if (mActionMode == 13) {
        mUnk15A8++;
        if (mUnk15A8 > 3) {
            isReleased = true;
        }
    }
    if (isReleased) {
        StartAction14();
    }
    if (info.mSkill->mId == 0x5BA) {
        mUnk18E8 = 1;
    }
    if (mStatus.GetHPRate() < 0.5f) {
        mUnk14C4 = 7;
        const GameScene::Point* point = GameTask::instance_->GetScene()->FindPoint(600);
        if (point != 0) {
            mUnk14D4 = point->mPosition;
            mUnk14E0 = atn::Vector3(0.0f, point->mRotationY, 0.0f);
            fn_80466B8C();
        } else {
            fn_80466A04();
        }
    }
}

atn::Vector3 LastCocoonQuadruped::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    position = mDamageSpheres[0].mPosition;
    return position;
}

void LastCocoonQuadruped::InitDamageSphere() {
    DamageSphere sphere;
    sphere.mRadius = 1.5f * mUnk5B0;
    for (int i = 0; i < 3; i++) {
        sphere.mPosition = mModel.GetNodeMatrix(sDamageSphereNodes[i])->GetTranslation();
        mDamageSpheres.push_back(sphere);
    }
    mUnk12A8_20 = 0;
}

void LastCocoonQuadruped::UpdateDamageSphere() {
    if (mDamageSpheres.empty()) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        mDamageSpheres[i].mPosition = mModel.GetNodeMatrix(sDamageSphereNodes[i])->GetTranslation();
        if (i == 1) {
            mDamageSpheres[i].mRadius = 10.0f;
        } else if (i == 2) {
            mDamageSpheres[i].mPosition = (mDamageSpheres[0].mPosition + mDamageSpheres[1].mPosition) * 0.5f;
            mDamageSpheres[i].mRadius = 17.0f;
        }
    }
}

void LastCocoonQuadruped::UpdateCollision() {
    mUnk614 = mPosition + mUnk5A4;
    mUnk620 = 1.5f * mUnk5B0;
    mUnk614.y += mUnk620;
    float radius = mUnk5B0;
    atn::Vector3 start = mUnk614;
    atn::Vector3 end = start;
    end.y += MAX(mUnk5B4 - 2.0f * radius, 1.0f);
    mColliCapsule.Set(start, end, radius);
    for (int i = 0; i < 5; i++) {
        float capsuleRadius = sCapsuleNodes[i].mRadius;
        start = mModel.GetNodeMatrix(sCapsuleNodes[i].mStart)->GetTranslation();
        end = mModel.GetNodeMatrix(sCapsuleNodes[i].mEnd)->GetTranslation();
        mCapsules[i].Set(start, end, capsuleRadius);
    }
    start = mPosition;
    end = start;
    end.y += 100.0f;
    mUnk17A8.Set(start, end, 50.0f);
}

void LastCocoonQuadruped::fn_804617A4() {
    if (mActionMode == 11 || mActionMode == 12) {
        mAIData.mPrevTarget = mAIData.mTarget;
        mUnk1454 = 0;
        mUnk14B8 = mUnk1554;
        mAIData.mTarget = mUnk14B8;
    } else if (mActionMode == 13) {
        mAIData.mPrevTarget = mAIData.mTarget;
        mUnk1454 = 0;
        mUnk14B8 = mUnk1574;
        mAIData.mTarget = mUnk14B8;
    } else if (mActionMode == 17) {
        mAIData.mPrevTarget = mAIData.mTarget;
        mUnk1454 = 0;
        mUnk14B8 = mUnk15C8;
        mAIData.mTarget = mUnk14B8;
    } else {
        mUnk1454 = 1;
        mUnk14B8 = mAIData.mTarget;
    }
}

void LastCocoonQuadruped::fn_80461838() {
    float speed = 0.0f;
    float moveSpeed = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 0 || mCtrlMode == 5 || mCtrlMode == 9 || mUnk12A7_04) {
        rotation = mRotation;
    } else if (mCtrlMode == 1) {
        rotation = mRotation;
    } else if (mCtrlMode == 7) {
        mPointMove.fn_80126214();
        atn::Vector3 direction = mPointMove.mUnk58;
        speed = direction.fn_8000D3A4();
        if (speed > 0.0001f) {
            rotation = atn::fn_80011034(direction.GetNormalize());
        } else {
            rotation = mRotation;
        }
    } else if (mCtrlMode == 3) {
        if (mUnk14C4 == 0) {
            atn::Vector3 direction = mUnk14B8->mPosition - mPosition;
            float distance = direction.fn_8000D3A4();
            if (distance < 0.00001f) {
                rotation = mRotation;
                speed = 0.0f;
            } else {
                direction.fn_800F7FF0();
                if (distance < 30.0f) {
                    speed = 0.0f;
                    float angle = atn::NormalizeAngle(atn::fn_80011034(direction).y - mRotation.y);
                    if (atn::fn_80011220(angle) >= atn::math::DegreeToRadian(75.0f)) {
                        fn_8016D454(angle);
                        return;
                    }
                } else {
                    speed = 0.6f;
                    atn::Vector3 difference = mAIData.fn_8011BF3C(0) - mPosition;
                    rotation = atn::fn_80011034(difference);
                    rotation.y -= atn::math::DegreeToRadian(9.0f);
                }
            }
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_80462038(speed, rotation, moveSpeed, 1);
}

void LastCocoonQuadruped::fn_80462038(float speed, const atn::Vector3& rotation, float moveSpeed, int a) {
    atn::Vector3 position = mPosition;
    atn::Vector3 newRotation = mRotation;
    float angle = atn::NormalizeAngle(rotation.y - newRotation.y);
    float step = atn::RenderConfig::instance_->mFrameStep;
    moveSpeed *= step;
    float rate = 0.75f * (float)__fabs(angle / (float)M_PI);
    float turnSpeed = mUnk56C;
    turnSpeed *= 1.0f + rate;
    float rotationSpeed = angle * turnSpeed;
    newRotation.y += rotationSpeed;
    mUnk570 *= 0.85f;
    if (mUnk570 < 0.001f) {
        mUnk570 = 0.0f;
    }
    if (speed > 1.0f) {
        speed = 1.0f;
    }
    if (speed > 0.4f) {
        speed = (speed - 0.4f) / 0.6f;
        speed *= moveSpeed;
        float limit = 0.25f;
        if (mUnk570 < 0.5f) {
            limit = 0.0f;
        }
        float rate = (float)__fabs(angle / (float)M_PI) - limit;
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        rate /= 1.0f - limit;
        speed *= 1.0f - 1.5f * rate;
        if (speed < 0.0f) {
            speed = 0.0f;
        }
    } else {
        speed = 0.0f;
    }
    mUnk580 += 0.25f * (0.7f * angle) - 0.4f * mUnk580;
    if ((float)__fabs(mUnk580) < 0.001f) {
        mUnk580 = 0.0f;
    }
    mUnk570 += 0.26f * speed - 0.125f * mUnk570;
    ControlMotion();
    mUnk574.x *= 0.3f;
    mUnk574.z *= 0.3f;

    atn::Vector3 velocity;
    velocity.x = mUnk570 * (float)sin(newRotation.y);
    velocity.y = 0.0f;
    velocity.z = mUnk570 * (float)cos(newRotation.y);
    velocity *= step;
    if (mUnk570 > 1.0f) {
        velocity *= 2.0f;
    }
    if (!mStatus.mUnkE8.fn_801404E0(1)) {
        mUnk574.y += step * (-98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030));
    }
    velocity += mUnk6B8;
    mUnk6B8.x *= 0.8f;
    mUnk6B8.y = 0.0f;
    mUnk6B8.z *= 0.8f;
    if (mUnk6B8.fn_8000D3A4() < 0.1f) {
        mUnk6B8.Set(0.0f, 0.0f, 0.0f);
    }
    velocity += mUnk574;
    if (velocity.y < -6.0f) {
        velocity.y = -6.0f;
    }

    atn::Vector3 oldPosition = position;
    atn::ColliEntry entry;
    int rotate = 1;
    atn::Sphere sphere = fn_80176548(position);
    unsigned int mask = a != 0 ? 0x80000000 : 0;
    if (mType == 0) {
        mask |= 0x20;
    } else if (mType == 3) {
        mask |= 0x40;
    } else if (mType == 2) {
        mask |= 0x80;
    }
    int hit = lbl_8087EE98->fn_8004D388(&entry, sphere.mCenter, velocity, sphere.mRadius, mask, &mColliCapsule, 0);
    position = entry.mPosition;
    position -= mUnk5A4;
    position.y -= sphere.mRadius;
    if (hit && oldPosition.y - position.y < 0.95f * -velocity.y) {
        velocity.y = 0.0f;
    }

    atn::Vector3 move = velocity + (position - oldPosition);
    float turn = 0.0f;
    if (move.GetSquareLength() > 0.001f && speed > 0.001f) {
        turn = atn::NormalizeAngle(atn::fn_80011034(move.GetNormalize()).y - mRotation.y);
    }
    turn *= 2.0f;
    mUnk584 = MAX(MIN(mUnk584 - 0.5f * turn, (float)M_PI / 3), -(float)M_PI / 3);
    mUnk584 *= 0.9f;
    if ((mUnk54C & 2) == 2 && position.y < 0.0f) {
        position.y = 0.0f;
    }
    mPosition = position;
    if (rotate) {
        mRotation = newRotation;
    }
    mUnk574 = velocity;
    mUnk574.x /= step;
    mUnk574.z /= step;
}

void LastCocoonQuadruped::ControlMotion() {
    if (mUnk12A7_40) {
        return;
    }
    if (mCtrlMode == 6 && mControl && !mControl->VFunc13()) {
        return;
    }
    if (mCtrlMode == 9 || mUnk12A7_04) {
        return;
    }
    if (mCtrlMode == 2 && mAIData.mUnkE2 >= 20 && mAIData.mUnkE2 <= 22 && !mAIData.mUnkE0_4000) {
        return;
    }
    float step = atn::RenderConfig::instance_->mFrameStep;
    atn::Motion* walkMotion = mModel.GetMotion(mUnk484[1]);
    float walkEnd = walkMotion != 0 ? walkMotion->fn_800A08D4() : 30.0f;
    if (0.0f == walkEnd) {
        walkEnd = 30.0f;
    }
    atn::Motion* runMotion = mModel.GetMotion(mUnk484[3]);
    float runEnd = runMotion != 0 ? runMotion->fn_800A08D4() : 30.0f;
    if (0.0f == runEnd) {
        runEnd = 30.0f;
    }
    float walk = mUnk500.x;
    float run = mUnk500.z;
    float speed = mUnk570 / step;
    float rate;
    float walkSpeed;
    float runSpeed;
    if (speed < walk) {
        rate = speed / walk;
        walkSpeed = 1.0f;
        runSpeed = 0.0f;
    } else if (speed < run) {
        rate = 1.0f;
        walkSpeed = 1.0f + (speed - walk) / (run - walk);
        runSpeed = 0.0f;
    } else {
        rate = 2.0f;
        walkSpeed = 0.0f;
        runSpeed = 0.1f * (speed / run - 1.0f) + 1.0f;
    }
    if ((atn::RenderManager::instance_->mCamera.mPosition - mPosition).GetSquareLength() > 62500.0f) {
        mModel.SetUnk34C(1);
        mModel.SetUnk20(0, 1.0f);
        if (rate < 0.5f) {
            mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, 1.0f);
        } else if (rate < 1.5f) {
            mModel.SetMotion(0, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, walkSpeed);
        } else {
            mModel.SetMotion(0, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
            mModel.SetMotionSpeed(0, runSpeed);
        }
    } else {
        mModel.SetUnk34C(3);
        float blend = 1.0f - rate;
        if (blend < 0.0f) {
            blend = 0.0f;
        } else if (blend > 1.0f) {
            blend = 1.0f;
        }
        mModel.SetMotion(0, mUnk484[0], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetUnk20(0, blend);

        blend = 1.0f - (float)__fabs(1.0f - rate);
        if (blend < 0.0f) {
            blend = 0.0f;
        } else if (blend > 1.0f) {
            blend = 1.0f;
        }
        mModel.SetMotion(1, mUnk484[1], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(1, walkSpeed);
        mModel.SetUnk20(1, blend);

        blend = rate - 1.0f;
        if (blend < 0.0f) {
            blend = 0.0f;
        } else if (blend > 1.0f) {
            blend = 1.0f;
        }
        mModel.SetMotion(2, mUnk484[3], 0.0f, 1, 0, 0.1f, 1);
        mModel.SetMotionSpeed(2, runSpeed);
        mModel.SetUnk20(2, blend);
    }
}

void LastCocoonQuadruped::fn_80462CCC(atn::Matrix3x4* matrix, const atn::NodeChunk& node) {
    if (fn_8012A288(&mSightControl, matrix, node)) {
        return;
    }
    const char* name = node.mName;
    if (strcmp(name, "neck") == 0) {
        if (mUnk648 == 0) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            atn::Matrix3x4 rotation = atn::RotMatrixZ(mUnk580 - 0.7f * mUnk584);
            PSMTXConcat(rotation.m, matrix->m, matrix->m);
            matrix->SetTranslation(translation);
        }
    } else if (strcmp(name, "waist") == 0) {
        if (mCtrlMode != 8) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            atn::Matrix3x4 rotation = atn::EulerMatrix(atn::Vector3(mUnk15CC.y, 0.0f, 0.1f * mUnk15CC.y));
            PSMTXConcat(rotation.m, matrix->m, matrix->m);
            matrix->SetTranslation(translation);
        }
    } else if (strcmp(name, "spine") == 0) {
        if (mCtrlMode != 8) {
            atn::Vector3 translation = matrix->GetTranslation();
            matrix->fn_8010F668();
            atn::Matrix3x4 rotation = atn::EulerMatrix(atn::Vector3(0.0f, 0.0f, 0.3f * mUnk15CC.y));
            PSMTXConcat(rotation.m, matrix->m, matrix->m);
            matrix->SetTranslation(translation);
        }
    }
}

void LastCocoonQuadruped::fn_80463174() {
    if (mUnk14B8 == 0) {
        return;
    }
    atn::Vector3 target = mUnk14B8->GetPosition();
    atn::Vector3 difference = target - mPosition;
    float distance = difference.fn_8000D3A4();
    if (mUnk14C4 == 0) {
        if (mUnk14C0 > 60 && distance < 35.0f) {
            fn_80466AE4();
        }
    } else if (mUnk14C4 == 1) {
        if (mUnk14EC == 0) {
            fn_80467F50();
            mUnk14EC = 1;
        } else {
            bool isJump = true;
            if (mUnk14F0 <= 0) {
                bool isFound = false;
                atn::Vector3 position;
                int no = 0;
                if (mUnk1558 >= 0) {
                    for (GimmickCommon* gimmick = GimmickManager::GetInstance()->GetHead(); gimmick != 0;
                         gimmick = gimmick->GetNext()) {
                        if (gimmick->GetId() == 1109 && gimmick->Slot21()) {
                            position = gimmick->GetPosition();
                            no = gimmick->GetNo();
                            atn::Vector3 direction = position - mPosition;
                            float length = direction.fn_8000D3A4();
                            float rotationY = GetDirection().y;
                            float angle = atn::NormalizeDegree(atn::RadToDeg(atn::fn_80011034(direction.GetNormalize()).y - rotationY));
                            if (atn::fn_80011220(angle) <= 360.0f && length < 100.0f) {
                                isFound = true;
                                break;
                            }
                        }
                    }
                }
                if (isFound) {
                    mUnk1558 = 0;
                    mUnk14C4 = 6;
                    fn_80467C18(no, position);
                    isJump = false;
                } else if (mUnk14F0 < -2) {
                    mUnk1558++;
                    mUnk14C4 = 4;
                    mUnk1554 = mUnk14B8;
                    fn_80468B68(&mUnk1504, mUnk14F4, &mUnk14F4, 1);
                    fn_804672CC();
                    isJump = false;
                }
            }
            if (isJump) {
                mUnk14F0--;
                fn_80468B68(&mUnk1504, mUnk14F4, &mUnk14F4, 0);
                fn_80466CA4();
            }
        }
    } else if (mUnk14C4 == 4) {
        if (mUnk1554 == 0 || !mUnk1554->IsUnkD()) {
            mUnk14C4 = 0;
            fn_80466974();
        }
        atn::Vector3 direction = mUnk1554->GetPosition() - mPosition;
        float length = difference.fn_8000D3A4();
        float rotationY = GetDirection().y;
        float angle = atn::NormalizeDegree(atn::RadToDeg(atn::fn_80011034(direction.GetNormalize()).y - rotationY));
        if (atn::fn_80011220(angle) <= 45.0f && length < 100.0f) {
            atn::Vector3 start = mPosition;
            start.y += 10.0f;
            atn::Vector3 end = target;
            end.y += 10.0f;
            if (fn_801404F8()->fn_8004ECC0(0, start, end, 0x80000080, &mColliCapsule, 0) == 0) {
                mUnk14C4 = 5;
                fn_804678F4();
            }
        }
    } else if (mUnk14C4 == 5) {
        mUnk14C4 = 0;
        mUnk1574 = 0;
    } else if (mUnk14C4 == 6) {
        mUnk14C4 = 0;
    } else if (mUnk14C4 == 7) {
        fn_80466A04();
    }
}

void LastCocoonQuadruped::fn_804635B4() {
    if (mUnk14C4 == 4 && (mCtrlMode < 6 || mCtrlMode > 7)) {
        fn_80170A20(mUnk1554, -1.0f, 0);
    }
    fn_80461838();
}

void LastCocoonQuadruped::fn_80463610() {
    if (mModel.GetMotionNo(0) == 0x14A) {
        if (atn::fn_80011220(mModel.GetMotionFrame(0) - 3.0f) < FLT_EPSILON) {
            GameTask::instance_->SetShake(60, 0.3f, 0.3f);
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            SetMotion(0x14D, 0.0f, 0);
            GameTask::instance_->SetShake(180, 0.1f, 0.1f);
            atn::SE::Play("SE_EM206_027", mPosition, 1.0f, 0, -1);
        }
    } else {
        if (atn::fn_80011220(mModel.GetMotionFrame(0) - 50.0f) < FLT_EPSILON) {
            GameTask::instance_->SetLocalFlag(91, 1);
        } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk12A4_02 = 1;
            mColliCapsule.ClearFlags(1);
            for (int i = 0; i < 5; i++) {
                mCapsules[i].ClearFlags(1);
            }
            mUnk17A8.ClearFlags(1);
            mUnk12A6_80 = 1;
            fn_801765D8();
            for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->mNext) {
                if (enemy->mUnk60->mUnk24 == 59) {
                    atn::Vector3 front(0.0f, 0.0f, 1.0f);
                    front.fn_80011410(atn::RotMatrixY(mRotation.y));
                    enemy->StartAppear(mPosition, front);
                }
            }
        }
    }
}

void LastCocoonQuadruped::fn_804638A4() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80466974();
        return;
    }
    if (mModel.GetMotionFrame(0) < 20.0f) {
        atn::Vector3 direction = mUnk14B8->GetPosition() - mPosition;
        float angle = atn::NormalizeDegree(
            atn::RadToDeg(atn::fn_80011034(direction.GetNormalize()).y - mRotation.y));
        // The limit is in radians, the angle is not.
        float absAngle = atn::fn_80011220(angle);
        if (absAngle > atn::math::DegreeToRadian(2.0f)) {
            angle = angle / absAngle * atn::math::DegreeToRadian(2.0f);
        }
        mRotation.y += angle;
    }
    if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 26.0f) {
        fn_80144710();
        BattleTask::instance_->Attack(0, 0, this, db::GetSkill(0x5B4), mUnk590, 0.0f, 30, -1);
    }
}

void LastCocoonQuadruped::fn_80463C58() {
    if (mModel.GetMotionFrame(0) >= 5.0f) {
        StartAction9();
        atn::ColliEntry entry;
        mPosition = mUnk14D4;
        atn::Vector3 down(0.0f, -1000.0f, 0.0f);
        if (lbl_8087EE98->fn_8004ED34(&entry, mUnk14D4, down + mUnk14D4, 0x20000000, &mColliCapsule, 0)) {
            mPosition = entry.mPosition;
        }
        mRotation = mUnk14E0;
        atn::EffectManager::instance_->GroupClear(this, 101, 1);
    }
}

void LastCocoonQuadruped::fn_80463DCC() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        if (mUnk14C4 == 1 || mUnk14C4 == 7) {
            fn_80466974();
        } else {
            fn_80466AE4();
        }
    }
}

void LastCocoonQuadruped::fn_80463F20() {
    if (mUnk14C0 >= 45) {
        fn_80466974();
        return;
    }
    mPosition = mUnk1504.GetPosition(1.0f / 45.0f * mUnk14C0);
    atn::Vector3 previous = mUnk1504.GetPosition(1.0f / 45.0f * (mUnk14C0 - 1));
    mRotation = atn::fn_80011034(mPosition - previous);
    fn_80144710();
    const db::Skill* skill = db::GetSkill(0x5B4);
    BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, -1);
    if (mDebugDisp != 0) {
        atn::DrawHelper::instance_->DrawLineSphere(mPosition, mStatus.mUnkE8.mUnk28 + skill->mUnk40, 0.0f, 0xFFFF0000);
    }
}

void LastCocoonQuadruped::fn_80464608() {
    if (mUnk14C0 >= 33) {
        fn_80466974();
        return;
    }
    mPosition = mUnk1504.GetPosition(1.0f / 45.0f * mUnk14C0);
    atn::Vector3 previous = mUnk1504.GetPosition(1.0f / 45.0f * (mUnk14C0 - 1));
    mRotation = atn::fn_80011034(mPosition - previous);
    fn_80144710();
    const db::Skill* skill = db::GetSkill(0x5B4);
    BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, -1);
    if (mDebugDisp != 0) {
        atn::DrawHelper::instance_->DrawLineSphere(mPosition, mStatus.mUnkE8.mUnk28 + skill->mUnk40, 0.0f, 0xFFFF0000);
    }
}

void LastCocoonQuadruped::fn_80464CF0() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        if (mUnk1574 != 0) {
            StartAction13();
        } else {
            fn_80466974();
        }
        return;
    }
    if (mUnk14C0 < 24) {
        atn::ColliEntry entry;
        atn::Vector3 move = mUnk1568;
        move.y += -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
        atn::ColliEntry wallEntry;  // not used
        atn::Sphere sphere = fn_80176548(mPosition);
        sphere.mRadius += 30.0f;
        sphere.mCenter.y += 30.0f;
        lbl_8087EE98->fn_8004D388(&entry, sphere.mCenter, move, sphere.mRadius, 0x80000080, &mColliCapsule, 0);
        mPosition = entry.mPosition;
        mPosition -= mUnk5A4;
        mPosition.y -= sphere.mRadius;
    } else if (mUnk14C0 == 24) {
        fn_80144710();
        mUnk1574 = 0;
        float rotationY = mRotation.y;
        int hitId = BattleTask::instance_->GetHitId();
        BattleTask::instance_->Attack(0, 0, this, db::GetSkill(0x5B5), hitId, rotationY, 30, -1);
    } else {
        atn::ColliEntry entry;
        atn::Vector3 move(0.0f, -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030), 1.0f);
        move.fn_80011410(atn::EulerMatrix(mRotation));
        atn::ColliEntry wallEntry;  // not used
        atn::Sphere sphere = fn_80176548(mPosition);
        sphere.mRadius += 30.0f;
        sphere.mCenter.y += 30.0f;
        lbl_8087EE98->fn_8004D388(&entry, sphere.mCenter, move, sphere.mRadius, 0x80000080, &mColliCapsule, 0);
        mPosition = entry.mPosition;
        mPosition -= mUnk5A4;
        mPosition.y -= sphere.mRadius;
    }
}

void LastCocoonQuadruped::fn_80465294() {
    if (mUnk1574 == 0 || mUnk1574->mUnk560 != 0x6E) {
        StartAction14();
    } else if (mUnk14C0 % 30 == 0) {
        float amount = 50.0f;
        DamageResult result;
        result.mAmount = amount;
        result.mKind = 1;
        mUnk1574->mStatus.fn_8012DF7C(result.mAmount, 0, 0);
        BattleTask::instance_->fn_80108C10(result, mUnk1574->mPosition + atn::Vector3(0.0f, 15.0f, 0.0f), this,
                                           mUnk1574, 0, 0);
        result.mAmount /= -1;
        atn::Vector3 position = fn_80148B0C(0)->mPosition;
        position += atn::Vector3(0.0f, 15.0f, 0.0f);
        mStatus.fn_8012DF7C(result.mAmount, 0, 0);
        BattleTask::instance_->fn_80108C10(result, position, this, this, 0, 0);
    }
}

void LastCocoonQuadruped::fn_804654F0() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80466974();
    }
}

void LastCocoonQuadruped::fn_804655AC() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartAction16();
    } else if (mModel.GetMotionFrame(0) <= 30.0f) {
        atn::Vector3 move;
        move = mUnk15BC;
        bool isMoving = mModel.GetMotionFrame(0) <= 5.0f;
        if (!isMoving) {
            move.z = 0.0f;
            move.x = 0.0f;
        }
        mPosition += move;
        if (mModel.GetMotionFrame(0) > 20.0f) {
            const GameScene::Point* point = GameTask::instance_->GetScene()->FindPoint(600);
            if (point != 0) {
                atn::Vector3 direction = point->mPosition - mPosition;
                float angle = atn::NormalizeAngle(atn::fn_80011034(direction).y - mRotation.y);
                mRotation.y += 0.3f * angle;
            }
        } else {
            mRotation.y = atn::fn_80011034(mUnk15BC).y;
        }
    }
}

void LastCocoonQuadruped::fn_80465B88() {
    GimmickCommon* gimmick = fn_803EEE10(GimmickManager::instance_, 1109, mUnk15AC);
    if (gimmick->Slot21() == 0 || mUnk18E8 != 0) {
        if (mUnk18E8 != 0 && gimmick->Slot21() != 0) {
            gmk::ScriptParam param(4);
            gimmick->ScriptTrigger(&param);
        }
        mModel.ClearMotion(3, 1.0f);
        StartAction18();
        return;
    }
    if (mUnk14BC == 1) {
        if (mModel.GetMotionFrame(3) >= 10.0f) {
            mModel.SetMotionSpeed(3, 1.0f);
        }
        if (mModel.GetMotionFrame(3) >= 18.0f) {
            mUnk14BC = 2;
            atn::Vector3 position = mPosition + GetFront(mRotation) * 20.0f;
            atn::Vector3 target = mUnk14B8->GetPosition();
            target.y += 5.0f;
            atn::Vector3 direction = target - position;
            float distance = direction.fn_8000D3A4();
            direction.fn_800F7FF0();
            const db::Skill* skill = db::GetSkill(0x5BA);
            HomingParam homing;
            homing.mTarget = mUnk14B8;
            homing.mUnk10 = (float)M_PI / 25;
            homing.mUnk18 = 0.0f;
            homing.mUnk14 = distance / skill->mUnk4C;
            BattleTask::instance_->Throw(this, skill, position, direction, &homing, 0x100, 0, 0.0f, 1.0f);
        }
    } else if (mUnk14BC == 2) {
        if (mModel.GetMotionFrame(3) >= mModel.GetMotionEndFrame(3)) {
            mUnk14BC = 0;
            mModel.ClearMotion(3, 1.0f);
        }
    } else if (mUnk14C0 > 1200) {
        StartAction17(mUnk14B8);
    } else if (mUnk14C0 % 120 == 0) {
        mModel.SetMotion(3, 0x156, 0.0f, 0, 1, 0.1f, 1);
        mModel.SetMotionSpeed(3, 0.4f);
        mUnk14BC = 1;
    }
    for (int i = 0; i < BattleTask::HOMING_BULLET_MAX; i++) {
        HomingBullet& bullet = BattleTask::instance_->mHomingBullet[i];
        if (bullet.IsUsed() && bullet.GetParam().mSkill != 0 && bullet.GetParam().mSkill->mId == 0x5BA &&
            bullet.GetOwner() != this) {
            bullet.SetFlags(0x800);
        }
    }
}

void LastCocoonQuadruped::fn_80466370() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80466974();
        return;
    }
    if (mModel.GetMotionFrame(0) <= 20.0f) {
        mPosition += mUnk15BC;
    } else if (20.0f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) < 24.0f && mUnk14BC == 0) {
        const db::Skill* skill = db::GetSkill(0x5B5);
        BattleTask::GetInstance()->Explode(this, skill, mUnk590, mPosition, mRotation, 0.0f, 0, 30, -1, -1,
                                       1.0f);
        mUnk14BC = 1;
    }
    atn::Vector3 direction = mUnk15BC;
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    mRotation = atn::fn_80011034(direction);
}

void LastCocoonQuadruped::fn_804666D8() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80466974();
        return;
    }
    if (mModel.GetMotionFrame(0) > 80.0f) {
        if (mUnk1800 != 0) {
            BattleTask::instance_->fn_80107A68(&mModel);
            mUnk1800 = 0;
        }
        mModel.SetMotionSpeed(0, 1.0f);
    } else if (mModel.GetMotionFrame(0) > 60.0f) {
        if (mUnk1800 == 0) {
            BattleTask::instance_->fn_801079C0(&mModel, &mModel);
            mUnk1800 = 1;
        }
        mModel.SetMotionSpeed(0, 0.075f);
    } else if (mModel.GetMotionFrame(0) <= 10.0f) {
        // Nothing happens before the jump.
    } else if (10.0f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 55.0f) {
        mPosition += mUnk15BC;
    }
}

void LastCocoonQuadruped::fn_80466868() {
    if (atn::fn_80011220(mModel.GetMotionFrame(0) - 3.0f) < FLT_EPSILON) {
        GameTask::instance_->SetShake(60, 0.3f, 0.3f);
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80466974();
    }
}

void LastCocoonQuadruped::fn_80466974() {
    ResetAction(0);
    if (mUnk1800 != 0) {
        BattleTask::instance_->fn_80107A68(&mModel);
        mUnk1800 = 0;
    }
}

void LastCocoonQuadruped::fn_80466A04() {
    ResetAction(6);
    SetMotion(0x14A, 0.0f, 0);
    mUnk17A8.SetFlags(1);
    atn::SE::Play("SE_EM206_001", mPosition, 1.0f, 0, -1);
}

void LastCocoonQuadruped::fn_80466AE4() {
    ResetAction(7);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 0x156, 0.0f, 0, 0, 0.1f, 1);
}

void LastCocoonQuadruped::fn_80466B8C() {
    ResetAction(8);
    SetMotion(0x13F, 0.0f, 0);
    fn_80232B7C(this, 101);
    atn::EffectManager::instance_->PlayEfp(mUnk1790, &mModel, 1.0f);
}

void LastCocoonQuadruped::fn_80466CA4() {
    ResetAction(10);
    SetMotion(0x21, 0.0f, 1);
    mRotation = atn::fn_80011034(mUnk1504.GetPosition(1.0f / 45.0f) - mUnk1504.GetPosition(0.0f));
}

void LastCocoonQuadruped::fn_804672CC() {
    ResetAction(11);
    SetMotion(0x21, 0.0f, 1);
    mRotation = atn::fn_80011034(mUnk1504.GetPosition(1.0f / 45.0f) - mUnk1504.GetPosition(0.0f));
}

void LastCocoonQuadruped::fn_804678F4() {
    ResetAction(12);
    SetMotion(0x145, 0.0f, 0);
    mUnk155C = mUnk1554->mPosition;
    mUnk1568 = mUnk155C - mPosition;
    mUnk1568.y = 0.0f;
    mUnk1568 *= 1.0f / 30.0f;
    mRotation = atn::fn_80011034(mUnk1568.GetNormalize());
}

void LastCocoonQuadruped::fn_80467C18(int no, atn::Vector3 position) {
    ResetAction(15);
    SetMotion(0x142, 0.0f, 0);
    mUnk15AC = no;
    mUnk15B0 = position;
    mUnk15BC = (mUnk15B0 - mPosition) / 5.0f;
    mUnk15BC.y = 140.0f / 30.0f;
    atn::Vector3 direction = mUnk15BC;
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    mRotation = atn::fn_80011034(direction);
}

void LastCocoonQuadruped::fn_80467F50() {
    ResetAction(19);
    SetMotion(0x14A, 0.0f, 0);
    atn::EffectManager::instance_->GroupClear(this, 1000, 0);
    atn::SE::Play("SE_EM206_001", mPosition, 1.0f, 0, -1);
}

bool LastCocoonQuadruped::fn_80468038(int* count, atn::Vector3* position, float* rotationY) {
    (*count)++;
    if (*count > 5) {
        return true;
    }
    bool isAttacked = false;
    float attackRotation = 0.0f;
    float length = 40.0f;
    atn::Vector3 attackPosition(0.0f, 0.0f, 0.0f);
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (!player->IsUnkA() || !player->IsAttackingFrame()) {
            continue;
        }
        if (player->GetUnk560() == 4 || player->GetUnk560() == 5) {
            if (fn_800FBA9C(BattleTask::instance_, player, this, player->mSkill, -1, 0.0f) >= 0) {
                attackPosition = player->mPosition;
                attackRotation = player->mRotation.y;
                length = 30.0f;
                isAttacked = true;
                break;
            }
        } else if (player->GetUnk560() == 30) {
            if (player->mSkill != 0 && player->mSkill->mType == 1) {
                atn::Vector3 direction = player->fn_80158E1C().GetNormalize();
                atn::Vector3 start = player->mPosition;
                start.y += 20.0f;
                atn::Vector3 end = start + direction * 1000.0f;
                atn::ColliEntry entry;
                if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0, &player->mColliCapsule, 0) &&
                    (entry.mOwner->GetFlags() & 2) == 2 && entry.mOwner->GetOwner() == this) {
                    attackPosition = mPosition;
                    attackRotation = atn::fn_80011034(direction).y;
                    length = 40.0f;
                    isAttacked = true;
                    break;
                }
            }
        } else if (player->GetUnk560() == 14) {
            atn::Vector3 direction = player->fn_80158E1C();
            if (fn_800FBE70(BattleTask::instance_, player, this, player->mSkill, -1, &direction, 1, -1) >= 0) {
                attackPosition = direction;
                attackRotation = player->mRotation.y;
                isAttacked = true;
                break;
            }
        } else {
            attackPosition = player->mPosition;
            attackRotation = player->mRotation.y;
            isAttacked = true;
            break;
        }
    }
    if (isAttacked) {
        fn_80468534(position, rotationY, attackPosition, attackRotation, length);
        return true;
    }
    return false;
}

void LastCocoonQuadruped::fn_80468534(atn::Vector3* position, float* rotationY, const atn::Vector3& center,
                                      float angle, float length) {
    atn::ColliEntry entry;
    atn::Vector3 move(0.0f, 0.0f, length);
    atn::Vector3 start = center;
    start.y += mUnk620;
    atn::Vector3 farthest;
    float maxDistance = 0.0f;
    float farthestRotation = mRotation.y;
    for (int i = 0; i < 2; i++) {
        float side = (float)M_PI * i + angle - (float)M_PI / 2;
        atn::Vector3 end = atn::RotMatrixY(side) * move;
        lbl_8087EE98->fn_8004D388(&entry, start, end, mUnk620, 0x80000000, &mColliCapsule, 0);
        end = entry.mPosition;
        float distance = (end - start).GetSquareLength();
        if (distance > maxDistance) {
            farthestRotation = atn::NormalizeAngle((float)M_PI + side);
            maxDistance = distance;
            farthest = end;
        }
    }
    *position = farthest;
    *rotationY = farthestRotation;
}

atn::Vector3 LastCocoonQuadruped::fn_804687B0(int* id, int a, int b) {
    atn::Vector3 result = lbl_807C7030;
    atn::Vector3 center = lbl_807C7030;
    int count = 0;
    center.Set(0.0f, 0.0f, 0.0f);
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (player->IsUnkA() || player->mType == 0) {
            count++;
            center += player->mPosition;
        }
    }
    float rate = 1.0f / count;
    center *= rate;
    int farthestId = 0;
    float maxDistance = 0.0f;
    for (int i = 0; i < 10; i++) {
        if (sJumpPoints[i].mUnk08 == a && sJumpPoints[i].mUnk04 == b) {
            const GameScene::Point* point = GameTask::instance_->GetScene()->FindPoint(sJumpPoints[i].mId);
            if (point != 0) {
                float distance = (point->mPosition - center).GetSquareLength();
                if (distance > maxDistance) {
                    maxDistance = distance;
                    result = point->mPosition;
                    farthestId = point->mId;
                }
            }
        }
    }
    if (id != 0) {
        *id = farthestId;
    }
    return result;
}

atn::Vector3 LastCocoonQuadruped::fn_80468A08(int id, int* nextId) {
    atn::Vector3 result = lbl_807C7030;
    int next = 0;
    for (int i = 0; i < 10; i++) {
        if (id == sJumpPoints[i].mId) {
            next = i == 9 ? sJumpPoints[0].mId : sJumpPoints[i + 1].mId;
        }
    }
    const GameScene::Point* point = GameTask::instance_->GetScene()->FindPoint(next);
    if (point != 0) {
        result = point->mPosition;
    }
    if (nextId != 0) {
        *nextId = next;
    }
    return result;
}

bool LastCocoonQuadruped::fn_80468B68(Unk8032AF90* path, int id, int* lastId, int a) {
    int last = 0;
    int middle = 0;
    atn::Vector3 middlePosition = lbl_807C7030;
    atn::Vector3 lastPosition = lbl_807C7030;
    atn::Vector3 startPosition = lbl_807C7030;
    for (int i = 0; i < 10; i++) {
        if (id == sJumpPoints[i].mId) {
            int next = i + 1;
            if (next == 10) {
                next = 0;
            }
            middle = sJumpPoints[next].mId;
            if (a != 0) {
                last = 600;
            } else {
                int second = next + 1;
                if (second == 10) {
                    second = 0;
                }
                last = sJumpPoints[second].mId;
            }
            break;
        }
    }
    const GameScene::Point* point = GameTask::GetInstance()->GetScene()->FindPoint(id);
    if (point != 0) {
        startPosition = point->mPosition;
    }
    point = GameTask::GetInstance()->GetScene()->FindPoint(middle);
    if (point != 0) {
        middlePosition = point->mPosition;
    }
    point = GameTask::GetInstance()->GetScene()->FindPoint(last);
    if (point != 0) {
        lastPosition = point->mPosition;
    }
    std::vector<atn::Vector3> points;
    points.push_back(startPosition);
    points.push_back(middlePosition);
    points.push_back(lastPosition);
    path->fn_8032AF90(points);
    if (lastId != 0) {
        *lastId = last;
    }
    return true;
}

bool LastCocoonQuadruped::vfunc55() {
    return mActionMode == 16 && mUnk14BC == 1;
}

float LastCocoonQuadruped::GetConditionEffScale() const {
    return 3.0f;
}

LastCocoonQuadruped::~LastCocoonQuadruped() {}
