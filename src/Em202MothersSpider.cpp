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
#include "SpecialEnemyBase.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlBase.h"
#include "db/Skill.h"

static const float PI = 3.1415927f;

Em202MothersSpider::Em202MothersSpider(atn::Task* parent, const gs::NpcSetPoint* point)
    : Em202ForestSpider(parent, point), mSpitOutPoint(0), mDamageRate(0.05f), mSpitOutNum(5), mSpitOutTime(300) {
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
    if (!IsLoading() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1914.IsLoading() &&
        !mUnk1920.IsLoading() && !mUnk19B4.IsLoading() && !mUnk1938.IsLoading() && !loading) {
        if (mUnk1938.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            atn::Csv csv(mUnk1938.GetBuffer(), mUnk1938.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "AttackDist") == 0) {
                    mAttackDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "StopDist") == 0) {
                    mStopDist = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "GuardTheta") == 0) {
                    mGuardTheta = atn::atof(csv.GetNextCell());
                    if (fabsf(mGuardTheta - 180.0f) < FLT_EPSILON) {
                        mGuardTheta = 179.0f;
                    }
                } else if (strcmp(cell, "TackleID") == 0) {
                    mTackleID = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackID") == 0) {
                    mAttackID = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackNum") == 0) {
                    mAttackNum = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "TackleNum") == 0) {
                    mTackleNum = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "WaitTime") == 0) {
                    mWaitTime = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "DamageRate") == 0) {
                    mDamageRate = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "SpitOutNum") == 0) {
                    mSpitOutNum = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "SpitOutTime") == 0) {
                    mSpitOutTime = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ReinforceCount") == 0) {
                    mReinforceCount = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ReinforceCenter") == 0) {
                    mReinforceCenter = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "SpitOutPoint") == 0) {
                    mSpitOutPoint = GameTask::instance_->FindPoint(atn::atoi(csv.GetNextCell()));
                } else if (strcmp(cell, "ThreadPoint") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const gs::WarpPoint* threadPoint = GameTask::instance_->FindPoint(id);
                        if (threadPoint != 0) {
                            mThreadPoint.push_back(threadPoint);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "ReinforceChara") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        CharaTask* chara = EnemyManager::instance_->FindByField58(id);
                        if (chara != 0) {
                            mReinforceChara.push_back(chara);
                        }
                    } while (id != 0);
                }
            } while (csv.NextLine());
        }
        mStatus.mImmuneCondition |= 0x1C0;
        mStatus.mImmuneCondition |= 0x10000;
        mStatus.mImmuneCondition |= 0xC219;
        mStatus.mImmuneCondition |= 0x3800000;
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
    if ((mStatus.mCondition & 4) == 4) {
        PlayerTask* player = PlayerManager::instance_->GetPlayerByType(5);
        if (player != 0 && player->IsUnkD()) {
            mStatus.SetConditionWithTime(4, 10, 0);
        }
    }
    if (mUnk18F0 > 0) {
        PlayerTask* player = PlayerManager::instance_->GetCharaTop();
        if (player != 0 && player->mSkill != 0) {
            if (player->mCtrlMode == 6 && player->mUnk560 == 14) {
                chr::ControlBase* control = player->mControl.get();
                if (control != 0 && control->VFunc19() != 0 && mUnk1904 != 0) {
                    mUnk1904 = 0;
                    bool hit = false;
                    for (int i = 0; i < 4; i++) {
                        if (mUnk1538[i].mUnk00 != 0) {
                            float radius = 0.7f * player->mSkill->mEffect.mRadius;
                            atn::ColliSegment segment;
                            atn::Vector3 start = mUnk1538[i].mUnk88->GetModel()->GetNodeMatrix("spine")->GetTranslation();
                            atn::Vector3 end = mModel.GetNodeMatrix("head")->GetTranslation();
                            atn::Vector3 position(player->mPosition);
                            start.y = 0.0f;
                            end.y = 0.0f;
                            position.y = 0.0f;
                            atn::Sphere sphere;
                            segment.mStart = start;
                            segment.mEnd = end;
                            sphere.mCenter = position;
                            sphere.mRadius = radius;
                            if (atn::IsOverlap(segment, sphere)) {
                                hit = true;
                            }
                        }
                    }
                    if (hit) {
                        mUnk18F0 = 0;
                        if (mUnk18EC != 0) {
                            mUnk18EC->fn_8015C6A0();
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
        if (!mUnk1908[i]->HasBufferedSkill(156, 0) && !mUnk1908[i]->HasBufferedSkill(160, 0)) {
            mUnk1908[i]->mStatus.mBaseParam.mHPRecovery -= mDamageRate;
        }
    }
    fn_8014C540();
    Update();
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
    SpecialEnemyBase::fn_805A507C(mPosition, GetFront(), 1000, 1.2f * mUnk5B0, PI);
    mUnk196C = atn::RotMatrix('y', mRotation.y);
    atn::Vector3 translation(mPosition);
    atn::Vector3 offset(0.0f, 24.0f, -2.0f);
    offset.Transform(mUnk196C);
    translation += offset;
    mUnk196C.SetTranslation(translation);
}

void Em202MothersSpider::Damaged(AttackInfo& info, int a) {
    if (fn_8021A888(info.mSkill) && info.mAttacker->mType == 3 && !fn_80277B84(info.mAttacker) &&
        info.mSkill->mAttributes[4] > 0.0f) {
        info.mUnk64.mAmount = 0;
        info.mUnk88 = info.mSkill->mHitEffectType;
        info.mUnk84 = 1;
        info.mUnk90 = 0;
        return;
    }
    if (!mStatus.fn_80267B30() && mActionMode != 17) {
        if (mActionMode != 6) {
            info.mUnk10 = atn::constant::VEC3_ZERO;
        }
        if (info.mSkill->mType != 1) {
            bool guard = false;
            float dot = (info.mUnk1C - mPosition).Dot(GetFront());
            if (dot > (float)cos(mGuardTheta / 2.0f)) {
                guard = true;
            }
            if (guard) {
                info.mUnk10 = atn::constant::VEC3_ZERO;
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
            info.mUnk10 = atn::constant::VEC3_ZERO;
        }
    }
    float squareLength = info.mUnk10.GetSquareLength();
    if (!(fabsf(squareLength) < FLT_EPSILON) && squareLength >= 25.0f) {
        info.mUnk10.Normalize();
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
            if (mUnk199C == 0 && mUnk19A4 > mSpitOutNum) {
                atn::Vector3 direction = GetFront();
                direction.Transform(atn::RotMatrix('y', PI));
                StartDamageReaction(direction, -1);
                mUnk199C = 1;
            }
        }
        if (info.mSkill->mType == 1) {
            atn::Vector3 direction = GetFront();
            direction.Transform(atn::RotMatrix('y', PI));
            StartDamageReaction(direction, -1);
            mUnk199C = 1;
        }
    }
    if (mActionMode == 18) {
        info.mUnk10 *= 0.0f;
    }
    if ((mStatus.mCondition & 0x20) == 0x20) {
        vfunc87();
        mUnk19C0.Stop(0, 0);
    }
}

int Em202MothersSpider::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& a,
                                          const atn::Vector3& b) const {
    if (fn_8021A888(skill) && attacker->mType == 3 && !fn_80277B84(attacker) && skill->mAttributes[4] > 0.0f) {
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
        for (PlayerTask* player = PlayerManager::instance_->GetCharaTop(); player != 0; player = player->GetNext()) {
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
        mPointMove.Update();
        atn::Vector3 move(mPointMove.mUnk58);
        distance = move.GetLength();
        if (distance > 0.0001f) {
            rotation = atn::GetRotationFromDirection(move.GetNormalize());
        }
        move = mUnk14D4->GetPosition() - mPosition;
        move.y = 0.0f;
        // The initial value is not used, but its constant stands at this place in .sdata2 (0x8088391C).
        float targetDistance = 1.0e16f;
        targetDistance = move.GetLength();
        move.Normalize();
        atn::DirectionToRotation(move);
        mRotation.y = move.y;
        if (mUnk14F8 != 0) {
            rate *= 2.5f;
        } else if (targetDistance < mStopDist) {
            rate = 0.0f;
        }
        fn_801426A4(distance, rotation, mMoveSpeed * rate);
    } else if (mCtrlMode == 6) {
        fn_8013A258();
    } else {
        fn_8013CB68(distance, rotation, mMoveSpeed * rate, 0);
    }
}

void Em202MothersSpider::vfunc62() {
    if (!mUnk1908.empty()) {
        if ((mUnk1908[0]->mStatus.mCondition & 0x20) == 0x20) {
            mUnk199C = 1;
        }
        if (mUnk199C != 0) {
            vfunc92();
            mUnk199C = 0;
            return;
        }
    }
    if (mUnk14D4 != 0 && mUnk14DC >= mWaitTime) {
        if (mUnk14E0 <= 0 && (mStatus.mCondition & 4) != 4 && mUnk1908.empty()) {
            vfunc86();
        } else if ((mUnk14D4->mPosition - mPosition).GetLengthXZ() <= mAttackDist) {
            if (mUnk14E4 % 5 == 0) {
                vfunc77();
            } else {
                vfunc78();
            }
        }
    }
}

void Em202MothersSpider::vfunc81() {
    ResetAction();
    mActionMode = 11;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 328, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 direction = mUnk18EC->mPosition - mPosition;
    direction.Normalize();
    mRotation = atn::GetRotationFromDirection(direction);
    mUnk18F0 = 0;
    atn::EffectManager::instance_->GroupClear(&mUnk1538[0], 103, 1);
    mUnk18EC->SetPosition(mPosition + direction * 45.0f);
    mUnk18EC->mRotation = atn::GetRotationFromDirection(direction);
    mUnk18EC->fn_8015C3A8(this);
    int id;
    if (mUnk18EC->mType == 0) {
        id = -1;
        if (!GameTask::instance_->GetLocalFlag(230)) {
            GameTask::instance_->SetLocalFlag(230, 1);
        } else {
            GameTask::instance_->SetLocalFlag(234, 1);
        }
    } else {
        id = mUnk18EC->mScriptID;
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
    ResetAction();
    mActionMode = 19;
    mUnk14F8 = 1;
    if (mSpitOutPoint != 0) {
        MoveToWarpPoint(mSpitOutPoint->mId, 2);
    } else {
        vfunc94();
    }
}

void Em202MothersSpider::vfunc93() {
    atn::Vector3 difference = mPosition - mSpitOutPoint->mPosition;
    difference.y = 0.0f;
    if (difference.GetSquareLength() < 100.0f) {
        mUnk14F8 = 0;
        vfunc94();
    } else {
        vfunc61();
    }
}

void Em202MothersSpider::vfunc94() {
    ResetAction();
    mActionMode = 20;
    SetControlMode(3);
    mRotation = atn::Vector3(0.0f, mSpitOutPoint->mRotationY, 0.0f);
    mUnk19A0 = 0;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
}

// Tells the scripts that the player (232) or a friend (233) was spat out; returns whether it is the first time. The caller
// does not use the result: it is inferred from the code of 0x8027C38C.
inline bool Em202MothersSpider::SetSpitOutFlag(const CharaTask* chara) {
    if (chara->mType == 0) {
        if (!GameTask::instance_->GetLocalFlag(232)) {
            GameTask::instance_->SetLocalFlag(232, 1);
            return true;
        }
    } else {
        if (!GameTask::instance_->GetLocalFlag(233)) {
            GameTask::instance_->SetLocalFlag(233, 1);
            return true;
        }
    }
    return false;
}

void Em202MothersSpider::vfunc95() {
    // The result of this loop is not used.
    PlayerTask* player = PlayerManager::instance_->GetCharaTop();
    while (player != 0) {
        player = player->GetNext();
    }
    switch (mUnk14D8) {
        case 0:
            if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                mUnk14D8++;
                atn::eff::nbEffGroup(this, 100);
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
                atn::Vector3 direction = GetFront();
                atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                position += direction * 10.0f;
                if (!mUnk1908.empty()) {
                    for (unsigned int i = 0; i < mUnk1908.size(); i++) {
                        mUnk1908[i]->mUnk12AA_02 = 0;
                        mUnk1908[i]->SetUnkF1C(0);
                        mUnk1908[i]->SetPosition(position);
                        mUnk1908[i]->mStatus.SetConditionChange(0x8000, 300, 0, 0, 0, 0, 1);
                        mUnk1908[i]->fn_8016EB48(0, 0, 0);
                        mUnk1908[i]->StartKnockdown(direction * 25.0f, -1, 0);
                        SetSpitOutFlag(mUnk1908[i]);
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

const gs::WarpPoint* Em202MothersSpider::vfunc90() {
    // Looks for the nearest point.
    atn::Vector3 center;
    fn_80278218(center);
    const gs::WarpPoint* nearest = 0;
    float minLength = 1.0e16f;
    for (unsigned int i = 0; i < mThreadPoint.size(); i++) {
        float squareLength = (center - mThreadPoint[i]->mPosition).GetSquareLength();
        if (minLength > squareLength) {
            minLength = squareLength;
            nearest = mThreadPoint[i];
        }
    }
    return nearest;
}

CharaTask* Em202MothersSpider::vfunc91() {
    CharaTask* target = mUnk14D4;
    for (PlayerTask* player = PlayerManager::instance_->GetCharaTop(); player != 0; player = player->GetNext()) {
        if (fn_8027851C(player)) {
            if (target == 0 || rand() % 100 < 70) {
                target = player;
            }
        }
    }
    return target;
}
