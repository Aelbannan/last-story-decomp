#include "Em204MulueMp.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Bullet.h"
#include "GameBgm.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "MP/Manager2.h"
#include "PlayerManager.h"
#include "Event/CommonData.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_8004D124(atn::ColliList* list);  // collects the active objects again
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
bool fn_800CB58C(const atn::SoundHandle* handle);  // is the sound playing
void fn_800CB6E4(atn::SoundHandle* handle, const atn::Vector3* position);
atn::Vector3 fn_801781B0(const CharaTask* chara);  // center of mColliCapsule
void fn_8037D4C0(GameBgm* bgm, int number, float volume, int frame, int, int);
void fn_804DA490(MP::Manager2* manager, int);
// Static function of SpecialEnemyBase.
}

// Colors of one material by mUnk1518 of Em204MulueMp, sizeof 0x34. The name is descriptive.
struct MaterialColor {
    const char* mName;    // +0x00
    atn::Color mNormal;   // +0x04
    atn::Color mRed;      // +0x14
    atn::Color mBlue;     // +0x24
};

static MaterialColor sMaterialColors[6] = {
    {"em204_accessory", atn::Color(1.0f, 1.0f, 1.0f, 1.0f), atn::Color(0.78f, 0.24f, 0.24f, 1.0f),
     atn::Color(0.39f, 0.59f, 1.0f, 1.0f)},
    {"em204_skin", atn::Color(1.0f, 1.0f, 1.0f, 1.0f), atn::Color(0.78f, 0.24f, 0.24f, 1.0f),
     atn::Color(0.39f, 0.59f, 1.0f, 1.0f)},
    {"em204_armor", atn::Color(0.9f, 0.9f, 0.9f, 1.0f), atn::Color(0.78f, 0.24f, 0.24f, 1.0f),
     atn::Color(0.39f, 0.59f, 1.0f, 1.0f)},
    {"em204_hair", atn::Color(1.0f, 1.0f, 1.0f, 1.0f), atn::Color(0.78f, 0.24f, 0.24f, 1.0f),
     atn::Color(0.39f, 0.59f, 1.0f, 1.0f)},
    {"em204_eye", atn::Color(1.0f, 1.0f, 1.0f, 1.0f), atn::Color(0.5f, 0.5f, 0.5f, 1.0f),
     atn::Color(0.5f, 0.5f, 0.5f, 1.0f)},
    {"em204_koura", atn::Color(1.0f, 1.0f, 1.0f, 1.0f), atn::Color(0.59f, 0.24f, 0.24f, 1.0f),
     atn::Color(0.39f, 0.59f, 1.0f, 1.0f)},
};

static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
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

static inline float LengthXZ(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}

static inline float Random(float min, float max) {
    return (max - min) * (rand() / 32767.0f) + min;
}

static inline void SetEnable(atn::ColliBase& colli, int enable) {
    if (enable) {
        colli.SetFlags(1);
    } else {
        colli.ClearFlags(1);
    }
}

static inline void ChangeBattleBgm() {
    if (GameBgm::instance_ != 0) {
        fn_8037D4C0(GameBgm::instance_, 2232, 1.0f, 15, 1, 0);
    }
}

inline void Em204MulueMp::SetCapsuleEnable(int enable) {
    SetEnable(mUnk1698, enable);
    SetEnable(mUnk16F0, enable);
    SetEnable(mUnk1748, enable);
    SetEnable(mUnk17A0, enable);
    SetEnable(mUnk17F8, enable);
}

inline void Em204MulueMp::StartMotion(int motionNo, int loop, float speed) {
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, speed);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
}

inline void Em204MulueMp::ClearEffects() {
    atn::EffectManager::instance_->GroupClear(this, 101, 0);
    atn::EffectManager::instance_->GroupClear(this, 102, 0);
    atn::EffectManager::instance_->GroupClear(this, 103, 0);
}

inline void Em204MulueMp::ResetAction() {
    mActionMode = 6;
    SetControlMode(3);
    ClearEffects();
    mUnk151C = 1;
    mPosition.y = 0.0f;
}

inline void Em204MulueMp::StartDead() {
    mUnk14E0 = 0;
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 17;
    StartMotion(46, 0, 1.0f);
    ClearEffects();
    mUnk151C = 1;
}

inline void Em204MulueMp::StartColorSpin(int mode, int color) {
    mUnk14E0 = 0;
    mUnk14DC = 0;
    mActionMode = mode;
    SetControlMode(6);
    mUnk560 = 4;
    StartMotion(320, 1, 1.0f);
    mUnk151C = 0;
    if (mUnk1518 != color && lbl_8087F610 != 0) {
        fn_804DA490(lbl_8087F610, 3);
    }
    mUnk1518 = color;
}

// Degrees from the direction the character looks in to the target.
inline float Em204MulueMp::GetTargetAngle(const atn::Vector3& target) const {
    atn::Vector3 difference = target - mPosition;
    return atn::fn_802A7910(atn::fn_802A7964(atn::fn_80011034(difference.GetNormalize()).y - mRotation.y));
}

inline void Em204MulueMp::ReturnHome() {
    mUnk150C = 0;
    mUnk14F4 = -1;
    mUnk15E4 = mUnk15D4;
}

inline void Em204MulueMp::StartSpinEnd() {
    atn::EffectManager::instance_->GroupClear(this, 102, 0);
    mUnk14E0 = 0;
    mActionMode = 15;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(321, 0, 1.0f);
}

inline void Em204MulueMp::SelectTacklePoint() {
    mUnk14F0 = rand() % mTacklePoint.size();
    mUnk14F4 = mUnk14F0;
    mUnk15E4 = mTacklePoint[mUnk14F4]->mPosition;
}

inline void Em204MulueMp::NextTacklePoint() {
    mUnk14F4++;
    if ((int)mTacklePoint.size() <= mUnk14F4) {
        mUnk14F4 = 0;
    }
    if (mUnk14F4 == mUnk14F0) {
        mUnk14F4 = -1;
    }
    if (mUnk14F4 == -1) {
        mUnk15E4 = GetHomePosition();
    } else {
        mUnk15E4 = mTacklePoint[mUnk14F4]->mPosition;
    }
}

Em204MulueMp::Em204MulueMp(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14DC(0), mUnk14E0(0), mUnk14E4(1), mUnk14E8(0), mUnk14EC(0), mUnk14F0(0),
      mUnk14F4(0), mSpinTackleHpRate(0.5f), mUnk14FC(0), mSpinTackleMax(0), mUnk1504(0), mSpinTackleInterval(0),
      mUnk150C(0), mUnk1510(0), mUnk1518(0), mMoveTime(600), mMoveDistMax(1.0e16f), mUnk15F8(0), mUnk15FC(0.0f),
      mUnk1600(1), mUnk1604(18000), mUnk1608(0), mSpinTackleID(0), mDebugDisp(0) {
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mUnk1524.LoadRequest("ef_sk002b.eff");
    mUnk1530.LoadRequest("ef_sk008d.efp");
    mUnk153C.LoadRequest("ef_uc011.efp");
    for (int i = 0; i < 6; i++) {
        mColor[i] = sMaterialColors[i].mNormal;
    }
    Event::String path("database/chara/special/");
    Event::String name("db_em204_02_00.csv");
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
    mTackleID = 0;
    mBackID = 0;
    mBiteID = 0;
    mPressID = 0;
    mWaveID = 0;
    mStingID = 0;
    mSpinTackleID = 0;
    mSpinIceID = 0;
    mSpinIceWeakID = 0;
    mUnk1850.VFunc01(fileName.c_str());
}

bool Em204MulueMp::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1524.IsLoading() &&
        !mUnk1530.IsLoading() && !mUnk153C.IsLoading() && !mUnk1850.IsLoading()) {
        mColliCapsule.ClearFlags(0x80000000);
        mUnk1698.SetFlags(3);
        mUnk1698.SetOwner(this);
        mUnk16F0.SetFlags(3);
        mUnk16F0.SetOwner(this);
        mUnk1748.SetFlags(3);
        mUnk1748.SetOwner(this);
        mUnk17A0.SetFlags(3);
        mUnk17A0.SetOwner(this);
        mUnk17F8.SetFlags(3);
        mUnk17F8.SetOwner(this);
        fn_802B4B08();
        mTacklePoint.clear();
        if (mUnk1850.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            unsigned int size = mUnk1850.GetSize();
            atn::Csv csv((const char*)mUnk1850.GetBuffer(), size);
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "MoveTime") == 0) {
                    mMoveTime = atn::atoi(csv.GetNextCell());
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
                } else if (strcmp(cell, "SpinIceID") == 0) {
                    mSpinIceID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "SpinIceWeakID") == 0) {
                    mSpinIceWeakID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "SpinFrareID") == 0) {
                    mSpinFrareID = db::GetSkill(::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "SpinFrareWeakID") == 0) {
                    mSpinFrareWeakID = db::GetSkill(::atoi(csv.GetNextCell()));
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
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC0;
        mStatus.mUnk18 |= 0x1000000;
        mStatus.mUnk18 |= 0x208;
        mStatus.mUnk18 |= 0x2888414;
        mUnk54C |= 0x200;
        if (mSpinPoint.size() != 0) {
            mUnk15D4 = mSpinPoint[0]->mPosition;
        }
        mUnk1858.CreateFolder("em204")->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em204MulueMp::LoopExecute() {
    SetCapsuleEnable(mUnk151C);
    if (!mUnk12A7_04) {
        if (IsUnkD() && mActionMode != 6 && !vfunc60()) {
            SetActionMode(6);
        }
        vfunc63();
    } else if (mActionMode == 17) {
        vfunc57();
    }
    fn_8014C540();
    fn_80145334();
    fn_802B4B08();
    for (int i = 0; i < 7; i++) {
        mStatus.mUnkE8.mUnk54[i] = 0.0f;
    }
    if (mUnk1518 == 1) {
        mStatus.mUnkE8.mUnk54[0] = 4.0f;
        mStatus.mUnkE8.mUnk54[1] = -4.0f;
    } else if (mUnk1518 == 2) {
        mStatus.mUnkE8.mUnk54[0] = -4.0f;
        mStatus.mUnkE8.mUnk54[1] = 4.0f;
    }
    if (mModel.GetMotionNo(0) == 320) {
        if (!fn_800CB58C(&mUnk1548)) {
            mUnk1548 = atn::SE::Play("SE_EM204_003", mPosition, 1.0f, 0, -1);
        } else {
            fn_800CB6E4(&mUnk1548, &mPosition);
        }
    } else if (fn_800CB58C(&mUnk1548)) {
        mUnk1548.Stop(0, 0);
    }
}

void Em204MulueMp::Draw() {
    for (int i = 0; i < 6; i++) {
        if (mModel.fn_80092954(sMaterialColors[i].mName) != 0) {
            atn::Color color = sMaterialColors[i].mNormal;
            if (mUnk1518 == 1) {
                color = sMaterialColors[i].mRed;
            } else if (mUnk1518 == 2) {
                color = sMaterialColors[i].mBlue;
            }
            mColor[i] = atn::Lerp(mColor[i], color, 0.1f);
            mModel.fn_80092954(sMaterialColors[i].mName)->SetUnk18(ToGXColor(mColor[i]));
        }
    }
    fn_80149A30();
}

void Em204MulueMp::Damaged(AttackInfo& info, int a) {
    info.mUnk10 = lbl_807C7030;
    info.mUnk50 |= 0x10;
    fn_80151448(info);
    if (!mUnk12A7_04) {
        DamagedSub(info);
    } else {
        vfunc68(info);
    }
}

void Em204MulueMp::DamagedSub(AttackInfo& info) {
    if (info.mUnk64.mUnk04 != 0) {
        mUnk14EC += info.mUnk64.mUnk04;
        if (mUnk14EC >= mStatus.mUnkE8.mUnk84 / 2 && mUnk14E4 == 1) {
            mUnk14E4 = 3;
            mUnk14E8 = 0;
        }
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        StartDead();
    }
}

void Em204MulueMp::vfunc61() {
    ResetAction();
    if (LengthXZ(mPosition - mUnk15D4) > 130.0f) {
        mPosition = mUnk15D4;
    }
}

// Action mode 10.
void Em204MulueMp::UpdateSpin() {
    atn::Vector3 difference = mUnk15D4 - mPosition;
    float distance = difference.fn_8000D3A4();
    if (difference.GetSquareLength() < 100.0f) {
        if (mUnk14E0 > 35.0f) {
            StartSpinEnd();
            return;
        }
    } else {
        atn::Vector3 direction = difference.GetNormalize();
        direction.y = 0.0f;
        mPosition += direction * 10.0f;
        atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
        BattleTask::GetInstance()->Explode(this, db::GetSkill(1205), 1000, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
    if (mUnk14E0 <= 35.0f) {
        fn_802B55B0(mUnk14E0 % 10 == 0, 0);
    }
}

// Action mode 6.
void Em204MulueMp::Move() {
    switch (mCtrlMode) {
        case 6:
        case 7:
            break;
        default:
            SetControlMode(3);
            fn_80170A20(mUnk14D4, -1.0f, 0);
            break;
    }
    fn_802B43C8();
    atn::Vector3 center;
    center = fn_801781B0(this);
    atn::Vector3 direction(0.0f, 0.0f, 1.0f);
    Rotate(direction, 'y', mRotation.y);
    fn_805A507C(center, direction, 100, 1.2f * mUnk5B0, (float)M_PI);
    fn_802B475C();
}

void Em204MulueMp::vfunc63() {
    if (mAIData.mTarget == 0) {
        mAIData.mTarget = PlayerManager::instance_->GetHead();
    }
    if (mActionMode != 16 && mActionMode != 7) {
        mUnk14D4 = mAIData.mTarget;
    }
    float rate;
    if (mStatus.mUnkE8.mUnk84 > 0) {
        rate = mStatus.mHP / mStatus.mUnkE8.mUnk84;
    } else {
        rate = 0.0f;
    }
    if (rate < 0.4f && mUnk1608 == 0) {
        mUnk1608 = 1;
        ChangeBattleBgm();
    }
    mUnk14E0++;
    if (mAIData.mUnkC0 == 0 || mUnk14D4 == 0) {
        SetControlMode(3);
        mModel.ClearMotion(0, 0.0f);
        StartMotion(2, 1, 1.0f);
        ResetAction();
    } else if (mUnk14D4 != 0) {
        switch (mActionMode) {
            case 7:
                if (fn_80158BB4()) {
                    mUnk151C = 1;
                    fn_8004D124(atn::ColliList::GetInstance());
                    ResetAction();
                }
                if (mModel.GetMotionFrame(0) >= 23.0f && mModel.GetMotionFrame(0) <= 27.0f) {
                    BattleTask::instance_->Attack(0, 0, this, mBiteID, mUnk590, 0.0f, 30, -1);
                }
                break;
            case 8:
                fn_802B52D8();
                break;
            case 9:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    switch (mUnk1514) {
                        case 0:
                            fn_802B6AF8(2);
                            break;
                        case 2:
                            StartColorSpin(13, 1);
                            ReturnHome();
                            break;
                        case 3:
                            StartColorSpin(12, 2);
                            break;
                        case 4:
                            StartColorSpin(14, 1);
                            ReturnHome();
                            break;
                        case 5:
                            StartColorSpin(14, 2);
                            ReturnHome();
                            break;
                        default:
                            mUnk14E0 = 0;
                            mActionMode = 11;
                            SetControlMode(6);
                            mUnk560 = 4;
                            StartMotion(320, 1, 1.0f);
                            atn::EffectManager::instance_->mUnkC4 = 1;
                            atn::EffectManager::instance_->mUnkC8 = 1;
                            fn_80232B7C(this, 102);
                            atn::EffectManager::instance_->PlayEfp(mUnk1530, &mModel, 1.0f);
                            atn::EffectManager::instance_->mUnkC4 = 0;
                            atn::EffectManager::instance_->mUnkC8 = 0;
                            mUnk151C = 0;
                            mUnk1518 = 0;
                            break;
                    }
                }
                break;
            case 11:
                if (mUnk14E0 > 35.0f) {
                    StartSpinEnd();
                } else if (mUnk14E0 <= 35.0f) {
                    fn_802B55B0(mUnk14E0 % 10 == 0, 0);
                }
                break;
            case 12:
                fn_802B596C();
                break;
            case 13:
                fn_802B5DA4();
                break;
            case 14:
                fn_802B6104();
                break;
            case 15:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    ResetAction();
                }
                break;
            case 16:
                if (mUnk15FC < 0.0f) {
                    ResetAction();
                } else {
                    mRotation.y += mUnk1600 ? 2.0f * (float)M_PI / 180.0f : -2.0f * (float)M_PI / 180.0f;
                    mUnk15FC -= 1.0f;
                }
                break;
            case 10:
                UpdateSpin();
                break;
            case 17:
                vfunc57();
                break;
            default:
                Move();
                break;
        }
    }
    mUnk15F8++;
}

void Em204MulueMp::SetActionMode(int mode) {}

void Em204MulueMp::vfunc64() {}

void Em204MulueMp::fn_802B43C8() {
    atn::Vector3 rotation = mRotation;
    float distance = 0.0f;
    float moveRate = 1.0f;
    if (mCtrlMode == 7) {
        atn::Vector3 difference = mUnk14D4->mPosition - mPosition;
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
    mUnk14CC_40 = 1;
    fn_8013CB68(distance, rotation, mMoveSpeed * moveRate, 1);
    SetCapsuleEnable(1);
    fn_8004D124(atn::ColliList::GetInstance());
}

void Em204MulueMp::fn_802B475C() {
    if (mUnk14D4 == 0) {
        return;
    }
    atn::Vector3 move = mPosition - mUnk15D4;
    if (move.fn_8000D3A4() >= mMoveDistMax) {
        mUnk1510 = 3;
        mUnk15F8 = 0;
        fn_802B6F80();
    } else {
        atn::Vector3 target(mUnk14D4->GetPosition());
        atn::Vector3 difference = target - mPosition;
        float distance = difference.fn_8000D3A4();
        float angle = atn::fn_802A7910(
            atn::fn_802A7964(atn::fn_80011034(difference.GetNormalize()).y - GetDirection().y));
        if (mUnk15F8 < mMoveTime) {
            switch (mUnk14E8 % 5) {
                case 0:
                case 3:
                    mUnk1510 = 2;
                    break;
                case 1:
                case 2:
                case 4:
                    mUnk1510 = 1;
                    break;
            }
        } else {
            mUnk1510 = 3;
            mUnk15F8 = 0;
        }
        fn_802B6F80();
    }
}

void Em204MulueMp::fn_802B4B08() {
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
    mUnk1698.Set(start, end, radius);
    radius = 7.0f;
    start = mModel.GetNodeMatrix("rightforearm")->GetTranslation();
    end = mModel.GetNodeMatrix("rightmiddle1")->GetTranslation();
    mUnk16F0.Set(start, end, radius);
    radius = 5.0f;
    start = mModel.GetNodeMatrix("leftleg")->GetTranslation();
    end = mModel.GetNodeMatrix("leftfoot")->GetTranslation();
    mUnk1748.Set(start, end, radius);
    radius = 5.0f;
    start = mModel.GetNodeMatrix("rightleg")->GetTranslation();
    end = mModel.GetNodeMatrix("rightfoot")->GetTranslation();
    mUnk17A0.Set(start, end, radius);
    radius = 9.0f;
    start = mModel.GetNodeMatrix("joint2")->GetTranslation();
    end = mModel.GetNodeMatrix("joint4")->GetTranslation();
    mUnk17F8.Set(start, end, radius);
}

void Em204MulueMp::UpdateDamageSphere() {
    if (mDamageSpheres.size() == 0) {
        return;
    }
    atn::Vector3 position = mModel.GetNodeMatrix("spine1")->GetTranslation();
    mDamageSpheres[0].mRadius = 1.5f * mUnk5B0;
    mDamageSpheres[0].mPosition = position + mUnk5A4;
    mDamageSpheres[0].mPosition.y = mPosition.y + mDamageSpheres[0].mRadius;
}

atn::Vector3 Em204MulueMp::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mModel.GetNodeMatrix("spine1")->GetTranslation();
        position.y = mPosition.y;
    } else {
        position = mPosition;
    }
    return position;
}

void Em204MulueMp::fn_802B52D8() {
    if (mUnk14DC == 0) {
        if (mUnk14E0 > 60) {
            StartMotion(3, 1, 1.0f);
            mUnk14DC = 1;
        } else {
            atn::Matrix3x4 matrix;
            PSMTXRotRad(matrix.m, 'y', GetDirection().y);
            mPosition += matrix * atn::Vector3(0.0f, 0.0f, -0.25f);
        }
    } else if (mUnk14DC == 1) {
        if (mUnk14E0 > 10) {
            StartMotion(325, 0, 0.5f);
            mUnk14DC = 2;
        }
    } else if (mUnk14DC == 2) {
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

void Em204MulueMp::fn_802B55B0(int fire, int arg) {
    if (mStingID == 0) {
        return;
    }
    atn::Matrix3x4 matrix;
    atn::SetEuler(matrix, mRotation);
    atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
    if (fire != 0 && lbl_8087F610 != 0) {
        atn::SE::Play("SE_EM204_014", mPosition, 1.0f, 0, -1);
        int num = lbl_8087F610->mPlayerNum;
        for (int i = 0; i < num; i++) {
            MP::PlayerInfo* player = lbl_8087F610->GetPlayer(i);
            if (player == 0 || player->mUnk0D0_80 != 1 || player->mChara == 0) {
                continue;
            }
            atn::Vector3 target = player->mChara->GetModel()->GetNodeMatrix("hips")->GetTranslation();
            atn::Vector3 direction = (target - position).GetNormalize();
            Bullet* bullet = BattleTask::instance_->fn_801010A0();
            if (bullet == 0) {
                break;
            }
            BulletParam param;
            param.mUnk00 = 2.0f;
            param.mEff = &mUnk1524;
            param.mUnk08 = 0;
            param.mSkill = mStingID;
            bullet->fn_8010EE78(param, position, direction, this, -1, 0, -1.0f);
        }    }
}

void Em204MulueMp::fn_802B596C() {
    atn::Vector3 target;
    target = mUnk15D4;
    target.y += 40.0f;
    atn::Vector3 difference = target - mPosition;
    float distance = difference.fn_8000D3A4();
    if (mUnk14DC != 0 || difference.GetSquareLength() < 100.0f) {
        if (mUnk14DC == 0) {
            if (mUnk14E0 > 60) {
                mUnk14E0 = 0;
                mUnk14DC = 1;
            }
        } else if (mUnk14E0 > 35.0f) {
            StartSpinEnd();
        } else if (mUnk14E0 > 10) {
            mPosition.y -= 2.0f;
            if (mPosition.y < 0.0f) {
                mPosition.y = 0.0f;
            }
        } else {
            atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
            if (mUnk14E0 == 10) {
                atn::Vector3 direction(0.0f, -1.0f, 0.000001f);
                BattleTask::instance_->Throw(this, mSpinIceID, position, direction, 0, 0, 0, 0.0f, 1.0f);
            } else {
                atn::Vector3 direction(0.0f, -1.0f, 2.0f);
                Rotate(direction, 'y', 2.0f * (float)M_PI / 10.0f * mUnk14E0);
                Rotate(direction, 'x', Random(-1.5f * (float)M_PI / 100.0f, 1.5f * (float)M_PI / 100.0f));
                direction.fn_800F7FF0();
                BattleTask::instance_->Throw(this, mSpinIceWeakID, position, direction, 0, 0, 0, 0.0f, 1.0f);
            }
        }
    } else {
        atn::Vector3 direction = difference.GetNormalize();
        mPosition += direction * 10.0f;
        atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
        BattleTask::GetInstance()->Explode(this, db::GetSkill(1205), 1000, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em204MulueMp::fn_802B5DA4() {
    atn::Vector3 difference = mUnk15E4 - mPosition;
    float distance = difference.fn_8000D3A4();
    if (difference.GetSquareLength() < 25.0f) {
        bool end = false;
        if (mUnk14DC == 0) {
            if (mUnk14E0 > 60) {
                mUnk14E0 = 0;
                mUnk14DC = 1;
                if ((int)mTacklePoint.size() >= 1) {
                    SelectTacklePoint();
                } else {
                    end = true;
                }
            }
        } else if (mUnk14F4 == -1) {
            mUnk150C++;
            if (mUnk150C >= 2) {
                end = true;
            } else {
                SelectTacklePoint();
            }
        } else {
            NextTacklePoint();
        }
        if (end) {
            StartSpinEnd();
        }
    } else {
        atn::Vector3 direction = difference.GetNormalize();
        direction.y = 0.0f;
        mPosition += direction * 10.0f;
        atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
        BattleTask::GetInstance()->Explode(this, mSpinTackleID, 1000, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em204MulueMp::fn_802B6104() {
    atn::Vector3 difference(0.0f, 0.0f, 0.0f);
    if (mUnk14DC < 2) {
        difference = mUnk15E4 - mPosition;
    } else {
        atn::Vector3 target;
        target = mUnk15D4;
        target.y += 40.0f;
        difference = target - mPosition;
    }
    float distance = difference.fn_8000D3A4();
    if (mUnk14DC == 3 || difference.GetSquareLength() < 25.0f) {
        bool end = false;
        if (mUnk14DC == 0) {
            if (mUnk14E0 > 60) {
                mUnk14E0 = 0;
                mUnk14DC = 1;
                if ((int)mTacklePoint.size() >= 1) {
                    SelectTacklePoint();
                }
            }
        } else if (mUnk14DC == 1) {
            if (mUnk14F4 == -1) {
                mUnk150C++;
                if (mUnk150C >= 2) {
                    end = true;
                } else {
                    SelectTacklePoint();
                }
            } else {
                NextTacklePoint();
            }
            if (end) {
                mUnk14E0 = 0;
                mUnk14DC = 2;
            }
        } else if (mUnk14DC == 2) {
            if (mUnk14E0 > 30) {
                mUnk14E0 = 0;
                mUnk14DC = 3;
            }
        } else if (mUnk14DC == 3) {
            if (mUnk14E0 > 35.0f) {
                StartSpinEnd();
            } else if (mUnk14E0 > 10) {
                mPosition.y -= 2.0f;
                if (mPosition.y < 0.0f) {
                    mPosition.y = 0.0f;
                }
            } else {
                atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                if (mUnk14E0 == 10) {
                    atn::Vector3 direction(0.0f, -1.0f, 0.000001f);
                    BattleTask::instance_->Throw(this, mUnk1518 == 1 ? mSpinFrareID : mSpinIceID, position, direction, 0,
                                                 0, 0, 0.0f, 1.0f);
                } else {
                    atn::Vector3 direction(0.0f, -1.0f, 2.0f);
                    Rotate(direction, 'y', 2.0f * (float)M_PI / 10.0f * mUnk14E0);
                    Rotate(direction, 'x', Random(-1.5f * (float)M_PI / 100.0f, 1.5f * (float)M_PI / 100.0f));
                    direction.fn_800F7FF0();
                    BattleTask::instance_->Throw(this, mUnk1518 == 1 ? mSpinFrareWeakID : mSpinIceWeakID, position,
                                                 direction, 0, 0, 0, 0.0f, 1.0f);
                }
            }
        }
    } else {
        atn::Vector3 direction = difference.GetNormalize();
        mPosition += direction * 10.0f;
        atn::Vector3 position = mModel.GetNodeMatrix("hips")->GetTranslation();
        BattleTask::GetInstance()->Explode(this, mSpinTackleID, 1000, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em204MulueMp::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        mUnk151C = 0;
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 30) {
                fn_80232B7C(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk153C, &mModel, 1.0f);
                StopModelEfp(1);
            }
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else {
        mUnk1434 = 55;
        if (mModel.GetMotionNo(0) == 46 && mModel.GetMotionFrame(0) < 70.0f) {
            atn::Vector3 move(0.0f, 0.0f, -35.0f / mModel.GetMotionEndFrame(0));
            Rotate(move, 'y', mRotation.y);
            mPosition += move;
        }
    }
}

void Em204MulueMp::fn_802B6928() {
    mUnk14E0 = 0;
    mActionMode = 7;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(342, 0, 0.75f);
    fn_8004D124(atn::ColliList::GetInstance());
}

void Em204MulueMp::fn_802B69C0() {
    mUnk14E0 = 0;
    mActionMode = 8;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(455, 1, 0.5f);
    mUnk14DC = 0;
}

void Em204MulueMp::fn_802B6A5C(int next) {
    mUnk14E0 = 0;
    mActionMode = 9;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    StartMotion(319, 0, 1.0f);
    mUnk1514 = next;
}

void Em204MulueMp::fn_802B6AF8(int arg) {
    mUnk14E0 = 0;
    mActionMode = 10;
    SetControlMode(6);
    mUnk560 = 4;
    StartMotion(320, 1, 1.0f);
    atn::EffectManager::instance_->mUnkC4 = 1;
    atn::EffectManager::instance_->mUnkC8 = 1;
    fn_80232B7C(this, 102);
    atn::EffectManager::instance_->PlayEfp(mUnk1530, &mModel, 1.0f);
    atn::EffectManager::instance_->mUnkC4 = 0;
    atn::EffectManager::instance_->mUnkC8 = 0;
    mUnk151C = 0;
    mUnk15E4 = mSpinPoint[rand() % mSpinPoint.size()]->mPosition;
    mUnk15F4 = 0;
    mUnk15F0 = arg;
    mUnk1518 = 0;
}

void Em204MulueMp::fn_802B6C64() {
    mUnk14E0 = 0;
    mActionMode = 16;
    SetControlMode(6);
    mUnk560 = 4;
    mUnk590 = BattleTask::instance_->GetHitId();
    atn::Vector3 target(mUnk14D4->GetPosition());
    float angle = GetTargetAngle(target);
    if (angle < 0.0f) {
        mUnk1600 = 0;
        mUnk15FC = -angle / 2.0f;
    } else {
        mUnk1600 = 1;
        mUnk15FC = angle / 2.0f;
    }
}

void Em204MulueMp::fn_802B6F80() {
    atn::Vector3 target(mUnk14D4->GetPosition());
    atn::Vector3 difference = target - mPosition;
    float distance = difference.fn_8000D3A4();
    float angle = atn::fn_802A7910(
        atn::fn_802A7964(atn::fn_80011034(difference.GetNormalize()).y - GetDirection().y));
    bool front = false;
    if (angle <= 22.5f && angle >= -22.5f) {
        front = true;
    }
    switch (mUnk1510) {
        case 1:
            if (distance < 40.0f) {
                if (front) {
                    fn_802B6928();
                    mUnk14E8++;
                } else {
                    fn_802B6C64();
                }
            }
            break;
        case 2:
            if (distance < 70.0f) {
                if (front) {
                    fn_802B69C0();
                    mUnk14E8++;
                } else {
                    fn_802B6C64();
                }
            }
            break;
        case 4:
            fn_802B6A5C(1);
            break;
        case 3:
            mUnk1504++;
            if (mUnk1504 < 3) {
                fn_802B6A5C(0);
                break;
            }
            mUnk14FC++;
            if (mStatus.mHP / mStatus.mUnkE8.mUnk84 < 0.4f) {
                if (rand() % 2 == 0) {
                    fn_802B6A5C(4);
                } else {
                    fn_802B6A5C(5);
                }
                break;
            }
            switch (mUnk1518) {
                case 0:
                    fn_802B6A5C(2);
                    mUnk14FC = 0;
                    break;
                case 1:
                    if (mUnk14FC < 3) {
                        fn_802B6A5C(2);
                    } else {
                        fn_802B6A5C(3);
                        mUnk14FC = 0;
                    }
                    break;
                case 2:
                    if (mUnk14FC < 3) {
                        fn_802B6A5C(3);
                    } else {
                        fn_802B6A5C(2);
                        mUnk14FC = 0;
                    }
                    break;
            }
            break;
    }
}

void Em204MulueMp::GetSyncState(SyncState* state) {
    MulueSyncState* mulueState = static_cast<MulueSyncState*>(state);
    mulueState->mActionMode = mActionMode;
    mulueState->mActionState = mActionState;
    mulueState->mUnk08 = mUnk1518;
    mulueState->mUnk0A = mUnk151C;
    mulueState->mUnk0C = mUnk1608;
}

void Em204MulueMp::SetSyncState(const SyncState* state) {
    const MulueSyncState* mulueState = static_cast<const MulueSyncState*>(state);
    int color = mUnk1518;
    if (mulueState->mActionMode == 17 && mActionMode != 17) {
        StartDead();
    }
    if (mUnk1608 == 0 && mulueState->mUnk0C != 0) {
        ChangeBattleBgm();
    }
    mActionMode = mulueState->mActionMode;
    mActionState = mulueState->mActionState;
    mUnk1518 = mulueState->mUnk08;
    mUnk151C = mulueState->mUnk0A;
    mUnk1608 = mulueState->mUnk0C;
    if (color != mUnk1518 && lbl_8087F610 != 0) {
        fn_804DA490(lbl_8087F610, 3);
    }
}

Em204MulueMp::~Em204MulueMp() {}
