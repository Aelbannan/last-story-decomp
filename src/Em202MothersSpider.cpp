#include "Em202MothersSpider.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "EnemyManager.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlBase.h"
#include "db/Skill.h"

static const float PI = 3.1415927f;

// First argument of fn_80051B70; the names are descriptive.
struct Segment {
    atn::Vector3 mStart;  // +0x00
    atn::Vector3 mEnd;    // +0x0C
};

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
int fn_80051B70(const Segment* segment, const atn::ColliShape* sphere);  // do they touch
void fn_80126214(CharaPointMove* pointMove);
void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float distance, float speed);
void fn_8015C3A8(CharaTask* chara, CharaTask* enemy);
void fn_8015C6A0(CharaTask* chara);
void fn_805A507C(atn::Vector3 position, atn::Vector3 direction, float radius, float angle, int damage);
}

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

static inline float LengthXZ(const atn::Vector3& v) {
    return sqrt(v.x * v.x + v.z * v.z);
}

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

// Is condition 19 or 24 set.
inline bool Em202MothersSpider::IsGuardDisabled() const {
    return (mStatus.mUnk0C & 0x80000) == 0x80000 || (mStatus.mUnk0C & 0x1000000) == 0x1000000;
}

Em202MothersSpider::Em202MothersSpider(atn::Task* parent, const gs::NpcSetPoint* point)
    : Em202ForestSpider(parent, point), mUnk1968(0), mUnk19A8(0.05f), mUnk19AC(5), mUnk19B0(300) {
    mUnk199C = 0;
    mUnk18FC = 3.0f;
    mUnk1900 = 0;
    mUnk19A4 = 0;
    mUnk1950 = atn::Color(0.945098f, 0.7137255f, 0.3176471f, 1.0f);
    mUnk14E0 = 450;
    mUnk19B4.LoadRequest("/effect/ef_sk002d.efp");
}

Em202MothersSpider::~Em202MothersSpider() {}

bool Em202MothersSpider::Query() {
    bool loading = false;
    for (int i = 0; i < 4; i++) {
        if (mUnk1538[i].mUnk8C.IsLoading() || mUnk1538[i].mUnk98.IsLoading() || mUnk1538[i].mUnkA4.IsLoading() ||
            mUnk1538[i].mUnkB0.IsLoading() || mUnk1538[i].mUnkBC.IsLoading() || mUnk1538[i].mUnkC8.IsLoading() ||
            mUnk1538[i].mUnkD4.IsLoading() || mUnk1538[i].mUnkE0.IsLoading()) {
            loading = true;
            break;
        }
    }
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1914.IsLoading() &&
        !mUnk1920.IsLoading() && !mUnk19B4.IsLoading() && !mUnk1938.IsLoading() && !loading) {
        if (mUnk1938.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            atn::Csv csv(mUnk1938.GetBuffer(), mUnk1938.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "AttackDist") == 0) {
                    mUnk1504 = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "StopDist") == 0) {
                    mUnk1510 = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "GuardTheta") == 0) {
                    mUnk1514 = atn::atof(csv.GetNextCell());
                    if ((float)__fabs(mUnk1514 - 180.0f) < FLT_EPSILON) {
                        mUnk1514 = 179.0f;
                    }
                } else if (strcmp(cell, "TackleID") == 0) {
                    mUnk150C = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackID") == 0) {
                    mUnk1508 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackNum") == 0) {
                    mUnk1518 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "TackleNum") == 0) {
                    mUnk1520 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "WaitTime") == 0) {
                    mUnk1524 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "DamageRate") == 0) {
                    mUnk19A8 = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "SpitOutNum") == 0) {
                    mUnk19AC = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "SpitOutTime") == 0) {
                    mUnk19B0 = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ReinforceCount") == 0) {
                    mUnk152C = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ReinforceCenter") == 0) {
                    mUnk14BC = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "SpitOutPoint") == 0) {
                    mUnk1968 = GameTask::instance_->FindPoint(atn::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "ThreadPoint") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* threadPoint = GameTask::instance_->FindPoint(id);
                        if (threadPoint != 0) {
                            mUnk14C0.push_back(threadPoint);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "ReinforceChara") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        CharaTask* chara = EnemyManager::instance_->FindByField58(id);
                        if (chara != 0) {
                            mUnk14B0.push_back(chara);
                        }
                    } while (id != 0);
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        mUnk12AA_08 = 1;
        fn_802797DC();
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em202MothersSpider::LoopExecute() {
    vfunc60();
    if ((mStatus.mUnk0C & 4) == 4) {
        PlayerTask* player = PlayerManager::instance_->fn_8054A340(5);
        if (player != 0 && IsActive(player)) {
            mStatus.fn_80133130(4, 10, 0);
        }
    }
    if (mUnk18F0 > 0) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player != 0 && player->mSkill != 0) {
            if (player->mCtrlMode == 6 && player->mUnk560 == 14) {
                chr::ControlBase* control = player->mControl.get();
                if (control != 0 && control->VFunc19() != 0 && mUnk1904 != 0) {
                    mUnk1904 = 0;
                    bool hit = false;
                    for (int i = 0; i < 4; i++) {
                        if (mUnk1538[i].mUnk00 != 0) {
                            float radius = 0.7f * player->mSkill->mUnk58;
                            Segment segment;
                            atn::Vector3 start = mUnk1538[i].mUnk88->mModel.GetNodeMatrix("spine")->GetTranslation();
                            atn::Vector3 end = mModel.GetNodeMatrix("head")->GetTranslation();
                            atn::Vector3 position(player->mPosition);
                            start.y = 0.0f;
                            end.y = 0.0f;
                            position.y = 0.0f;
                            atn::ColliShape sphere;
                            segment.mStart = start;
                            segment.mEnd = end;
                            sphere.mCenter = position;
                            sphere.mRadius = radius;
                            if (fn_80051B70(&segment, &sphere)) {
                                hit = true;
                            }
                        }
                    }
                    if (hit) {
                        mUnk18F0 = 0;
                        if (mUnk18EC != 0) {
                            fn_8015C6A0(mUnk18EC);
                        }
                        mUnk18EC = 0;
                        mUnk14E0 = 450;
                        fn_80279054();
                        vfunc82();
                    }
                }
            } else {
                mUnk1904 = 1;
            }
        }
    } else {
        mUnk1904 = 1;
    }
    if (mAIData.mUnkC0 == 0 || mUnk14D4 == 0) {
        SetControlMode(3);
        mActionMode = 6;
        vfunc61();
    } else {
        if (mActionMode == 0) {
            mActionMode = 6;
        }
        switch (mActionMode) {
            case 7:
                vfunc64();
                break;
            case 8:
                vfunc65();
                break;
            case 9:
                vfunc66();
                break;
            case 10:
                vfunc67();
                break;
            case 11:
                vfunc68();
                break;
            case 12:
                vfunc69();
                break;
            case 16:
                vfunc70();
                break;
            case 13:
                vfunc71();
                break;
            case 14:
                vfunc72();
                break;
            case 15:
                vfunc73();
                break;
            case 19:
                vfunc93();
                break;
            case 20:
                vfunc95();
                break;
            case 2:
                vfunc57();
                break;
            case 17:
                vfunc74();
                break;
            case 18:
                vfunc75();
                break;
            default:
                vfunc63();
                if (mActionMode == 6) {
                    vfunc62();
                }
                break;
        }
    }
    for (unsigned int i = 0; i < mUnk1908.size(); i++) {
        if (!mUnk1908[i]->fn_801789D8(156, 0) && !mUnk1908[i]->fn_801789D8(160, 0)) {
            mUnk1908[i]->mStatus.mUnkE8.mUnk8C -= mUnk19A8;
        }
    }
    fn_8014C540();
    fn_80145334();
    fn_80279280();
    mUnk14DC++;
    if (mUnk14E0 > 0) {
        mUnk14E0--;
    }
    atn::Vector3 start(mPosition);
    atn::Vector3 end;
    end = start;
    end.y = mPosition.y + mUnk5B0;
    mColliCapsule.Set(start, end, mUnk5B0);
    mUnk1500++;
    if (mUnk1500 > 10 && (mActionMode == 6 || mActionMode == 16)) {
        fn_80277BC0();
        mUnk1500 = 0;
    }
    fn_805A507C(mPosition, fn_8014052C(), 1.2f * mUnk5B0, PI, 1000);
    mUnk196C = atn::RotMatrix('y', mRotation.y);
    atn::Vector3 translation(mPosition);
    atn::Vector3 offset(0.0f, 24.0f, -2.0f);
    PSMTXMultVec(mUnk196C.m, (const Vec*)&offset, (Vec*)&offset);
    translation += offset;
    mUnk196C.m[0][3] = translation.x;
    mUnk196C.m[1][3] = translation.y;
    mUnk196C.m[2][3] = translation.z;
}

void Em202MothersSpider::Damaged(AttackInfo& info, int a) {
    if (fn_8021A888(info.mSkill) && info.mAttacker->mType == 3 && !fn_80277B84(info.mAttacker) &&
        info.mSkill->mUnk74[4] > 0.0f) {
        info.mUnk64.mUnk04 = 0;
        info.mUnk88 = info.mSkill->mUnkC4;
        info.mUnk84 = 1;
        info.mUnk90 = 0;
        return;
    }
    if (!IsGuardDisabled() && mActionMode != 17) {
        if (mActionMode != 6) {
            info.mUnk10 = lbl_807C7030;
        }
        if (info.mSkill->mType != 1) {
            bool guard = false;
            float dot = (info.mUnk1C - mPosition).fn_801A03E8(fn_8014052C());
            if (dot > (float)cos(mUnk1514 / 2.0f)) {
                guard = true;
            }
            if (guard) {
                info.mUnk10 = lbl_807C7030;
                info.mUnk48 = 1;
            }
        } else {
            mUnk1534++;
            if (mUnk1534 >= 2) {
                mUnk1530 = 1;
            }
        }
    }
    if (info.mAttacker != 0 && info.mAttacker->mUnk12AA_02) {
        info.mUnk48 = 0;
        info.mUnk0C |= 0x800;
        info.mUnk0C |= 0x100000;
        if (info.mSkill->mType == 1) {
            info.mUnk10 = lbl_807C7030;
        }
    }
    float squareLength = info.mUnk10.GetSquareLength();
    if (!((float)__fabs(squareLength) < FLT_EPSILON) && squareLength >= 25.0f) {
        info.mUnk10.fn_800F7FF0();
        info.mUnk10 *= 4.9f;
    }
    if (mActionMode == 19 || mActionMode == 20) {
        info.mUnk10 *= 0.0f;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em202MothersSpider::DamagedSub(AttackInfo& info) {
    if (!mUnk1908.empty()) {
        if (info.mAttacker != 0 && info.mAttacker->mUnk12AA_02) {
            mUnk19A4++;
            if (mUnk199C == 0 && mUnk19A4 > mUnk19AC) {
                atn::Vector3 direction = fn_8014052C();
                PSMTXMultVec(atn::RotMatrix('y', PI).m, (const Vec*)&direction, (Vec*)&direction);
                fn_8015E4B0(direction, -1);
                mUnk199C = 1;
            }
        }
        if (info.mSkill->mType == 1) {
            atn::Vector3 direction = fn_8014052C();
            PSMTXMultVec(atn::RotMatrix('y', PI).m, (const Vec*)&direction, (Vec*)&direction);
            fn_8015E4B0(direction, -1);
            mUnk199C = 1;
        }
    }
    if (mActionMode == 18) {
        info.mUnk10 *= 0.0f;
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        vfunc87();
        mUnk19C0.Stop(0, 0);
    }
}

int Em202MothersSpider::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& a,
                                          const atn::Vector3& b) const {
    if (fn_8021A888(skill) && attacker->mType == 3 && !fn_80277B84(attacker) && skill->mUnk74[4] > 0.0f) {
        return 3;
    }
    return 0;
}

void Em202MothersSpider::vfunc60() {
    mAIData.mPrevTarget = mAIData.mTarget;
    if (mActionMode >= 9 && mActionMode <= 11) {
        mUnk1454 = 0;
        mUnk14D4 = mUnk18E8;
    } else {
        mUnk1454 = 1;
        mUnk14D4 = mAIData.mTarget;
    }
    if (mUnk14D4 == 0) {
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (!player->mUnk12AA_02) {
                mUnk14D4 = player;
            }
        }
    }
    mAIData.mTarget = mUnk14D4;
}

void Em202MothersSpider::vfunc61() {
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
        const CharaTask* target = mUnk14D4;
        move = target->mPosition - mPosition;
        move.y = 0.0f;
        float targetDistance = move.fn_8000D3A4();
        move.fn_800F7FF0();
        atn::DirectionToRotation(move);
        mRotation.y = move.y;
        if (mUnk14F8 != 0) {
            rate *= 2.5f;
        } else if (targetDistance < mUnk1510) {
            rate = 0.0f;
        }
        fn_801426A4(this, rotation, distance, mMoveSpeed * rate);
    } else if (mCtrlMode == 6) {
        fn_8013A258();
    } else {
        fn_8013CB68(distance, rotation, mMoveSpeed * rate, 0);
    }
}

void Em202MothersSpider::vfunc62() {
    if (!mUnk1908.empty()) {
        if ((mUnk1908[0]->mStatus.mUnk0C & 0x20) == 0x20) {
            mUnk199C = 1;
        }
        if (mUnk199C != 0) {
            vfunc92();
            mUnk199C = 0;
            return;
        }
    }
    if (mUnk14D4 != 0 && mUnk14DC >= mUnk1524) {
        if (mUnk14E0 <= 0 && (mStatus.mUnk0C & 4) != 4 && mUnk1908.empty()) {
            vfunc86();
        } else if (LengthXZ(mUnk14D4->mPosition - mPosition) <= mUnk1504) {
            if (mUnk14E4 % 5 == 0) {
                vfunc77();
            } else {
                vfunc78();
            }
        }
    }
}

void Em202MothersSpider::vfunc81() {
    fn_8027688C();
    mActionMode = 11;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 328, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 direction = mUnk18EC->mPosition - mPosition;
    direction.fn_800F7FF0();
    mRotation = GetRotation(direction);
    mUnk18F0 = 0;
    atn::EffectManager::instance_->GroupClear(&mUnk1538[0], 103, 1);
    mUnk18EC->SetPosition(mPosition + direction * 45.0f);
    mUnk18EC->mRotation = GetRotation(direction);
    fn_8015C3A8(mUnk18EC, this);
    int id;
    if (mUnk18EC->mType == 0) {
        id = -1;
        if (!GameTask::instance_->GetLocalFlag(230)) {
            GameTask::instance_->SetLocalFlag(230, 1);
        } else {
            GameTask::instance_->SetLocalFlag(234, 1);
        }
    } else {
        id = mUnk18EC->mUnk58;
        if (!GameTask::instance_->GetLocalFlag(231)) {
            GameTask::instance_->SetLocalFlag(231, 1);
        } else {
            GameTask::instance_->SetLocalFlag(235, 1);
        }
    }
    GameTask::instance_->SetLocalFlag(121, id);
}

void Em202MothersSpider::vfunc68() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk14E0 = 450;
        mUnk1908.push_back(mUnk18EC);
        mUnk18EC->fn_8016EB48(0, 0, 0);
        mUnk18EC->mUnk12AA_02 = 1;
        mUnk18EC->SetUnkF1C(&mUnk196C);
        mUnk18EC->fn_8015495C(0, 1, 1, 1);
        mUnk18EC = 0;
        fn_80279054();
        vfunc76();
        mUnk199C = 0;
        mUnk19A4 = 0;
    }
}

void Em202MothersSpider::vfunc92() {
    fn_8027688C();
    mActionMode = 19;
    mUnk14F8 = 1;
    if (mUnk1968 != 0) {
        fn_8017039C(mUnk1968->mId, 2);
    } else {
        vfunc94();
    }
}

void Em202MothersSpider::vfunc93() {
    atn::Vector3 difference = mPosition - mUnk1968->mPosition;
    difference.y = 0.0f;
    if (difference.GetSquareLength() < 100.0f) {
        mUnk14F8 = 0;
        vfunc94();
    } else {
        vfunc61();
    }
}

void Em202MothersSpider::vfunc94() {
    fn_8027688C();
    mActionMode = 20;
    SetControlMode(3);
    mRotation = atn::Vector3(0.0f, mUnk1968->mRotationY, 0.0f);
    mUnk19A0 = 0;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
}

void Em202MothersSpider::vfunc95() {
    // The result of this loop is not used.
    PlayerTask* player = PlayerManager::instance_->GetHead();
    while (player != 0) {
        player = player->GetNext();
    }
    switch (mUnk14D8) {
        case 0:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk14D8++;
                fn_80232B7C(this, 100);
                atn::EffectManager::instance_->PlayEfp(mUnk19B4, &mModel, 1.0f);
                mUnk19C0 = atn::SE::Play("SE_EM202_008", mPosition, 1.0f, 0, -1);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 323, 0.0f, 1, 0, 0.1f, 1);
            }
            break;
        case 1:
            mUnk19A0++;
            if (mUnk19A0 >= 5) {
                mUnk14D8++;
                mUnk19A0 = 0;
                atn::EffectManager::instance_->GroupClear(this, 100, 1);
                mUnk19C0.Stop(0, 0);
                mModel.mUnk34C = 1;
                mModel.mMotionSets[0].mUnk20 = 1.0f;
                mModel.SetMotionSpeed(0, 1.0f);
                mModel.SetMotion(0, 324, 0.0f, 0, 0, 0.1f, 1);
            }
            break;
        case 2:
            if (mModel.GetMotionFrame(0) >= 7.0f && mModel.GetMotionFrame(0) <= 15.0f) {
                atn::Vector3 direction = fn_8014052C();
                atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                position += direction * 10.0f;
                if (!mUnk1908.empty()) {
                    for (unsigned int i = 0; i < mUnk1908.size(); i++) {
                        mUnk1908[i]->mUnk12AA_02 = 0;
                        mUnk1908[i]->SetUnkF1C(0);
                        mUnk1908[i]->SetPosition(position);
                        mUnk1908[i]->mStatus.fn_8012F440(0x8000, 300, 0, 0, 0, 0, 1);
                        mUnk1908[i]->fn_8016EB48(0, 0, 0);
                        mUnk1908[i]->fn_8015E7A0(direction * 25.0f, -1, 0);
                        if (mUnk1908[i]->mType == 0) {
                            if (!GameTask::instance_->GetLocalFlag(232)) {
                                GameTask::instance_->SetLocalFlag(232, 1);
                            }
                        } else {
                            if (!GameTask::instance_->GetLocalFlag(233)) {
                                GameTask::instance_->SetLocalFlag(233, 1);
                            }
                        }
                    }
                    mUnk1908.clear();
                }
                mUnk14E0 = 450;
            } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                vfunc76();
            }
            break;
    }
}

const GameScene::Point* Em202MothersSpider::vfunc90() {
    // Looks for the nearest point.
    atn::Vector3 center;
    fn_80278218(center);
    const GameScene::Point* nearest = 0;
    float minLength = 1.0e16f;
    for (unsigned int i = 0; i < mUnk14C0.size(); i++) {
        float squareLength = (center - mUnk14C0[i]->mPosition).GetSquareLength();
        if (minLength > squareLength) {
            minLength = squareLength;
            nearest = mUnk14C0[i];
        }
    }
    return nearest;
}

CharaTask* Em202MothersSpider::vfunc91() {
    CharaTask* target = mUnk14D4;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (fn_8027851C(player)) {
            if (target == 0 || rand() % 100 < 70) {
                target = player;
            }
        }
    }
    return target;
}
