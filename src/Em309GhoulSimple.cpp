#include "Em309GhoulSimple.h"

#include <boost/bind.hpp>
#include <float.h>
#include <macros.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "EnemyManager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlStickByQuark.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

extern "C" {
void fn_80128930(CharaPointMove* pointMove, const CharaTask* target, const atn::Vector3* position, int a);
void fn_801255C8(CharaPointMove* pointMove);
void fn_80126214(CharaPointMove* pointMove);
void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float speed, float a);
// Moves a sphere through the collision objects; the entry gets the position where it stops.
int fn_8004D388(atn::ColliList* list, atn::ColliEntry* result, const atn::Vector3* start, const atn::Vector3* move,
                float radius, unsigned int mask, const atn::ColliBase* ignore, int flag);
}

Em309GhoulSimple::Em309GhoulSimple(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14D8(0.0f, 0.0f, 0.0f), mAttackDistance(40.0f), mWaitFrame(90),
      mSometimeAttackLong(10), mUnk153C(3.0f), mUnk1540(0.0f, 0.0f, 0.0f), mUnk154C(0.0f, 0.0f, 0.0f), mUnk1570(0),
      mUnk15B8(-1.0f), mUnk1648(0), mUnk164C(0), mUnk1654(0) {
    // Both literals are followed by a second zero in the string pool (0x80748DDB, 0x80748E07).
    char name[0x100];
    char path[0x100];
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s\0", name);
    } else {
        sprintf(path, "/database/chara/special/db_em309_01_00.csv\0");
    }
    mUnk14B4.VFunc01(path);
    mUnk152C.LoadRequest("/effect/ef_sk030b.efp");
    mUnk15BC = "/effect/ef_sk036e.efp";

    mAttackNormal.mSkillId = 1610;
    mAttackNormal.mCoolTime = 90;
    mUnk14F8.mSkillId = 1611;
    mUnk14F8.mCoolTime = 150;
    mAttackLong.mSkillId = 1612;
    mAttackLong.mCoolTime = 120;
    mAttackLong.mChargeTime = 30;
    mAttackRolling.mSkillId = 1613;
    mAttackRolling.mCoolTime = 0;
    mUnk12A5_40 = 1;
}

bool Em309GhoulSimple::Query() {
    if (mUnk164C == 0) {
        if (mUnk14B4.IsLoading()) {
            return false;
        }
        unsigned int size = mUnk14B4.GetSize();
        fn_80306078((const char*)mUnk14B4.GetBuffer(), size);
        if (mUnk15B8 > 0.0f && mUnk1574.size() != 0) {
            mUnk163C.LoadRequest(mUnk15BC.c_str());
        }
        mUnk164C++;
    } else {
        if (fn_8013655C()) {
            return false;
        }
        if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
            return false;
        }
        if (mUnk152C.IsLoading()) {
            return false;
        }
        if (mUnk163C.IsLoading()) {
            return false;
        }
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        if (mUnk15B8 > 0.0f && mUnk1574.size() != 0) {
            mUnk1648 = 1;
        }
        mStatus.mUnk18 |= 0x40;
        mStatus.mUnk18 |= 0x80;
        mStatus.mUnk18 |= 0x100;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x1;
        mStatus.mUnk18 |= 0x10;
        mStatus.mUnk18 |= 0x4000;
        mStatus.mUnk18 |= 0x1000000;
        mStatus.mUnk18 |= 0x2000000;
        mStatus.mUnk18 |= 0x4;
        mStatus.mUnk18 |= 0x8000;
        vfunc61();
        return true;
    }
    return false;
}

void Em309GhoulSimple::fn_80306078(const char* text, unsigned int size) {
    atn::Csv csv(text, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "AttackNormalSkillId") == 0) {
            mAttackNormal.mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackNormalCoolTime") == 0) {
            mAttackNormal.mCoolTime = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackLongSkillId") == 0) {
            mAttackLong.mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackLongChargeTime") == 0) {
            mAttackLong.mChargeTime = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackLonglCoolTime") == 0) {
            mAttackLong.mCoolTime = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackRollingSkillId") == 0) {
            mAttackRolling.mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackDistance") == 0) {
            mAttackDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "WaitFrame") == 0) {
            mWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "SometimeAttackLong") == 0) {
            mSometimeAttackLong = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "HeadAttackStartFlag") == 0) {
            fn_805A4984(mUnk1558, csv);
        } else if (strcmp(cell, "HeadAttackNotifyFlag") == 0) {
            fn_805A4984(mUnk1560, csv);
        } else if (strcmp(cell, "SummonHp") == 0) {
            mUnk15B8 = atn::atof(csv.GetNextCell()) / 100.0f;
        } else if (strcmp(cell, "SummonEnemy") == 0) {
            for (;;) {
                int id = atoi(csv.GetNextCell());
                if (id == 0) {
                    break;
                }
                Unk1578 enemy;
                enemy.mUnk00 = id;
                mUnk1574.push_back(enemy);
            }
        } else if (strcmp(cell, "SummonWarpPoint") == 0) {
            for (int i = 0; i < mUnk1574.size(); i++) {
                Unk1578& enemy = mUnk1574[i];
                enemy.mUnk04 = atoi(csv.GetNextCell());
            }
        } else if (strcmp(cell, "SummonNotifyFlag") == 0) {
            fn_805A4984(mUnk1568, csv);
        } else if (strcmp(cell, "SummonEfp") == 0) {
            mUnk15BC = csv.GetNextCell();
        } else if (strcmp(cell, "Speed") == 0) {
            mUnk153C = atn::atof(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

void Em309GhoulSimple::LoopExecute() {
    if (!mUnk12A7_04 || !IsUnkD()) {
        vfunc63();
    }
    if (mAttackNormal.mUnk0C > 0) {
        mAttackNormal.mUnk0C--;
    }
    if (mUnk14F8.mUnk0C > 0) {
        mUnk14F8.mUnk0C--;
    }
    if (mAttackLong.mUnk0C > 0) {
        mAttackLong.mUnk0C--;
    }
    if (mAttackRolling.mUnk0C > 0) {
        mAttackRolling.mUnk0C--;
    }
    fn_8014C540();
    atn::Vector3 position(mPosition);
    atn::Vector3 rotation(mRotation);
    if (mActionMode == 12) {
        if (mActionState == 0) {
            mPosition.y += mUnk5B0 * (mModel.GetMotionFrame(0) / mModel.GetMotionEndFrame(0));
        } else {
            mPosition.y += mUnk5B0;
            mUnk154C.x += -(float)M_PI / 6.0f;
            mRotation.x = mUnk154C.x;
        }
    }
    if ((mFlags & 1) != 1 && !mUnk12A4_02) {
        fn_80145334();
    }
    if (mActionMode == 12) {
        mPosition = position;
        mRotation = rotation;
    }
    if (mUnk1570 != 0) {
        BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(this);
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            int index = hate->fn_80108378(player);
            hate->mUnk128[index] = player->mType == 0 ? 1.0f : 0.3f;
        }
    }
}

void Em309GhoulSimple::Draw() {
    fn_80149A30();
}

int Em309GhoulSimple::vfunc65(AttackInfo& info) {
    if (mUnk14CC_20) {
        return 0;
    }
    if (mActionMode == 13) {
        if (info.mSkill != 0 && info.mSkill->mId == 1624) {
            info.mUnk10 *= 0.0f;
            info.mUnk0C |= 0x80;
            return 1;
        }
        return 0;
    }
    info.mUnk10 *= 0.0f;
    if (!mStatus.fn_80267B30()) {
        info.mUnk0C |= 8;
    }
    return 1;
}

void Em309GhoulSimple::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        SetActionMode(2);
        return;
    }
    if (info.mSkill != 0 && info.mSkill->mId == 203) {
        atn::Vector3 direction(info.mUnk10);
        direction.y = 0.0f;
        if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
            direction.fn_800F7FF0();
            mRotation = atn::fn_80011034(direction);
            mRotation.y += (float)M_PI;
        }
        vfunc61();
        SetActionMode(12);
    }
    if (mActionMode == 13 && info.mSkill != 0 && info.mSkill->mId == 1624) {
        fn_805A4A20(mUnk1560, 1);
        mUnk1570 = 1;
    }
}

void Em309GhoulSimple::vfunc61() {
    SetControlMode(2);
    SetActionMode(6);
}

void Em309GhoulSimple::SetActionMode(int mode) {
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
            mUnk14D4 = mAIData.mTarget;
            fn_80128930(&mAIData.mPointMove, mUnk14D4, &mPosition, 0);
            mAIData.mPointMove.mUnk28 = 0.9f * mAttackDistance;
            fn_801255C8(&mAIData.mPointMove);
            mUnk14CC_40 = 1;
            break;
        case 9:
        case 10:
        case 11:
            mUnk14D4 = mAIData.mTarget;
            if (mUnk14D4 != 0) {
                mUnk14D8 = mUnk14D4->mPosition - mPosition;
                mUnk14D8.y = 0.0f;
                if (!(atn::fn_80011220(mUnk14D8.GetSquareLength()) < FLT_EPSILON)) {
                    mUnk14D8.fn_800F7FF0();
                }
            } else {
                mUnk14D8.Set(0.0f, 0.0f, 1.0f);
                mUnk14D8.fn_80011410(atn::RotMatrix('y', mRotation.y));
            }
            if (mActionMode == 9) {
                fn_805A4F20(320, 1.0f, 0.0f, 0, 1);
            } else if (mActionMode == 10) {
                fn_805A4F20(323, 1.0f, 0.0f, 0, 1);
            } else {
                fn_805A4F20(325, 1.0f, 0.0f, 0, 1);
            }
            mUnk14C8 = BattleTask::instance_->GetHitId();
            mUnk14CC_10 = 1;
            break;
        case 12:
            mUnk1540 = -fn_8014052C();
            mUnk154C.Set(0.0f, 0.0f, 0.0f);
            fn_805A4F20(330, 1.0f, 0.0f, 0, 1);
            mUnk14C8 = BattleTask::instance_->GetHitId();
            mUnk14CC_10 = 1;
            break;
        case 13:
            fn_805A4F20(61, 1.0f, 0.0f, 0, 1);
            mUnk14CC_10 = 1;
            break;
        case 14:
            fn_805A4F20(336, 1.0f, 0.0f, 0, 1);
            mUnk14CC_10 = 1;
            break;
        case 2:
            if ((mStatus.mUnk0C & 0x20) == 0x20 && prevMode != 2) {
                SetDead();
            }
            fn_805A4F20(46, 1.0f, 0.0f, 0, 1);
            break;
    }
}

void Em309GhoulSimple::vfunc63() {
    mActionTimer++;
    if (IsUnkD() && (mActionMode == 7 || mActionMode == 8)) {
        if (!vfunc60()) {
            SetActionMode(6);
        } else if (mUnk1648 != 0 &&
                   (mStatus.mUnkE8.mUnk84 > 0 ? mStatus.mHP / mStatus.mUnkE8.mUnk84 : 0.0f) <= mUnk15B8) {
            SetActionMode(14);
        }
    }
    switch (mActionMode) {
        case 6:
            if (vfunc60()) {
                SetActionMode(8);
            }
            vfunc64();
            break;
        case 7:
            if (mUnk14CC_80) {
                if (mSometimeAttackLong > rand() % 100 && mAttackLong.mUnk0C <= 0) {
                    SetActionMode(11);
                } else {
                    SetActionMode(8);
                }
            }
            vfunc64();
            break;
        case 8:
            if (mAIData.mTarget != mUnk14D4) {
                if (mSometimeAttackLong > rand() % 100 && mAttackLong.mUnk0C <= 0) {
                    SetActionMode(11);
                } else {
                    SetActionMode(8);
                }
            } else {
                int ctrlMode = mUnk14D4->mCtrlMode;
                int programMode = mUnk14D4->mUnk560;
                fn_805A45FC(50.0f, 360.0f, 0.0f);  // the result is not used
                if (mActionTimer % 10 == 0 && mAttackLong.mUnk0C <= 0 && ctrlMode == 6 &&
                    (programMode == 29 || programMode == 13)) {
                    SetActionMode(11);
                } else if (mUnk14CC_80) {
                    atn::Vector3 difference = mUnk14D4->mPosition - mPosition;
                    if (difference.GetSquareLength() < mAttackDistance * mAttackDistance) {
                        if (mAttackNormal.mUnk0C <= 0) {
                            SetActionMode(9);
                        }
                    } else {
                        SetActionMode(8);
                    }
                }
            }
            vfunc64();
            break;
        case 9:
        case 10:
        case 11:
        case 13:
            if (mUnk14CC_80) {
                SetActionMode(7);
            }
            vfunc64();
            break;
        case 12:
            if (mUnk14CC_80) {
                SetActionMode(7);
            }
            vfunc64();
            break;
        case 14:
            if (mUnk14CC_80) {
                SetActionMode(7);
            }
            vfunc64();
            break;
        case 2:
            fn_805A40BC();
            break;
        default:
            SetActionMode(6);
            break;
    }
}

void Em309GhoulSimple::vfunc64() {
    float distance = 0.0f;
    float moveRate = !mStatus.IsUnkA() ? mUnk153C : 0.8f;
    atn::Vector3 rotation(mRotation);
    int isLockMove = 0;
    if (mCtrlMode == 2) {
        if (mActionMode != 11 && mActionMode != 12 && mActionMode != 13 && mActionMode != 2) {
            mModel.SetMotionSpeed(0, !mStatus.IsUnkA() ? 2.0f : 0.6f);
        } else {
            mModel.SetMotionSpeed(0, 1.0f);
        }
        switch (mActionMode) {
            case 7:
                if (mActionTimer > (!mStatus.IsUnkA() ? mWaitFrame / 8 : mWaitFrame)) {
                    mUnk14CC_80 = 1;
                }
                break;
            case 8: {
                fn_80126214(&mAIData.mPointMove);
                if (mAIData.mPointMove.GetUnk2C()) {
                    mUnk14CC_80 = 1;
                }
                atn::Vector3 move(mAIData.mPointMove.GetUnk58());
                distance = move.GetSquareLength();
                if (distance > 0.0001f) {
                    rotation = atn::fn_80011034(move.GetNormalize());
                } else {
                    rotation = mRotation;
                }
                break;
            }
            case 9:
            case 10: {
                rotation = atn::fn_80011034(mUnk14D8);
                float frame = mModel.GetMotionFrame(0);
                if (mActionState == 0) {
                    if (mActionMode == 9 && frame >= 36.0f) {
                        BattleTask::instance_->Attack(this, db::GetSkill(mAttackNormal.mSkillId), mUnk14C8, 0.0f, 30, -1);
                        mActionState++;
                    } else if (mActionMode == 10 && frame >= 40.0f) {
                        BattleTask::instance_->Attack(this, db::GetSkill(mUnk14F8.mSkillId), mUnk14C8, 0.0f, 30, -1);
                        mActionState++;
                    }
                } else if (frame >= mModel.GetMotionEndFrame(0)) {
                    mUnk14CC_80 = 1;
                }
                break;
            }
            case 11: {
                rotation = atn::fn_80011034(mUnk14D8);
                float frame = mModel.GetMotionFrame(0);
                if (mActionState == 0) {
                    if (frame >= mModel.GetMotionEndFrame(0)) {
                        mModel.SetMotion(0, 326, 0.0f, 1, 0, 0.1f, 1);
                        mActionTimer = 0;
                        mActionState++;
                    }
                } else if (mActionState == 1) {
                    if (mActionTimer > 30) {
                        mModel.SetMotion(0, 327, 0.0f, 0, 0, 0.1f, 1);
                        fn_80232B7C((const atn::Task*)&mUnk152C, 0);  // the key is only compared, any address works
                        atn::EffectManager::instance_->PlayEfp(mUnk152C, &mModel, 1.0f);
                        mActionState++;
                    }
                } else if (mActionState == 2) {
                    if (frame >= 40.0f) {
                        mActionState++;
                    }
                } else {
                    // Three rows of explosions that grow with the motion.
                    if (mActionTimer % 2 == 0) {
                        float rate = MIN(MAX((frame - 40.0f) / 28.0f, 0.0f), 1.0f);
                        float length = 330.0f * rate;
                        atn::Vector3 position(mPosition);
                        const atn::Matrix3x4* left = mModel.GetNodeMatrix("lefthand");
                        const atn::Matrix3x4* right = mModel.GetNodeMatrix("righthand");
                        if (left != 0 && right != 0) {
                            position = (left->GetTranslation() + right->GetTranslation()) * 0.5f;
                        }
                        atn::Vector3 offset = mUnk14D8 * length;
                        const db::Skill* skill = db::GetSkill(mAttackLong.mSkillId);
                        for (int i = 0; i < 5; i++) {
                            atn::Vector3 target = position + offset;
                            position.y += 2.0f * (i * skill->mUnk58);
                            BattleTask::instance_->Explode(this, skill, mUnk14C8, target, mRotation, 0.0f, 0, 30, -1,
                                                           -1, 1.0f);
                        }
                        offset.fn_80011410(atn::RotMatrix('y', -(float)M_PI / 12.0f));
                        for (int i = 0; i < 5; i++) {
                            atn::Vector3 target = position + offset;
                            position.y += 2.0f * (i * skill->mUnk58);
                            BattleTask::instance_->Explode(this, skill, mUnk14C8, target, mRotation, 0.0f, 0, 30, -1,
                                                           -1, 1.0f);
                        }
                        offset.fn_80011410(atn::RotMatrix('y', (float)M_PI / 6.0f));
                        for (int i = 0; i < 5; i++) {
                            atn::Vector3 target = position + offset;
                            position.y += 2.0f * (i * skill->mUnk58);
                            BattleTask::instance_->Explode(this, skill, mUnk14C8, target, mRotation, 0.0f, 0, 30, -1,
                                                           -1, 1.0f);
                        }
                    }
                    if (frame >= mModel.GetMotionEndFrame(0)) {
                        mUnk14CC_80 = 1;
                    }
                }
                break;
            }
            case 12: {
                // Rolls and bounces off the walls.
                rotation = atn::fn_80011034(mUnk1540);
                float frame = mModel.GetMotionFrame(0);
                if (mActionState == 0) {
                    if (frame >= mModel.GetMotionEndFrame(0)) {
                        mModel.SetMotion(0, 331, 0.0f, 1, 0, 0.1f, 1);
                        mActionState++;
                    }
                } else if (mActionTimer > 300) {
                    mUnk14CC_80 = 1;
                } else {
                    atn::Sphere sphere = fn_80176548(mPosition);
                    atn::ColliEntry entry;
                    float speed = 10.0f;
                    atn::Vector3 move(mUnk1540.x * speed, -5.0f, mUnk1540.z * speed);
                    if (fn_8004D388(lbl_8087EE98, &entry, &sphere.mCenter, &move, sphere.mRadius, 0x80020000, 0, 0)) {
                        mPosition = entry.mPosition;
                        if ((entry.mUnk3C & 0x20) == 0x20) {
                            atn::SE::Play("SE_EM309_016", entry.mPosition, 1.0f, 0, -1);
                            atn::Vector3 direction;
                            atn::Vector3 end = sphere.mCenter + mUnk1540 * 50.0f;
                            atn::ColliEntry wall;
                            if (fn_8004ED34(lbl_8087EE98, &wall, &sphere.mCenter, &end, 0x80000000, 0, 0)) {
                                direction = mUnk1540;
                                direction.y = 0.0f;
                                direction.fn_80011410(atn::RotMatrix(wall.mUnk28, (float)M_PI));
                                direction = -direction;
                                direction.fn_800F7FF0();
                            } else {
                                atn::Vector3 next = sphere.mCenter + mUnk1540;
                                direction = entry.mPosition - next;
                                direction.y = 0.0f;
                                direction.fn_800F7FF0();
                            }
                            mUnk1540 = direction;
                        }
                    } else {
                        mPosition = entry.mPosition;
                    }
                    float angle = atn::NormalizeAngle(atn::fn_80011034(-mUnk1540).y - mRotation.y);
                    angle *= 0.6f;
                    mRotation.y += angle;
                    mPosition.y -= sphere.mRadius;
                }
                if (mActionState == 1 && mActionTimer % 6 == 0) {
                    BattleTask* battle = BattleTask::instance_;
                    battle->Explode(this, db::GetSkill(mAttackRolling.mSkillId), mUnk14C8, mPosition, mRotation, 0.0f, 0,
                                    30, -1, -1, 1.0f);
                }
                return;
            }
            case 13: {
                // Turns to the character of the wall slash.
                float frame = mModel.GetMotionFrame(0);
                if (frame <= 25.0f) {
                    float angle = atn::NormalizeAngle(mUnk154C.y - mRotation.y);
                    angle *= 0.6f;
                    mRotation.y += angle;
                } else {
                    mRotation.y = mUnk154C.y;
                    if (frame >= mModel.GetMotionEndFrame(0)) {
                        mUnk14CC_80 = 1;
                    }
                }
                return;
            }
            case 14: {
                float frame = mModel.GetMotionFrame(0);
                if (mActionState == 0) {
                    if (frame >= 40.0f) {
                        for (int i = 0; i < mUnk1574.size(); i++) {
                            const Unk1578& summon = mUnk1574[i];
                            EnemyTask* enemy = EnemyManager::instance_ != 0
                                                   ? EnemyManager::instance_->FindByField58(summon.mUnk00)
                                                   : 0;
                            GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->mUnk10D8 : 0;
                            const GameScene::Point* point = scene != 0 ? scene->FindPoint(summon.mUnk04) : 0;
                            if (enemy != 0 && point != 0) {
                                atn::Vector3 position(point->mPosition);
                                atn::Vector3 direction;
                                atn::Matrix3x4 matrix = atn::RotMatrix('y', point->mRotationY);
                                direction = atn::Vector3(0.0f, 0.0f, 1.0f);
                                direction.fn_80011410(matrix);
                                enemy->fn_80176ACC();
                                enemy->SetTaskPause(0);
                                enemy->mActionMode = 0;
                                enemy->mStatus.fn_8012D8B8();
                                enemy->fn_8015495C(0, 1, 1, 1);
                                enemy->mAIData.mUnkC0 = 1;
                                enemy->mUnk54C &= ~0x2000;
                                enemy->StartAppear(position, direction);
                                fn_80232B7C((const atn::Task*)&summon, i);  // the key is only compared, any address works
                                atn::EffectManager::instance_->PlayEfp(mUnk163C, &enemy->mModel, 1.0f);
                            }
                        }
                        fn_805A4A20(mUnk1568, 1);
                        mActionState++;
                    }
                } else if (frame >= mModel.GetMotionEndFrame(0)) {
                    mUnk1648 = 0;
                    mUnk14CC_80 = 1;
                }
                break;
            }
        }
    } else {
        fn_805A4258();
        return;
    }
    if (isLockMove) {
        fn_801426A4(this, rotation, distance, moveRate);
    } else {
        fn_8013CB68(distance, rotation, mMoveSpeed * moveRate, 0);
    }
}

void Em309GhoulSimple::UpdateCollision() {
    mUnk620 = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 start(mUnk614);
    atn::Vector3 end;
    int spine = mModel.GetNodeNoByName("spine1", 0);
    if (spine > -1) {
        end = mModel.mUnk008.mNodeMtx[spine].GetTranslation();
    } else {
        end = start;
        end.y += mUnk5B4 - 2.0f * mUnk620;
    }
    mColliCapsule.Set(start, end, mUnk620);
}

void Em309GhoulSimple::InitDamageSphere() {
    DamageSphere sphere;
    mDamageSpheres.clear();
    sphere.mRadius = mUnk5B0;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mPosition.y += sphere.mRadius;
    mDamageSpheres.push_back(sphere);
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em309GhoulSimple::UpdateDamageSphere() {
    if (mDamageSpheres.size() < 2) {
        return;
    }
    mDamageSpheres[0].mRadius = mColliCapsule.mShape.mRadius;
    mDamageSpheres[0].mPosition = mColliCapsule.mShape.mStart;
    mDamageSpheres[1].mRadius = 0.5f * mColliCapsule.mShape.mRadius;
    mDamageSpheres[1].mPosition = mColliCapsule.mShape.mEnd;
    mDamageSpheres[1].mPosition.y += 0.5f * mColliCapsule.mShape.mRadius;
}

atn::Vector3 Em309GhoulSimple::GetTargetPosition(int a) const {
    atn::Vector3 position(mPosition);
    if (a == 0) {
        position = mPosition;
    } else if (fn_805A49E8(mUnk1558) > 0 && mDamageSpheres.size() >= 2) {
        position = mDamageSpheres[1].mPosition;
    } else {
        position = mPosition;
    }
    return position;
}

bool Em309GhoulSimple::GetWallSlashTarget(atn::Vector3& target) const {
    if (mCtrlMode != 2 || mActionMode == 12 || mDamageSpheres.size() < 2) {
        return false;
    }
    float radius = mColliCapsule.GetRadius();
    target = mDamageSpheres[1].mPosition + fn_8014052C() * radius * 0.8f;
    return true;
}

boost::function<void()> Em309GhoulSimple::GetSpecialWallSlashFunc(CharaTask* chara) {
    vfunc61();
    SetActionMode(13);
    mUnk154C = chara->mPosition - mPosition;
    mUnk154C.y = 0.0f;
    atn::DirectionToRotation(mUnk154C);
    atn::Vector3 target;
    GetWallSlashTarget(target);
    const db::Skill* skill = db::GetSkill(1624);
    chara->mPrevSkill = chara->mSkill;
    chara->mSkill = skill;
    return boost::bind(&CharaTask::SetProgramControl, chara,
                       new (MEMORY_TAG_0, "", "", 0) chr::ControlThrustForGhoul(chara, this, "neck"));
}

void Em309GhoulSimple::SetMindows(atn::MindowsFolder* folder) {
    char name[0x100];
    sprintf(name, "Em309 GhoulLight[%d]\0", mUnk58);
    atn::MindowsFolder* root = mUnk1650.CreateFolder(folder, name);
    fn_805A5224(root);
    atn::MindowsFolder* attack = root->AddFolder("AttackNormal");
    attack->AddInt("SkillID", &mAttackNormal.mSkillId, 0, 999999, 1, 0, 0);
    attack->AddInt("CoolTime", &mAttackNormal.mCoolTime, 0, 999999, 1, 0, 0);
    attack = root->AddFolder("AttackLong");
    attack->AddInt("SkillID", &mAttackNormal.mSkillId, 0, 999999, 1, 0, 0);
    attack->AddInt("ChargeTime", &mAttackNormal.mChargeTime, 0, 999999, 1, 0, 0);
    attack->AddInt("CoolTime", &mAttackNormal.mCoolTime, 0, 999999, 1, 0, 0);
    attack = root->AddFolder("AttackRolling");
    attack->AddInt("SkillID", &mAttackNormal.mSkillId, 0, 999999, 1, 0, 0);
    root->AddFloat("AttackDistance", &mAttackDistance, 0.0f, 9999.0f, 1.0f, 0, 0);
    root->AddInt("WaitFrame", &mWaitFrame, 0, 999, 1, 0, 0);
    root->AddInt("SometimeAttackLong", &mSometimeAttackLong, 0, 999, 1, 0, 0);
}

float Em309GhoulSimple::GetConditionEffScale() const {
    return 3.0f;
}

Em309GhoulSimple::~Em309GhoulSimple() {}
