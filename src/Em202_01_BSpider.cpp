#include "Em202_01_BSpider.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>

#include "BattleTask.h"
#include "FriendManager.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Color.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "db/Skill.h"

static const float PI = 3.1415927f;

// Defined in Em202SpiderBase.cpp: color of the body while the guard is disabled.
extern const atn::Color lbl_807C8398;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_80126214(CharaPointMove* pointMove);
void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float distance, float speed);
void fn_8016F824(CharaTask* chara, int pointId, int a);  // moves to a point of the scene
atn::Vector3 fn_801781B0(const CharaTask* chara);        // middle of the collision capsule
}

// The points that the spider moves between, which of them it has used, and their positions. The names are descriptive.
static const int POINT_IDS[6] = {178, 122, 127, 109, 125, 112};
static int sPointUsed[6];
static atn::Vector3 sPointPositions[6];

// Sounds of the needle attack: charge and shot. The third one is not used here. The name is descriptive.
static const char* const NEEDLE_SE[3] = {"SE_EM202_008", "SE_EM202_002", "SE_DG001_014"};

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

// Is condition 19 or 24 set.
inline bool Em202_01_BSpider::IsGuardDisabled() const {
    return (mStatus.mUnk0C & 0x80000) == 0x80000 || (mStatus.mUnk0C & 0x1000000) == 0x1000000;
}

inline void Em202_01_BSpider::ResetAction() {
    mUnk14B4 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

inline void Em202_01_BSpider::StopEffects() {
    mUnk153C.Stop(15, 0);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
}

inline void Em202_01_BSpider::StartWait() {
    ResetAction();
    mActionMode = 0;
    SetControlMode(3);
    StopEffects();
}

inline void Em202_01_BSpider::StartStun() {
    ResetAction();
    mActionMode = 14;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 0.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 1, 0.1f, 1);
    fn_80232B7C(this, 200);
    atn::EffectManager::instance_->PlayEfp(mUnk1530, &mModel, 1.0f);
    BattleTask::GetInstance()->fn_80108F38(fn_801781B0(this), 0x80);
}

inline float Em202_01_BSpider::GetDistance(const CharaTask* target) const {
    atn::Vector3 position(target->mPosition);
    return (position - mPosition).fn_8000D3A4();
}


Em202_01_BSpider::Em202_01_BSpider(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId), mUnk14B0(0), mUnk14B4(0), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C8(0),
      mUnk14D8(0), mUnk14DC(0), mUnk14E0(0.0f), mUnk14E4(0.0f), mUnk14EC(0), mUnk14F0(1.0f, 1.0f, 1.0f, 1.0f) {
    for (int i = 0; i < 6; i++) {
        sPointPositions[i] = GameTask::instance_->GetScene()->FindUnk98(POINT_IDS[i])->mPosition;
    }
    mMoveSpeed = 0.5f;
    mCtrlMode = 3;
    for (int i = 0; i < 6; i++) {
        sPointUsed[i] = 0;
    }
    mUnk1500.LoadRequest("/effect/ef_sk002b.eff");
    mUnk150C.LoadRequest("/effect/ef_uc001.efp");
    mUnk1518.LoadRequest("/effect/ef_sk002d.efp");
    mUnk1524.LoadRequest("/effect/ef_uc007.efp");
    mUnk1530.LoadRequest("/effect/ef_sc003_01b.efp");
}

Em202_01_BSpider::~Em202_01_BSpider() {}

bool Em202_01_BSpider::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1500.IsLoading() &&
        !mUnk150C.IsLoading() && !mUnk1518.IsLoading() && !mUnk1524.IsLoading() && !mUnk1530.IsLoading()) {
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC218;
        mStatus.mUnk18 |= 0x3800000;
        mUnk500 *= 4.0f;
        mUnk14C8 = 2;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em202_01_BSpider::LoopExecute() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mActionMode >= 10 && mActionMode <= 12) {
        mUnk1454 = 0;
    } else {
        mUnk1454 = 1;
        mUnk14B0 = mAIData.mTarget;
    }
    mAIData.mTarget = mUnk14B0;
    mUnk14B4++;
    if (mAIData.mUnkC0 == 0 || mUnk14B0 == 0) {
        SetControlMode(3);
        if (mActionMode == 2) {
            vfunc57();
        } else {
            fn_80270B8C();
        }
    } else {
        switch (mActionMode) {
            case 6:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                } else if (mModel.GetMotionFrame(0) >= 17.0f && mModel.GetMotionFrame(0) <= 22.0f) {
                    fn_80144710();
                    int hitId = mUnk590;
                    const db::Skill* skill = db::GetSkill(1011);
                    BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
                }
                break;
            case 8:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                } else if (mModel.GetMotionFrame(0) >= 12.0f && mModel.GetMotionFrame(0) <= 17.0f) {
                    int hitId = mUnk590;
                    const db::Skill* skill = db::GetSkill(1013);
                    BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
                }
                break;
            case 10:
                fn_80271104();
                break;
            case 12:
                if (mPointMove.mUnk2C != 0) {
                    mMoveSpeed = 0.5f;
                    fn_80271DAC(mUnk14B0);
                } else {
                    fn_80270B8C();
                }
                break;
            case 2:
                vfunc57();
                break;
            case 11:
                fn_802714B0();
                break;
            case 13:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                }
                break;
            case 14:
                if (mUnk14B4 >= 450) {
                    StartWait();
                }
                break;
            default:
                if (mCtrlMode != 6 && mUnk14B0 != 0) {
                    float distance = GetDistance(mUnk14B0);
                    if (mUnk14C8 >= 2) {
                        mUnk14C8 = 0;
                        fn_802721A0();
                    } else if (distance < 31.0f) {
                        switch (rand() % 8 + 1) {
                            case 6:
                            case 7:
                                fn_8027179C(mUnk14B0);
                                break;
                            case 8:
                                fn_80271AA4(mUnk14B0);
                                break;
                        }
                    }
                }
                if (mActionMode == 0) {
                    if (mCtrlMode != 6) {
                        if (mCtrlMode == 7) {
                            if (mUnk14B0 != mPointMove.mTarget) {
                                if (fn_8027232C(mUnk14B0, 0)) {
                                    break;
                                }
                                SetControlMode(3);
                            }
                        } else {
                            if (fn_8027232C(mUnk14B0, 0)) {
                                break;
                            }
                            mCtrlMode = 3;
                            fn_80170A20(mUnk14B0, -1.0f, 0);
                        }
                    }
                    fn_80270B8C();
                }
                break;
        }
    }
    fn_8014C540();
    fn_80145334();
}

void Em202_01_BSpider::Draw() {
    atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);
    if (IsGuardDisabled()) {
        color = lbl_807C8398;
    }
    mUnk14F0 = Lerp(mUnk14F0, color, 0.15f);
    mModel.fn_80092954("em202_body")->SetUnk18(ToGXColor(mUnk14F0));
    mModel.fn_80092954("em202_tail")->SetUnk18(ToGXColor(mUnk14F0));
    fn_80149A30();
}

void Em202_01_BSpider::Damaged(AttackInfo& info, int a) {
    if (mActionMode >= 9 && mActionMode <= 10) {
        info.mUnk10 = lbl_807C7030;
    }
    if (!IsGuardDisabled() && mActionMode != 13 && info.mSkill->mType != 1) {
        bool guard = false;
        float dot = (info.mUnk1C - mPosition).fn_801A03E8(fn_8014052C());
        // The angle is in degrees here, but cos takes radians.
        if (mActionMode >= 9 && mActionMode <= 10) {
            if (dot < -(float)cos(90.0)) {
                guard = true;
            }
        } else if (dot > (float)cos(90.0)) {
            guard = true;
        }
        if (guard) {
            info.mUnk10 = lbl_807C7030;
            info.mUnk48 = 1;
        }
    }
    if (mActionMode == 14) {
        info.mUnk10 *= 0.0f;
    }
    float squareLength = info.mUnk10.GetSquareLength();
    if (!((float)__fabs(squareLength) < FLT_EPSILON) && squareLength >= 25.0f) {
        info.mUnk10.fn_800F7FF0();
        info.mUnk10 *= 4.9f;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em202_01_BSpider::DamagedSub(AttackInfo& info) {
    if (mCtrlMode == 6 && (mUnk560 == 0x16 || mUnk560 == 0x17)) {
        mActionMode = 0;
        ResetAction();
        StopEffects();
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_80272660();
    } else if (info.mSkill != 0 && info.mSkill->mId == 6033) {
        StartStun();
    }
}

void Em202_01_BSpider::fn_80270B8C() {
    float distance = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation(mRotation);
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move(mPointMove.mUnk58);
        distance = move.fn_8000D3A4();
        if (distance > 0.0001f) {
            rotation = GetRotation(move.GetNormalize());
        }
        const CharaTask* target = mUnk14B0;
        move = target->mPosition - mPosition;
        move.y = 0.0f;
        move.fn_800F7FF0();
        atn::DirectionToRotation(move);
        mRotation.y = move.y;
        fn_801426A4(this, rotation, distance, mMoveSpeed * rate);
    } else if (mCtrlMode == 6) {
        fn_8013A258();
    } else {
        fn_8013CB68(distance, rotation, mMoveSpeed * rate, 0);
    }
}

void Em202_01_BSpider::StartGuarded(int a) {
    ResetAction();
    mActionMode = 13;
    SetControlMode(6);
    mUnk560 = 0x16;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 477, 0.0f, 0, 0, 0.05f, 1);
}

void Em202_01_BSpider::fn_80271104() {
    switch (mUnk14D0) {
        case 0:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk14D0 = 1;
                fn_80232B7C(this, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk1518, &mModel, 1.0f);
                mUnk153C = atn::SE::Play(NEEDLE_SE[0], mPosition, 1.0f, 0, -1);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 323, 0.0f, 1, 0, 0.1f, 1);
            }
            break;
        case 1:
            mUnk14C4++;
            if (mUnk14C4 >= 60) {
                mUnk14D0 = 2;
                mUnk14C4 = 0;
                atn::EffectManager::instance_->GroupClear(this, 0, 1);
                mUnk153C.Stop(0, 0);
                atn::SE::Play(NEEDLE_SE[1], mPosition, 1.0f, 0, -1);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 324, 0.0f, 0, 0, 0.1f, 1);
            }
            break;
        case 2:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                StartWait();
                sPointUsed[mUnk14BC] = 0;
            } else if (12.5f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) < 13.5f) {
                mUnk14C4++;
                if (mUnk14C4 < 15) {
                    mModel.SetMotionFrame(0, 12.0f);
                }
            } else if (mModel.GetMotionFrame(0) >= 7.0f && mModel.GetMotionFrame(0) <= 9.0f) {
                atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                atn::Vector3 direction = fn_8014052C();
                BattleTask::GetInstance()->Throw(this, db::GetSkill(1010), position, direction, 0, 0, 0, 0.0f, 1.0f);
            }
            break;
    }
}

void Em202_01_BSpider::fn_802714B0() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        switch (mUnk14D8) {
            case 0:
                mActionMode = 0;
                break;
            case 6:
                fn_8027179C(mUnk14E8);
                break;
            case 7:
            case 8:
                fn_80271AA4(mUnk14E8);
                break;
            case 10:
                fn_80271DAC(mUnk14E8);
                break;
        }
    } else if (5.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 16.0f) {
        mUnk14DC += 2;
        float angle = atn::NormalizeAngle(mUnk14E4 - mUnk14E0);
        mRotation.y = atn::NormalizeAngle(mUnk14E0 + mUnk14DC * angle / 12.0f);
    }
}

void Em202_01_BSpider::vfunc57() {
    if (mModel.mMotionSets[0].mMotionNo != 46) {
        fn_80272660();
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 29) {
                fn_80232B7C(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk150C, &mModel, 1.0f);
                StopModelEfp(1);
            }
        } else {
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
        }
    } else {
        mUnk1434 = 30;
    }
}

void Em202_01_BSpider::fn_8027179C(CharaTask* target) {
    if (!fn_8027232C(target, 6)) {
        ResetAction();
        mActionMode = 6;
        SetControlMode(6);
        mUnk560 = 4;
        mUnk14C8++;
        atn::Vector3 position(target->mPosition);
        mRotation = GetRotation((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 319, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202_01_BSpider::fn_80271AA4(CharaTask* target) {
    if (!fn_8027232C(target, 8)) {
        ResetAction();
        mActionMode = 8;
        SetControlMode(6);
        mUnk560 = 4;
        mUnk590 = BattleTask::instance_->GetHitId();
        atn::Vector3 position(target->mPosition);
        mRotation = GetRotation((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202_01_BSpider::fn_80271DAC(CharaTask* target) {
    if (!fn_8027232C(target, 10)) {
        ResetAction();
        mActionMode = 10;
        SetControlMode(6);
        mUnk560 = 4;
        // Middle of the player and the friends that are alive.
        atn::Vector3 position;
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player->mUnk12A4_10) {
            position = player->mPosition;
        } else {
            int count = 1;
            position = lbl_807C7030;
            position = player->mPosition;
            for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
                if ((chara->mStatus.mUnk0C & 0x20) != 0x20) {
                    count++;
                    position += chara->mPosition;
                }
            }
            float scale = 1.0f / count;
            position *= scale;
        }
        mRotation = GetRotation((position - mPosition).GetNormalize());
        mRotation.x = 0.0f;
        mRotation.z = 0.0f;
        mUnk14C4 = 0;
        mUnk14D0 = 0;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202_01_BSpider::fn_802721A0() {
    // Looks for the farthest point.
    float maxDistance = 0.0f;
    int index = 0;
    for (int i = 0; i < 6; i++) {
        atn::Vector3 difference = sPointPositions[i] - mPosition;
        if (maxDistance < difference.GetSquareLength()) {
            maxDistance = difference.GetSquareLength();
            index = i;
        }
    }
    int first = index;
    while (sPointUsed[index] != 0) {
        index++;
        if (index >= 6) {
            index = 0;
        }
        if (index == first) {
            break;
        }
    }
    sPointUsed[index] = 1;
    mUnk14BC = index;
    fn_8016F824(this, POINT_IDS[index], 2);
    mActionMode = 12;
    mUnk14C4 = 0;
    mMoveSpeed = 1.0f;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 20, 0.0f, 0, 0, 0.1f, 1);
}

int Em202_01_BSpider::fn_8027232C(CharaTask* target, int mode) {
    if (mActionMode == 11) {
        return 0;
    }
    mUnk14E0 = mRotation.y;
    mUnk14E4 = GetRotation(target->mPosition - mPosition).y;
    float angle = atn::NormalizeAngle(mUnk14E4 - mUnk14E0);
    if (-PI / 8.0f < angle && angle < PI / 8.0f) {
        return 0;
    }
    mUnk14DC = 0;
    mUnk14D8 = mode;
    mUnk14E8 = target;
    mActionMode = 11;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
    return 1;
}

void Em202_01_BSpider::fn_80272660() {
    if (mActionMode == 10 && mUnk14D0 == 1) {
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
    }
    StopEffects();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
    fn_800EB7A0();
}
