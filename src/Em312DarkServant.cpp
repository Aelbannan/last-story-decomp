#include "Em312DarkServant.h"

#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Em006DarkMaster.h"
#include "EnemyManager.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

extern "C" {
void fn_80128930(CharaPointMove* pointMove, const CharaTask* target, const atn::Vector3* position, int a);
void fn_801255C8(CharaPointMove* pointMove);
void fn_80126214(CharaPointMove* pointMove);
}

Em312DarkServant::Em312DarkServant(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14D4(0), mUnk14D8(1), mUnk14DC(0), mUnk14E0(0), mMoveRadius(50.0f),
      mAttackLength(40.0f), mBreathIntervalInit(900), mBreathInterval(1200), mAttackCountMax(3), mDamageCountMax(3) {
    // Both literals are followed by a second zero in the string pool (0x807490C7, 0x807490F3).
    char name[0x100];
    char path[0x100];
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s\0", name);
    } else {
        sprintf(path, "/database/chara/special/db_em312_00_00.csv\0");
    }
    mUnk14B4.VFunc01(path);
    mUnk1580.LoadRequest("/effect/ef_bs007a.efp");
    mUnk158C.LoadRequest("/effect/ef_bs027a.efp");

    mUnk14EC[0].mSkillId = 1250;
    mUnk14EC[0].mCoolTime = 240;
    mUnk14EC[1].mSkillId = 1251;
    mUnk14EC[1].mCoolTime = 120;
    mUnk14EC[2].mSkillId = 1252;
    mUnk14EC[2].mCoolTime = 0;
    mUnk14EC[3].mSkillId = 1253;
    mUnk14EC[3].mCoolTime = 0;

    mUnk152C[0].mUnk00 = 319;
    mUnk152C[0].mUnk04 = 54.0f;
    mUnk152C[0].mUnk08 = -1;
    mUnk152C[0].mUnk0C = 2;
    mUnk152C[1].mUnk00 = 322;
    mUnk152C[1].mUnk04 = 52.0f;
    mUnk152C[1].mUnk08 = -1;
    mUnk152C[1].mUnk0C = 1;
    mUnk152C[2].mUnk00 = 325;
    mUnk152C[2].mUnk04 = 15.0f;
    mUnk152C[2].mUnk08 = -1;
    mUnk152C[2].mUnk0C = 2;
    mUnk152C[3].mUnk00 = 330;
    mUnk152C[3].mUnk04 = 38.0f;
    mUnk152C[3].mUnk08 = -1;
    mUnk152C[3].mUnk0C = 2;
}

Em312DarkServant::~Em312DarkServant() {}

bool Em312DarkServant::Query() {
    if (fn_8013655C()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14B4.IsLoading()) {
        return false;
    }
    if (mUnk1580.IsLoading() || mUnk158C.IsLoading()) {
        return false;
    }
    unsigned int size = mUnk14B4.GetSize();
    fn_8030DEB0((const char*)mUnk14B4.GetBuffer(), size);
    mStatus.mUnk18 |= 0x100;
    mStatus.mUnk18 |= 0x10000;
    mStatus.mUnk18 |= 0x8;
    mStatus.mUnk18 |= 0x10;
    mStatus.mUnk18 |= 0x200;
    mStatus.mUnk18 |= 0x4000;
    mStatus.mUnk18 |= 0x8000;
    mStatus.mUnk18 |= 0x800000;
    mStatus.mUnk18 |= 0x2000000;
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    const char* master = strstr(mSetPoint->mUserData, "master=");
    if (master != 0) {
        EnemyManager* manager = EnemyManager::instance_;
        if (manager != 0) {
            EnemyTask* enemy = manager->FindByField58(atoi(master + 7));
            if (enemy->mUnk146C == 6) {
                mUnk14D4 = static_cast<Em006DarkMaster*>(enemy);
            }
        }
    }
    vfunc61();
    return true;
}

void Em312DarkServant::fn_8030DEB0(const char* text, unsigned int size) {
    atn::Csv csv(text, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "MoveRadius") == 0) {
            mMoveRadius = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "AttackLength") == 0) {
            mAttackLength = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "BreathIntervalInit") == 0) {
            mBreathIntervalInit = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "BreathInterval") == 0) {
            mBreathInterval = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackCountMax") == 0) {
            mAttackCountMax = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "DamageCountMax") == 0) {
            mDamageCountMax = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "VertSkillId") == 0) {
            mUnk14EC[0].mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "VertIntervalFrame") == 0) {
            mUnk14EC[0].mCoolTime = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "HorzSkillId") == 0) {
            mUnk14EC[1].mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "HorzIntervalFrame") == 0) {
            mUnk14EC[1].mCoolTime = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackAllSkillId") == 0) {
            mUnk14EC[2].mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "BreathSkillId") == 0) {
            mUnk14EC[3].mSkillId = atoi(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

void Em312DarkServant::LoopExecute() {
    if (!mUnk12A7_04 || !IsUnkD()) {
        vfunc63();
    }
    fn_8014C540();
    if ((mFlags & 1) != 1 && !mUnk12A4_02) {
        fn_80145334();
    }
}

void Em312DarkServant::Draw() {
    if (mUnk14D8 != 0) {
        fn_80149A30();
    }
}

int Em312DarkServant::vfunc65(AttackInfo& info) {
    switch (mActionMode) {
        case 9:
        case 10:
        case 11:
            info.mUnk10 *= 0.0f;
            break;
        case 12:
            if (mActionTimer >= 25) {
                info.mUnk10 *= 0.0f;
                break;
            }
            // fall through
        default:
            if (info.mUnk10.GetSquareLength() > 0.2f) {
                info.mUnk10.fn_800F7FF0();
                info.mUnk10 *= 0.2f;
            }
            break;
    }
    return mUnk14D8;
}

void Em312DarkServant::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        SetActionMode(2);
        return;
    }
    if (info.mUnk44 != 1) {
        mUnk14E0++;
    }
    if ((mStatus.mUnk0C & 0x4000) == 0x4000) {
        mUnk14E0 = mDamageCountMax;
    }
    if (fn_8030E490()) {
        fn_8030E4AC();
    } else if (mActionMode == 12 && mActionTimer < 25) {
        SetActionMode(6);
    }
}

bool Em312DarkServant::fn_8030E490() const { return mUnk14E0 >= mDamageCountMax; }

void Em312DarkServant::fn_8030E4AC() {
    mUnk14E0 = mDamageCountMax;
    if (mActionMode != 13) {
        SetActionMode(13);
        fn_80310084();
        if ((mStatus.mUnk0C & 0x4000) != 0x4000) {
            mStatus.SetCondition(0x4000, 0);
        }
    }
}

void Em312DarkServant::fn_8030E530() {
    mUnk14E0 = 0;
    if ((mStatus.mUnk0C & 0x4000) == 0x4000) {
        mStatus.fn_8012F440(0x4000, 0, 1, 0, 0, 0, 1);
    }
    if (mUnk14D8 != 0 && IsUnkJ()) {
        mUnk14A8_04 = 1;
        mUnk54C &= ~0x2000;
    }
}

void Em312DarkServant::fn_8030E5C8() {
    if (mUnk14DC != 0) {
        mUnk14DC = 0;
        if (mUnk14D4 != 0) {
            atn::static_vector<Em312DarkServant*, 8>& servants = mUnk14D4->GetServants();
            for (int i = 0; i < servants.size(); i++) {
                servants[i]->fn_8030E5C8();
            }
        }
    }
}

void Em312DarkServant::vfunc61() {
    SetControlMode(2);
    SetActionMode(6);
    mUnk156C = mBreathIntervalInit;
}

void Em312DarkServant::SetActionMode(int mode) {
    if (mUnk12A7_04) {
        return;
    }
    int prevMode = mActionMode;
    mActionState = 0;
    mActionTimer = 0;
    mUnk14C4 = 0;
    mUnk14C8 = 0;
    mUnk14CC_80 = 0;
    mUnk14CC_40 = 0;
    mUnk14CC_20 = 0;
    mUnk14CC_10 = 0;
    mUnk14CC_08 = 1;
    mUnk14D0 = 0;
    mActionMode = mode;
    switch (mode) {
        case 6:
            mUnk14CC_40 = 1;
            break;
        case 7:
            mUnk14CC_40 = 1;
            break;
        case 8:
            fn_80128930(&mAIData.mPointMove, mAIData.mTarget, &mPosition, 0);
            fn_801255C8(&mAIData.mPointMove);
            mUnk14CC_40 = 1;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
            fn_805A4F20(mUnk152C[mode - 9].mUnk00, 1.0f, 0.0f, 0, 1);
            mUnk14EC[mActionMode - 9].mUnk0C = mUnk14EC[mActionMode - 9].mCoolTime;
            if (mActionMode == 11) {
                fn_8030E5C8();
            } else {
                if (mActionMode == 12) {
                    mUnk156C = mBreathInterval;
                }
                if (mUnk14D8 != 0) {
                    mUnk14DC++;
                }
            }
            mUnk14CC_40 = 0;
            break;
        case 13:
            fn_805A4F20(481, 1.0f, 0.0f, 0, 1);
            mUnk14CC_40 = 0;
            if (mUnk14D8 != 0 && !IsUnkJ()) {
                mUnk14A8_04 = 0;
                mUnk54C |= 0x2000;
            }
            break;
        case 2:
            if ((mStatus.mUnk0C & 0x20) == 0x20 && prevMode != 2) {
                SetDead();
            }
            mUnk14CC_40 = 0;
            fn_80310084();
            break;
    }
    if (prevMode != 7 && mActionMode == 7) {
        mUnkFC0 = mAIData.mTarget;
    } else if (prevMode == 7 && mActionMode != 7) {
        mUnkFC0 = 0;
    }
}

void Em312DarkServant::vfunc63() {
    mActionTimer++;
    if (IsUnkD()) {
        for (int i = 0; i < 4; i++) {
            if (mUnk14EC[i].mUnk0C > 0) {
                mUnk14EC[i].mUnk0C--;
            }
        }
        if (mUnk14D8 != 0 && mUnk156C > 0) {
            mUnk156C--;
        }
        fn_8030F380();
        if (mUnk14D8 == 0 && atn::EffectManager::instance_->GroupCheck(this, 0) == 0) {
            fn_80232B7C(this, 0);
            float scale = 0.75f + (float)(rand() % 1001) / 1000.0f;
            atn::EffectManager::instance_->PlayEfp(
                mUnk1580, &mModel,
                atn::Vector3(0.0f, -(0.5f * mUnk5B4 * ((float)(rand() % 1001) / 1000.0f)), 0.0f), lbl_807C7030, scale);
        }
        if (mActionMode != 9 && mUnk14D8 == 0 && mUnk14D4 != 0) {
            mAIData.mPrevTarget = mAIData.mTarget = mUnk14D4->mAIData.mTarget;
        }
        if (mUnk14D4 != 0 && (mUnk14D4->mStatus.mUnk0C & 0x20) == 0x20) {
            SetActionMode(2);
        }
    }
    if (IsUnkD() && mActionMode != 6 && mActionMode != 11) {
        if (!vfunc60()) {
            SetActionMode(6);
        } else if (mAIData.mTarget != mAIData.mPrevTarget) {
            SetActionMode(6);
        }
    }
    switch (mActionMode) {
        case 6:
            if (mCtrlMode == 2 && vfunc60()) {
                if (mUnk14E0 >= mDamageCountMax) {
                    SetActionMode(13);
                } else if (mUnk14D4 != 0 &&
                           (mUnk14D4->mStatus.mUnkE8.mUnk84 > 0
                                ? mUnk14D4->mStatus.mHP / mUnk14D4->mStatus.mUnkE8.mUnk84
                                : 0.0f) < 0.5f) {
                    SetActionMode(7);
                } else {
                    SetActionMode(8);
                }
            }
            vfunc64();
            break;
        case 7: {
            if (mUnk14E0 >= mDamageCountMax) {
                SetActionMode(13);
                break;
            }
            atn::Vector3 difference = mAIData.mTarget->mPosition - mPosition;
            if (mUnk14CC_80 || mActionState == 0 || difference.GetSquareLength() < mAttackLength * mAttackLength) {
                if (mUnk156C <= 0 && (mStatus.mUnk0C & 4) != 4) {
                    SetActionMode(12);
                } else if (mUnk14DC >= mAttackCountMax && mUnk14D8 != 0) {
                    SetActionMode(11);
                } else if (fn_8030FEAC(mAttackLength) >= 2 && mUnk14EC[1].mUnk0C <= 0) {
                    SetActionMode(10);
                } else if (mUnk14EC[0].mUnk0C <= 0) {
                    SetActionMode(9);
                }
            }
            vfunc64();
            break;
        }
        case 8: {
            if (mUnk14E0 >= mDamageCountMax) {
                SetActionMode(13);
                break;
            }
            atn::Vector3 difference = mAIData.mTarget->mPosition - mPosition;
            if (mUnk14CC_80 || difference.GetSquareLength() < mAttackLength * mAttackLength) {
                if (mUnk156C <= 0 && (mStatus.mUnk0C & 4) != 4) {
                    SetActionMode(12);
                } else if (mUnk14DC >= mAttackCountMax && mUnk14D8 != 0) {
                    SetActionMode(11);
                } else if (fn_8030FEAC(mAttackLength) >= 2 && mUnk14EC[1].mUnk0C <= 0) {
                    SetActionMode(10);
                } else if (mUnk14EC[0].mUnk0C <= 0) {
                    SetActionMode(9);
                }
            } else if (mUnk14D4 != 0 &&
                       (mUnk14D4->mStatus.mUnkE8.mUnk84 > 0
                            ? mUnk14D4->mStatus.mHP / mUnk14D4->mStatus.mUnkE8.mUnk84
                            : 0.0f) < 0.5f) {
                atn::Vector3 toMaster = mUnk14D4->mPosition - mPosition;
                if (toMaster.GetSquareLength() > mMoveRadius * mMoveRadius) {
                    SetActionMode(7);
                }
            }
            vfunc64();
            break;
        }
        case 9:
        case 10:
        case 11:
        case 12:
            if (mUnk14CC_80) {
                SetActionMode(6);
            }
            vfunc64();
            break;
        case 13:
            if (mUnk14CC_80) {
                SetActionMode(6);
            }
            vfunc64();
            break;
        case 2:
            mColliCapsule.ClearFlags(1);
            mUnk12A4_02 = 1;
            fn_800EAECC();
            break;
        default:
            SetActionMode(6);
            break;
    }
}

// The servant is visible while the leader has bit 0x10 of +0x12A4 or it uses the attack of action mode 11.
void Em312DarkServant::fn_8030F380() {
    int visible = 0;
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player != 0) {
        visible = player->GetUnk12A4_10();
    }
    if (!visible && mUnk152C[2].mUnk00 == mModel.mMotionSets[0].mMotionNo && mModel.GetMotionFrame(0) >= 36.0f) {
        visible = 1;
    }
    if (visible && mUnk14D8 == 0) {
        mUnk14D8 = 1;
        if (mActionMode != 13) {
            mUnk14A8_04 = 1;
            mUnk54C &= ~0x2000;
        }
        fn_80232B7C(this, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk1580, &mModel, 1.0f);
        atn::SE::Play("SE_DG020_008", mPosition, 1.0f, 0, -1);
    } else if (!visible && mUnk14D8 != 0) {
        mUnk14D8 = 0;
        mUnk14A8_04 = 0;
        mUnk54C |= 0x2000;
        if (mActionMode == 11 && mModel.GetMotionFrame(0) < 36.0f) {
            SetActionMode(6);
        }
        fn_80310084();
    }
}

void Em312DarkServant::vfunc64() {
    float distance = 0.0f;
    float moveRate = 1.0f;
    atn::Vector3 rotation(mRotation);
    int isLockMove = 0;
    if (mCtrlMode == 2) {
        switch (mActionMode) {
            case 6:
                mUnk14CC_80 = 1;
                break;
            case 7: {
                // Stays between the master and the target.
                isLockMove = 1;
                float nearRadius = 0.8f * mMoveRadius;
                float farRadius = 1.2f * mMoveRadius;
                if (mActionState == 0) {
                    atn::Vector3 direction;
                    if (mAIData.mTarget != 0) {
                        direction = mAIData.mTarget->GetPosition() - mUnk14D4->GetPosition();
                    } else {
                        direction = mPosition - mUnk14D4->GetPosition();
                    }
                    float length = direction.fn_8000D3A4();
                    if (length > 0.0f) {
                        direction.fn_800F7FF0();
                    }
                    float radius = length / 2.0f;
                    if (radius > nearRadius) {
                        radius = nearRadius;
                    }
                    atn::Vector3 destination = mUnk14D4->GetPosition() + direction * radius;
                    destination.y = mPosition.y;
                    atn::Vector3 move = destination - mPosition;
                    distance = move.fn_8000D3A4();
                    if (distance > 0.0f) {
                        move.fn_800F7FF0();
                    }
                    if (distance < 0.1f) {
                        distance = 0.0f;
                        rotation = mRotation;
                    } else if (distance < 10.0f) {
                        distance = 0.0f;
                        rotation = atn::fn_80011034(move);
                    } else if (distance < 40.0f) {
                        rotation = atn::fn_80011034(move);
                    } else if (distance < 70.0f) {
                        rotation = atn::fn_80011034(move);
                        moveRate = 3.0f;
                    } else {
                        mActionState = 1;
                        fn_80128930(&mAIData.mPointMove, mUnk14D4, &mPosition, 0);
                        fn_801255C8(&mAIData.mPointMove);
                    }
                } else if (mActionState == 1) {
                    fn_80126214(&mAIData.mPointMove);
                    atn::Vector3 move(mAIData.mPointMove.GetUnk58());
                    if (move.GetSquareLength() > 0.0f) {
                        distance = move.fn_8000D3A4();
                        move.fn_800F7FF0();
                        rotation = atn::fn_80011034(move);
                    }
                    if (mAIData.mPointMove.GetUnk2C() ||
                        (mPosition - mAIData.mUnkF8).GetSquareLength() < farRadius * farRadius) {
                        mActionState = 0;
                    }
                    moveRate = 1.5f;
                }
                if (mUnk14D4 == 0 || !mUnk14D4->IsUnkD()) {
                    mActionState = -1;
                    mUnk14CC_80 = 1;
                }
                break;
            }
            case 8: {
                fn_80126214(&mAIData.mPointMove);
                atn::Vector3 move(mAIData.mPointMove.GetUnk58());
                distance = move.fn_8000D3A4();
                if (distance > 0.0001f) {
                    rotation = atn::fn_80011034(move.GetNormalize());
                }
                if (mAIData.mPointMove.GetUnk2C()) {
                    mUnk14CC_80 = 1;
                }
                break;
            }
            case 9:
            case 10:
            case 12:
                if (mAIData.mTarget != 0) {
                    float frame = mModel.GetMotionFrame(0);
                    const Unk14EC& attack = mUnk14EC[mActionMode - 9];
                    const Unk152C& motion = mUnk152C[mActionMode - 9];
                    atn::Vector3 direction = mAIData.mTarget->GetPosition() - mPosition;
                    if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                        direction.fn_800F7FF0();
                    }
                    if (motion.mUnk0C == 0 || mActionTimer < 15) {
                        rotation = atn::fn_80011034(direction);
                    }
                    if (mActionState == 0) {
                        if (motion.mUnk0C == 1) {
                            rotation = atn::fn_80011034(direction);
                        }
                        if (frame >= motion.mUnk04) {
                            int hitId = motion.mUnk08 >= 0 ? motion.mUnk08
                                                                    : BattleTask::GetInstance()->GetHitId();
                            const db::Skill* skill = db::GetSkill(attack.mSkillId);
                            BattleTask::GetInstance()->Attack(this, skill, hitId, 0.0f, 30, -1);
                            mActionState++;
                        }
                    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                        mUnk14CC_80 = 1;
                    }
                } else {
                    mUnk14CC_80 = 1;
                }
                break;
            case 11: {
                float frame = mModel.GetMotionFrame(0);
                const Unk14EC& attack = mUnk14EC[mActionMode - 9];
                const Unk152C& motion = mUnk152C[mActionMode - 9];
                atn::Vector3 direction;
                if (mAIData.mTarget != 0) {
                    // The game drops this difference and goes on with the unset vector (0x8030FAEC).
                    mAIData.mTarget->GetPosition() - mPosition;
                    if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
                        direction.fn_800F7FF0();
                    }
                } else {
                    direction = fn_8014052C();
                }
                if (motion.mUnk0C == 0 || mActionTimer < 15) {
                    rotation = atn::fn_80011034(direction);
                }
                if (mActionState == 0) {
                    if (motion.mUnk0C == 1) {
                        rotation = atn::fn_80011034(direction);
                    }
                    if (frame >= mModel.GetMotionEndFrame(0)) {
                        mActionState++;
                        mModel.SetMotion(0, 326, 0.0f, 1, 0, 0.1f, 1);
                        fn_8030FFF0();
                    }
                } else if (mActionState == 1) {
                    if (motion.mUnk0C == 1) {
                        rotation = atn::fn_80011034(direction);
                    }
                    mUnk14D0++;
                    if (mUnk14D0 >= 60) {
                        mActionState++;
                        mModel.SetMotion(0, 327, 0.0f, 0, 0, 0.1f, 1);
                        fn_80310084();
                    }
                } else if (mActionState == 2) {
                    if (motion.mUnk0C == 1) {
                        rotation = atn::fn_80011034(direction);
                    }
                    if (frame >= motion.mUnk04) {
                        int hitId = motion.mUnk08 >= 0 ? motion.mUnk08
                                                                : BattleTask::GetInstance()->GetHitId();
                        const db::Skill* skill = db::GetSkill(attack.mSkillId);
                        BattleTask::GetInstance()->Attack(this, skill, hitId, 0.0f, 30, -1);
                        mActionState++;
                    }
                } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mUnk14CC_80 = 1;
                }
                break;
            }
            case 13: {
                float frame = mModel.GetMotionFrame(0);
                if (mActionState == 0) {
                    if (frame >= mModel.GetMotionEndFrame(0)) {
                        mActionState++;
                        mModel.SetMotion(0, 482, 0.0f, 1, 0, 0.1f, 1);
                    }
                } else if (mActionState == 1) {
                    if (!fn_8030E490()) {
                        mActionState++;
                        mModel.SetMotion(0, 483, 0.0f, 0, 1, 0.1f, 1);
                    }
                } else if (frame >= mModel.GetMotionEndFrame(0)) {
                    mActionState++;
                    mUnk14CC_80 = 1;
                }
                break;
            }
        }
    } else {
        fn_805A4258();
        return;
    }
    if (isLockMove && GetUnkFC0() != 0) {
        fn_80140588(distance, rotation, mMoveSpeed * moveRate);
    } else {
        fn_8013CB68(distance, rotation, mMoveSpeed * moveRate, 0);
    }
}

int Em312DarkServant::fn_8030FEAC(float radius) {
    int count = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (!fn_8016F3D0(player, 1)) {
            atn::Vector3 difference = player->mPosition - mPosition;
            if (difference.GetSquareLength() < radius * radius) {
                count++;
            }
        }
    }
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (!fn_8016F3D0(enemy, 1)) {
            atn::Vector3 difference = enemy->mPosition - mPosition;
            if (difference.GetSquareLength() < radius * radius) {
                count++;
            }
        }
    }
    return count;
}

void Em312DarkServant::fn_8030FFF0() {
    fn_80232B7C(this, 1);
    atn::EffectManager::instance_->PlayEfp(mUnk158C, &mModel, 1.0f);
}

void Em312DarkServant::fn_80310084() { atn::EffectManager::instance_->GroupClear(this, 1, 1); }

void Em312DarkServant::SetMindows(atn::MindowsFolder* folder) {
    char name[0x100];
    sprintf(name, "Em312 DarkServant[%d]\0", mUnk58);
    atn::MindowsFolder* root = mMindowsFolder.CreateFolder(folder, name);
    fn_805A5224(root);
    root->AddFloat("MoveRadius", &mMoveRadius, 0.0f, 9999.0f, 1.0f, 0, 0);
    root->AddFloat("AttackLength", &mAttackLength, 0.0f, 9999.0f, 1.0f, 0, 0);
    root->AddInt("BreathIntervalInit", &mBreathIntervalInit, 0, 9999, 1, 0, 0);
    root->AddInt("BreathInterval", &mBreathInterval, 0, 9999, 1, 0, 0);
    root->AddInt("AttackCountMax", &mAttackCountMax, 0, 9999, 1, 0, 0);
    root->AddInt("DamageCountMax", &mDamageCountMax, 0, 9999, 1, 0, 0);
    atn::MindowsFolder* attack = root->AddFolder("VertAttack");
    attack->AddInt("SkillId", &mUnk14EC[0].mSkillId, 0, 99999, 1, 0, 0);
    attack->AddInt("CoolTime", &mUnk14EC[0].mCoolTime, 0, 99999, 1, 0, 0);
    attack = root->AddFolder("HorzAttack");
    attack->AddInt("SkillId", &mUnk14EC[1].mSkillId, 0, 99999, 1, 0, 0);
    attack->AddInt("CoolTime", &mUnk14EC[1].mCoolTime, 0, 99999, 1, 0, 0);
    attack = root->AddFolder("AllAttack");
    attack->AddInt("SkillId", &mUnk14EC[2].mSkillId, 0, 99999, 1, 0, 0);
    attack = root->AddFolder("BreathAttack");
    attack->AddInt("SkillId", &mUnk14EC[3].mSkillId, 0, 99999, 1, 0, 0);
}
