#include "Em202Spider.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Event/CommonData.h"
#include "FriendManager.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

static const float PI = 3.1415927f;

// Defined in Em202SpiderBase.cpp: color of the body while the guard is disabled.
extern const atn::Color lbl_807C8398;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
void fn_80126214(CharaPointMove* pointMove);
void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float distance, float speed);
atn::Vector3 fn_801781B0(const CharaTask* chara);  // middle of the collision capsule
void fn_805A507C(atn::Vector3 position, atn::Vector3 direction, float radius, float angle, int damage);
int fn_800C3118(const char* group);  // is a group of sounds loaded
}

// Sounds of the needle attack, charge and shot, and of the legs in a wall. The names are descriptive.
static const char* const SPIDER_SE[3] = {"SE_EM202_008", "SE_EM202_002", "SE_DG001_014"};
static const char* const LEG_SE_GROUP = "GROUP_DG001";
static const char* LEG_NODES[6] = {"leftbackarm2",  "leftmiddlearm2",  "leftfrontarm2",
                                   "rightbackarm2", "rightmiddlearm2", "rightfrontarm2"};

static inline bool IsRunning(const CharaTask* chara) {
    return (chara->GetFlags() & 4) != 4 && (chara->GetFlags() & 1) != 1;
}

static inline bool IsAlive(const CharaTask* chara) {
    return IsRunning(chara) && (chara->mStatus.mUnk0C & 0x20) != 0x20;
}

static inline bool IsCtrlMode(const CharaTask* chara, int mode, int subMode) {
    return chara->mCtrlMode == mode && chara->mUnk560 == subMode;
}

static inline bool IsActive(const CharaTask* chara) {
    return IsAlive(chara) && !IsCtrlMode(chara, 6, 0x1C);
}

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

// Middle of the player and the friends that are alive.
static inline atn::Vector3 GetPartyCenter() {
    int count = 1;
    atn::Vector3 position = lbl_807C7030;
    position = PlayerManager::instance_->GetHead()->mPosition;
    for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
        if ((chara->mStatus.mUnk0C & 0x20) != 0x20) {
            count++;
            position += chara->mPosition;
        }
    }
    float scale = 1.0f / count;
    position *= scale;
    return position;
}

// Keeps an index inside a closed path of count points.
static inline int WrapIndex(int index, int count) {
    if (index < 0) {
        index = count - 1;
    }
    if (index >= count) {
        index = 0;
    }
    return index;
}

// Is condition 19 or 24 set.
inline bool Em202Spider::IsGuardDisabled() const {
    return (mStatus.mUnk0C & 0x80000) == 0x80000 || (mStatus.mUnk0C & 0x1000000) == 0x1000000;
}

inline void Em202Spider::ResetAction() {
    mUnk14D8 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

inline void Em202Spider::StopEffects() {
    mUnk15A8.Stop(15, 0);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
}

inline void Em202Spider::StartWait() {
    ResetAction();
    mActionMode = 0;
    SetControlMode(3);
    StopEffects();
}

inline void Em202Spider::StartStun() {
    ResetAction();
    mActionMode = 12;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 0.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 1, 0.1f, 1);
    fn_80232B7C(this, 200);
    atn::EffectManager::instance_->PlayEfp(mUnk158C, &mModel, 1.0f);
    BattleTask::GetInstance()->fn_80108F38(fn_801781B0(this), 0x80);
}

inline void Em202Spider::StartRun(int pointId) {
    if (mUnk14B8 > 0) {
        ResetAction();
        mActionMode = 6;
        SetControlMode(6);
        mUnk560 = 4;
        mUnk1504 = pointId;
        fn_8017039C(pointId, 2);
        mUnk151C = 1;
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 2.0f);
        mModel.SetMotion(0, 20, 0.0f, 1, 1, 0.1f, 1);
    }
}

inline void Em202Spider::StartRun(CharaTask* target) {
    if (target != 0) {
        ResetAction();
        mActionMode = 6;
        SetControlMode(6);
        mUnk560 = 4;
        mUnk1504 = 0;
        fn_80170A20(target, 0.0f, 2);
        mUnk151C = 1;
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 2.0f);
        mModel.SetMotion(0, 20, 0.0f, 1, 1, 0.1f, 1);
    }
}

inline PlayerTask* Em202Spider::GetNearestPlayer() const {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    PlayerTask* nearest = 0;
    float minLength = 1.0e16f;
    for (; player != 0; player = player->GetNext()) {
        if (IsActive(player)) {
            float squareLength = (player->mPosition - mPosition).GetSquareLength();
            if (squareLength < minLength) {
                minLength = squareLength;
                nearest = player;
            }
        }
    }
    return nearest;
}

// Action 7: runs to the first needle point.
inline void Em202Spider::RunToNeedlePoint() {
    const GameScene::Point* point = GameTask::instance_->FindPoint(mUnk1504);
    atn::Vector3 difference = mPosition - point->mPosition;
    difference.y = 0.0f;
    if (difference.GetSquareLength() < 100.0f) {
        mUnk151C = 0;
        fn_80281924(mUnk14EC);
    } else {
        fn_8027EB14();
    }
}

// Action 8: runs to an outer point and from there to two needle points.
inline void Em202Spider::RunAway() {
    const GameScene::Point* point = GameTask::instance_->FindPoint(mUnk1504);
    atn::Vector3 difference = mPosition - point->mPosition;
    difference.y = 0.0f;
    if (difference.GetSquareLength() < 100.0f) {
        if (mUnk14F0 < 2) {
            mUnk1504 = mUnk14F4[mUnk14F0];
            fn_8017039C(mUnk1504, 2);
            mUnk14F0++;
        } else {
            mUnk151C = 0;
            fn_80281924(mUnk14EC);
        }
    } else {
        fn_8027EB14();
    }
}

Em202Spider::Em202Spider(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14D8(0), mUnk14DC(55.0f), mUnk14E4(0), mUnk14E8(0), mUnk14EC(0),
      mUnk14F0(0), mUnk14FC(0), mUnk1500(0), mUnk1504(0), mUnk1508(0), mUnk150C(0), mUnk1510(0), mUnk1514(0),
      mUnk1518(0), mUnk151C(0), mUnk1520(0), mUnk1524(0), mUnk1528(0), mUnk152C(0), mUnk1534(60), mUnk1538(0),
      mUnk153C(0.0f), mUnk1544(0), mUnk1548(0), mUnk154C(1), mUnk1598(1.0f, 1.0f, 1.0f, 1.0f) {
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mCtrlMode = 3;
    mUnk14C0.clear();
    mUnk14CC.clear();
    mUnk14F4[0] = 0;
    mUnk14F4[1] = 0;
    mUnk151C = 0;
    mUnk14B8 = 0;
    mUnk14BC = 0;
    Event::String path("database/chara/special/");
    Event::String name("db_em202_00_00.csv");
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
    mUnk1550.LoadRequest("/effect/ef_uc019.efp");
    mUnk155C.LoadRequest("/effect/ef_sk002b.eff");
    mUnk1568.LoadRequest("/effect/ef_uc001.efp");
    mUnk1574.LoadRequest("/effect/ef_sk002d.efp");
    mUnk1580.LoadRequest("/effect/ef_uc007.efp");
    mUnk158C.LoadRequest("/effect/ef_sc003_01b.efp");
}

Em202Spider::~Em202Spider() {}

bool Em202Spider::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1550.IsLoading() &&
        !mUnk155C.IsLoading() && !mUnk1568.IsLoading() && !mUnk1574.IsLoading() && !mUnk1580.IsLoading() &&
        !mUnk158C.IsLoading() && !mUnk14B0.IsLoading()) {
        if (mUnk14B0.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            atn::Csv csv(mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "start_state") == 0) {
                    const char* state = csv.GetNextCell();
                    if (strcmp(state, "1st") == 0) {
                        mUnk14E4 = 0;
                    } else if (strcmp(state, "2nd") == 0) {
                        mUnk14E4 = 1;
                    }
                } else if (strcmp(cell, "1st_needle_point") == 0) {
                    mUnk14B8 = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "NeedleChargeTime") == 0) {
                    mUnk1534 = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "tackle_point") == 0) {
                    mUnk14BC = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "CrowSkillID") == 0) {
                    mUnk1508 = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "JumpAttackSkillID") == 0) {
                    mUnk150C = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "TackleSkillID") == 0) {
                    mUnk1510 = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "DashSkillID") == 0) {
                    mUnk1514 = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "NeedleSkillID") == 0) {
                    mUnk1518 = db::GetSkill(atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "needle_point") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* needlePoint = GameTask::instance_->FindPoint(id);
                        if (needlePoint != 0) {
                            mUnk14C0.push_back(needlePoint);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "outer_point") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* outerPoint = GameTask::instance_->FindPoint(id);
                        if (outerPoint != 0) {
                            mUnk14CC.push_back(outerPoint);
                        }
                    } while (id != 0);
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        mUnk14E0 = mUnk5B0;
        mUnk5B0 = 25.0f;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em202Spider::LoopExecute() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mActionMode == 6 || mActionMode == 9) {
        mUnk1454 = 0;
    } else if (mUnk14E4 == 0) {
        mUnk1454 = 0;
        mUnk14EC = GetNearestPlayer();
    } else {
        mUnk1454 = 1;
        mUnk14EC = mAIData.mTarget;
    }
    mAIData.mTarget = mUnk14EC;
    mUnk14D8++;
    if (mAIData.mUnkC0 == 0 || mUnk14EC == 0) {
        SetControlMode(3);
    } else {
        if (mUnk154C != 0) {
            mUnk154C = 0;
            fn_80232B7C(this, 1000);
            atn::EffectManager::instance_->PlayEfp(mUnk1550, &mModel, 1.0f);
        }
        if (mCtrlMode == 2) {
            SetControlMode(3);
        }
        switch (mActionMode) {
            case 1:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                } else if (mModel.GetMotionFrame(0) >= 17.0f && mModel.GetMotionFrame(0) <= 22.0f) {
                    int hitId = mUnk590;
                    const db::Skill* skill = mUnk1508;
                    BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
                }
                break;
            case 2:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                } else if (mModel.GetMotionFrame(0) >= 18.0f && mModel.GetMotionFrame(0) <= 20.0f) {
                    int hitId = mUnk590;
                    const db::Skill* skill = mUnk150C;
                    BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
                }
                break;
            case 3:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                } else if (mModel.GetMotionFrame(0) >= 12.0f && mModel.GetMotionFrame(0) <= 17.0f) {
                    int hitId = mUnk590;
                    const db::Skill* skill = mUnk1510;
                    BattleTask::instance_->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
                }
                break;
            case 4:
                fn_8027F8A8();
                break;
            case 5:
                fn_8027FA7C();
                break;
            case 7:
                RunToNeedlePoint();
                break;
            case 8:
                RunAway();
                break;
            case 6:
                fn_80280184();
                break;
            case 10:
                vfunc57();
                break;
            case 9:
                fn_802805C8();
                break;
            case 11:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    StartWait();
                }
                break;
            case 12:
                if (mUnk14D8 >= 450) {
                    StartWait();
                }
                break;
            default:
                if (mCtrlMode != 6) {
                    fn_8027F504();
                }
                if (mActionMode == 0) {
                    if (mCtrlMode != 6) {
                        if (mCtrlMode == 7) {
                            if (mUnk14EC != mPointMove.mTarget) {
                                if (fn_802826A0(mUnk14EC, 0)) {
                                    break;
                                }
                                SetControlMode(3);
                            }
                        } else {
                            if (fn_802826A0(mUnk14EC, 0)) {
                                break;
                            }
                            mCtrlMode = 3;
                            fn_80170A20(mUnk14EC, -1.0f, 0);
                        }
                    }
                    fn_8027EB14();
                }
                break;
        }
    }
    mUnk5B0 = mUnk14E0;
    fn_8014C540();
    fn_80145334();
    atn::Vector3 start(mPosition);
    start.y -= 7.0f;
    if (mActionMode == 5) {
        atn::Vector3 offset = fn_8014052C() * 20.0f;
        start += offset;
        mUnk620 = mUnk5B0;
        mUnk614 = start;
        mUnk614.y += mUnk620;
    }
    atn::Vector3 end;
    end = start;
    end.y = mPosition.y + mUnk5B0;
    mColliCapsule.Set(start, end, mUnk5B0);
    mUnk1548++;
    if (mActionMode == 6) {
        mUnk1548++;
    }
    if (mUnk1548 > 10 && ((mActionMode >= 6 && mActionMode <= 9) || mActionMode == 0)) {
        fn_8027F69C();
        mUnk1548 = 0;
    }
}

void Em202Spider::Draw() {
    atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);
    if (IsGuardDisabled()) {
        color = lbl_807C8398;
    }
    mUnk1598 = Lerp(mUnk1598, color, 0.15f);
    mModel.fn_80092954("em202_body")->SetUnk18(ToGXColor(mUnk1598));
    mModel.fn_80092954("em202_tail")->SetUnk18(ToGXColor(mUnk1598));
    fn_80149A30();
}

void Em202Spider::Damaged(AttackInfo& info, int a) {
    if (!IsGuardDisabled() && mActionMode != 11) {
        if (mActionMode >= 4 && mActionMode <= 5) {
            info.mUnk10 = lbl_807C7030;
        }
        if (info.mSkill->mType != 1) {
            bool guard = false;
            float dot = (info.mUnk1C - mPosition).fn_801A03E8(fn_8014052C());
            // The angle is in degrees here, but cos takes radians.
            if (mActionMode >= 4 && mActionMode <= 5) {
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
    }
    if (mActionMode == 12) {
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

void Em202Spider::DamagedSub(AttackInfo& info) {
    mUnk14FC += info.mUnk64.mUnk04;
    if (mCtrlMode == 6 && (mUnk560 == 0x16 || mUnk560 == 0x17)) {
        mActionMode = 0;
        ResetAction();
        StopEffects();
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        fn_802829DC();
    } else if (info.mSkill != 0 && info.mSkill->mId == 6033) {
        StartStun();
    }
    switch (mUnk14E4) {
        case 0:
            if (info.mSkill->mType == 1 || mUnk14FC >= 60.0f) {
                mUnk14E8 = 1;
            }
            break;
        case 1:
            if (mActionMode != 4 && mActionMode != 5) {
                if (info.mSkill->mType == 1) {
                    mUnk1500 = 1;
                }
                mUnk14FC = 0;
            }
            if (mUnk14FC >= 120) {
                mUnk1500 = 1;
            }
            break;
    }
}

void Em202Spider::UpdateDamageSphere() {
    if (mDamageSpheres.size() != 0) {
        if (mActionMode == 5) {
            atn::Vector3 offset = fn_8014052C() * 20.0f;
            mDamageSpheres[0].mRadius = 1.5f * mUnk5B0;
            mDamageSpheres[0].mPosition = mPosition + mUnk5A4 + offset;
            mDamageSpheres[0].mPosition.y += 0.5f * mDamageSpheres[0].mRadius;
        } else {
            mDamageSpheres[0].mRadius = 1.5f * mUnk5B0;
            mDamageSpheres[0].mPosition = mPosition + mUnk5A4;
            mDamageSpheres[0].mPosition.y += 0.5f * mDamageSpheres[0].mRadius;
        }
    }
}

void Em202Spider::StartGuarded(int a) {
    ResetAction();
    mActionMode = 11;
    SetControlMode(6);
    mUnk560 = 0x16;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 477, 0.0f, 0, 0, 0.05f, 1);
}

void Em202Spider::fn_8027EB14() {
    float distance = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation(mRotation);
    bool pointMove = false;
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move(mPointMove.mUnk58);
        distance = move.fn_8000D3A4();
        if (distance > 0.0001f) {
            rotation = GetRotation(move.GetNormalize());
        }
        const CharaTask* target = mUnk14EC;
        move = target->mPosition - mPosition;
        move.y = 0.0f;
        float targetDistance = move.fn_8000D3A4();
        if (mActionMode == 7) {
            mRotation = GetRotation(atn::Vector3(0.0f, 0.0f, -1.0f));
        } else {
            move.fn_800F7FF0();
            atn::DirectionToRotation(move);
            mRotation.y = move.y;
        }
        if ((mActionMode < 6 || mActionMode > 8) && targetDistance < mUnk14DC) {
            if (targetDistance < 0.8f * mUnk14DC) {
                rotation = -GetRotation(move.GetNormalize());
                rate = 1.0f;
            } else {
                rate = 0.0f;
            }
        }
        pointMove = true;
        if (mUnk151C != 0) {
            rate *= 2.0f;
            if (mUnk1514 != 0) {
                fn_805A507C(mPosition, fn_8014052C(), mUnk1514->mUnk58, mUnk1514->mUnk50, 20);
                BattleTask::instance_->Attack(0, 0, this, mUnk1514, mUnk590, rotation.y - mRotation.y, 30, -1);
            }
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    if (pointMove) {
        fn_801426A4(this, rotation, distance, mMoveSpeed * rate);
    } else {
        fn_8013CB68(distance, rotation, mMoveSpeed * rate, 0);
    }
}

void Em202Spider::fn_8027F504() {
    if (mUnk14EC == 0) {
        return;
    }
    atn::Vector3 position(mUnk14EC->GetPosition());
    float distance = (position - mPosition).fn_8000D3A4();
    switch (mUnk14E4) {
        case 0:
            if (mUnk14E8 == 0) {
                if (mUnk1524 < 2) {
                    if (distance < 50.0f) {
                        fn_80281054(mUnk14EC);
                        mUnk1524++;
                    }
                } else {
                    fn_80281ED8();
                    mUnk1524 = 0;
                }
            } else {
                fn_80281634(mUnk14EC, 6);
                mUnk14E4 = 1;
                mUnk14E8 = 0;
                mUnk14FC = 0;
            }
            break;
        case 1:
            if (mUnk1500 == 0 && mUnk1544 < 3) {
                if (mUnk14D8 > 60) {
                    if (mUnk1524 < 2) {
                        if (distance < 50.0f) {
                            fn_80281054(mUnk14EC);
                            mUnk1524++;
                        }
                    } else if (distance < 50.0f) {
                        fn_80281344(mUnk14EC);
                        mUnk1524 = 0;
                        mUnk1544++;
                    }
                }
            } else {
                fn_80281F88();
                mUnk1524 = 0;
                mUnk1544 = 0;
                mUnk1500 = 0;
                mUnk14FC = 0;
            }
            break;
    }
}

void Em202Spider::fn_8027F69C() {
    bool played = false;
    for (int i = 0; i < 6; i++) {
        atn::Vector3 end;
        end = mModel.GetNodeMatrix(LEG_NODES[i])->GetTranslation();
        end -= GetPosition();
        end.x *= 1.3f;
        end.z *= 1.3f;
        end += GetPosition();
        end.y = mPosition.y;
        atn::ColliEntry entry;
        if (fn_8004ED34(lbl_8087EE98, &entry, &GetPosition(), &end, 0x80000000, 0, 0)) {
            if (!played && fn_800C3118(LEG_SE_GROUP)) {
                atn::SE::Play(SPIDER_SE[2], entry.mPosition, 1.0f, 0, -1);
                played = true;
            }
            fn_80232B7C(0, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk1580, entry.mPosition, lbl_807C7030, 1.0f);
        }
    }
}

void Em202Spider::fn_8027F8A8() {
    if (mUnk1520 < 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk1520 = 0;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 332, 0.0f, 1, 0, 0.1f, 1);
        }
    } else if (mUnk1520 < 30) {
        mUnk1520++;
    } else {
        switch (mUnk1528) {
            case 5:
                fn_80281924(mUnk14EC);
                break;
            case 6:
                StartRun(mUnk14BC);
                break;
            default:
                StartWait();
                break;
        }
        mUnk1528 = 0;
        mUnk1520 = -1;
    }
}

void Em202Spider::fn_8027FA7C() {
    switch (mUnk1530) {
        case 0:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk1530 = 1;
                fn_80232B7C(this, 100);
                atn::EffectManager::instance_->PlayEfp(mUnk1574, &mModel, 1.0f);
                mUnk15A8 = atn::SE::Play(SPIDER_SE[0], mPosition, 1.0f, 0, -1);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 323, 0.0f, 1, 0, 0.1f, 1);
            }
            break;
        case 1:
            mUnk1520++;
            if (mUnk1520 >= mUnk1534) {
                mUnk1530 = 2;
                mUnk1520 = 0;
                atn::EffectManager::instance_->GroupClear(this, 100, 1);
                mUnk15A8.Stop(0, 0);
                atn::SE::Play(SPIDER_SE[1], mPosition, 1.0f, 0, -1);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 324, 0.0f, 0, 0, 0.1f, 1);
            }
            break;
        case 2:
            if (mModel.GetMotionFrame(0) >= 7.0f && mModel.GetMotionFrame(0) <= 9.0f) {
                atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                atn::Vector3 direction = fn_8014052C();
                BattleTask::instance_->Throw(this, mUnk1518, position, direction, 0, 0, 0, 0.0f, 1.0f);
            } else if (12.5f < mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) < 13.5f) {
                mUnk1520++;
                if (mUnk1520 < 15) {
                    mModel.SetMotionFrame(0, 12.0f);
                }
            } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk152C++;
                if (mUnk14E4 == 0 && mUnk152C >= 2) {
                    fn_80281634(mUnk14EC, 6);
                    mUnk14E4 = 1;
                } else if (mUnk14E4 == 1) {
                    StartRun(mUnk14EC);
                } else {
                    StartWait();
                }
            }
            break;
    }
}

void Em202Spider::fn_80280184() {
    mUnk1520++;
    if (mUnk1504 <= 0) {
        if ((mUnk14EC->mPosition - mPosition).GetSquareLength() < 2500.0f) {
            fn_80281344(mUnk14EC);
            mUnk151C = 0;
            return;
        }
    } else {
        const GameScene::Point* point = GameTask::instance_->FindPoint(mUnk1504);
        atn::Vector3 difference = mPosition - point->mPosition;
        difference.y = 0.0f;
        float squareLength = difference.GetSquareLength();
        if (squareLength < 100.0f) {
            StartWait();
            mUnk151C = 0;
            return;
        }
    }
    fn_8027EB14();
}

void Em202Spider::fn_802805C8() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        switch (mUnk1538) {
            case 0:
                StartWait();
                break;
            case 1:
                fn_80281054(mUnk1540);
                break;
            case 2:
                fn_80281344(mUnk1540);
                break;
            case 3:
                fn_80281344(mUnk1540);
                break;
            case 5:
                fn_80281924(mUnk1540);
                break;
        }
    } else if (5.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 16.0f) {
        mRotation.y += mUnk153C * mModel.GetMotionSpeed(0) / 12.0f;
    }
}

void Em202Spider::vfunc57() {
    if (mModel.mMotionSets[0].mMotionNo != 46) {
        fn_802829DC();
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
            if (mUnk1434 == 29) {
                atn::EffectManager::instance_->GroupClear(this, 1000, 1);
                fn_80232B7C(0, 0);
                atn::EffectManager::instance_->PlayEfp(mUnk1568, &mModel, 1.0f);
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

void Em202Spider::fn_80281054(CharaTask* target) {
    if (!fn_802826A0(target, 1)) {
        ResetAction();
        mActionMode = 1;
        SetControlMode(6);
        mUnk560 = 4;
        atn::Vector3 position(target->mPosition);
        mRotation = GetRotation((position - mPosition).GetNormalize());
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 319, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202Spider::fn_80281344(CharaTask* target) {
    if (!fn_802826A0(target, 3)) {
        ResetAction();
        mActionMode = 3;
        SetControlMode(6);
        mUnk560 = 4;
        atn::Vector3 position(target->mPosition);
        mRotation = GetRotation((position - mPosition).GetNormalize());
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202Spider::fn_80281634(CharaTask* target, int next) {
    ResetAction();
    mActionMode = 4;
    SetControlMode(3);
    mUnk1528 = next;
    mUnk1520 = -1;
    atn::Vector3 position(target->mPosition);
    mRotation = GetRotation((position - mPosition).GetNormalize());
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 331, 0.0f, 0, 0, 0.1f, 1);
}

void Em202Spider::fn_80281924(CharaTask* target) {
    if (!fn_802826A0(target, 5)) {
        ResetAction();
        mActionMode = 5;
        SetControlMode(3);
        if (mUnk14E4 == 0) {
            mRotation = GetRotation(atn::Vector3(0.0f, 0.0f, -1.0f));
        } else {
            // Middle of the player and the friends that are alive.
            atn::Vector3 position;
            PlayerTask* player = PlayerManager::instance_->GetHead();
            if (player->mUnk12A4_10) {
                position = player->mPosition;
            } else {
                int count = 1;
                position = lbl_807C7030;
                position = player->mPosition;
                for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0;
                     chara = chara->GetNext()) {
                    if ((chara->mStatus.mUnk0C & 0x20) != 0x20) {
                        count++;
                        position += chara->mPosition;
                    }
                }
                float scale = 1.0f / count;
                position *= scale;
            }
            mRotation = GetRotation((position - mPosition).GetNormalize());
        }
        mUnk1520 = 0;
        mUnk1530 = 0;
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202Spider::fn_80281ED8() {
    if (mUnk14B8 > 0) {
        ResetAction();
        mActionMode = 7;
        mUnk1504 = mUnk14B8;
        fn_8017039C(mUnk1504, 2);
        mUnk1520 = 0;
        mUnk151C = 1;
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 2.0f);
        mModel.SetMotion(0, 20, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202Spider::fn_80281F88() {
    int outer = 0;
    // Looks for a wall beside and in front of the spider.
    atn::ColliEntry sideEntry;
    atn::ColliEntry frontEntry;
    atn::Vector3 end;
    end = atn::Vector3(1000.0f * -fn_8014052C().x, 0.0f, 0.0f);
    end += mPosition;
    int side = fn_8004ED34(lbl_8087EE98, &sideEntry, &mPosition, &end, 0x80000000, 0, 0);
    if (side != 0 && (sideEntry.mOwner->GetFlags() & 4) != 4) {
        side = 0;
    }
    end = atn::Vector3(0.0f, 0.0f, 1000.0f * -fn_8014052C().z);
    end += mPosition;
    int front = fn_8004ED34(lbl_8087EE98, &frontEntry, &mPosition, &end, 0x80000000, 0, 0);
    if (front != 0 && (frontEntry.mOwner->GetFlags() & 4) != 4) {
        front = 0;
    }
    atn::Vector3 wall;
    if (side != 0 && front != 0) {
        wall = sideEntry.mPosition;
        if ((GetPosition() - frontEntry.mPosition).GetSquareLength() <
            (GetPosition() - sideEntry.mPosition).GetSquareLength()) {
            wall = frontEntry.mPosition;
        }
    } else if (side != 0) {
        wall = sideEntry.mPosition;
    } else if (front != 0) {
        wall = frontEntry.mPosition;
    } else {
        return;
    }
    // Outer point that is the nearest to the wall.
    float minLength = 1.0e16f;
    for (int i = 0; i < mUnk14CC.size(); i++) {
        float squareLength = (wall - mUnk14CC[i]->mPosition).GetSquareLength();
        if (minLength > squareLength) {
            minLength = squareLength;
            outer = i;
        }
    }
    // The needle points are half as many. Takes the ones that are far from the players.
    atn::Vector3 center = GetPartyCenter();
    int count = mUnk14C0.size();
    int needle;
    if (outer % 2 == 1) {
        int prev = WrapIndex(outer / 2 - 1, count);
        int next = WrapIndex(outer / 2 + 1, count);
        float prevLength = (center - mUnk14C0[prev]->mPosition).GetSquareLength();
        float nextLength = (center - mUnk14C0[next]->mPosition).GetSquareLength();
        if (prevLength > nextLength) {
            needle = prev;
        } else {
            needle = next;
        }
    } else {
        needle = outer / 2;
    }
    mUnk14F4[0] = mUnk14C0[needle]->mId;
    int prev = WrapIndex(needle - 1, count);
    int next = WrapIndex(needle + 1, count);
    float prevLength = (center - mUnk14C0[prev]->mPosition).GetSquareLength();
    float nextLength = (center - mUnk14C0[next]->mPosition).GetSquareLength();
    if (prevLength > nextLength) {
        mUnk14F4[1] = mUnk14C0[prev]->mId;
    } else {
        mUnk14F4[1] = mUnk14C0[next]->mId;
    }
    mUnk14F0 = 0;
    mUnk1504 = mUnk14CC[outer]->mId;
    fn_8017039C(mUnk1504, 2);
    ResetAction();
    mActionMode = 8;
    mUnk1520 = 0;
    mUnk151C = 1;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 20, 0.0f, 0, 0, 0.1f, 1);
}

int Em202Spider::fn_802826A0(CharaTask* target, int next) {
    if (mActionMode == 9) {
        return 0;
    }
    float angle = mRotation.y;
    mUnk153C = atn::NormalizeAngle(GetRotation(target->mPosition - mPosition).y - angle);
    if (-PI / 8.0f < mUnk153C && mUnk153C < PI / 8.0f) {
        return 0;
    }
    mUnk1538 = next;
    mUnk1540 = target;
    ResetAction();
    mActionMode = 9;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 333, 0.0f, 0, 1, 0.1f, 1);
    return 1;
}

void Em202Spider::fn_802829DC() {
    if (mActionMode == 5 && mUnk1530 == 1) {
        atn::EffectManager::instance_->GroupClear(this, 0, 0);
    }
    StopEffects();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 10;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
    fn_800EB7A0();
}
