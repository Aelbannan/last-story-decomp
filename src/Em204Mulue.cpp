#include "Em204Mulue.h"
#include "SpecialEnemyBase.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "Bullet.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

struct SkillOption;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Calculates what a skill does to a character.
int fn_8003EA3C(AttackInfo::Unk64* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                unsigned int flags, const SkillOption* option, int, int);
extern const SkillOption lbl_807C6B90;  // default options
void fn_8004D124(atn::ColliList* list);  // collects the active objects again
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
void fn_800CB6E4(atn::SoundHandle* handle, const atn::Vector3* position);
// Shows the numbers of a hit.
void fn_80108C10(BattleTask* battle, const AttackInfo::Unk64* result, const atn::Vector3* position,
                 CharaTask* attacker, CharaTask* target, int, int);
void fn_801426A4(CharaTask* chara, const atn::Vector3* rotation, float distance, float speed);
void fn_801595BC(CharaTask* chara, const atn::Matrix3x4* point, int, int motion, int);  // is caught
void fn_8015A46C(CharaTask* chara, const atn::Vector3* direction);  // is thrown
void fn_8015AC48(CharaTask* chara, int);  // is released
void fn_80166A54(CharaTask* chara);
void fn_8016BEDC(CharaTask* chara, CharaTask* target, const atn::Vector3* offset);
atn::Vector3 fn_801781B0(const CharaTask* chara);  // center of mColliCapsule
void fn_803E3384(GameUI* ui);  // takes over the button help and clears it
// Static function of SpecialEnemyBase.
}

static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

static inline atn::Color ToColor(GXColor color) {
    atn::Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

static inline void Transform(const atn::Matrix3x4& matrix, atn::Vector3& v) {
    PSMTXMultVec(matrix.m, (const Vec*)&v, (Vec*)&v);
}

static inline atn::Vector3 operator*(const atn::Matrix3x4& matrix, const atn::Vector3& v) {
    atn::Vector3 result(v);
    Transform(matrix, result);
    return result;
}

static inline void Rotate(atn::Vector3& v, char axis, float angle) {
    atn::Matrix3x4 matrix;
    PSMTXRotRad(matrix.m, axis, angle);
    Transform(matrix, v);
}

static inline atn::Matrix3x4 ScaleMatrix(const atn::Vector3& scale) {
    atn::Matrix3x4 result;
    PSMTXScale(result.m, scale.x, scale.y, scale.z);
    return result;
}

static inline void Scale(atn::Matrix3x4& matrix, const atn::Vector3& scale) {
    matrix = matrix * ScaleMatrix(scale);
}

static inline void SetTranslation(atn::Matrix3x4& matrix, const atn::Vector3& v) {
    matrix.m[0][3] = v.x;
    matrix.m[1][3] = v.y;
    matrix.m[2][3] = v.z;
}

static inline bool IsHelpless(const CharaStatus& status) {
    return (status.mUnk0C & 0x80000) == 0x80000 || (status.mUnk0C & 0x1000000) == 0x1000000;
}

// 0 to max in 1000 steps.
static inline float Random(float max) {
    return max * ((rand() % 1001) / 1000.0f);
}

static inline void Attack(CharaTask* attacker, const db::Skill* skill, int hitId) {
    BattleTask::instance_->Attack(0, 0, attacker, skill, hitId, 0.0f, 30, -1);
}

static inline void SetEnable(atn::ColliBase& colli, int enable) {
    if (enable) {
        colli.SetFlags(1);
    } else {
        colli.ClearFlags(1);
    }
}

static inline void StartAttention(GameCamera& camera, CharaTask* chara, const atn::Vector3& position,
                                  bool immediate = false) {
    camera.mTarget = chara;
    GameCamera::Attention& attention = camera.mAttention;
    attention.mPrevEnable = attention.mEnable;
    attention.mEnable = true;
    attention.mPosition = position;
    attention.mUnk24 = 0.0f;
    attention.mTime = immediate ? attention.mDuration : 0;
}

inline void Em204Mulue::SetCapsuleEnable(int enable) {
    SetEnable(mUnk168C, enable);
    SetEnable(mUnk16E4, enable);
    SetEnable(mUnk173C, enable);
    SetEnable(mUnk1794, enable);
    SetEnable(mUnk17EC, enable);
}

inline void Em204Mulue::StartMotion(int motionNo, int loop, float speed) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, speed);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
}

inline void Em204Mulue::ClearEffects() {
    atn::EffectManager::instance_->GroupClear(this, 101, 0);
    atn::EffectManager::instance_->GroupClear(this, 102, 0);
    atn::EffectManager::instance_->GroupClear(this, 103, 0);
    mUnk1538.Stop(0, 0);
}

inline void Em204Mulue::ResetAction() {
    mActionMode = 6;
    SetControlMode(3);
    ClearEffects();
    SetCapsuleEnable(1);
}

inline void Em204Mulue::ReleaseTarget() {
    if (mUnk1644 != 0) {
        fn_8015AC48(mUnk1644, -1);
        mUnk1644 = 0;
    }
}

// Ends the catch when the caught player is free again.
inline void Em204Mulue::UpdateRelease() {
    if (mUnk1644 != 0 && mUnk1644->mUnk560 != 17 && mUnk1644->mCtrlMode == 6) {
        fn_8015AC48(mUnk1644, -1);
        mUnk1644 = 0;
        mModel.ClearMotion(0, 0.0f);
        mUnk14C8 = 0;
        ResetAction();
    }
}

inline void Em204Mulue::StartDrain() {
    mUnk14C0 = 0;
    mActionMode = 12;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(332, 0, 0.5f);
}

inline void Em204Mulue::StartSpinEnd() {
    mUnk1538.Stop(0, 0);
    mUnk14C0 = 0;
    mActionMode = 19;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(321, 0, 1.0f);
}

inline void Em204Mulue::StartSpinTackle() {
    mUnk14C0 = 0;
    mUnk14B8 = 0;
    mActionMode = 18;
    SetControlMode(6);
    mUnk560 = 4;
    StartMotion(320, 1, 1.0f);
    SetCapsuleEnable(0);
    mUnk14F0 = 0;
    mUnk14D8 = -1;
    mUnk15D4 = GetHomePosition();
}

inline void Em204Mulue::StartStand() {
    mUnk14C0 = 0;
    mActionMode = 25;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(62, 0, 1.0f);
}

inline void Em204Mulue::StartThrust() {
    mUnk14C0 = 0;
    mActionMode = 24;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(61, 0, 0.0f);
    mModel.SetMotionSpeed(0, 0.0f);
    if (mCommentary) {
        GameTask::instance_->SetLocalFlag(mThrustFlag, 1);
    }
}

inline void Em204Mulue::StartDamage() {
    mUnk14C0 = 0;
    mActionMode = 22;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    atn::EffectManager::instance_->GroupClear(this, 103, 0);
    StartMotion(56, 0, 1.0f);
    ReleaseTarget();
}

inline void Em204Mulue::Turn() {
    mRotation.y += mUnk15EC ? 2.0f * (float)M_PI / 180.0f : -2.0f * (float)M_PI / 180.0f;
    mUnk15E8 -= 1.0f;
}

// Degrees from the direction the character looks in to the target.
inline float Em204Mulue::GetTargetAngle(const atn::Vector3& target) const {
    atn::Vector3 difference = target - mPosition;
    return atn::fn_802A7910(atn::fn_802A7964(atn::fn_80011034(difference.GetNormalize()).y - mRotation.y));
}

inline void Em204Mulue::SelectTacklePoint() {
    mUnk14D4 = rand() % mTacklePoint.size();
    mUnk14D8 = mUnk14D4;
    mUnk15D4 = mTacklePoint[mUnk14D8]->mPosition;
}

inline void Em204Mulue::NextTacklePoint() {
    mUnk14D8++;
    if ((int)mTacklePoint.size() <= mUnk14D8) {
        mUnk14D8 = 0;
    }
    if (mUnk14D8 == mUnk14D4) {
        mUnk14D8 = -1;
    }
    if (mUnk14D8 == -1) {
        mUnk15D4 = GetHomePosition();
    } else {
        mUnk15D4 = mTacklePoint[mUnk14D8]->mPosition;
    }
}

Em204Mulue::Em204Mulue(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mMoveTime(600), mUnk14C0(0), mUnk14C4(1), mUnk14C8(0),
      mUnk14CC(0), mUnk14D0(0), mUnk14D4(-1), mUnk14D8(-1), mSpinTackleHpRate(0.5f), mUnk14E0(0), mSpinTackleMax(0),
      mUnk14E8(0), mSpinTackleInterval(0), mUnk14F0(0), mUnk14F4(0), mMoveDistMax(1.0e16f), mUnk15E4(0),
      mUnk15E8(0.0f), mUnk15EC(1), mUnk15F4(1.0f, 1.0f, 1.0f, 1.0f), mUnk1604(1.0f, 1.0f, 1.0f, 1.0f), mUnk1644(0),
      mUnk1648(1), mSpinTackleID(0), mStunFlag(100), mThrustFlag(101), mHintFlag(0), mDebugDisp(0), mCommentary(0) {
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mUnk1614.SetIdentity();
    mUnk14FC.LoadRequest("ef_sk015a.efp");
    mUnk1508.LoadRequest("ef_sk002b.eff");
    mUnk1514.LoadRequest("ef_sk008d.efp");
    mUnk1520.LoadRequest("ef_uc011.efp");
    mUnk152C.LoadRequest("ef_cm009.efp");
    mUnk1654.LoadRequest("ef_sc012.efp");
    Event::String path("database/chara/special/");
    Event::String name("db_em204_00_00.csv");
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
    mUnk1844.VFunc01(fileName.c_str());
}

Em204Mulue::~Em204Mulue() {}

bool Em204Mulue::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk14FC.IsLoading() &&
        !mUnk1508.IsLoading() && !mUnk1514.IsLoading() && !mUnk1520.IsLoading() && !mUnk152C.IsLoading() &&
        !mUnk1654.IsLoading() && !mUnk1844.IsLoading()) {
        mColliCapsule.ClearFlags(0x80000000);
        mUnk168C.SetFlags(3);
        mUnk168C.SetOwner(this);
        mUnk16E4.SetFlags(3);
        mUnk16E4.SetOwner(this);
        mUnk173C.SetFlags(3);
        mUnk173C.SetOwner(this);
        mUnk1794.SetFlags(3);
        mUnk1794.SetOwner(this);
        mUnk17EC.SetFlags(3);
        mUnk17EC.SetOwner(this);
        fn_802A7970();
        mTacklePoint.clear();
        if (mUnk1844.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            atn::Csv csv((const char*)mUnk1844.GetBuffer(), mUnk1844.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "StaggTime") == 0) {
                    mStaggTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "DownTime") == 0) {
                    mDownTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "MoveTime") == 0) {
                    mMoveTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ReleaseDamage") == 0) {
                    mReleaseDamage = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "TacklePoint") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* point = GameTask::instance_->mUnk10D8->FindPoint(id);
                        if (point != 0) {
                            mTacklePoint.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "SpinPoint") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* point = GameTask::instance_->mUnk10D8->FindPoint(id);
                        if (point != 0) {
                            mSpinPoint.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "TackleID") == 0) {
                    mTackleID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "BackID") == 0) {
                    mBackID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "BiteID") == 0) {
                    mBiteID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "PressID") == 0) {
                    mPressID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "WaveID") == 0) {
                    mWaveID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "StingID") == 0) {
                    mStingID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "SpinTackleID") == 0) {
                    mSpinTackleID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "Commentary") == 0) {
                    if (strcmp(csv.GetNextCell(), "on") == 0) {
                        mCommentary = 1;
                    }
                } else if (strcmp(cell, "StunFlag") == 0) {
                    mStunFlag = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThrustFlag") == 0) {
                    mThrustFlag = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "HintFlag") == 0) {
                    mHintFlag = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "MoveDistMax") == 0) {
                    mMoveDistMax = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "SpinTackleHpRate") == 0) {
                    mSpinTackleHpRate = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "SpinTackleMax") == 0) {
                    mSpinTackleMax = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "SpinTackleInterval") == 0) {
                    mSpinTackleInterval = atn::atoi(csv.GetNextCell());
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        mUnk54C |= 0x200;
        if (mSpinPoint.size() != 0) {
            mUnk15C4 = mSpinPoint[0]->mPosition;
        }
        mUnk15F4 = ToColor(mModel.fn_80092954("em204_koura")->mUnk18);
        atn::MindowsFolder* folder = mUnk184C.CreateFolder("em204");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        folder->AddBool("Commentary", &mCommentary, 0, 0);
        folder->AddInt("ToStaggTime", &mToStaggTime, 5, 100, 1, 0, 0);
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

// Action mode 6.
void Em204Mulue::Move() {
    switch (mCtrlMode) {
        case 6:
        case 7:
            break;
        default:
            SetControlMode(3);
            fn_80170A20(mUnk14B0, -1.0f, 0);
            break;
    }
    fn_802A711C();
    const atn::Vector3& colliCenter = fn_801781B0(this);
    atn::Vector3 center(colliCenter);
    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
    Rotate(direction, 'y', mRotation.y);
    SpecialEnemyBase::fn_805A507C(center, direction, 100, 1.2f * mUnk5B0, (float)M_PI);
    fn_802A74A4();
}

void Em204Mulue::LoopExecute() {
    fn_8014C0B4(27, 20);
    fn_8014C0B4(28, 455);
    fn_8014C0B4(29, 455);
    fn_8014C0B4(30, 455);
    mUnk50C = 0.7f;
    switch (mActionMode) {
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 26:
            break;
        default:
            mUnk14B0 = mAIData.mTarget;
            break;
    }
    mUnk14C0++;
    if (mAIData.mUnkC0 == 0 || mUnk14B0 == 0) {
        SetControlMode(3);
        mModel.ClearMotion(0, 0.0f);
        StartMotion(2, 1, 1.0f);
        ResetAction();
    } else if (mUnk14B0 != 0) {
        switch (mActionMode) {
            case 7:
                fn_802A820C();
                break;
            case 8:
                fn_802A8718();
                break;
            case 9:
                if (fn_80158BB4()) {
                    SetCapsuleEnable(1);
                    fn_8004D124(atn::ColliList::GetInstance());
                    ResetAction();
                }
                if (mModel.GetMotionFrame(0) >= 23.0f && mModel.GetMotionFrame(0) <= 27.0f) {
                    Attack(this, mBiteID, mUnk590);
                }
                break;
            case 10:
                fn_802A8BBC();
                break;
            case 20:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    ResetAction();
                }
                break;
            case 11:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartDrain();
                }
                UpdateRelease();
                break;
            case 12:
                fn_802A91D0();
                break;
            case 13:
                fn_802A94C8();
                break;
            case 14:
                fn_802A97C8();
                break;
            case 15:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    switch (mUnk14F8) {
                        case 0:
                            fn_802AB794(2);
                            break;
                        case 2:
                            StartSpinTackle();
                            break;
                        default:
                            fn_802AB5E8();
                            break;
                    }
                }
                break;
            case 17:
                if (mUnk14C0 > 35.0f) {
                    atn::EffectManager::instance_->GroupClear(this, 102, 0);
                    if (mUnk1648 != 1 || mUnk14C0 > 70.0f) {
                        StartSpinEnd();
                        break;
                    }
                }
                if (mUnk1648 > 0 && mUnk14C0 <= 35.0f) {
                    fn_802A9ADC(mUnk14C0 % 10 == 5, mUnk1648 >= 1);
                }
                break;
            case 18:
                fn_802AA1B8();
                break;
            case 19:
                if (mModel.GetMotionFrame(0) >= 15.0f) {
                    fn_802AB97C();
                }
                break;
            case 21:
                if (mUnk14B8 == 0) {
                    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                        StartMotion(55, 0, 0.5f);
                        mUnk14B8 = 1;
                        mUnk14C0 = 0;
                    }
                } else if (mUnk14B8 == 1) {
                    if (mUnk14C0 > mStaggTime && (mUnk1648 != 0 || mUnk14C0 > mStaggTime * 2)) {
                        ResetAction();
                        mUnk15E4 = 0;
                    }
                }
                break;
            case 22:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mUnk14C0 = 0;
                    mActionMode = 23;
                    SetControlMode(6);
                    mUnk560 = 4;
                    mUnk590 = BattleTask::instance_->GetHitId();
                    StartMotion(59, 1, 1.0f);
                    wchar_t text[256];
                    memset(text, 0, sizeof(text));
                    const wchar_t* format = lbl_8087F1E4->GetText(119);
                    atn::swprintf(text, format, mUnk60->mName);
                    BattleTask::instance_->fn_80109828((const char*)text);
                }
                break;
            case 23:
                if (mUnk14C0 > mDownTime) {
                    StartStand();
                }
                break;
            case 24:
                mModel.SetMotionFrame(0, mUnk14B4->mModel.GetMotionFrame(0));
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) || mUnk14B4->mCtrlMode != 6 ||
                    mUnk14B4->mUnk560 != 75) {
                    StartStand();
                }
                break;
            case 25:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    ResetAction();
                    mUnk15E4 = 0;
                }
                break;
            case 26:
                if (mUnk15E8 < 0.0f) {
                    ResetAction();
                } else {
                    Turn();
                }
                break;
            case 16:
                fn_802AA534();
                break;
            case 27:
                vfunc57();
                break;
            default:
                Move();
                break;
        }
    }
    mUnk15E4++;
    fn_8014C540();
    fn_80145334();
    fn_802A7970();
    if (mActionMode == 11 || mActionMode == 12 || mActionMode == 13) {
        atn::Matrix3x4 matrix(*mModel.GetNodeMatrix("catchpoint"));
        atn::Vector3 position = matrix.GetTranslation();
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
        atn::Vector3 scale(1.0f / mScale.x, 1.0f / mScale.y, 1.0f / mScale.z);
        Scale(matrix, scale);
        mUnk1614 = matrix;
        SetTranslation(mUnk1614, position);
    }
    if (mActionMode == 23) {
        CharaTask* player = PlayerManager::instance_->GetHead();
        atn::Vector3 difference = mPosition - player->mPosition;
        if (difference.fn_8000D3A4() < 50.0f && !player->mUnk12A7_40 && !player->mUnk12A4_80 &&
            (player->mCtrlMode != 6 || player->mUnk560 == 4)) {
            if (GameUI::instance_ != 0) {
                GameUI::instance_->mUnk764 = GameUI::Unk764(6, 17);
            }
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                atn::Vector3 offset(0.0f, 24.0f, -20.0f);
                fn_8016BEDC(player, this, &offset);
                mUnk14B4 = player;
                StartThrust();
                atn::SE::Play("SE_UICOM_011", 1.0f, 0, -1);
                if (GameUI::instance_ != 0) {
                    fn_803E3384(GameUI::instance_);
                }
            }
        }
    }
}

void Em204Mulue::Draw() {
    if (mModel.fn_80092954("em204_koura") != 0) {
        atn::Color color = mUnk15F4;
        if (mActionMode == 18) {
            color = atn::Color(0.95f, 0.1f, 0.1f, 1.0f);
        }
        mUnk1604 = atn::Lerp(mUnk1604, color, 0.1f);
        mModel.fn_80092954("em204_koura")->SetUnk18(ToGXColor(mUnk1604));
    }
    fn_80149A30();
}

void Em204Mulue::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 22) {
        return;
    }
    info.mUnk10 = lbl_807C7030;
    info.mUnk50 |= 0x10;
    if (mActionMode != 21 && mActionMode != 24 && mActionMode != 23 && !IsHelpless(mStatus)) {
        info.mUnk48 = 1;
    }
    if (info.mSkill != 0 && info.mSkill->mId == 204) {
        info.mUnk50 |= 0x80;
    }
    fn_80151448(info);
    DamagedSub(info);
    if (info.mSkill != 0 && info.mSkill->mId == 204) {
        info.mUnk94 |= 0x80;
    }
}

void Em204Mulue::DamagedSub(AttackInfo& info) {
    if (info.mUnk64.mUnk04 != 0) {
        mUnk14D0 += info.mUnk64.mUnk04;
        if (mActionMode == 21) {
            if (info.mAttacker != 0 && info.mAttacker->mType == 0) {
                StartDamage();
                mUnk1648++;
            }
        } else if (mActionMode == 11 || mActionMode == 12) {
            mUnk14C8 += info.mUnk64.mUnk04;
            if (mUnk14C8 > mReleaseDamage && mUnk1644 != 0) {
                fn_8015AC48(mUnk1644, -1);
                mUnk1644 = 0;
                mUnk14C8 = 0;
                mModel.ClearMotion(0, 0.0f);
                ResetAction();
            }
        }
        if (mUnk14D0 >= mStatus.mUnkE8.mUnk84 / 2 && mUnk14C4 == 1) {
            mUnk14C4 = 3;
            mUnk14CC = 0;
        }
        if (mStatus.mHP <= 0.0f && (mActionMode == 12 || mActionMode == 10) && mUnk1644 != 0) {
            fn_8015AC48(mUnk1644, -1);
            mUnk1644 = 0;
            mUnk14C8 = 0;
        }
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_802ABF6C();
    }
}

void Em204Mulue::StartGuarded(int a) {}

void Em204Mulue::fn_802A711C() {
    atn::Vector3 rotation = mRotation;
    float distance = 0.0f;
    float moveRate = 1.0f;
    if (mCtrlMode == 7) {
        atn::Vector3 difference = mUnk14B0->mPosition - mPosition;
        distance = difference.fn_8000D3A4();
        if (distance < 0.0001f) {
            rotation = mRotation;
        } else {
            rotation = atn::fn_80011034(difference.GetNormalize());
        }
        moveRate = 0.5f;
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    SetCapsuleEnable(0);
    fn_8004D124(atn::ColliList::GetInstance());
    fn_8013CB68(distance, rotation, mMoveSpeed * moveRate, 1);
    SetCapsuleEnable(1);
    fn_8004D124(atn::ColliList::GetInstance());
}

void Em204Mulue::fn_802A74A4() {
    if (mUnk14B0 == 0) {
        return;
    }
    atn::Vector3 move = mPosition - mUnk15C4;
    if (move.fn_8000D3A4() >= mMoveDistMax) {
        mUnk14F4 = 6;
        mUnk15E4 = 0;
        fn_802AC0E0();
    } else {
        atn::Vector3 target(mUnk14B0->GetPosition());
        atn::Vector3 difference = target - mPosition;
        float distance = difference.fn_8000D3A4();
        float angle = atn::fn_802A7910(
            atn::fn_802A7964(atn::fn_80011034(difference.GetNormalize()).y - GetDirection().y));
        CharaTask* player = PlayerManager::instance_->GetHead();
        if (mUnk15E4 >= 60 && (player->fn_801789D8(156, 0) || player->fn_801789D8(160, 0))) {
            if (!GameTask::instance_->GetLocalFlag(220)) {
                GameTask::instance_->SetLocalFlag(220, 1);
            }
            mUnk14F4 = 6;
            mUnk15E4 = 0;
        } else if (mUnk15E4 < mMoveTime) {
            switch (mUnk14CC % 5) {
                case 0:
                    if (70.0f < distance && distance < mMoveDistMax) {
                        mUnk14F4 = 2;
                    } else {
                        mUnk14F4 = 1;
                    }
                    break;
                case 1:
                case 2:
                case 4:
                    mUnk14F4 = 1;
                    break;
                case 3:
                    mUnk14F4 = 3;
                    break;
            }
        } else {
            mUnk14F4 = 6;
            mUnk15E4 = 0;
        }
        fn_802AC0E0();
    }
}

void Em204Mulue::fn_802A7970() {
    mUnk620 = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    float radius;
    atn::Vector3 start;
    atn::Vector3 end;
    start = mUnk614;
    end = mModel.GetNodeMatrix("head")->GetTranslation();
    end.y -= 1.0f;
    mColliCapsule.Set(start, end, mUnk620);
    radius = 7.0f;
    start = mModel.GetNodeMatrix("leftforearm")->GetTranslation();
    end = mModel.GetNodeMatrix("leftmiddle1")->GetTranslation();
    mUnk168C.Set(start, end, radius);
    radius = 7.0f;
    start = mModel.GetNodeMatrix("rightforearm")->GetTranslation();
    end = mModel.GetNodeMatrix("rightmiddle1")->GetTranslation();
    mUnk16E4.Set(start, end, radius);
    radius = 5.0f;
    start = mModel.GetNodeMatrix("leftleg")->GetTranslation();
    end = mModel.GetNodeMatrix("leftfoot")->GetTranslation();
    mUnk173C.Set(start, end, radius);
    radius = 5.0f;
    start = mModel.GetNodeMatrix("rightleg")->GetTranslation();
    end = mModel.GetNodeMatrix("rightfoot")->GetTranslation();
    mUnk1794.Set(start, end, radius);
    radius = 9.0f;
    start = mModel.GetNodeMatrix("joint2")->GetTranslation();
    end = mModel.GetNodeMatrix("joint4")->GetTranslation();
    mUnk17EC.Set(start, end, radius);
}

void Em204Mulue::UpdateDamageSphere() {
    if (mDamageSpheres.size() == 0) {
        return;
    }
    atn::Vector3 position = mModel.GetNodeMatrix("spine1")->GetTranslation();
    mDamageSpheres[0].mRadius = 1.5f * mUnk5B0;
    mDamageSpheres[0].mPosition = position + mUnk5A4;
    mDamageSpheres[0].mPosition.y = mPosition.y + mDamageSpheres[0].mRadius;
}

atn::Vector3 Em204Mulue::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mModel.GetNodeMatrix("spine1")->GetTranslation();
        position.y = mPosition.y;
    } else {
        position = mPosition;
    }
    return position;
}

int Em204Mulue::GetAttackedSpecialType(CharaTask* attacker) {
    return false;
}

void Em204Mulue::StartAttackedSpecialType(int type, CharaTask* attacker) {
    if (type == 2 && mActionMode != 24) {
        StartThrust();
    }
}

void Em204Mulue::fn_802A820C() {
    if (mUnk14B8 == 0) {
        if (mUnk15E8 < 0.0f) {
            mUnk14B8 = 1;
            fn_80232B7C(this, 101);
            atn::EffectManager::instance_->PlayEfp(mUnk14FC, &mModel, 1.0f);
            mUnk14C0 = 0;
        } else {
            Turn();
        }
    } else if (mUnk14B8 == 1) {
        float moveRate = 0.8f;
        atn::Vector3 direction = mUnk15D4 - mPosition;
        direction.y = 0.0f;
        float distance = direction.fn_8000D3A4();
        direction.fn_800F7FF0();
        atn::DirectionToRotation(direction);
        if (distance < 10.0f) {
            mUnk12A7_10 = 0;
            ResetAction();
        } else {
            mUnk12A7_10 = 1;
            SetCapsuleEnable(0);
            fn_8004D124(atn::ColliList::GetInstance());
            fn_801426A4(this, &direction, distance, mMoveSpeed * moveRate);
            SetCapsuleEnable(1);
            fn_8004D124(atn::ColliList::GetInstance());
        }
        atn::Vector3 position = mModel.GetNodeMatrix("head")->GetTranslation();
        BattleTask::instance_->Explode(this, mTackleID, 1000, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em204Mulue::fn_802A8718() {
    if (mUnk14B8 == 0) {
        if (mUnk15E8 < 0.0f) {
            mUnk14B8 = 1;
            mUnk14C0 = 0;
        } else {
            Turn();
        }
    } else if (mUnk14B8 == 1) {
        float moveRate = 0.8f;
        atn::Vector3 direction = mUnk15D4 - mPosition;
        direction.y = 0.0f;
        float distance = direction.fn_8000D3A4();
        direction.fn_800F7FF0();
        atn::DirectionToRotation(direction);
        if (distance < 10.0f) {
            mUnk12A7_10 = 0;
            ResetAction();
        } else {
            mUnk12A7_10 = 1;
            SetCapsuleEnable(0);
            fn_8004D124(atn::ColliList::GetInstance());
            fn_801426A4(this, &direction, distance, mMoveSpeed * moveRate);
            SetCapsuleEnable(1);
            fn_8004D124(atn::ColliList::GetInstance());
        }
        atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
        BattleTask::instance_->Explode(this, mBackID, 1000, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em204Mulue::fn_802A8BBC() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        CharaTask* target = 0;
        float minimum = 1.0e16f;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (!player->IsUnkD()) {
                continue;
            }
            atn::Vector3 difference = player->mPosition - mPosition;
            float angle = atn::fn_802A7910(
                atn::fn_802A7964(atn::fn_80011034(difference.GetNormalize()).y - mRotation.y));
            float distance = difference.GetSquareLength();
            if (-50.0f < angle && angle < 50.0f && distance < 2500.0f) {
                if (player == mUnk14B0) {
                    target = mUnk14B0;
                    break;
                }
                if (distance < minimum) {
                    target = player;
                    minimum = distance;
                }
            }
        }
        if (target != 0) {
            if ((target->mStatus.mUnk0C & 0x80) == 0x80) {
                target->mStatus.ClearCondition(0x80);
                fn_80166A54(target);
            }
            fn_801595BC(target, &mUnk1614, 20, -1, -1);
            mUnk1644 = target;
            mUnk14B0 = target;
            mUnk14C0 = 0;
            mActionMode = 11;
            SetControlMode(6);
            mUnk560 = 4;
            mUnk590 = BattleTask::instance_->GetHitId();
            StartMotion(331, 0, 0.5f);
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            if (PlayerManager::instance_->GetHead()->mUnk560 != 17) {
                atn::swprintf(text, lbl_8087F1E4->GetText(114), mUnk60->mName);
                BattleTask::instance_->fn_80109828((const char*)text);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(115), mUnk60->mName);
                BattleTask::instance_->fn_80109828((const char*)text);
            }
        } else {
            mUnk14C0 = 0;
            mActionMode = 20;
            SetControlMode(6);
            mUnk560 = 4;
            mUnk590 = BattleTask::instance_->GetHitId();
            ReleaseTarget();
            StartMotion(329, 0, 0.5f);
        }
    }
}

void Em204Mulue::fn_802A91D0() {
    if (mUnk14C0 > 160) {
        mUnk14C0 = 0;
        mActionMode = 13;
        SetControlMode(6);
        mUnk560 = 4;
        mUnk590 = BattleTask::instance_->GetHitId();
        StartMotion(328, 0, 0.5f);
        SetCapsuleEnable(0);
    }
    if (mUnk1644 != 0 && mUnk14C0 % 30 == 0) {
        CharaStatus& status = mUnk1644->mStatus;
        int damage = mStatus.mUnkE8.mUnk78 * 20;
        int hp = (int)status.mHP;
        damage = (damage < hp - 1 ? damage : hp - 1) < 0 ? 0 : (damage < hp - 1 ? damage : hp - 1);
        status.fn_8012DF7C(damage, 0, 0);
        atn::Vector3 position = mUnk1644->fn_80148B0C(0)->mPosition;
        position += atn::Vector3(0.0f, 15.0f, 0.0f);
        AttackInfo::Unk64 result;
        result.mUnk00 = 1;
        result.mUnk04 = damage;
        fn_80108C10(BattleTask::instance_, &result, &position, this, mUnk1644, 0, 0);
    }
    UpdateRelease();
}

void Em204Mulue::fn_802A94C8() {
    if (fn_80158BB4()) {
        ResetAction();
    }
    if (mUnk1644 != 0 && mModel.GetMotionFrame(0) > 31.0f && mModel.GetMotionFrame(0) <= 32.0f) {
        AttackInfo::Unk64 result;
        result.mUnk00 = 1;
        const db::Skill* skill = db::GetSkill(1204);
        fn_80144710();
        fn_8003EA3C(&result, skill, this, mUnk14B0, 0, &lbl_807C6B90, 0, 0);
        atn::Vector3 position = mUnk14B0->fn_80148B0C(0)->mPosition;
        position += atn::Vector3(0.0f, 15.0f, 0.0f);
        fn_80108C10(BattleTask::instance_, &result, &position, this, mUnk1644, 0, 0);
        atn::Vector3 direction(0.0f, 0.0f, 10.0f);
        Rotate(direction, 'y', mRotation.y);
        atn::Vector3 start = mPosition;
        start.y += 3.0f;
        atn::Vector3 end = mUnk1644->mPosition;
        end.y += 3.0f;
        atn::ColliEntry entry;
        if (fn_8004ED34(atn::ColliList::GetInstance(), &entry, &start, &end, 0x80000000, 0, 0) &&
            (entry.mOwner->GetFlags() & 4) == 4) {
            entry.mPosition += entry.mUnk28;
            mUnk1644->SetPosition(entry.mPosition);
        }
        fn_8015A46C(mUnk1644, &direction);
        mUnk1644 = 0;
    }
}

void Em204Mulue::fn_802A97C8() {
    if (mUnk14B8 == 0) {
        if (mUnk14C0 > 60) {
            StartMotion(3, 1, 1.0f);
            mUnk14B8 = 1;
        } else {
            atn::Matrix3x4 matrix = atn::RotMatrix('y', mRotation.y);
            mPosition += matrix * atn::Vector3(0.0f, 0.0f, -0.25f);
        }
    } else if (mUnk14B8 == 1) {
        if (mUnk14C0 > 10) {
            StartMotion(325, 0, 0.5f);
            mUnk14B8 = 2;
        }
    } else if (mUnk14B8 == 2) {
        atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
        if (fn_80158BB4()) {
            ResetAction();
        }
        if (mModel.GetMotionFrame(0) >= 17.0f && mModel.GetMotionFrame(0) <= 19.0f) {
            BattleTask::GetInstance()->Explode(this, mPressID, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        }
        if (mModel.GetMotionFrame(0) >= 20.0f && mModel.GetMotionFrame(0) <= 22.0f) {
            BattleTask::GetInstance()->Explode(this, mWaveID, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        }
    }
}

void Em204Mulue::fn_802A9ADC(int aimed, int arg) {
    if (mStingID == 0) {
        return;
    }
    atn::Matrix3x4 matrix;
    atn::SetEuler(matrix, mRotation);
    atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
    atn::Vector3 playerDirection;
    PlayerTask* target = PlayerManager::instance_->fn_8054A340(1);
    if (target != 0) {
        // The result stays unused: the loop below reads the variable outside, which nothing sets (0x802AA0B0).
        atn::Vector3 targetPosition = target->mPosition;
        atn::Vector3 playerDirection = targetPosition - position;
        playerDirection.y = 0.0f;
        playerDirection.fn_800F7FF0();
    }
    if (aimed) {
        atn::SE::Play("SE_EM204_014", mPosition, 1.0f, 0, -1);
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (!player->IsUnkD() || (arg != 0 && player->mType == 3)) {
                continue;
            }
            atn::Vector3 playerPosition = player->GetModel()->GetNodeMatrix("hips")->GetTranslation();
            atn::Vector3 direction = (playerPosition - position).GetNormalize();
            Bullet* bullet = BattleTask::instance_->fn_801010A0();
            if (bullet == 0) {
                break;
            }
            BulletParam param;
            param.mUnk00 = 2.0f;
            param.mEff = &mUnk1508;
            param.mUnk08 = 0;
            param.mSkill = mStingID;
            bullet->fn_8010EE78(param, position, direction, this, -1, 0, -1.0f);
        }
    } else {
        for (int i = 0; i < mStingID->mUnk48; i++) {
            Bullet* bullet = BattleTask::instance_->fn_801010A0();
            if (bullet == 0) {
                break;
            }
            float angle = (float)M_PI / 6.0f * (mModel.GetMotionFrame(0) - 17.0f);
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            atn::Matrix3x4 matrixY;
            PSMTXRotRad(matrixY.m, 'y', Random((float)M_PI / 6.0f));
            Transform(matrixY, direction);
            atn::Matrix3x4 matrixZ;
            PSMTXRotRad(matrixZ.m, 'z', Random(2.0f * (float)M_PI));
            Transform(matrixZ, direction);
            atn::Matrix3x4 matrixAngle;
            PSMTXRotRad(matrixAngle.m, 'y', angle);
            Transform(matrixAngle, direction);
            Transform(matrix, direction);
            if (target != 0) {
                atn::Vector3 flat;
                flat = direction;
                flat.y = 0.0f;
                flat.fn_800F7FF0();
                if (playerDirection.fn_801A03E8(flat) > 0.9659258f) {
                    continue;
                }
            }
            BulletParam param;
            param.mUnk00 = 2.0f;
            param.mEff = i % 3 != 1 ? 0 : &mUnk1508;
            param.mUnk08 = 0;
            param.mSkill = mStingID;
            bullet->fn_8010EE78(param, position, direction, this, -1, 0, -1.0f);
        }
    }
}

void Em204Mulue::fn_802AA1B8() {
    atn::Vector3 difference = mUnk15D4 - mPosition;
    float distance = difference.fn_8000D3A4();
    if (difference.GetSquareLength() < 25.0f) {
        bool end = false;
        if (mUnk14B8 == 0) {
            if (mUnk14C0 > 60) {
                mUnk14C0 = 0;
                mUnk14B8 = 1;
                if ((int)mTacklePoint.size() >= 1) {
                    SelectTacklePoint();
                } else {
                    end = true;
                }
            }
        } else if (mUnk14D8 == -1) {
            mUnk14F0++;
            if (mUnk14F0 >= 2) {
                end = true;
            } else {
                SelectTacklePoint();
            }
        } else {
            NextTacklePoint();
        }
        if (end) {
            atn::EffectManager::instance_->GroupClear(this, 102, 0);
            StartSpinEnd();
        }
    } else {
        atn::Vector3 direction = difference.GetNormalize();
        direction.y = 0.0f;
        mPosition += direction * 10.0f;
        atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
        BattleTask::GetInstance()->Explode(this, mSpinTackleID, 1000, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
    fn_800CB6E4(&mUnk1538, &mPosition);
}

void Em204Mulue::fn_802AA534() {
    atn::Vector3 difference = mUnk15C4 - mPosition;
    float distance = difference.fn_8000D3A4();
    if (difference.GetSquareLength() < 100.0f) {
        if (mUnk14C0 > 35.0f) {
            atn::EffectManager::instance_->GroupClear(this, 102, 0);
            if (mUnk1648 != 1 || mUnk14C0 > 70.0f) {
                StartSpinEnd();
                CharaTask* player = PlayerManager::instance_->GetHead();
                if (player->fn_801789D8(156, 0) || player->fn_801789D8(160, 0)) {
                    if (!GameTask::instance_->GetLocalFlag(220)) {
                        GameTask::instance_->SetLocalFlag(220, 1);
                    }
                }
                return;
            }
        }
    } else {
        atn::Vector3 direction = difference.GetNormalize();
        direction.y = 0.0f;
        mPosition += direction * 10.0f;
        atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
        BattleTask::GetInstance()->Explode(this, db::GetSkill(1205), 1000, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
    if (mUnk1648 > 0 && mUnk14C0 <= 35.0f) {
        fn_802A9ADC(mUnk14C0 % 10 == 5, mUnk1648 >= 1);
    }
    fn_800CB6E4(&mUnk1538, &mPosition);
}

void Em204Mulue::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        SetCapsuleEnable(0);
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 30) {
                fn_80232B7C(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk1520, &mModel, 1.0f);
                atn::SoundHandle sound = atn::SE::Play("SE_BTCOM_023", mPosition, 1.2f, 0, -1);
                sound.SetPitch(0.5f, 0);
                StopModelEfp(1);
            }
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else {
        mUnk1434 = 55;
        if (mModel.GetMotionNo(0) == 46) {
            if (mModel.GetMotionFrame(0) < 70.0f) {
                atn::Vector3 move(0.0f, 0.0f, -35.0f / mModel.GetMotionEndFrame(0));
                Rotate(move, 'y', mRotation.y);
                mPosition += move;
            }
            GameTask* game = GameTask::instance_;
            if (mModel.GetMotionFrame(0) < 60.0f) {
                atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
                if (mUnk15F0 == 0) {
                    StartAttention(game->mCamera, this, position);
                    mUnk15F0 = 1;
                } else {
                    game->mCamera.mTarget = this;
                    game->mCamera.mAttention.mPosition = position;
                }
            } else if (mUnk15F0 != 0) {
                game->mCamera.mTarget = 0;
                game->mCamera.mAttention.mEnable = false;
                mUnk15F0 = 0;
            }
        }
    }
}

void Em204Mulue::fn_802AABD8() {
    mUnk14C0 = 0;
    mActionMode = 7;
    SetControlMode(3);
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(20, 1, 3.0f);
    mUnk14B8 = 0;
    atn::Vector3 target;
    target = mUnk15D4;
    float angle = GetTargetAngle(target);
    if (angle < 0.0f) {
        mUnk15EC = 0;
        mUnk15E8 = -angle / 2.0f;
    } else {
        mUnk15EC = 1;
        mUnk15E8 = angle / 2.0f;
    }
}

void Em204Mulue::fn_802AAF2C() {
    mUnk14C0 = 0;
    mActionMode = 8;
    SetControlMode(3);
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(455, 1, 3.0f);
    mUnk14B8 = 0;
    atn::Vector3 target;
    target = mUnk15D4;
    float angle = GetTargetAngle(target);
    if (angle < 0.0f) {
        mUnk15EC = 0;
        mUnk15E8 = -angle / 2.0f;
    } else {
        mUnk15EC = 1;
        mUnk15E8 = angle / 2.0f;
    }
}

void Em204Mulue::fn_802AB280() {
    mUnk14C0 = 0;
    mActionMode = 9;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(342, 0, 0.75f);
    SetCapsuleEnable(0);
    fn_8004D124(atn::ColliList::GetInstance());
}

void Em204Mulue::fn_802AB354() {
    mUnk14C0 = 0;
    mActionMode = 10;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(330, 0, 0.5f);
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    atn::swprintf(text, lbl_8087F1E4->GetText(113), mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
}

void Em204Mulue::fn_802AB42C() {
    mUnk14C0 = 0;
    mActionMode = 14;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(455, 1, 0.5f);
    mUnk14B8 = 0;
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    atn::swprintf(text, lbl_8087F1E4->GetText(116), mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
}

void Em204Mulue::fn_802AB510(int next) {
    mUnk14C0 = 0;
    mActionMode = 15;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(319, 0, 1.0f);
    mUnk1538 = atn::SE::Play("SE_EM204_003", mPosition, 1.0f, 0, -1);
    mUnk14F8 = next;
}

void Em204Mulue::fn_802AB5E8() {
    mUnk14C0 = 0;
    mActionMode = 17;
    SetControlMode(6);
    mUnk560 = 4;
    StartMotion(320, 1, 1.0f);
    if (mUnk1648 > 0) {
        atn::EffectManager::instance_->mUnkC4 = 1;
        atn::EffectManager::instance_->mUnkC8 = 1;
        fn_80232B7C(this, 102);
        atn::EffectManager::instance_->PlayEfp(mUnk1514, &mModel, 1.0f);
        atn::EffectManager::instance_->mUnkC4 = 0;
        atn::EffectManager::instance_->mUnkC8 = 0;
        SetCapsuleEnable(0);
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        atn::swprintf(text, lbl_8087F1E4->GetText(117), mUnk60->mName);
        BattleTask::instance_->fn_80109828((const char*)text);
    }
}

void Em204Mulue::fn_802AB794(int arg) {
    mUnk14C0 = 0;
    mActionMode = 16;
    SetControlMode(6);
    mUnk560 = 4;
    StartMotion(320, 1, 1.0f);
    if (mUnk1648 > 0) {
        atn::EffectManager::instance_->mUnkC4 = 1;
        atn::EffectManager::instance_->mUnkC8 = 1;
        fn_80232B7C(this, 102);
        atn::EffectManager::instance_->PlayEfp(mUnk1514, &mModel, 1.0f);
        atn::EffectManager::instance_->mUnkC4 = 0;
        atn::EffectManager::instance_->mUnkC8 = 0;
        SetCapsuleEnable(0);
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        const wchar_t* format = lbl_8087F1E4->GetText(117);
        atn::swprintf(text, format, mUnk60->mName);
        BattleTask::instance_->fn_80109828((const char*)text);
    }
    mUnk15D4 = mSpinPoint[rand() % mSpinPoint.size()]->mPosition;
    mUnk15E0 = 0;
}

void Em204Mulue::fn_802AB97C() {
    mUnk14C0 = 0;
    mActionMode = 21;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    atn::EffectManager::instance_->GroupClear(this, 101, 0);
    atn::EffectManager::instance_->GroupClear(this, 102, 0);
    fn_80232B7C(this, 103);
    atn::EffectManager::instance_->PlayEfp(mUnk1654, &mModel, atn::Vector3(0.0f, -8.0f, 0.0f), lbl_807C7030, 10.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 53, 0.0f, 0, 0, 0.03f, 1);
    mUnk14B8 = 0;
    GameTask::instance_->SetLocalFlag(80, 2);
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk152C, &mModel, 1.0f);
    wchar_t text[256];
    memset(text, 0, sizeof(text));
    atn::swprintf(text, lbl_8087F1E4->GetText(118), mUnk60->mName);
    BattleTask::instance_->fn_80109828((const char*)text);
    if (mCommentary) {
        GameTask::instance_->SetLocalFlag(mStunFlag, 1);
    }
    if (mHintFlag != 0 && !GameTask::instance_->GetLocalFlag(mHintFlag)) {
        GameTask::instance_->SetLocalFlag(mHintFlag, 1);
    }
    ReleaseTarget();
    atn::EffectManager::instance_->GroupClear(this, 101, 0);
    atn::EffectManager::instance_->GroupClear(this, 102, 0);
    mUnk1538.Stop(0, 0);
    SetCapsuleEnable(1);
}

void Em204Mulue::fn_802ABC50(int arg) {
    mUnk14C0 = 0;
    mActionMode = 26;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    atn::Vector3 target(mUnk14B0->GetPosition());
    float angle = GetTargetAngle(target);
    if (angle < 0.0f) {
        mUnk15EC = 0;
        mUnk15E8 = -angle / 2.0f;
    } else {
        mUnk15EC = 1;
        mUnk15E8 = angle / 2.0f;
    }
}

void Em204Mulue::fn_802ABF6C() {
    int motionNo = 46;
    mUnk14C0 = 0;
    if (mActionMode == 24) {
        motionNo = 49;
    }
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 27;
    StartMotion(motionNo, 0, 1.0f);
    atn::EffectManager::instance_->GroupClear(this, 101, 0);
    atn::EffectManager::instance_->GroupClear(this, 102, 0);
    atn::EffectManager::instance_->GroupClear(this, 103, 0);
    mUnk1538.Stop(0, 0);
    SetCapsuleEnable(1);
    ReleaseTarget();
    fn_800EB7A0();
}

void Em204Mulue::fn_802AC0E0() {
    atn::Vector3 target(mUnk14B0->GetPosition());
    atn::Vector3 difference = target - mPosition;
    float distance = difference.fn_8000D3A4();
    float angle = atn::fn_802A7910(
        atn::fn_802A7964(atn::fn_80011034(difference.GetNormalize()).y - GetDirection().y));
    bool front = false;
    if (angle <= 22.5f && angle >= -22.5f) {
        front = true;
    }
    switch (mUnk14F4) {
        case 1:
            if (distance < 40.0f) {
                if (front) {
                    fn_802AB280();
                    mUnk14CC++;
                } else {
                    fn_802ABC50(1);
                }
            }
            break;
        case 2:
            if (distance < 80.0f) {
                if (front) {
                    fn_802AB354();
                    mUnk14CC++;
                } else {
                    fn_802ABC50(1);
                }
            }
            break;
        case 3:
            if (distance < 70.0f) {
                if (front) {
                    fn_802AB42C();
                    mUnk14CC++;
                } else {
                    fn_802ABC50(1);
                }
            }
            break;
        case 7:
            fn_802AB510(1);
            break;
        case 4:
            fn_802AABD8();
            break;
        case 5:
            fn_802AAF2C();
            break;
        case 6:
            if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < mSpinTackleHpRate && mUnk14E0 < mSpinTackleMax &&
                mUnk14E8 >= mSpinTackleInterval) {
                fn_802AB510(2);
                mUnk14E8 = 0;
                mUnk14E0++;
            } else {
                mUnk14E8++;
                fn_802AB510(0);
            }
            break;
    }
}
