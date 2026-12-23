#include "LastCocoonImago.h"

#include <float.h>
#include <macros.h>
#include <math.h>
#include <string.h>
#include <wchar.h>

#include "BattleTask.h"
#include "Config.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Camera.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include <boost/tokenizer.hpp>
#include "chr/ControlBase.h"
#include "chr/ControlExtern.h"
#include "chr/ControlStickByQuark.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gmk/ScriptParam.h"
#include "gs/NpcSetPoint.h"

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

struct XscaCamera;  // camera animation inside an xsca file; the real type is unknown

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_80094958(atn::ModelBase* model, const char* material, const atn::Color* a, const atn::Color* b,
                 const atn::Color* c);  // colours of a material
int fn_801240B4(ConfigKeyInput* input, int button);
void fn_80392D2C(GameCamera* camera, const atn::Camera* start, float speed);      // goes back from another camera
void fn_803E3050(GameUI* ui, atn::Vector3 position, atn::Vector3 screenPosition, const atn::Vector2& size,
                 float distance);
void fn_803E3384(GameUI* ui);

// Camera animation: the object of a file by its number and the values of its curves at a frame.
XscaCamera* fn_805BDCC0(atn::XscaData* data, unsigned int index);
void fn_805BF414(XscaCamera* anim, atn::Vector3* result, int x, int y, int z, float frame);
float fn_805BF208(XscaCamera* anim, int curve, float frame);
}

// Nodes and radius of one damage sphere. The names are descriptive.
struct DamageSphereNode {
    const char* mStart;
    const char* mEnd;
    const char* mMaterial;
    int mUnk0C;
    int mFlag;  // local flag that is set when the player aims at the sphere
    float mRadius;
    int mUnk18;
};

static const DamageSphereNode sDamageSphereNodes[3] = {
    {"reference", "", "", -1, -1, 25.0f, 0},
    {"head", "", "em206_body_l", 100, 200, 12.0f, 1000},
    {"spine1", "", "", -1, -1, 30.0f, 1000},
};

// Nodes and radius of one capsule. The names are descriptive.
struct CapsuleNode {
    const char* mStart;
    const char* mEnd;
    float mRadius;
};

static const CapsuleNode sCapsuleNodes[11] = {
    {"neck", "ef_eye", 8.0f},
    {"spine", "neck", 20.0f},
    {"rightleg", "rightfoot", 10.0f},
    {"rightupleg", "rightleg", 10.0f},
    {"leftleg", "leftfoot", 10.0f},
    {"leftupleg", "leftleg", 10.0f},
    {"righthand", "rightmiddle3", 10.0f},
    {"rightarm", "righthand", 10.0f},
    {"lefthand", "leftmiddle1", 10.0f},
    {"leftarm", "lefthand", 10.0f},
    {"tail1", "tail3", 15.0f},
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

static inline void RotateYXZ(atn::Matrix3x4& matrix, const atn::Vector3& rotation) {
    atn::Matrix3x4 result;
    PSMTXConcat(matrix.m, atn::EulerMatrixYXZ(rotation).m, result.m);
    matrix = result;
}

static inline float GetDistance(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).fn_8000D3A4();
}

static inline void SetFlagOnce(int flag) {
    if (GameTask::instance_->GetLocalFlag(flag) == 0) {
        GameTask::instance_->SetLocalFlag(flag, 1);
    }
}

// Is there nothing between a point and a sphere. The same as 0x803ABE54.
static inline bool IsPointVisible(const atn::Vector3& start, const atn::Vector3& center, float radius) {
    atn::ColliSegment segment;
    segment.mStart = start;
    segment.mEnd = center;
    float length = (segment.mEnd - segment.mStart).fn_8000D3A4();
    if (!((float)__fabs(length) < FLT_EPSILON)) {
        segment.mEnd -= segment.mStart;
        segment.mEnd.fn_800F7FF0();
        segment.mEnd *= length - radius;
        segment.mEnd += segment.mStart;
    }
    return lbl_8087EE98->fn_8004ECC0(0, segment.mStart, segment.mEnd, 0x80000000, 0, 0) == 0;
}

inline void LastCocoonImago::ResetAction(int action) {
    mUnk14BC = 0;
    mUnk14C0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mActionMode = action;
}

inline void LastCocoonImago::EndAction() {
    ResetAction(0);
    SetControlMode(3);
}

inline void LastCocoonImago::SetMotion(int motionNo, int loop, int force, float blendSpeed) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, motionNo, 0.0f, loop, force, blendSpeed, 1);
}

inline void LastCocoonImago::SetAttribute(int attribute) {
    for (int i = 0; i < 11; i++) {
        mCapsules[i].SetAttribute(attribute);
    }
}

inline void LastCocoonImago::InitSphereState() {
    for (int i = 0; i < 3; i++) {
        mUnk18D4[i].mUnk00 = sDamageSphereNodes[i].mUnk18;
        mUnk18D4[i].mUnk04 = 0;
    }
}

inline void LastCocoonImago::StartAction7(atn::Vector3 direction) {
    ResetAction(7);
    SetControlMode(3);
    SetMotion(0x14A, 0, 1, 0.025f);
    atn::Vector3 back = direction.GetNormalize();
    atn::Vector3 push = direction;
    push.y *= 0.3f;
    mUnk6B8 = push;
    mUnk14E0 = GetRotation(-back);
}

inline void LastCocoonImago::StartAction8(atn::Vector3 direction) {
    ResetAction(8);
    SetControlMode(3);
    SetMotion(0x33, 0, 1, 0.025f);
    atn::Vector3 back = direction.GetNormalize();
    atn::Vector3 push = direction;
    push.y *= 0.3f;
    mUnk6B8 = push;
    mUnk14E0 = GetRotation(-back);
}

inline void LastCocoonImago::StartAction9(atn::Vector3 direction) {
    ResetAction(9);
    SetControlMode(3);
    SetMotion(0x156, 0, 1, 0.025f);
    mUnk14D4 = direction;
}

inline void LastCocoonImago::StartAction10(atn::Vector3 direction) {
    ResetAction(10);
    SetControlMode(3);
    SetMotion(0x14D, 0, 1, 0.025f);
    mUnk14D4 = direction;
}

inline void LastCocoonImago::StartThrow() {
    ResetAction(11);
    SetControlMode(3);
    SetMotion(0x13F, 0, 1, 0.025f);
    fn_80232B7C(this, 1000);
    atn::EffectManager::instance_->PlayEfp(mUnk14F0, &mModel, 1.0f);
    SetAttribute(4);
    mUnk14FC = mUnk14B8;
}

inline void LastCocoonImago::StartAction14() {
    ResetAction(14);
    SetControlMode(3);
    SetMotion(0x2F, 0, 0, 0.1f);
    mUnk574 = lbl_807C7030;
}

inline void LastCocoonImago::StartAction15() {
    ResetAction(15);
    SetControlMode(3);
    SetMotion(0x38, 0, 1, 0.025f);
    mUnk197C = true;
    mUnk574.y = 0.0f;
}

inline void LastCocoonImago::ControlAppear() {
    if (mUnk14BC == 0) {
        if (mModel.GetMotionFrame(0) >= 30.0f) {
            mUnk14BC = 1;
            SetMotion(0x145, 0, 0, 0.025f);
        }
    } else if (mUnk14BC == 1) {
        if (mModel.GetMotionFrame(0) > 60.0f) {
            GameTask::instance_->SetLocalFlag(90, 1);
        } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            EndAction();
        }
    }
}

inline void LastCocoonImago::ControlAction9() {
    mModel.SetMotionSpeed(0, mStatus.fn_8012DB04());
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    } else if (mModel.GetMotionFrame(0) >= 57.0f && mModel.GetMotionFrame(0) <= 65.0f) {
        const db::Skill* skill = db::GetSkill(0x5B8);
        fn_80144710();
        BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, -1);
        if (mDebugDisp != 0) {
            atn::DrawHelper::instance_->DrawLineSphere(
                mPosition, mStatus.mUnkE8.mUnk28 + skill->mUnk40, 0.0f, 0xFFFF0000);
        }
    }
}

inline void LastCocoonImago::ControlAction15() {
    float y = mPosition.y;
    atn::Vector3 target = mUnk1960->GetPosition();
    mPosition = atn::Lerp(mPosition, target, 0.1f);
    mPosition.y = y;
    mUnk574.y += -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
    mPosition.y += mUnk574.y;
    if (mPosition.y < -20.0f) {
        mPosition.y = -20.0f;
        mUnk574.y = 0.0f;
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    }
}

inline void LastCocoonImago::ControlAction13() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        StartThrow();
    }
}

inline void LastCocoonImago::ControlLockOn() {
    switch (mUnk18CC) {
        case 1:
            if (mUnk18D0 == 0) {
                fn_8045EDEC(mUnk18C8);
            }
            break;
        case 2:
            for (int i = 0; i < 2; i++) {
                fn_8045EDEC(i);
            }
            break;
    }
}

LastCocoonImago::LastCocoonImago(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0), mUnk14D0(5),
      mUnk18C8(1), mUnk18CC(1), mUnk18D0(0), mUnk18EC(0), mUnk18F0(0), mUnk1960(0), mUnk1978(0), mUnk197C(false),
      mDebugDisp(0), mUnk1988(40.0f) {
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
    Event::String fileName(path + name);
    mParamFile.VFunc01(fileName.c_str());
    mUnk14F0.LoadRequest("ef_sk023a.efp");
    mUnk18F8 = 0;
    mUnk1948 = lbl_807C7030;
    mUnk1954 = 30.0f;
    mUnk1958 = 0;
    mUnk195C = 0;
    mCamera.VFunc01("camera/battle/cm000_em206_00.xsca");
    mUnk196C.LoadRequest("ef_uc030.efp");
    mUnk14A8_80 = 1;
}

bool LastCocoonImago::Query() {
    if (!IsLoading() && !mUnk14F0.IsLoading() && !mParamFile.IsLoading() && !mCamera.IsLoading() &&
        !mUnk196C.IsLoading()) {
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        atn::MindowsFolder* folder = mMindows.CreateFolder("LastCocoonImago");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        if (mParamFile.GetBuffer() != 0 && GameTask::instance_ != 0) {
            if (GameTask::instance_->GetScene() != 0) {
                mUnk18F4 = GameTask::instance_->GetScene()->FindPoint(2);
            }
        }
        mUnk56C = 0.02f;
        mUnk5B0 = 25.0f;
        mUnk5B4 = 120.0f;
        for (int i = 0; i < 11; i++) {
            mCapsules[i].SetFlags(3);
            mCapsules[i].SetOwner(this);
            mCapsules[i].ClearFlags(0x80000000);
        }
        mUnk18FC.SetFlags(3);
        mUnk18FC.SetOwner(this);
        UpdateCollision();
        InitSphereState();
        return true;
    }
    return false;
}

void LastCocoonImago::ControlThrow() {
    if (mUnk14BC == 0) {
        if (mModel.GetMotionFrame(0) >= 104.0f) {
            mUnk14BC = 1;
            mUnk12CC = 0.4f;
            atn::Vector3 position = mModel.GetNodeMatrix("righthand")->GetTranslation();
            atn::Vector3 target = mUnk14FC->mModel.GetNodeMatrix("hips")->GetTranslation();
            atn::Vector3 direction = (target - position).GetNormalize();
            BattleTask::GetInstance()->Throw(this, db::GetSkill(0x5B7), position, direction, 0, 0x24, 0, 0.0f, 1.0f);
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        SetAttribute(0);
        EndAction();
    }
}

void LastCocoonImago::LoopExecute() {
    if (mUnk18F8 == 0) {
        for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
            if (gimmick->mId == 28060 && gimmick->mNo == 100) {
                mUnk18F8 = gimmick;
                mUnk1948 = gimmick->mPosition;
                break;
            }
        }
    }
    if (mUnk1960 == 0) {
        for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
            if (gimmick->mId == 28120 && gimmick->mNo == 1) {
                mUnk1960 = gimmick;
                break;
            }
        }
    }
    mUnk14B8 = mAIData.mTarget;
    if (mUnk14B8 == 0) {
        mAIData.mTarget = mUnk14B8 = PlayerManager::instance_->GetHead();
    }
    mUnk14C0++;
    if (mAIData.mUnkC0 == 0 || mUnk14B8 == 0) {
        SetControlMode(3);
        if (mActionMode == 6) {
            ControlAppear();
        }
    } else {
        if (mUnk14B8 != 0) {
            switch (mActionMode) {
                case 6:
                    ControlAppear();
                    break;
                case 7:
                    fn_8045E548();
                    break;
                case 8:
                    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                        EndAction();
                    }
                    fn_8045ABB4(mUnk14E0, 0.0f, mMoveSpeed);
                    break;
                case 9:
                    ControlAction9();
                    break;
                case 10:
                    fn_8045E780();
                    break;
                case 11:
                    ControlThrow();
                    break;
                case 12:
                    fn_8045D3A4();
                    break;
                case 14:
                    fn_8045DF34();
                    break;
                case 13:
                    ControlAction13();
                    break;
                case 15:
                    ControlAction15();
                    break;
                case 2:
                    vfunc57();
                    break;
                case 0:
                default:
                    if (mCtrlMode != 6) {
                        SetControlMode(3);
                        fn_80170A20(mUnk14B8, -1.0f, 0);
                    }
                    fn_8045B82C();
                    if (mCtrlMode != 6) {
                        fn_8045BFFC();
                    }
                    break;
            }
        }
        ControlLockOn();
        fn_8045CB24();
        if (mUnk18EC == 0 && GameTask::instance_->GetLocalFlag(206) == 2) {
            mUnk18EC = 1;
        }
        if (mUnk195C > 0) {
            mUnk195C++;
            if (mUnk195C > 150) {
                SetFlagOnce(209);
            }
        }
    }
    if (mUnk197C && mActionMode != 15) {
        mPosition.y = -20.0f;
    }
    fn_8014C540();
    Update();
    fn_8045F4CC();
    if (!mUnk197C && mUnk18F4 != 0) {
        atn::Vector3 difference = mUnk18F4->mPosition - mPosition;
        difference.y = 0.0f;
        if (difference.GetSquareLength() < 15.0f * 15.0f && mUnk1960->mState == 2) {
            gmk::ScriptParam param(3);
            mUnk1960->ScriptTrigger(&param);
            StartAction15();
        }
    }
}

void LastCocoonImago::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 12 && info.mSkill->mId != 0x5BC) {
        return;
    }
    if (info.mUnk40 == 3) {
        if (mUnk18F8->mState < 3 || mUnk18F8->mState > 4) {
            mUnk1958++;
            if (mUnk1958 > 3) {
                gmk::ScriptParam param;
                atn::Vector3 difference = mPosition - mUnk1948;
                if (difference.fn_801C3910() < 30.0f) {
                    param.mState = 3;
                    StartAction14();
                } else {
                    param.mState = 4;
                    mUnk195C = 1;
                }
                mUnk18F8->ScriptTrigger(&param);
                mUnk18FC.ClearFlags(1);
            } else {
                gmk::ScriptParam param;
                param.mState = mUnk1958 % 2 == 0 ? 2 : 6;
                mUnk18F8->ScriptTrigger(&param);
                SetFlagOnce(211);
            }
        }
        return;
    }
    info.mUnk10 *= 0.0f;
    if (mActionMode == 14 || mActionMode == 12) {
        info.mUnk0C |= 0x80;
    } else if (!mStatus.fn_80267B30() && (info.mSkill->mUnk90 & 0x80000) != 0x80000) {
        info.mUnk0C |= 8;
    }
    if (info.mUnk40 == 1) {
        info.mUnk0C |= 0x80000000;
        info.mUnk0C &= ~8;
        fn_80232B7C(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk196C, &mModel, 1.0f);
    }
    fn_80151448(info);
    DamagedSub(info);
}

void LastCocoonImago::DamagedSub(AttackInfo& info) {
    if (mActionMode == 12) {
        return;
    }
    if (mActionMode == 14) {
        if ((mStatus.mUnk0C & 0x20) == 0x20) {
            fn_8045EB60();
        }
        return;
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_8045EB60();
        return;
    }
    if (info.mSkill->mId == 6033) {
        atn::Vector3 direction = info.mUnk28 * 0.5f;
        if (mUnk18EC != 0) {
            SetFlagOnce(207);
            direction = mUnk18F4->mPosition - mPosition;
            direction.y = 0.0f;
            direction.fn_800F7FF0();
            direction *= 0.5f;
        }
        if (!mUnk197C) {
            StartAction7(direction);
        }
    } else if (info.mUnk40 == 1) {
        if (info.mSkill->mUnk3C >= 3 && mActionMode != 7) {
            atn::Vector3 direction = info.mUnk28 * 5.0f;
            direction.y = 0.0f;
            if (mUnk18EC != 0) {
                direction *= 0.1f;
            }
            if (!mUnk197C) {
                StartAction8(direction);
            }
        }
        mUnk18D4[1].mUnk04 = 15;
    }
    if (mUnk18EC == 0 && mStatus.GetHPRate() < 0.7f) {
        SetFlagOnce(206);
    }
}

atn::Vector3 LastCocoonImago::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mPosition;
    } else if (mUnk18D0 != 0 && mActionMode != 12) {
        position = mDamageSpheres[mUnk18C8].mPosition;
    }
    return position;
}

bool LastCocoonImago::HasWeakPoint(wchar_t* name) const {
    if (BattleTask::instance_ != 0 && BattleTask::instance_->mUnk3E2E8 != &mUnk18FC && mParam != 0 &&
        mParam->mUnkC4 > 0 && GameTask::instance_ != 0) {
        GameMessage* entry = GameTask::instance_->mUnk54F4.Find(mParam->mUnkC4);
        if (entry != 0) {
            wcscpy(name, entry->mText);
            return true;
        }
    }
    return false;
}

bool LastCocoonImago::EnableCharaInfo(atn::ColliBase* colli) const {
    return colli != &mUnk18FC;
}

void LastCocoonImago::InitDamageSphere() {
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
    sphere.mPosition = mUnk1948;
    sphere.mRadius = mUnk1954;
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void LastCocoonImago::UpdateDamageSphere() {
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
    mDamageSpheres[3].mPosition = mUnk1948;
}

void LastCocoonImago::fn_8045ABB4(const atn::Vector3& rotation, float power, float speed) {
    if (mUnk197C) {
        power = 0.0f;
    }
    atn::Vector3 position = mPosition;
    atn::Vector3 newRotation = mRotation;
    mUnk14C8 = 0;
    float turn = atn::NormalizeAngle(rotation.y - newRotation.y);
    float time = atn::RenderConfig::instance_->mFrameStep;
    float turnRate = mUnk56C;
    float angleRate = 0.75f;
    angleRate *= atn::fn_80011220(turn / (float)M_PI);
    turnRate *= 1.0f + angleRate;
    turn *= turnRate;
    float newAngle = newRotation.y + turn;
    if (turn < (float)M_PI / 180.0f * 2.0f) {
        mUnk14C8 = 1;
    }
    newRotation.y = newAngle;
    atn::Vector3 move(0.0f, 0.0f, 1.0f);
    Transform(atn::RotMatrix('y', newRotation.y), move);
    if (power > 1.0f / 3.0f) {
        move *= 1.0f / 3.0f * speed;
        mUnk14C8 = 1;
    } else {
        move *= 0.0f;
    }
    if (mActionMode != 7 && mActionMode != 8) {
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
    lbl_8087EE98->fn_8004D388(&entry, shape.mCenter, move, shape.mRadius, mask, &mColliCapsule, 0);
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

void LastCocoonImago::ControlMotion() {
    if (mCtrlMode == 6 && mControl && !mControl->VFunc13()) {
        return;
    }
    if (mUnk197C) {
        SetMotion(0x3B, 1, 0, 0.025f);
    } else if (mUnk14C8 != 0) {
        SetMotion(0x14, 1, 0, 0.025f);
    } else {
        SetMotion(2, 1, 0, 0.025f);
    }
}

void LastCocoonImago::UpdateCollision() {
    mUnk620 = mUnk5B0;
    float radius = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += radius;
    atn::Vector3 start = mUnk614;
    atn::Vector3 end = start;
    end.y += mUnk5B4 - 2.0f * radius;
    mColliCapsule.Set(start, end, radius);
    for (int i = 0; i < 11; i++) {
        float capsuleRadius = sCapsuleNodes[i].mRadius;
        start = mModel.GetNodeMatrix(sCapsuleNodes[i].mStart)->GetTranslation();
        end = mModel.GetNodeMatrix(sCapsuleNodes[i].mEnd)->GetTranslation();
        mCapsules[i].Set(start, end, capsuleRadius);
    }
    atn::Sphere sphere;
    sphere.mCenter = mUnk1948;
    sphere.mRadius = mUnk1954;
    mUnk18FC.SetShape(sphere);
    mUnk148C = mModel.GetNodeMatrix("head")->GetTranslation();
    mUnk1498 = 13.0f;
}

void LastCocoonImago::fn_8045B82C() {
    float power = 0.0f;
    float speed = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (!mStatus.fn_80316F74()) {
        speed *= 2.0f;
    }
    if (mCtrlMode == 7) {
        bool isPoint = false;
        if (mUnk18EC != 0 && mUnk14B8 == PlayerManager::instance_->GetHead()) {
            atn::Vector3 toPoint = mUnk18F4->mPosition - mPosition;
            atn::Vector3 toTarget = mUnk14B8->GetPosition() - mPosition;
            toPoint.y = 0.0f;
            toTarget.y = 0.0f;
            if (toPoint.GetSquareLength() < toTarget.GetSquareLength()) {
                if (toPoint.GetSquareLength() > 5.0f * 5.0f) {
                    toPoint.fn_800F7FF0();
                    toTarget.fn_800F7FF0();
                    if (toPoint.fn_801A03E8(toTarget) > 0.70710677f) {
                        isPoint = true;
                        power = 1.0f;
                        rotation = GetRotation(toPoint);
                    }
                } else {
                    power = 0.0f;
                    rotation = GetRotation(toPoint);
                    isPoint = true;
                }
            }
        }
        if (!isPoint) {
            atn::Vector3 direction = (mUnk14B8->GetPosition() - mPosition).GetNormalize();
            if ((mUnk14B8->GetPosition() - mPosition).fn_8000D3A4() < 60.0f) {
                power = 0.0f;
            } else {
                power = 1.0f;
            }
            rotation = GetRotation(direction);
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8045ABB4(rotation, power, mMoveSpeed * speed);
}

void LastCocoonImago::fn_8045BFFC() {
    if (mUnk14B8 == 0) {
        return;
    }
    if (!mUnk197C && mUnk1960 != 0 && mUnk1960->mState == 1) {
        atn::Vector3 difference = mUnk18F4->mPosition - mPosition;
        difference.y = 0.0f;
        if (difference.GetSquareLength() < 18.0f * 18.0f) {
            StartAction10(GetFront(mRotation));
            return;
        }
    }
    int time = !mStatus.fn_80316F74() ? 60 : 120;
    if (mUnk18EC != 0) {
        time *= 2;
    }
    if (mUnk14C0 <= time) {
        return;
    }
    if (mUnk14D0 >= 5 || mUnk14C0 > time * 2) {
        if (mUnk197C) {
            StartThrow();
        } else if (mUnk18EC != 0) {
            if (mUnk18F0 != 0) {
                StartAction10(GetFront(mRotation));
                SetFlagOnce(210);
            } else {
                StartThrow();
            }
        } else {
            StartThrow();
        }
        mUnk14D0 = 0;
    } else {
        atn::Vector3 target = mUnk14B8->GetPosition();
        atn::Vector3 direction = target - mPosition;
        float distance = direction.fn_8000D3A4();
        direction.fn_800F7FF0();
        atn::Vector3 front = GetFront(mRotation);
        // The angle is not converted to radians.
        if (front.fn_801A03E8(direction) >= (float)cos(60.0)) {
            if (distance < 60.0f) {
                StartAction9(direction);
                mUnk14D0++;
            } else if (distance < 120.0f) {
                if (!mUnk197C) {
                    StartAction10(direction);
                }
                mUnk14D0++;
            }
        }
    }
}

inline void LastCocoonImago::SetTransform(const atn::Vector3& position, const atn::Vector3& direction) {
    mPosition = position;
    mRotation = GetRotation(direction);
}

void LastCocoonImago::StartAppear(const atn::Vector3& a, const atn::Vector3& b) {
    ResetAction(6);
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 2, 1.0f, 0, 1, 0.025f, 1);
    mModel.SetMotionFrame(0, 0.0f);
    SetTransform(a, b);
    fn_80144710();
    mModel.fn_8000D430(atn::Model::MotionCallback());
}

void LastCocoonImago::fn_8045CB24() {
    float body;
    float rightArm;
    float leftArm;
    leftArm = rightArm = body =
                0.6f * MIN(1.0f, 0.5f * sinf((float)M_PI / 180.0f * (4.0f * mUnk1978)) + 0.5f) + 0.2f;
    switch (mActionMode) {
        case 9:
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
                mUnk1978 = 67;
            } else {
                float rate = MIN(1.0f, (mModel.GetMotionFrame(0) - 76.0f) / 30.0f);
                body *= rate;
                rightArm *= rate;
                leftArm *= rate;
                mUnk1978 = 67;
            }
            break;
        case 10:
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
                mUnk1978 = 67;
            } else {
                float rate = MIN(1.0f, (mModel.GetMotionFrame(0) - 65.0f) / 15.0f);
                body *= rate;
                rightArm *= rate;
                leftArm *= rate;
                mUnk1978 = 67;
            }
            break;
        case 12:
            if (mModel.GetMotionFrame(0) > 140.0f) {
                leftArm = rightArm = body =
                0.6f * MIN(1.0f, 0.5f * sinf((float)M_PI / 180.0f * (64.0f * mUnk1978)) + 0.5f) + 0.2f;
                float end = mModel.GetMotionEndFrame(0) - 120.0f;
                if (mModel.GetMotionFrame(0) > end) {
                    float rate = MAX(0.0f, 1.0f - (mModel.GetMotionFrame(0) - end) / 90.0f);
                    body *= rate;
                    rightArm *= rate;
                    leftArm *= rate;
                }
            } else {
                leftArm = rightArm = body =
                0.6f * MIN(1.0f, 0.5f * sinf((float)M_PI / 180.0f * (16.0f * mUnk1978)) + 0.5f) + 0.2f;
            }
            break;
        case 7:
        case 8:
        case 14:
            leftArm = rightArm = body =
                0.6f * MIN(1.0f, 0.5f * sinf((float)M_PI / 180.0f * (16.0f * mUnk1978)) + 0.5f) + 0.2f;
            break;
    }
    atn::Color bodyColor(body, body, body, 1.0f);
    atn::Color rightArmColor(rightArm, rightArm, rightArm, 1.0f);
    atn::Color leftArmColor(leftArm, leftArm, leftArm, 1.0f);
    atn::Color white(1.0f, 1.0f, 1.0f, 1.0f);
    fn_80094958(&mModel, "em206_body_l", &bodyColor, &white, &white);
    fn_80094958(&mModel, "em206_tail_l", &bodyColor, &white, &white);
    fn_80094958(&mModel, "em206_rarm_l", &rightArmColor, &white, &white);
    fn_80094958(&mModel, "em206_larm_l", &leftArmColor, &white, &white);
    mUnk1978++;
}

void LastCocoonImago::SetEnableExtraColli(int enable) {
    for (int i = 0; i < 11; i++) {
        if (enable != 0) {
            mCapsules[i].SetFlags(1);
        } else {
            mCapsules[i].ClearFlags(1);
        }
    }
}

void LastCocoonImago::vfunc57() {
    if (mUnk18F8->mState == 5 && mUnk18F8->GetCurrentModel() != 0) {
        mUnk18F8->GetCurrentModel()->SetMotionSpeed(0, 1.0f);
        if (mUnk18F8->GetCurrentModel()->GetMotionFrame(0) < 201.0f) {
            mUnk18F8->GetCurrentModel()->SetMotionFrame(0, 201.0f);
        }
    }
    if (mUnk14C0 == 120) {
        for (int i = 0; i < 11; i++) {
            mCapsules[i].ClearFlags(1);
        }
        SetFlagOnce(205);
    } else {
        mModel.GetMotionEndFrame(0);
    }
}

void LastCocoonImago::fn_8045D3A4() {
    XscaCamera* anim = fn_805BDCC0(mCamera.GetXsca(), 0);
    atn::Vector3 position;
    atn::Vector3 target;
    fn_805BF414(anim, &position, 1, 2, 3, mModel.GetMotionFrame(0));
    fn_805BF414(anim, &target, 7, 8, 9, mModel.GetMotionFrame(0));
    atn::Matrix3x4 matrix = atn::TransMatrix(mPosition);
    RotateYXZ(matrix, atn::Vector3(0.0f, mRotation.y, 0.0f));
    position.fn_80011410(matrix);
    target.fn_80011410(matrix);
    atn::Camera camera(GameTask::GetInstance()->GetCamera().mCamera);
    camera.SetPosition(position);
    camera.SetTarget(target);
    float angle = atn::math::DegreeToRadian(fn_805BF208(anim, 0, mModel.GetMotionFrame(0)));
    float aspectRate = camera.mAspectRate;
    camera.SetAngleOfView(2.0f * (float)atan((float)tan(0.5f * angle) / aspectRate));
    camera.CalcMatrix();
    if (mModel.GetMotionFrame(0) < mModel.GetMotionEndFrame(0)) {
        atn::RenderManager::instance_->SetCamera(camera);
    } else {
        for (int i = 0; i < 11; i++) {
            mCapsules[i].ClearFlags(1);
        }
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 30.0f) {
        SetFlagOnce(205);
    }
    if ((mUnk14BC == 0 && mModel.GetMotionFrame(0) > 139.0f) || (mUnk14BC == 1 && mModel.GetMotionFrame(0) > 144.0f) ||
        (mUnk14BC == 2 && mModel.GetMotionFrame(0) > 150.0f) || (mUnk14BC == 3 && mModel.GetMotionFrame(0) > 155.0f) ||
        (mUnk14BC == 4 && mModel.GetMotionFrame(0) > 170.0f) || (mUnk14BC == 5 && mModel.GetMotionFrame(0) > 190.0f) ||
        (mUnk14BC == 6 && mModel.GetMotionFrame(0) > 220.0f)) {
        mUnk14BC++;
        fn_80232B7C(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk196C, &mModel, 1.0f);
        if (mUnk14BC % 2 == 0) {
            atn::SE::Play("SE_EM206_011", mPosition, 1.0f, 0, -1);
        }
    }
    if (mModel.GetMotionFrame(0) >= 140.0f && mModel.GetMotionFrame(0) < mModel.GetMotionEndFrame(0) - 10.0f) {
        atn::RenderConfig::instance_->mUnk240 = 1;
    } else {
        atn::RenderConfig::instance_->mUnk240 = 0;
    }
    if (mModel.GetMotionFrame(0) >= 200.0f && (mStatus.mUnk0C & 0x20) != 0x20) {
        fn_80392D2C(&GameTask::instance_->mCamera, &camera, 1.0f / 30.0f);
        StartAction14();
        mModel.SetMotion(0, 0x30, 0.0f, 1, 0, 0.025f, 1);
        mUnk14BC = 2;
        gmk::ScriptParam param(3);
        mUnk18F8->ScriptTrigger(&param);
        atn::RenderConfig::instance_->mUnk240 = 0;
    }
}

void LastCocoonImago::fn_8045DF34() {
    if (mUnk14BC == 0) {
        if (mModel.GetMotionFrame(0) < 60.0f) {
            atn::Vector3 position = mUnk18F8->GetPosition();
            position = atn::Lerp(position, mPosition, 0.05f);
            position.y = mUnk1948.y;
            mUnk18F8->mPosition = position;
            mUnk1948 = position;
            atn::Vector3 rotation = mUnk18F8->GetRotation();
            float turn = atn::NormalizeAngle(mRotation.y - rotation.y) * 0.05f;
            rotation.y = atn::NormalizeAngle(rotation.y + turn);
            mUnk18F8->mRotation = rotation;
        } else {
            atn::Vector3 position = mUnk18F8->GetPosition();
            position = mPosition;
            position.y = mUnk1948.y;
            mUnk18F8->mPosition = position;
            mUnk1948 = position;
            atn::Vector3 rotation = mUnk18F8->GetRotation();
            rotation = mRotation;
            mUnk18F8->mRotation = rotation;
            if (mModel.GetMotionFrame(0) >= 85.0f) {
                mUnk14BC++;
                const db::Skill* skill = db::GetSkill(0x5BD);
                atn::Vector3 hitPosition = mPosition + GetFront(mRotation);
                BattleTask* battle = BattleTask::GetInstance();
                battle->Explode(PlayerManager::instance_->GetHead(), skill, battle->GetHitId(), hitPosition, mRotation,
                                0.0f, 0, 30, -1, -1, 1.0f);
            }
        }
    } else if (mUnk14BC == 1) {
        atn::Vector3 position = mUnk18F8->GetPosition();
        position = mPosition;
        position.y = mUnk1948.y;
        mUnk18F8->mPosition = position;
        mUnk1948 = position;
        atn::Vector3 rotation = mUnk18F8->GetRotation();
        rotation = mRotation;
        mUnk18F8->mRotation = rotation;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14BC++;
            mModel.SetMotion(0, 0x30, 1.0f, 1, 0, 0.1f, 1);
            SetFlagOnce(208);
        }
    } else {
        mUnk18F8->GetCurrentModel()->SetMotionFrame(0, mUnk18F8->GetCurrentModel()->GetMotionEndFrame(0));
        CharaTask* player = PlayerManager::instance_->GetHead();
        atn::Vector3 difference(player->mPosition.x - mPosition.x, 0.0f, player->mPosition.z - mPosition.z);
        if (difference.fn_8000D3A4() < 80.0f) {
            int enable = player->fn_8016DDB0(0);
            if (player->mCtrlMode == 6 && player->mUnk560 == 4) {
                enable = 1;
            }
            difference.fn_800F7FF0();
            if (difference.fn_801A03E8(GetFront(mRotation)) < 0.0f) {
                enable = 0;
            }
            if (enable != 0) {
                if (GameUI::instance_ != 0) {
                    GameUI::Unk764 help(6, 0x11);
                    help.mUnk18 = 1;
                    GameUI::instance_->mUnk764 = help;
                }
                if (fn_801231D0(&Config::instance_->mUnk48C, 0) != 0) {
                    player->SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlThrustForCocoon(player, this, 0x5BC));
                    fn_8045ECC4();
                    if (GameUI::instance_ != 0) {
                        fn_803E3384(GameUI::instance_);
                    }
                }
            }
        }
    }
}

void LastCocoonImago::fn_8045E548() {
    if (mUnk14BC == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14EC = 210;
            mUnk14BC = 1;
            mModel.SetMotion(0, 0x14B, 0.0f, 1, 1, 0.025f, 1);
        }
    } else if (mUnk14BC == 1) {
        mUnk14EC--;
        if (mUnk14EC < 0) {
            InitSphereState();
            mUnk14BC = 2;
            mModel.SetMotion(0, 0x14C, 0.0f, 0, 1, 0.025f, 1);
        }
    } else if (mUnk14BC == 2) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            atn::Vector3 direction = GetFront(mRotation);
            direction *= 15.0f;
            StartAction10(direction);
            return;
        }
    }
    fn_8045ABB4(mUnk14E0, 0.0f, mMoveSpeed);
}

void LastCocoonImago::fn_8045E780() {
    mModel.SetMotionSpeed(0, mStatus.fn_8012DB04());
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        EndAction();
    }
    if (mModel.GetMotionFrame(0) >= 28.0f && mModel.GetMotionFrame(0) <= 58.0f) {
        float time = mModel.mMotionSets[0].mSpeed * atn::RenderConfig::instance_->mFrameStep;
        atn::Vector3 front = GetFront(mRotation);
        mPosition += front * 3.75f * time;
        float turn = time * (0.15f * (GetRotation(mUnk14D4).y - mRotation.y));
        mRotation.y = atn::NormalizeAngle(mRotation.y + turn);
        if (mModel.GetMotionFrame(0) >= 35.0f && mModel.GetMotionFrame(0) <= 46.0f) {
            const db::Skill* skill = db::GetSkill(0x5B6);
            fn_80144710();
            BattleTask::instance_->Attack(0, 0, this, skill, mUnk590, 0.0f, 30, -1);
        }
    }
}

void LastCocoonImago::fn_8045EB60() {
    bool isDown = mActionMode == 14;
    mUnk14BC = 0;
    mUnk14C0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, isDown ? 0x31 : 0x37, 0.0f, 0, 0, 0.025f, 1);
    mModel.SetMotionSpeed(0, 0.5f);
    if (isDown) {
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotionFrame(0, 200.0f);
        gmk::ScriptParam param;
        param.mState = 5;
        mUnk18F8->ScriptTrigger(&param);
    }
    mUnk574 = lbl_807C7030;
}

void LastCocoonImago::fn_8045ECC4() {
    mUnk14BC = 0;
    mUnk14C0 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 12;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x31, 0.0f, 0, 0, 0.1f, 1);
    mUnk574 = lbl_807C7030;
    gmk::ScriptParam param;
        param.mState = 5;
    mUnk18F8->ScriptTrigger(&param);
}

void LastCocoonImago::fn_8045EDEC(int index) {
    GameTask* game = GameTask::instance_;
    atn::Sphere target;
    target.mCenter = mDamageSpheres[index].mPosition;
    target.mRadius = mDamageSpheres[index].mRadius;
    GameUI::Unk764 guide;
    if (game->mCamera.mMode == 3 || game->mCamera.mMode == 1 || game->mCamera.mMode == 4) {
        atn::ColliSegment line;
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
        atn::Vector2 size(atn::fn_80011220(screen0.x - screen1.x) * 0.5f, atn::fn_80011220(screen0.y - screen1.y) * 0.5f);
        bool isLockOn = false;
        if (atn::fn_80051B70(line, sphere) && IsPointVisible(line.mStart, sphere.mCenter, sphere.mRadius)) {
            isLockOn = true;
            atn::Vector3 screen(center.x, center.y, screen0.z);
            fn_803E3050(GameUI::instance_, target.mCenter, screen, size, distance);
            int button = Config::instance_->mUnk0B0 != 0 ? fn_801240B4(&Config::instance_->mUnk48C, 0x24) : 1;
            if (button != 0 && mUnk18D0 == 0 && index < 3) {
                GameTask::instance_->SetLocalFlag(sDamageSphereNodes[index].mFlag, 1);
                mUnk18D0 = 1;
            }
        }
        if (!isLockOn && distance < 800.0f && IsPointVisible(line.mStart, sphere.mCenter, sphere.mRadius)) {
            atn::Vector3 screen(center.x, center.y, screen0.z);
            fn_803E3050(GameUI::instance_, target.mCenter, screen, size, distance);
        }
    }
}

void LastCocoonImago::fn_8045F4CC() {
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (gimmick->mKind == 1 && gimmick->Slot21() != 0) {
            const atn::ColliSphere* colli = static_cast<atn::ColliSphere*>(gimmick->Slot18());
            if (colli != 0) {
                bool isHit = false;
                atn::Sphere sphere = colli->GetShape();
                atn::ColliCapsuleShape capsule = mColliCapsule.mShape;
                if (atn::fn_80051B14(sphere, capsule)) {
                    isHit = true;
                }
                capsule = mCapsules[6].mShape;
                if (atn::fn_80051B14(sphere, capsule)) {
                    isHit = true;
                }
                capsule = mCapsules[8].mShape;
                if (atn::fn_80051B14(sphere, capsule)) {
                    isHit = true;
                }
                if (isHit) {
                    gmk::ScriptParam param;
                    param.mState = 4;
                    gimmick->ScriptTrigger(&param);
                }
            }
        }
    }
}

bool LastCocoonImago::vfunc55() {
    if (mActionMode == 11 && 80.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 105.0f) {
        return true;
    }
    return false;
}

void LastCocoonImago::GetMeteorShootPositions(atn::Vector3* positions, const atn::Vector3& a) const {
    positions[0] = mModel.GetNodeMatrix("rightshoulder")->GetTranslation();
    positions[1] = mModel.GetNodeMatrix("spine1")->GetTranslation();
    positions[2] = mModel.GetNodeMatrix("leftshoulder")->GetTranslation();
    positions[3] = mModel.GetNodeMatrix("hips")->GetTranslation();
}

atn::Vector3 LastCocoonImago::GetKagenuiTargetPosition(const CharaTask* a) const {
    atn::Vector3 position = mModel.GetNodeMatrix("head")->GetTranslation();
    position.y += 10.0f;
    return position;
}

LastCocoonImago::~LastCocoonImago() {}
