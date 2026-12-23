#include "Em315Coffin.h"

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "AttackInfo.h"
#include "BattleTask.h"
#include "Config.h"
#include "GimmickCommon.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Function without a declaration in the shared headers; the name is unknown.
extern "C" void fn_80099E9C(atn::Model* model, const char* node, float offset, const char* name);

static inline atn::Color ToColor(GXColor color) {
    atn::Color result;
    result.r = color.r / 255.0f;
    result.g = color.g / 255.0f;
    result.b = color.b / 255.0f;
    result.a = color.a / 255.0f;
    return result;
}

static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

Em315Coffin::Em315Coffin(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mFrame(90), mStableStart(0), mAlpha(0.0f) {
    char name[0x100];
    char path[0x100];
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s\0", name);
    } else {
        sprintf(path, "/database/chara/special/db_em315_00_00.csv\0");
    }
    mUnk14B4.VFunc01(path);
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mUnk14D4 = *fn_80204E04(mType, 1);
    mUnk1564.LoadRequest("/effect/ef_bs023a.efp");
    mUnk1570.LoadRequest("/effect/ef_bs023b.eff");
    mUnk157C.LoadRequest("/effect/ef_bs023d.efp");
    mUnk1620.LoadRequest("/effect/ef_cm007.efp");
    mDrainAttack.mSkillId = 1350;
    mDrainAttack.mCoolTime = 180;
    mWideAttack.mSkillId = 1351;
    mWideAttack.mCoolTime = 180;
    mRayAttack.mSkillId = 1352;
    mRayAttack.mCoolTime = 90;
    mUnk12AA_10 = 1;
}

Em315Coffin::~Em315Coffin() {}

bool Em315Coffin::Query() {
    if (IsLoading()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14B4.IsLoading()) {
        return false;
    }
    if (mUnk1564.IsLoading() || mUnk1570.IsLoading() || mUnk157C.IsLoading()) {
        return false;
    }
    if (mUnk1620.IsLoading()) {
        return false;
    }
    mUnk14D4.mUnk30 = 5.0f * mUnk5B0;
    fn_80099E9C(&mModel, "hips", 0.5f, "em305");
    fn_80313AAC((const char*)mUnk14B4.GetBuffer(), mUnk14B4.GetSize());
    mStatus.mUnk18 |= 0xC010;
    mStatus.mUnk18 |= 0x2000000;
    mStatus.mUnk18 |= 4;
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    vfunc61();
    return true;
}

void Em315Coffin::fn_80313AAC(const char* data, unsigned int size) {
    atn::Csv csv(data, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "DrainSkillId") == 0) {
            mDrainAttack.mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "WideSkillId") == 0) {
            mWideAttack.mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "DrainIntervalFrame") == 0) {
            mDrainAttack.mCoolTime = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "WideIntervalFrame") == 0) {
            mWideAttack.mCoolTime = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "ShadeRaySkillId") == 0) {
            mRayAttack.mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "ShadeRayIntervalFrame") == 0) {
            mRayAttack.mCoolTime = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "ShadeRayFrame") == 0) {
            mFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "BattleMoveRange") == 0) {
            mUnk14D4.mUnk30 = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "CatchNotifyFlag") == 0) {
            fn_805A4984(mCatchNotifyFlag, csv);
        } else if (strcmp(cell, "StableStart") == 0) {
            mStableStart = atoi(csv.GetNextCell());
            if (mStableStart != 0) {
                mUnk1658 = mModel.fn_80092954("em315_02");
                if (mUnk1658 != 0) {
                    atn::Color color = ToColor(mUnk1658->mUnk18);
                    color.a = 0.0f;
                    mUnk1658->SetUnk18(ToGXColor(color));
                }
            }
        }
    } while (csv.NextLine());
}

void Em315Coffin::LoopExecute() {
    mUnk64 = &mUnk14D4;
    if (!(mUnk12A7_04 && IsUnkD())) {
        vfunc63();
        mDrainAttack.Update();
        mWideAttack.Update();
        mRayAttack.Update();
    }
    fn_8014C540();
    if ((mFlags & 1) != 1 && !mUnk12A4_02) {
        Update();
    }
    if (mActionMode != 9) {
        mRotation.x *= 0.8f;
        if ((float)__fabs(mRotation.x) < (float)M_PI / 100) {
            mRotation.x = 0.0f;
        }
    }
    fn_80315654();
}

void Em315Coffin::vfunc8() {}

void Em315Coffin::Draw() {
    DrawRegister();
}

int Em315Coffin::vfunc65(AttackInfo& info) {
    info.mUnk10 = lbl_807C7030;
    return true;
}

void Em315Coffin::DamagedSub(AttackInfo& info) {
    if (mActionMode == 10) {
        mAIData.mTarget->fn_8016EB48(0, 0, 0);
        mRayAttack.fn_803140B4();
        fn_80315FE0();
    }
    if (IsUnkI()) {
        SetActionMode(2);
    } else if (mActionMode != 9) {
        SetActionMode(6);
    }
}

void Em315Coffin::vfunc61() {
    SetControlMode(2);
    if (mStableStart != 0) {
        SetActionMode(12);
    } else {
        SetActionMode(6);
    }
}

void Em315Coffin::SetActionMode(int mode) {
    if (mUnk12A7_04) {
        return;
    }
    int previousMode = mActionMode;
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
    mAIData.mUnkE2 = 23;
    switch (mode) {
    case 6:
        mUnk14CC_40 = 1;
        break;
    case 7:
        mAIData.mPointMove.fn_80128930(mAIData.mTarget, mPosition, 0);
        mAIData.mPointMove.mUnk28 = mUnk64->mUnk30;
        mAIData.mPointMove.fn_801255C8();
        mUnk14CC_40 = 1;
        break;
    case 8:
        mAIData.mUnkE2 = 4;
        mUnk14CC_40 = 1;
        break;
    case 9:
        fn_805A4F20(322, 1.0f, 0.0f, 0, 1);
        mUnk14CC_40 = 0;
        mUnk14C8 = BattleTask::instance_->GetHitId();
        mWideAttack.fn_803140B4();
        mDrainAttack.fn_803140B4();
        mUnk161C = mAIData.mTarget;
        mUnk15F8 = mUnk161C->mPosition;
        mUnk1604.Set(0.0f, 0.0f, 0.0f);
        break;
    case 10:
        fn_805A4F20(325, 1.0f, 0.0f, 0, 1);
        mUnk14CC_40 = 0;
        mRayAttack.fn_803140B4();
        break;
    case 11:
        mUnk14CC_40 = 1;
        break;
    case 12:
        fn_805A4F20(43, 0.0f, 0.0f, 0, 1);
        mUnk14CC_40 = 0;
        break;
    case 13:
        fn_805A4F20(43, 1.0f, 0.0f, 0, 1);
        mUnk14CC_40 = 0;
        break;
    case 2:
        if (IsUnkI() && previousMode != 2) {
            SetDead();
        }
        fn_805A4F20(46, 1.0f, 0.0f, 0, 1);
        mUnk14CC_40 = 0;
        break;
    }
    if (mActionMode == 7 || mActionMode == 8) {
        mUnkFC0 = mAIData.mTarget;
    } else {
        mUnkFC0 = 0;
    }
}

void Em315Coffin::vfunc63() {
    mActionTimer++;
    if (mStableStart != 0) {
        if (mAIData.mUnkC0 > 0) {
            mStableStart = 0;
            mAlpha.Start(1.0f, 30.0f, 1.0f);
            SetActionMode(13);
        }
        return;
    }
    if (mAlpha.IsActive()) {
        mAlpha.Update();
        if (mUnk1658 != 0) {
            atn::Color color = ToColor(mUnk1658->mUnk18);
            color.a = mAlpha.mValue;
            mUnk1658->SetUnk18(ToGXColor(color));
        }
    }
    if (IsUnkD() && mActionMode != 6 && mActionMode != 2 && mActionMode != 9 && mActionMode != 13) {
        if (mAIData.mUnkC0 == 0 || mAIData.mTarget == 0 || mAIData.mTarget->mAIData.mUnkC0 == 0) {
            SetActionMode(6);
        } else if (mAIData.mTarget != mAIData.mPrevTarget) {
            SetActionMode(6);
        }
    }
    switch (mActionMode) {
    case 6:
        if (mAIData.mUnkC0 != 0 && mAIData.mTarget != 0 && mAIData.mTarget->mAIData.mUnkC0 != 0) {
            SetActionMode(7);
        }
        vfunc64();
        break;
    case 7:
        if (mUnk14CC_80) {
            if ((mAIData.mTarget->mPosition - mPosition).GetSquareLength() < 1.2f * (1.2f * (mUnk64->mUnk30 * mUnk64->mUnk30))) {
                SetActionMode(8);
            } else {
                SetActionMode(7);
            }
        }
        vfunc64();
        break;
    case 8:
        if ((mAIData.mTarget->mPosition - mPosition).GetSquareLength() > 2.0f * (2.0f * (mUnk64->mUnk30 * mUnk64->mUnk30))) {
            SetActionMode(7);
        } else if (mWideAttack.mTimer <= 0 && mSurroundCharas.size() >= 2) {
            SetActionMode(9);
        } else if (mRayAttack.mTimer <= 0 && mAIData.mTarget->mUnk12A6_04 && mAIData.mTarget->mStatus.mUnk0C == 0) {
            if (mAIData.mTarget->mCtrlMode != 6 || mAIData.mTarget->mUnk560 != 0x7A) {
                mAIData.mTarget->fn_80164168(mFrame, mRayAttack.mSkillId);
                fn_805A4A20(mCatchNotifyFlag, mAIData.mTarget->mType == 0 ? -1 : mAIData.mTarget->mUnk58);
            }
            mAIData.mTarget->fn_8016F530(this);
            SetActionMode(10);
        } else if (mDrainAttack.mTimer <= 0 &&
                   (mAIData.mTarget->mSurroundCharas.size() < 2 || mAIData.mTarget->mStatus.mUnk0C != 0)) {
            if (mAIData.mTarget->fn_8016F4D8(this) ? true : mAIData.mTarget->fn_8016F530(0) != 0) {
                mAIData.mTarget->fn_8016F530(this);
                SetActionMode(9);
            }
        }
        vfunc64();
        break;
    case 9:
        if (mUnk14CC_80) {
            SetActionMode(8);
        }
        vfunc64();
        break;
    case 10:
        if (mUnk14CC_80) {
            SetActionMode(8);
        }
        vfunc64();
        break;
    case 11:
        vfunc64();
        break;
    case 12:
        vfunc64();
        break;
    case 13:
        if (mUnk14CC_80) {
            SetActionMode(6);
        }
        vfunc64();
        break;
    case 2:
        fn_805A40BC();
        if (!mUnk14CC_80) {
            vfunc64();
        }
        break;
    default:
        SetActionMode(6);
        break;
    }
}

void Em315Coffin::vfunc64() {
    float speed = 0.0f;
    float speedRate = 1.0f;
    atn::Vector3 rotation = mRotation;
    bool isLookAtTarget = false;
    if (mCtrlMode == 2) {
        switch (mActionMode) {
        case 6:
            mUnk14CC_80 = 1;
            break;
        case 7: {
            mAIData.mPointMove.fn_80126214();
            atn::Vector3 direction = mAIData.mPointMove.GetUnk58();
            speed = direction.fn_8000D3A4();
            if (speed > 0.0001f) {
                rotation = atn::fn_80011034(direction.GetNormalize());
            }
            if (mAIData.mPointMove.GetUnk2C()) {
                mUnk14CC_80 = 1;
            }
            break;
        }
        case 8:
            if (mAIData.mTarget != 0) {
                isLookAtTarget = true;
                atn::Vector3 difference = mAIData.mTarget->GetPosition() - mPosition;
                speed = difference.fn_8000D3A4();
                if (speed < 0.0001f) {
                    speed = 0.0f;
                    rotation = mRotation;
                } else {
                    difference.fn_800F7FF0();
                    if (speed < 0.8f * mUnk64->mUnk30) {
                        speed = speed < 20.0f ? 1.0f : 0.5f;
                        rotation = atn::fn_80011034(-difference);
                    } else if (speed > 1.2f * mUnk64->mUnk30) {
                        speed = 1.0f;
                        rotation = atn::fn_80011034(difference);
                    } else if (Config::GetInstance()->GetSurround().mEnabled) {
                        atn::Vector3 goal = BattleTask::GetInstance()->fn_80109950(this);
                        atn::Vector3 toGoal = goal - mPosition;
                        speed = toGoal.fn_8000D3A4();
                        if (speed > 0.0f) {
                            toGoal.fn_800F7FF0();
                        }
                        if (speed < 3.0f) {
                            if (speed > 0.0f) {
                                rotation = atn::fn_80011034(toGoal);
                            } else {
                                rotation = mRotation;
                            }
                            speed = 0.0f;
                        } else if (speed > 10.0f) {
                            if (difference.fn_8013C394(toGoal).y >= 0.0f) {
                                rotation = atn::fn_80011034(atn::Vector3(0.0f, 1.0f, 0.0f).fn_8013C394(difference));
                            } else {
                                rotation = atn::fn_80011034(difference.fn_8013C394(atn::Vector3(0.0f, 1.0f, 0.0f)));
                            }
                        } else {
                            rotation = atn::fn_80011034(toGoal);
                        }
                        speedRate = Config::GetInstance()->GetSurround().mMoveSpeedRatio;
                    } else {
                        speed = 0.0f;
                        rotation = atn::fn_80011034(difference);
                    }
                }
            }
            break;
        case 9: {
            mModel.SetMotionSpeed(0, GetStatus()->fn_8012DB04());
            float frame = mModel.GetMotionFrame(0);
            if (mActionState == 0) {
                atn::Vector3 hips = mModel.GetNodeMatrix("hips")->GetTranslation();
                mUnk15F8 = mUnk161C->GetPosition() - fn_8014052C() * 10.0f;
                atn::ColliEntry entry;
                atn::Vector3 start = mUnk15F8;
                start.y += 1.0f;
                atn::Vector3 end = start;
                end.y -= 20.0f;
                if (fn_801404F8()->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
                    mUnk15F8.y = entry.mUnk04.y;
                }
                if (mUnk15F8.y - mPosition.y >= 35.0f) {
                    mUnk14CC_80 = 1;
                } else {
                    atn::Vector3 direction = mUnk15F8 - hips;
                    mUnk1604 = atn::fn_80011034(direction);
                    mUnk1604.x -= (float)M_PI / 2;
                    float step = atn::RenderConfig::GetInstance()->GetFrameStep() * GetStatus()->fn_8012DB04();
                    mPosition.y += step;
                    mRotation.y = mUnk1604.y;
                    mRotation.x += step * (0.15f * atn::NormalizeAngle(mUnk1604.x - mRotation.x));
                    if (frame >= 25.0f) {
                        mUnk1610 = mPosition;
                        mActionState++;
                    }
                }
            } else if (mActionState == 1) {
                if (frame >= 36.0f) {
                    mPosition = atn::Lerp(mUnk1610, mUnk15F8, MIN(1.0f, (frame - 35.0f) / 4.0f));
                }
                if (frame >= 39.0f) {
                    BattleTask::GetInstance()->Explode(this, db::GetSkill(mWideAttack.mSkillId), mUnk14C8,
                                                       mColliCapsule.GetStart(), lbl_807C7030, 0.0f, 0, 30, -1, -1, 1.0f);
                    mActionState++;
                }
                if (mModel.GetMotionNo(0) != 322) {
                    mUnk14CC_80 = 1;
                }
            } else {
                if (frame >= 43.0f) {
                    mModel.SetMotionSpeed(0, 1.0f);
                } else if (frame >= 39.999f) {
                    mModel.SetMotionSpeed(0, 0.1f);
                }
                if (frame >= mModel.GetMotionEndFrame(0) || mModel.GetMotionNo(0) != 322) {
                    mUnk14CC_80 = 1;
                }
            }
            return;
        }
        case 10:
            if (mAIData.mTarget != 0) {
                atn::Vector3 difference = mAIData.mTarget->GetPosition() - mPosition;
                if (!(atn::fn_80011220(difference.GetSquareLength()) < FLT_EPSILON)) {
                    difference.fn_800F7FF0();
                }
                rotation = atn::fn_80011034(difference);
                float frame = mModel.GetMotionFrame(0);
                if (mActionState == 0) {
                    if (frame >= mModel.GetMotionEndFrame(0)) {
                        mActionState++;
                        mActionTimer = 0;
                        mModel.SetMotion(0, 326, 0.0f, 1, 1, 0.1f, 1);
                        fn_80315964();
                    }
                } else if (mActionState == 1) {
                    int ctrlMode = mAIData.mTarget->GetCtrlMode();
                    int action = mAIData.mTarget->GetUnk560();
                    if (mActionTimer >= mFrame || ctrlMode != 6 || action != 0x7A) {
                        mActionState++;
                        mActionTimer = 0;
                        mModel.SetMotion(0, 327, 0.0f, 0, 1, 0.1f, 1);
                        mRayAttack.fn_803140B4();
                        mDrainAttack.fn_803140B4();
                        fn_80315FE0();
                        atn::EffectManager::GetInstance()->GroupClear(this, 0, 1);
                    }
                } else if (frame >= mModel.GetMotionEndFrame(0)) {
                    mUnk14CC_80 = 1;
                    mAIData.mTarget->fn_8016F5EC(this);
                }
            }
            break;
        case 11: {
            mAIData.mPointMove.fn_80126214();
            atn::Vector3 direction = mAIData.mPointMove.GetUnk58();
            speed = direction.fn_8000D3A4();
            if (speed > 0.0001f) {
                rotation = atn::fn_80011034(direction.GetNormalize());
            }
            if (mAIData.mPointMove.GetUnk2C()) {
                mUnk14CC_80 = 1;
            }
            break;
        }
        case 12:
            return;
        case 13: {
            float frame = mModel.GetMotionFrame(0);
            if (frame >= mModel.GetMotionEndFrame(0)) {
                mUnk14CC_80 = 1;
            }
            break;
        }
        case 2: {
            float frame = mModel.GetMotionFrame(0);
            if (frame >= mModel.GetMotionEndFrame(0)) {
                atn::EffectManager::GetInstance()->fn_8031564C(1);
                atn::EffectManager::GetInstance()->fn_800F7FA8(0, 0);
                atn::EffectManager::GetInstance()->PlayEfp(mUnk1620, 0, mPosition, mRotation, 3.0f);
                atn::EffectManager::GetInstance()->fn_8031564C(0);
                atn::SE::Play("SE_BTCOM_023", mPosition, 1.0f, 0, -1);
                mUnk14CC_80 = 1;
            }
            break;
        }
        }
    } else {
        fn_805A4258();
        return;
    }
    if (isLookAtTarget && GetUnkFC0() != 0) {
        fn_80140588(speed, rotation, mMoveSpeed * speedRate);
    } else {
        fn_8013CB68(speed, rotation, mMoveSpeed * speedRate, 0);
    }
}

void Em315Coffin::fn_80315654() {
    mUnk620 = mUnk5B0;
    mUnk614 = mPosition + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 start(mPosition.x, mPosition.y + mUnk620, mPosition.z);
    const atn::Matrix3x4* hips = mModel.GetNodeMatrix("hips");
    if (hips != 0) {
        start = hips->GetTranslation();
    }
    atn::Vector3 end;
    end = start;
    atn::Vector3 offset(0.0f, mUnk5B4 - 2.0f * mUnk620, 0.0f);
    atn::Matrix3x4 matrix = atn::EulerMatrix(mRotation);
    offset.fn_80011410(matrix);
    end += offset;
    mColliCapsule.Set(start, end, mUnk620);
    mColliCapsule.SetAttribute(0x80);
}

void Em315Coffin::fn_80315964() {
    fn_80315FE0();
    atn::Vector3 start = mColliCapsule.GetEnd();
    atn::Vector3 end = mAIData.mTarget->mColliCapsule.GetEnd();
    atn::Vector3 direction = end - start;
    float length = direction.fn_8000D3A4();
    if (!(atn::fn_80011220(length) < FLT_EPSILON)) {
        direction.fn_800F7FF0();
    }
    atn::eff::nbEffGroup(this, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1564, &mModel, 1.0f);
    atn::EffectManager::instance_->PlayEfp(mUnk157C, &mAIData.mTarget->mModel, 1.0f);
    mUnk1588 = atn::TransMatrix(start);
    mUnk1588.Rotate(atn::fn_80011034(direction));
    mUnk1588.Scale(1.0f, 1.0f, length / 20.0f);
    atn::EffectManager::instance_->PlayEx(&mUnk1570, -1, 5, &mUnk1588, 0, 0, 1.0f, 0, 0, -1, 1);
}

void Em315Coffin::fn_80315FE0() {
    if (atn::EffectManager::instance_->GroupCheck(this, 0)) {
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
    }
}

void Em315Coffin::SetMindows(atn::MindowsFolder* folder) {
    char name[0x100];
    sprintf(name, "Em315 Coffin[%d]\0", mUnk58);
    folder = mUnk165C.CreateFolder(folder, name);
    fn_805A5224(folder);
    atn::MindowsFolder* drainFolder = folder->AddFolder("DrainAttack");
    drainFolder->AddInt("SkillId", &mDrainAttack.mSkillId, 0, 99999, 1, 0, 0);
    drainFolder->AddInt("CoolTime", &mDrainAttack.mCoolTime, 0, 99999, 1, 0, 0);
    atn::MindowsFolder* wideFolder = folder->AddFolder("WideAttack");
    wideFolder->AddInt("SkillId", &mWideAttack.mSkillId, 0, 99999, 1, 0, 0);
    wideFolder->AddInt("CoolTime", &mWideAttack.mCoolTime, 0, 99999, 1, 0, 0);
    atn::MindowsFolder* rayFolder = folder->AddFolder("RayAttack");
    rayFolder->AddInt("SkillId", &mRayAttack.mSkillId, 0, 99999, 1, 0, 0);
    rayFolder->AddInt("CoolTime", &mRayAttack.mCoolTime, 0, 99999, 1, 0, 0);
    rayFolder->AddInt("Frame", &mFrame, 0, 99999, 1, 0, 0);
}

float Em315Coffin::vfunc38() {
    return atn::math::DegreeToRadian(210.0f);
}
