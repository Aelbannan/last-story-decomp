#include "Em204BigMulue.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Bullet.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/ColliSphere.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gmk/ScriptParam.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_8004D124(atn::ColliList* list);  // collects the active objects again
// Finds what a sphere hits first on its way along a direction; result is the place.
int fn_8004D314(atn::ColliList* list, atn::Vector3* result, const atn::Vector3* start, const atn::Vector3* direction,
                float radius, unsigned int mask, const atn::ColliBase* ignore, int flag);
int fn_80051A88(const atn::ColliShape* a, const atn::ColliShape* b);  // do two spheres touch
void fn_80063D3C(atn::DrawHelper* helper, const atn::Vector3* position, unsigned int color, float size, float arg4);
void fn_800638B0(atn::DrawHelper* helper, const atn::Vector3* start, const atn::Vector3* end, unsigned int color,
                 float arg4, float arg5);
void fn_801588A0(CharaTask* chara, const db::Skill* skill, const atn::Vector3* position);  // starts a wall slash
atn::ColliShape fn_80176548(const CharaTask* chara, const atn::Vector3* position);  // collision sphere at a position
void fn_803E3384(GameUI* ui);  // takes over the button help and clears it
}

// Descriptive name. The register use in 0x802AEB08, 0x802B07F0 and 0x802B17AC shows a function with a reference.
static inline float Abs(const float& value) { return (float)__fabs(value); }

Em204BigMulue::Em204BigMulue(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14D4(0), mUnk14DC(0), mUnk14E0(0), mUnk14E4(0), mUnk14E8(false),
      mAttackDistance(40.0f), mUnk150C(0), mWaitFrame(30), mAttackChanceFrame(80), mTumbleFrame(180),
      mStaggerFrame(80), mUnk1520(60), mBaseMotionSpeed(0.4f), mBaseMotionBlendSpeed(0.01f), mUnk1548(0),
      mTumbleDamageRate(0.1f), mUnk1550(0.0f), mUnk1554(0), mUnk1A40(true), mCollisionOnOff(1),
      mBodyPressOffset(45.0f), mUnk1A9C(0), mDebugDisp(0), mDebugLog(0) {
    mUnk12A5_40 = 1;
    // Both texts end with two zeros in the pool, like in the other special enemies.
    char name[0x100];
    char path[0x100];
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s\0", name);
    } else {
        sprintf(path, "/database/chara/special/db_em204_01_00.csv\0");
    }
    mUnk14B4.VFunc01(path);
    mUnk1A6C.LoadRequest("/effect/ef_sk002b.eff");
    mUnk1A60.LoadRequest("/effect/ef_sk008d.efp");
    mUnk1A78.LoadRequest("/effect/ef_uc011.efp");
}

bool Em204BigMulue::Query() {
    if (fn_8013655C()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14B4.IsLoading()) {
        return false;
    }
    if (mUnk1A6C.IsLoading() || mUnk1A60.IsLoading() || mUnk1A78.IsLoading()) {
        return false;
    }
    unsigned int size = mUnk14B4.GetSize();
    fn_802AC8E8((const char*)mUnk14B4.GetBuffer(), size);
    if (mUnk1A9C != 0) {
        atn::MindowsFolder* folder = mUnk1A9C->AddFolder("PartsColli");
        for (int i = 0; i < mPartsColli.size(); i++) {
            char name[0x100];
            sprintf(name, "%s-%s\0", mPartsColli[i].mStartNode.c_str(), mPartsColli[i].mEndNode.c_str());
            folder->AddFloat(name, &mPartsColli[i].mRadius, 0.0f, 9999.0f, 1.0f, 0, 0);
        }
        atn::MindowsFolder* damageFolder = mUnk1A9C->AddFolder("DamageColli");
        for (int i = 0; i < mDamageColli.size(); i++) {
            char name[0x100];
            sprintf(name, "%s\0", mDamageColli[i].mNode.c_str());
            damageFolder->AddFloat(name, &mDamageColli[i].mRadius, 0.0f, 9999.0f, 1.0f, 0, 0);
        }
    }
    mColliCapsule.ClearFlags(0x80000000);
    mStatus.mUnk18 |= 0x1C0;
    mStatus.mUnk18 |= 0x10000;
    mStatus.mUnk18 |= 0xC219;
    mStatus.mUnk18 |= 0x1800000;
    mStatus.mUnk18 |= 0x4;
    mStatus.mUnk18 &= ~0x2000000;
    UpdateCollision();
    for (int i = 0; i < mPartsColli.size(); i++) {
        mUnk1564[i].ClearFlags(1);
        mUnk1564[i].SetOwner(this);
        mUnk1564[i].SetFlags(2);
        mUnk1564[i].ClearFlags(0x80000000);
    }
    mUnk54C |= 0x200;
    InitDamageSphere();
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    vfunc61();
    mUnk14E4 = 100;
    fn_802B1B08(0);
    mColliCapsule.ClearFlags(1);
    mScale = atn::Vector3(5.1f, 5.1f, 5.1f);
    return true;
}

void Em204BigMulue::fn_802AC8E8(const char* text, unsigned int size) {
    atn::Csv csv(text, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "BiteID") == 0) {
            mBiteID = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "PressID") == 0) {
            mPressID = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "WaveID") == 0) {
            mWaveID = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "TackleID") == 0) {
            mTackleID = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "CollisionID") == 0) {
            mCollisionID = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "StingID") == 0) {
            mStingID = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "WallSlashID") == 0) {
            mWallSlashID = db::GetSkill(::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "WaitFrame") == 0) {
            mWaitFrame = ::atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackDistance") == 0) {
            mAttackDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "AttackChanceFrame") == 0) {
            mAttackChanceFrame = atn::atoi(csv.GetNextCell());
        } else if (strcmp(cell, "TumbleFrame") == 0) {
            mTumbleFrame = atn::atoi(csv.GetNextCell());
        } else if (strcmp(cell, "StaggerFrame") == 0) {
            mStaggerFrame = atn::atoi(csv.GetNextCell());
        } else if (strcmp(cell, "TumbleDamageRate") == 0) {
            mTumbleDamageRate = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "StaggerNotifyFlag") == 0) {
            fn_805A4984(mStaggerNotifyFlag, csv);
        } else if (strcmp(cell, "TumbleNotifyFlag") == 0) {
            fn_805A4984(mTumbleNotifyFlag, csv);
        } else if (strcmp(cell, "Collision") == 0) {
            PartsColli colli;
            colli.mStartNode = csv.GetNextCell();
            colli.mEndNode = csv.GetNextCell();
            colli.mRadius = atn::atof(csv.GetNextCell());
            mPartsColli.push_back(colli);
        } else if (strcmp(cell, "DamageSphere") == 0) {
            DamageColli colli;
            colli.mNode = csv.GetNextCell();
            colli.mRadius = atn::atof(csv.GetNextCell());
            colli.mUnk10 = atn::atof(csv.GetNextCell());
            mDamageColli.push_back(colli);
        }
    } while (csv.NextLine());
}

void Em204BigMulue::LoopExecute() {
    if (!mUnk14E8) {
        mUnk14E8 = true;
        fn_802B1B08(1);
        GameTask::instance_->SetGlobalFlag(104, 1, 0);
    }
    if (!mUnk12A7_04 || !IsUnkD()) {
        if (IsUnkD() && mActionMode != 6 && !vfunc60()) {
            SetActionMode(6);
        }
        vfunc63();
    }
    if (mStatus.mHP / mStatus.mUnkE8.mUnk84 <= 0.4f) {
        mUnk14D4 = 1;
    } else {
        mUnk14D4 = 0;
    }
    if (!mUnk12A7_04 && mUnk1A40 && mAIData.mUnkC0 > 0) {
        fn_802AE954();
        for (int i = 0; i < mDamageColli.size(); i++) {
            mDamageColli[i].mPosition = mModel.GetNodeMatrix(mDamageColli[i].mNode.c_str())->GetTranslation();
        }
    }
    fn_8014C540();
    if ((mFlags & 1) != 1 && !mUnk12A4_02) {
        fn_80145334();
    }
    if (mActionMode == 14 && mActionState == 4) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if ((mPosition - player->mPosition).fn_8000D3A4() < 80.0f && !player->mUnk12A7_40 && !player->mUnk12A4_80 &&
            (player->mCtrlMode != 6 || player->mUnk560 == 4)) {
            if (GameUI::instance_ != 0) {
                GameUI::instance_->mUnk764 = GameUI::Unk764(6, 17);
            }
            if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
                mActionState = 5;
                atn::Vector3 position = mDamageSpheres[0].mPosition;
                position.y += 18.0f;
                mUnk1A48 = player->mPosition;
                BattleCharaTask::NextActionCommand command;
                command.mUnk00 = 1;
                command.mUnk02 = 0;
                command.mUnk04 = 5;
                command.mUnk08 = 90;
                command.mUnk0C = mUnk1A48;
                player->SetNextAction(command);
                fn_801588A0(player, mWallSlashID, &position);
                atn::SE::Play("SE_UICOM_011", 1.0f, 0, -1);
                if (GameUI::instance_ != 0) {
                    fn_803E3384(GameUI::instance_);
                }
            }
        }
    }
}

void Em204BigMulue::Draw() {
    fn_80149A30();
}

bool Em204BigMulue::vfunc65(AttackInfo& info) {
    info.mUnk10 = lbl_807C7030;
    info.mUnk50 |= 0x10;
    if (mActionMode == 12 && mCollisionOnOff == 0) {
        mCollisionOnOff = 1;
    }
    if (mActionMode == 14) {
        if (mActionState == 7) {
            info.mUnk48 = 1;
        } else if (mActionState == 5 && info.mSkill == mWallSlashID) {
            info.mUnk0C |= 0x80;
        }
    } else {
        info.mUnk48 = 1;
    }
    bool isGuard = (mStatus.mUnk0C & 0x80000) == 0x80000 || (mStatus.mUnk0C & 0x1000000) == 0x1000000;
    if (isGuard) {
        info.mUnk48 = 0;
    }
    return true;
}

void Em204BigMulue::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        SetActionMode(2);
        return;
    }
    if (mActionMode != 14) {
        return;
    }
    if (mActionState == 5) {
        if (info.mSkill == mWallSlashID) {
            mUnk14DC = 6;
            SetActionMode(14);
        }
    } else if (mActionState == 2 || mActionState == 0) {
        float rate = mStatus.mHP / mStatus.mUnkE8.mUnk84;
        mUnk1550 += rate * rate;
        if (mUnk1550 > 5.0f) {
            mUnk14DC = 3;
            SetActionMode(14);
        } else if (info.mSkill != 0 && (info.mSkill->mUnk90 & 0x2000000) == 0x2000000) {
            mUnk14DC = 3;
            SetActionMode(14);
        }
    }
}

void Em204BigMulue::vfunc61() {
    SetControlMode(2);
    SetActionMode(6);
}

void Em204BigMulue::InitDamageSphere() {
    DamageSphere sphere;
    for (int i = 0; i < mDamageColli.size(); i++) {
        sphere.mPosition = mModel.GetNodeMatrix(mDamageColli[i].mNode.c_str())->GetTranslation();
        sphere.mRadius = mUnk5B0 * mDamageColli[i].mRadius;
        mDamageSpheres.push_back(sphere);
    }
}

void Em204BigMulue::UpdateDamageSphere() {
    if (mDamageSpheres.size() == 0) {
        return;
    }
    for (int i = 0; i < mDamageColli.size(); i++) {
        mDamageSpheres[i].mRadius = mUnk5B0 * mDamageColli[i].mRadius;
        mDamageSpheres[i].mPosition = mModel.GetNodeMatrix(mDamageColli[i].mNode.c_str())->GetTranslation();
    }
    if (mActionMode == 11) {
        mDamageSpheres[1].mPosition.y -= 8.0f;
    }
}

void Em204BigMulue::UpdateCollision() {
    mUnk620 = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    float radius = 0.1f * mUnk620;
    atn::Vector3 start;
    atn::Vector3 end;
    start = mModel.GetNodeMatrix("spine1")->GetTranslation();
    end = mModel.GetNodeMatrix("neck")->GetTranslation();
    end.y -= 1.0f;
    mColliCapsule.Set(start, end, radius);
    for (int i = 0; i < mPartsColli.size(); i++) {
        radius = mUnk5B0 * mPartsColli[i].mRadius;
        start = mModel.GetNodeMatrix(mPartsColli[i].mStartNode.c_str())->GetTranslation();
        end = mModel.GetNodeMatrix(mPartsColli[i].mEndNode.c_str())->GetTranslation();
        mUnk1564[i].Set(start, end, radius);
    }
}

// Triggers the gimmicks of kind 1 that touch one of the damage spheres.
void Em204BigMulue::fn_802AE954() {
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (gimmick->mKind != 1 || gimmick->Slot21() == 0) {
            continue;
        }
        atn::ColliSphere* colli = static_cast<atn::ColliSphere*>(gimmick->Slot18());
        if (colli == 0) {
            continue;
        }
        bool hit = false;
        atn::ColliShape shape = colli->GetShape();
        for (int i = 0; i < mDamageColli.size(); i++) {
            atn::ColliShape sphere;
            sphere.mCenter = mDamageSpheres[i].mPosition;
            sphere.mRadius = mDamageSpheres[i].mRadius;
            if (fn_80051A88(&shape, &sphere)) {
                hit = true;
                break;
            }
        }
        if (hit) {
            gmk::ScriptParam param;
            param.mState = 4;
            gimmick->ScriptTrigger(&param);
        }
    }
}

atn::Vector3 Em204BigMulue::GetTargetPosition(int a) const {
    atn::Vector3 position = mPosition;
    if (a == 0) {
        position = mDamageSpheres[3].mPosition;
    } else {
        position = mPosition;
    }
    return position;
}

void Em204BigMulue::SetActionMode(int mode) {
    if (mUnk12A7_04) {
        return;
    }
    int timer = mActionTimer;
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
    if (mUnk14DC != 0) {
        mActionState = mUnk14DC;
        mActionTimer = timer;
    }
    int prevMode = mActionMode;
    mUnk14D8 = mode;
    mActionMode = mode;
    if (mAIData.mTarget != 0) {
        mUnk1500 = mAIData.mTarget->mPosition;
    }
    if (mActionMode == 14) {
        mUnk1454 = 0;
    } else {
        mUnk1454 = 1;
    }
    switch (mActionMode) {
        case 6:
            mUnk14CC_40 = 1;
            fn_802B1B08(1);
            break;
        case 7:
            fn_802B1744(2, 1, mBaseMotionSpeed, 0.0f);
            break;
        case 8:
            mUnk14EC = mAIData.mTarget;
            fn_802B1744(455, 1, 2.0f * mBaseMotionSpeed, 0.0f);
            break;
        case 9:
            if (mActionState == 1) {
                fn_802B1744(20, 1, 2.0f * mBaseMotionSpeed, 0.0f);
            } else if (mActionState == -1) {
                fn_802B1744(455, 1, 2.0f * mBaseMotionSpeed, 0.0f);
            }
            break;
        case 10:
            mUnk150C = 0;
            fn_802B1744(455, 1, 2.0f * mBaseMotionSpeed, 0.0f);
            break;
        case 11: {
            int direction = fn_802B0430(11, 0);
            if (direction == 0) {
                fn_802B1744(342, 0, mBaseMotionSpeed, 0.0f);
            } else {
                mUnk14DC = direction;
                mUnk14E0 = 11;
                SetActionMode(9);
            }
            break;
        }
        case 12: {
            int direction = fn_802B0430(11, 0);
            if (direction == 0) {
                fn_802B1744(325, 0, mBaseMotionSpeed, 0.0f);
            } else {
                mUnk14DC = direction;
                mUnk14E0 = 12;
                SetActionMode(9);
            }
            break;
        }
        case 13:
            mActionState = 0;
            fn_802B1744(319, 0, 3.0f * mBaseMotionSpeed, 0.0f);
            break;
        case 14:
            if (mActionState == 6) {
                fn_802B1744(49, 0, 2.0f * mBaseMotionSpeed, 0.0f);
            } else if (mActionState == 0) {
                mUnk1550 = 0.0f;
                fn_805A4A20(mStaggerNotifyFlag, 1);
                fn_802B1744(53, 0, 2.0f * mBaseMotionSpeed, 0.0f);
            } else {
                fn_802B1744(56, 0, 2.0f * mBaseMotionSpeed, 0.0f);
            }
            break;
        case 2:
            if ((mStatus.mUnk0C & 0x20) == 0x20 && prevMode != 2) {
                SetDead();
            }
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 46, 0.0f, 0, 1, 0.1f, 1);
            break;
    }
    mUnk14DC = 0;
}

void Em204BigMulue::vfunc63() {
    mActionTimer++;
    atn::Vector3 difference(0.0f, 0.0f, 0.0f);
    if (mAIData.mTarget != 0) {
        difference = mAIData.mTarget->mPosition - mPosition;
    }
    if (mActionMode >= 6 && mCtrlMode == 6) {
        mCtrlMode = 2;
    }
    switch (mActionMode) {
        case 6:
            if (vfunc60()) {
                SetActionMode(7);
            }
            vfunc64();
            break;
        case 7:
            if (mUnk14CC_80) {
                mUnk14E4 = 0;
                atn::Vector3 center;
                if (fn_802B0D90(&center)) {
                    if ((mPosition - center).GetSquareLength() > 2500.0f) {
                        SetActionMode(10);
                        mUnk1500 = center;
                    } else if (mUnk14E0 == 0) {
                        SetActionMode(8);
                    } else {
                        SetActionMode(mUnk14E0);
                        mUnk14E0 = 0;
                    }
                } else {
                    SetActionMode(8);
                }
            }
            vfunc64();
            break;
        case 8:
            if (mUnk14CC_80) {
                if (mUnk1548 >= 5) {
                    mUnk1554 = 1;
                    SetActionMode(13);
                    mUnk1548 = 0;
                } else if (difference.GetSquareLength() < mAttackDistance * mAttackDistance) {
                    switch (mUnk14D4) {
                        case 0:
                            if (rand() % 10 < 7) {
                                SetActionMode(11);
                            } else {
                                SetActionMode(12);
                            }
                            break;
                        case 1:
                            if (rand() % 10 < 5) {
                                SetActionMode(11);
                            } else {
                                SetActionMode(12);
                            }
                            break;
                    }
                    mUnk1548++;
                } else {
                    SetActionMode(7);
                }
            }
            vfunc64();
            break;
        case 9:
        case 10:
            if (mUnk14CC_80) {
                if (mUnk14E0 == 0) {
                    SetActionMode(8);
                } else {
                    SetActionMode(mUnk14E0);
                    mUnk14E0 = 0;
                }
            }
            vfunc64();
            break;
        case 11:
            if (mUnk14CC_80) {
                SetActionMode(7);
            }
            vfunc64();
            break;
        case 12:
            if (mUnk14CC_80) {
                mUnk1554 = 1;
                SetActionMode(13);
            }
            vfunc64();
            break;
        case 13:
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
            if (mUnk12A4_02) {
                fn_802B1B08(0);
            }
            break;
        default:
            SetActionMode(6);
            break;
    }
}

void Em204BigMulue::vfunc64() {
    atn::Vector3 rotation = mRotation;
    float distance = 0.0f;
    float moveRate = 1.0f;
    if (mCtrlMode == 2) {
        switch (mActionMode) {
            case 7:
                if (mActionTimer > mWaitFrame + mUnk14E4) {
                    mUnk14CC_80 = 1;
                }
                break;
            case 8:
                if (mActionTimer % 15 >= 10) {
                    if (fn_802B12D8(0, 0.4f, 10.0f, 3.0f)) {
                        mModel.SetMotionSpeed(0, 2.0f * mBaseMotionSpeed);
                    } else {
                        mUnk14CC_80 = 1;
                    }
                }
                break;
            case 9: {
                float over;
                int direction = fn_802B0430(mUnk14E0, &over);
                if (direction == 0) {
                    mUnk14CC_80 = 1;
                } else {
                    if (mActionState != direction) {
                        if (direction == 1) {
                            fn_802B1744(20, 1, 2.0f * mBaseMotionSpeed, 0.0f);
                        } else if (direction == -1) {
                            fn_802B1744(455, 1, 2.0f * mBaseMotionSpeed, 0.0f);
                        }
                    }
                    mActionState = direction;
                    if (direction == 1) {
                        fn_802B17AC(0.5f, 1.0f, 0.0f);
                    } else if (direction == -1) {
                        fn_802B17AC(-0.5f, 1.0f, 0.0f);
                    }
                }
                if (mActionTimer % 15 >= 10) {
                    fn_802B12D8(0, 0.4f, 0.0f, 3.0f);
                }
                break;
            }
            case 10:
                if (fn_802B07F0(40)) {
                    mUnk14CC_80 = 1;
                }
                break;
            case 11:
                if (mModel.GetMotionFrame(0) <= 16.0f) {
                    fn_802B12D8(0, 0.4f, 0.0f, 3.0f);
                }
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mUnk14CC_80 = 1;
                }
                if (mModel.GetMotionFrame(0) >= 22.0f && mModel.GetMotionFrame(0) <= 23.5f) {
                    atn::Vector3 position = mModel.GetNodeMatrix("chin")->GetTranslation();
                    BattleTask::GetInstance()->Explode(this, mBiteID, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1,
                                                       1.0f);
                }
                if (mModel.GetMotionFrame(0) >= 23.0f && mModel.GetMotionFrame(0) <= 27.0f) {
                    mModel.SetMotionSpeed(0, 0.2f * mBaseMotionSpeed);
                } else {
                    mModel.SetMotionSpeed(0, mBaseMotionSpeed);
                }
                break;
            case 12:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mUnk14CC_80 = 1;
                }
                if (mModel.GetMotionFrame(0) >= 28.0f && mModel.GetMotionFrame(0) <= 34.0f) {
                    mModel.SetMotionSpeed(0, 6.0f / (6.0f + mAttackChanceFrame));
                }
                if (mModel.GetMotionFrame(0) >= 34.0f) {
                    mModel.SetMotionSpeed(0, mBaseMotionSpeed);
                }
                if (mModel.GetMotionFrame(0) >= 17.0f && mModel.GetMotionFrame(0) <= 19.0f) {
                    mCollisionOnOff = 0;
                    atn::Vector3 position = mModel.GetNodeMatrix("head")->GetTranslation();
                    BattleTask::GetInstance()->Explode(this, mPressID, mUnk590, position, mRotation, 0.0f, 0, 30, -1,
                                                       -1, 1.0f);
                    position = mModel.GetNodeMatrix("spine1")->GetTranslation();
                    BattleTask::GetInstance()->Explode(this, mPressID, mUnk590, position, mRotation, 0.0f, 0, 30, -1,
                                                       -1, 1.0f);
                    position = mModel.GetNodeMatrix("joint1")->GetTranslation();
                    BattleTask::GetInstance()->Explode(this, mPressID, mUnk590, position, mRotation, 0.0f, 0, 30, -1,
                                                       -1, 1.0f);
                }
                if (mModel.GetMotionFrame(0) >= 20.0f && mModel.GetMotionFrame(0) <= 22.0f) {
                    atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                    BattleTask::GetInstance()->Explode(this, mWaveID, mUnk590, position, mRotation, 0.0f, 0, 30, -1, -1,
                                                       1.0f);
                }
                if (mModel.GetMotionFrame(0) >= 24.0f) {
                    mCollisionOnOff = 1;
                }
                if (mModel.GetMotionFrame(0) <= 22.0f) {
                    fn_802B17AC(-45.0f, 22.0f, 0.0f);
                }
                if (mModel.GetMotionFrame(0) >= 42.0f && mModel.GetMotionFrame(0) <= 60.0f) {
                    fn_802B17AC(45.0f, 18.0f, 0.0f);
                }
                break;
            case 13:
                switch (mActionState) {
                    case 0:
                        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                            mActionTimer = 0;
                            mActionState = 1;
                            fn_802B1744(320, 1, 3.0f * mBaseMotionSpeed, 1.0f);
                            mCollisionOnOff = 0;
                        }
                        break;
                    case 1: {
                        if (mActionTimer > mUnk1520) {
                            if (mUnk1554 != 0) {
                                mUnk14DC = 0;
                                SetActionMode(14);
                            } else {
                                mActionState = 2;
                                fn_802B1744(321, 0, 2.0f * mBaseMotionSpeed, 1.0f);
                            }
                            mCollisionOnOff = 1;
                        }
                        if (mActionTimer <= mUnk1520) {
                            fn_802B1B50(mActionTimer % 10 == 0);
                        }
                        atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
                        BattleTask::GetInstance()->Explode(this, mTackleID, mUnk590, position, mRotation, 0.0f, 0, 30,
                                                           -1, -1, 1.0f);
                        break;
                    }
                    case 2:
                        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                            mUnk14CC_80 = 1;
                        }
                        break;
                }
                break;
            case 14:
                switch (mActionState) {
                    case 0:
                        if (mModel.GetMotionFrame(0) > 30.0f) {
                            mActionState = 2;
                            mActionTimer = 0;
                            fn_802B1744(55, 1, mBaseMotionSpeed, 0.0f);
                        }
                        break;
                    case 2:
                        if (mActionTimer > mStaggerFrame) {
                            mUnk14CC_80 = 1;
                        }
                        break;
                    case 3:
                        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                            mActionState = 4;
                            mActionTimer = 0;
                            fn_802B1744(59, 1, mBaseMotionSpeed, 0.0f);
                            fn_805A4A20(mTumbleNotifyFlag, 1);
                        }
                        if (mModel.GetMotionFrame(0) < 20.0f) {
                            fn_802B17AC(40.0f, 20.0f, 0.0f);
                        } else if (mModel.GetMotionFrame(0) <= mModel.GetMotionEndFrame(0)) {
                            fn_802B17AC(-20.0f, mModel.GetMotionEndFrame(0) - 20.0f, 0.0f);
                        }
                        break;
                    case 4:
                        if (mActionTimer > mTumbleFrame) {
                            mActionState = 7;
                            fn_802B1744(62, 0, 4.0f * mBaseMotionSpeed, 0.0f);
                        }
                        break;
                    case 6:
                        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                            mActionState = 7;
                            fn_802B1744(62, 0, 4.0f * mBaseMotionSpeed, 0.0f);
                        }
                        break;
                    case 7:
                        if (mModel.GetMotionFrame(0) > 25.0f) {
                            mUnk1554 = 0;
                            SetActionMode(13);
                        } else if (mModel.GetMotionFrame(0) > 15.0f && mModel.GetMotionFrame(0) < 25.0f) {
                            fn_802B17AC(-20.0f, 10.0f, 0.0f);
                        }
                        break;
                }
                break;
            case 2:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    fn_802B19EC(2);
                }
                if (mModel.GetMotionNo(0) == 46 && mModel.GetMotionFrame(0) < 70.0f) {
                    fn_802B17AC(-100.0f, 70.0f, 0.0f);
                }
                break;
        }
    } else {
        fn_805A4258();
        return;
    }
    fn_802B1B08(0);
    fn_8004D124(atn::ColliList::GetInstance());
    fn_8013CB68(distance, rotation, mMoveSpeed * moveRate, 1);
    if (mCollisionOnOff != 0) {
        fn_802B1B08(1);
        fn_8004D124(atn::ColliList::GetInstance());
    }
}

int Em204BigMulue::fn_802B0430(int mode, float* distance) {
    int result = 0;
    int maxDistance;
    int minDistance;
    switch (mode) {
        case 11:
            maxDistance = 22500;
            minDistance = 22500;
            break;
        case 12:
            maxDistance = 48400;
            minDistance = (220.0f - mBodyPressOffset) * (220.0f - mBodyPressOffset);
            break;
        default:
            return 0;
    }
    float length = (mAIData.mTarget->mPosition - mPosition).GetSquareLength();
    if (length > maxDistance) {
        result = 1;
        if (distance != 0) {
            *distance = length - maxDistance;
        }
    }
    atn::ColliEntry entry;
    atn::Vector3 start = mPosition;
    atn::Vector3 end(0.0f, 0.0f, 300.0f);
    atn::Matrix3x4 matrix;
    atn::SetEuler(matrix, mRotation);
    PSMTXMultVec(matrix.m, (const Vec*)&end, (Vec*)&end);
    end += mPosition;
    start.y += 15.0f;
    end.y += 15.0f;
    if (fn_8004ED34(atn::ColliList::GetInstance(), &entry, &start, &end, fn_80179D44() | 0x80000000, 0, 0)) {
        length = (entry.mPosition - mPosition).GetSquareLength();
        if (length < minDistance) {
            result = -1;
            if (distance != 0) {
                *distance = length - minDistance;
            }
        }
    }
    mUnk1AA8 = entry.mPosition;
    return result;
}

bool Em204BigMulue::fn_802B07F0(int radius) {
    int prev = mUnk150C;
    atn::Vector3 target;
    if (fn_802B12D8(&mUnk1500, 1.0f, 90.0f, 0.0f)) {
        mUnk150C = -1;
        target = mPosition - (mUnk1500 - mPosition);
    } else {
        mUnk150C = 1;
        target = mUnk1500;
    }
    if (fn_802B12D8(&target, 1.0f, 15.0f, 0.0f)) {
        mUnk150C = 0;
    }
    if (mUnk150C != prev) {
        switch (mUnk150C) {
            case 0:
                fn_802B1744(455, 1, 2.0f * mBaseMotionSpeed, 0.0f);
                break;
            case 1:
                fn_802B1744(20, 1, 2.0f * mBaseMotionSpeed, 0.0f);
                break;
            case -1:
                fn_802B1744(455, 1, 2.0f * mBaseMotionSpeed, 0.0f);
                break;
        }
    }
    if (mUnk150C == 0) {
        if (mActionTimer % 15 >= 10) {
            fn_802B12D8(&target, 0.4f, 10.0f, 3.0f);
        }
    } else {
        fn_802B12D8(&target, 1.0f, 0.1f, 10.0f);
        fn_802B17AC(mUnk150C, 1.0f, 0.0f);
    }
    return (target - mPosition).GetSquareLength() < radius * radius;
}

int Em204BigMulue::fn_802B0D90(atn::Vector3* offset) {
    int result = 0;
    atn::Vector3 points[4];
    int i;
    for (i = 0; i < 4; i++) {
        atn::ColliShape shape = fn_80176548(this, &mPosition);
        shape.mCenter += mRotation * shape.mRadius;
        shape.mRadius *= 0.5f;
        float angle = atn::NormalizeAngle(0.5f * ((float)M_PI * i) + mRotation.y);
        atn::Vector3 hit;
        atn::Vector3 start;
        atn::Vector3 direction(0.0f, 0.0f, 300.0f);
        start = mPosition;
        start.y += 20.0f;
        atn::Matrix3x4 matrix;
        PSMTXRotRad(matrix.m, 'y', angle);
        PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
        if (!fn_8004D314(lbl_8087EE98, &hit, &start, &direction, shape.mRadius, 0x80000000, 0, 0)) {
            break;
        }
        points[i] = hit;
        if (mDebugDisp != 0) {
            fn_80063D3C(atn::DrawHelper::instance_, &points[i], 0xFF00FFFF, 20.0f, 0.0f);
            atn::Vector3 end = start + direction;
            fn_800638B0(atn::DrawHelper::instance_, &start, &end, 0xFF00FFFF, 10.0f, 7.0f);
        }
    }
    if (i == 4) {
        atn::Vector3 center0;
        atn::Vector3 center1;
        center0 = (points[0] + points[2]) * 0.5f;
        center1 = (points[1] + points[3]) * 0.5f;
        *offset = center0 + center1 - mPosition;
        offset->y = 0.0f;
        mCenterPos = *offset;
        if (mDebugDisp != 0) {
            fn_80063D3C(atn::DrawHelper::instance_, &center0, 0xFFFFFF00, 10.0f, 0.0f);
            fn_80063D3C(atn::DrawHelper::instance_, &center1, 0xFFFFAA00, 10.0f, 0.0f);
            fn_800638B0(atn::DrawHelper::instance_, &center0, &mCenterPos, 0xFF00FFFF, 10.0f, 7.0f);
            fn_800638B0(atn::DrawHelper::instance_, &center1, &mCenterPos, 0xFF00AAFF, 10.0f, 7.0f);
        }
        result = 1;
    }
    if (mDebugDisp != 0) {
        atn::Vector3 position;
        atn::Vector3 center;
        position = mPosition;
        center = mCenterPos;
        position.y = 0.0f;
        center.y = 0.0f;
        if ((position - center).GetSquareLength() < 2500.0f) {
            fn_80063D3C(atn::DrawHelper::instance_, &mCenterPos, 0xFF0044AA, 20.0f, 0.0f);
        } else {
            fn_80063D3C(atn::DrawHelper::instance_, &mCenterPos, 0xFFAA0000, 20.0f, 0.0f);
        }
    }
    return result;
}

bool Em204BigMulue::GetWallSlashTarget(atn::Vector3& target) const {
    return false;
}

boost::function<void()> Em204BigMulue::GetSpecialWallSlashFunc(CharaTask* chara) {
    return boost::function<void()>();
}

// Angle between two angles, the short way round.
static inline float LerpAngle(float from, float to, float rate) {
    float difference = to - from;
    if (difference > (float)M_PI) {
        return rate * (difference - 2 * (float)M_PI) + from;
    } else if (difference < -(float)M_PI) {
        return rate * (2 * (float)M_PI + difference) + from;
    }
    return rate * difference + from;
}

bool Em204BigMulue::fn_802B12D8(const atn::Vector3* target, float rate, float limit, float maxStep) {
    if (target == 0 && mAIData.mTarget == 0) {
        return false;
    }
    atn::Vector3 direction;
    if (target != 0) {
        direction = *target - mPosition;
    } else {
        direction = mAIData.mTarget->mPosition - mPosition;
    }
    if (!((float)__fabs(direction.GetSquareLength()) < FLT_EPSILON)) {
        PSVECNormalize((const Vec*)&direction, (Vec*)&direction);
    }
    atn::Vector3 rotation = direction;
    atn::DirectionToRotation(rotation);
    float angle = LerpAngle(mRotation.y, rotation.y, rate);
    float step = atn::NormalizeAngle(angle - mRotation.y);
    if (!(Abs(maxStep) < FLT_EPSILON)) {
        float degree = 180.0f / (float)M_PI * step;
        if (Abs(degree) >= maxStep) {
            int sign = 1;
            if (degree < 0.0f) {
                sign = -1;
            }
            angle = (float)M_PI / 180.0f * maxStep * sign + mRotation.y;
        }
        mRotation.y = angle;
        atn::NormalizeAngle(mRotation.y);
    }
    if (Abs(180.0f / (float)M_PI * step) >= limit) {
        return true;
    }
    return false;
}

void Em204BigMulue::fn_802B1744(int motionNo, int loop, float speed, float blendSpeed) {
    if (Abs(speed) < FLT_EPSILON) {
        speed = mBaseMotionSpeed;
    }
    if (Abs(blendSpeed) < FLT_EPSILON) {
        blendSpeed = mBaseMotionBlendSpeed;
    }
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, speed);
    mModel.SetMotion(0, motionNo, 0.0f, loop, 0, blendSpeed, 1);
}

void Em204BigMulue::fn_802B17AC(float distance, float frame, float speed) {
    if (Abs(frame) < FLT_EPSILON) {
        frame = mModel.GetMotionEndFrame(0);
    }
    if (Abs(speed) < FLT_EPSILON) {
        speed = mModel.GetMotionSpeed(0);
    }
    atn::Vector3 move(0.0f, 0.0f, speed * (distance / frame));
    atn::Matrix3x4 matrix;
    atn::SetEuler(matrix, mRotation);
    PSMTXMultVec(matrix.m, (const Vec*)&move, (Vec*)&move);
    mPosition += move;
}

void Em204BigMulue::fn_802B19EC(int mode) {
    switch (mode) {
        case 12:
            fn_80232B7C(this, 1000);
            atn::EffectManager::instance_->PlayEfp(mUnk1A54, &mModel, 1.0f);
            break;
        case 2:
            fn_80232B7C(0, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk1A78, &mModel, 1.0f);
            break;
    }
}

void Em204BigMulue::fn_802B1B08(int enable) {
    for (int i = 0; i < mPartsColli.size(); i++) {
        if (enable != 0) {
            mUnk1564[i].SetFlags(1);
        } else {
            mUnk1564[i].ClearFlags(1);
        }
    }
}

void Em204BigMulue::fn_802B1B50(int fire) {
    if (mStingID == 0) {
        return;
    }
    atn::Matrix3x4 matrix;
    atn::SetEuler(matrix, mRotation);
    if (fire == 0) {
        return;
    }
    atn::SE::Play("SE_EM204_014", mPosition, 1.0f, 0, -1);
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (!player->IsUnkD()) {
            continue;
        }
        atn::Vector3 target = player->GetModel()->GetNodeMatrix("hips")->GetTranslation();
        Bullet* bullet = BattleTask::instance_->fn_801010A0();
        if (bullet != 0) {
            atn::Vector3 position = GetModel()->GetNodeMatrix("hips")->GetTranslation();
            atn::Vector3 direction = (target - position).GetNormalize();
            BulletParam param;
            param.mUnk00 = 2.0f;
            param.mEff = &mUnk1A6C;
            param.mUnk08 = 0;
            param.mSkill = mStingID;
            bullet->fn_8010EE78(param, position, direction, this, -1, 0, -1.0f);
        }
    }
}

void Em204BigMulue::SetMindows(atn::MindowsFolder* parent) {
    char name[0x100];
    sprintf(name, "Em204 BigMulue\0");
    atn::MindowsFolder* folder = mUnk1A98.CreateFolder(parent, name);
    fn_805A5224(folder);
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddBool("DebugLog", &mDebugLog, 0, 0);
    folder->AddInt("ActionMode", &mActionMode, 0, 100000, 1, 0, 0);
    folder->AddFloat("AttackDistance", &mAttackDistance, 0.0f, 500.0f, 1.0f, 0, 0);
    folder->AddInt("WaitFrame", &mWaitFrame, 0, 500, 1, 0, 0);
    folder->AddInt("AttackChanceFrame", &mAttackChanceFrame, 0, 500, 1, 0, 0);
    folder->AddInt("TumbleFrame", &mTumbleFrame, 0, 500, 1, 0, 0);
    folder->AddInt("StaggerFrame", &mStaggerFrame, 0, 500, 1, 0, 0);
    folder->AddFloat("BaseMotionSpeed", &mBaseMotionSpeed, 0.0f, 50.0f, 1.0f, 0, 0);
    folder->AddFloat("BaseMotionBlendSpeed", &mBaseMotionBlendSpeed, 0.0f, 50.0f, 0.01f, 0, 0);
    folder->AddVector3("WallSlashPos", &mWallSlashPos, -5000.0f, 5000.0f, 1.0f, 0, 0);
    folder->AddVector3("CenterPos", &mCenterPos, -5000.0f, 5000.0f, 1.0f, 0, 0);
    folder->AddFloat("BodyPressOffset", &mBodyPressOffset, -5000.0f, 5000.0f, 1.0f, 0, 0);
    folder->AddBool("CollisionOnOff", &mCollisionOnOff, 0, 0);
    folder->AddInt("ActionTimer", &mActionTimer, 0, 500, 1, 0, 0);
    folder->AddInt("ActionState", &mActionState, -1, 500, 1, 0, 0);
    mUnk1A9C = folder;
}

float Em204BigMulue::GetConditionEffScale() const {
    return 0.9f;
}

Em204BigMulue::~Em204BigMulue() {}
