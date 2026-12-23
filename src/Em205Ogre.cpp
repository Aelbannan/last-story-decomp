#include "Em205Ogre.h"

#include <boost/bind.hpp>
#include <float.h>
#include <macros.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "SkillEffectManager.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlWall.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

extern "C" {
float PSVECMag(const Vec* v);
void fn_80128930(CharaPointMove* pointMove, const CharaTask* target, const atn::Vector3* position, int a);
void fn_80128A30(CharaPointMove* pointMove, const atn::Vector3* target, const atn::Vector3* position, int a, float b);
void fn_801255C8(CharaPointMove* pointMove);
void fn_80126214(CharaPointMove* pointMove);
float fn_8012DB04(const CharaStatus* status);                         // speed of the motions
int fn_80093C8C(const atn::ModelBase* model, const char* material);   // is the material visible
GimmickCommon* fn_803EEE10(GimmickManager* manager, int id, int no);  // finds a gimmick
void fn_800CB6B0(atn::SoundHandle* sound, float distance, int a);
int fn_80599C94(const SkillEffect* effect, const CharaTask* chara);   // does the effect apply to the character
}

static inline float Length(const atn::Vector3& v) {
    return PSVECMag((const Vec*)&v);
}

// Rotation that points along a direction. Inlined, the name is descriptive.
static inline atn::Vector3 GetDirectionRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation = direction;
    atn::DirectionToRotation(rotation);
    return rotation;
}

Em205Ogre::Em205Ogre(atn::Task* parent, const gs::NpcSetPoint* point)
    : SpecialEnemyBase(parent, point), mUnk14D8(0.0f, 0.0f, 0.0f), mAttackDistance(40.0f), mSkillId(1040),
      mSwingSkillId(1041), mSpitSkillId(1042), mWaitFrame(90), mHealCircle(0), mUnk14FC(0), mHealCircleMoveHpMin(0),
      mHealCircleMoveHpMax(100), mUnk150C(0) {
    mStatus.mUnk18 &= ~0x40;
    // Both literals are followed by a second zero in the string pool (0x80746837, 0x80746863).
    char name[0x100];
    char path[0x100];
    if (fn_805A3D6C(name, point->mUserData)) {
        sprintf(path, "/database/chara/special/%s\0", name);
    } else {
        sprintf(path, "/database/chara/special/db_em205_00_00.csv\0");
    }
    mUnk14B4.VFunc01(path);
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        MapTask* map = GameTask::instance_->GetCurrentMap();
        if (map->GetMapType() == 2 && map->GetMapId() == 10 && map->GetMapSubId() == 2) {
            mUnk1514.reset(new (MEMORY_TAG_3, "", "", 0) atn::EffFile);
            mUnk1514->LoadRequest("/data/eff/gm001_000a02.eff");
        }
    }
    mUnk12AB_10 = 1;
    mUnk149C = 4.0f;
}

bool Em205Ogre::Query() {
    if (fn_8013655C()) {
        return false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        return false;
    }
    if (mUnk14B4.IsLoading()) {
        return false;
    }
    if (mUnk1514 && mUnk1514->IsLoading()) {
        return false;
    }
    fn_802B7AF8((const char*)mUnk14B4.GetBuffer(), mUnk14B4.GetSize());
    mUnk149C = 2.5f * mScale.y;
    if (mUnk1438 != 0) {
        mUnk1438->SetTaskPause(0);
        mUnk1438->FreezeTask();
    }
    vfunc61();
    mStatus.mUnk18 |= 0x8;
    mStatus.mUnk18 |= 0x200;
    mStatus.mUnk18 |= 0x8000;
    mStatus.mUnk18 |= 0x800000;
    mStatus.mUnk18 |= 0x1000000;
    mStatus.mUnk18 |= 0x2000000;
    return true;
}

void Em205Ogre::fn_802B7AF8(const char* text, unsigned int size) {
    atn::Csv csv(text, size);
    do {
        const char* cell = csv.GetNextCell();
        if (strcmp(cell, "SkillId") == 0) {
            mSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "SwingSkillId") == 0) {
            mSwingSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "SpitSkillId") == 0) {
            mSpitSkillId = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "WaitFrame") == 0) {
            mWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackDistance") == 0) {
            mAttackDistance = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "HealCircleMoveHpMin") == 0) {
            mHealCircleMoveHpMin = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "HealCircleMoveHpMax") == 0) {
            mHealCircleMoveHpMax = atoi(csv.GetNextCell());
        }
    } while (csv.NextLine());
}

void Em205Ogre::LoopExecute() {
    if (!mUnk12A7_04 || !IsUnkD()) {
        vfunc63();
        fn_802B9C5C();
    }
    fn_8014C540();
    if ((mFlags & 1) != 1 && !mUnk12A4_02) {
        fn_80145334();
    }
    fn_802B98B0();
}

void Em205Ogre::Draw() { fn_80149A30(); }

bool Em205Ogre::vfunc65(AttackInfo& info) {
    mUnk1510 = 0;
    if (info.mUnk40 == 1) {
        info.mUnk0C |= 0x80;
        mUnk1510 = 1;
    } else if (mActionMode == 9 && mActionState <= 1) {
        info.mUnk10 *= 0.0f;
    }
    return true;
}

void Em205Ogre::DamagedSub(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        SetActionMode(2);
        return;
    }
    if (mUnk1510 != 0 || mActionMode != 9 || mActionState > 1) {
        SetActionMode(6);
    }
    fn_805A418C(info);
}

void Em205Ogre::StartGuarded(int a) {
    SetActionMode(6);
    CharaTask::StartGuarded(1);
}

void Em205Ogre::vfunc61() {
    SetControlMode(2);
    SetActionMode(6);
}

// Turns the attack towards the current target, or straight ahead without one. Inlined, the name is descriptive.
inline void Em205Ogre::SetAttackDirection() {
    mUnk14D4 = mAIData.mTarget;
    if (mUnk14D4 != 0) {
        mUnk14D8 = mUnk14D4->mPosition - mPosition;
        mUnk14D8.y = 0.0f;
        if (!((float)__fabs(mUnk14D8.GetSquareLength()) < FLT_EPSILON)) {
            PSVECNormalize((const Vec*)&mUnk14D8, (Vec*)&mUnk14D8);
        }
    } else {
        mUnk14D8.Set(0.0f, 0.0f, 1.0f);
        atn::Matrix3x4 matrix = atn::RotMatrix('y', mRotation.y);
        PSMTXMultVec(matrix.m, (const Vec*)&mUnk14D8, (Vec*)&mUnk14D8);
    }
}

void Em205Ogre::SetActionMode(int mode) {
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
            SetControlMode(2);
            break;
        case 8: {
            mUnk14D4 = mAIData.mTarget;
            fn_80128930(&mAIData.mPointMove, mUnk14D4, &mPosition, 0);
            float distance = MAX(3.0f * mUnk5B0, mAttackDistance);
            mAIData.mPointMove.mUnk28 = 0.8f * distance;
            fn_801255C8(&mAIData.mPointMove);
            mUnk14CC_40 = 1;
            SetControlMode(2);
            break;
        }
        case 9:
            SetAttackDirection();
            fn_805A4F20(348, 1.0f, 0.0f, 0, 1);
            mUnk14CC_40 = 0;
            SetControlMode(6);
            mUnk560 = 4;
            break;
        case 10:
            SetAttackDirection();
            fn_805A4F20(319, 1.0f, 0.0f, 0, 1);
            mUnk14CC_40 = 0;
            SetControlMode(6);
            mUnk560 = 4;
            break;
        case 11:
            if (mHealCircle != 0) {
                fn_80128A30(&mAIData.mPointMove, &mHealCircle->mPosition, &mPosition, 8, 0.0f);
                mAIData.mPointMove.mUnk28 = 0.75f * mHealCircle->GetRadius();
                fn_801255C8(&mAIData.mPointMove);
                mUnk14FC = 1;
            } else {
                SetActionMode(6);
                break;
            }
            mUnk14CC_40 = 1;
            SetControlMode(2);
            break;
        case 2:
            if ((mStatus.mUnk0C & 0x20) == 0x20 && prevMode != 2) {
                SetDead();
            }
            fn_805A4F20(46, 1.0f, 0.0f, 0, 1);
            mUnk14CC_40 = 0;
            SetControlMode(2);
            break;
    }
}

// Remaining hit points in percent, at least 1 while there are any. Inlined, the name is descriptive.
inline int Em205Ogre::GetHpPercent() const {
    int percent = 100.0f * (mStatus.mUnkE8.mUnk84 > 0 ? mStatus.mHP / mStatus.mUnkE8.mUnk84 : 0.0f);
    if (percent <= 0 && mStatus.mHP > 0.0f) {
        percent = 1;
    }
    return percent;
}

// Should the ogre go to a healing circle, or stay in it. Inlined, the name is descriptive.
inline bool Em205Ogre::IsHealCircleMove() const {
    int percent = GetHpPercent();
    if (mUnk14FC != 0) {
        if (percent >= mHealCircleMoveHpMax) {
            return false;
        }
    } else {
        if ((mUnk1374 & 1) == 1) {
            return false;
        }
        if (percent >= mHealCircleMoveHpMin) {
            return false;
        }
    }
    return mHealCircle != 0;
}

void Em205Ogre::vfunc63() {
    mActionTimer++;
    if (IsUnkD() && mActionMode != 6 && !vfunc60()) {
        SetActionMode(6);
        if (mControl.get() == 0 && mCtrlMode == 6) {
            SetControlMode(2);
        }
    }
    if (IsUnkD() && mAIData.mUnkC0 != 0) {
        if (mUnk14FC == 0) {
            if (IsHealCircleMove()) {
                SetActionMode(11);
            }
        } else if (!IsHealCircleMove()) {
            SetActionMode(6);
            mUnk14FC = 0;
        }
    }
    switch (mActionMode) {
        case 6:
            if (mCtrlMode == 2 && vfunc60()) {
                SetActionMode(8);
            }
            if (mControl.get() == 0 && mCtrlMode == 6) {
                SetControlMode(2);
            }
            vfunc64();
            break;
        case 7: {
            atn::Vector3 difference = mAIData.mTarget->mPosition - mPosition;
            if (difference.GetSquareLength() < mAttackDistance * mAttackDistance) {
                SetActionMode(9);
            } else if (mUnk14FC == 0 && mUnk14CC_80) {
                SetActionMode(8);
            }
            vfunc64();
            break;
        }
        case 8:
            if (mAIData.mTarget != mUnk14D4) {
                SetActionMode(8);
            } else {
                atn::Vector3 difference = mUnk14D4->mPosition - mPosition;
                float distance = MAX(3.0f * mUnk5B0, mAttackDistance);
                if (difference.GetSquareLength() < distance * distance) {
                    SetActionMode(9);
                } else {
                    if (fn_80093C8C(&mModel, "op_02_mask") == 0 && mActionTimer % 30 == 0 && rand() % 4 == 0) {
                        SetActionMode(10);
                    }
                    if (mUnk14CC_80) {
                        SetActionMode(8);
                    }
                }
            }
            vfunc64();
            break;
        case 9:
        case 10:
            if (mUnk14CC_80) {
                SetActionMode(7);
            }
            vfunc64();
            break;
        case 11:
            if (mUnk14CC_80) {
                SetActionMode(7);
            }
            vfunc64();
            break;
        case 2:
            fn_805A40BC();
            break;
        case 3:
        case 4:
            vfunc64();
            break;
        default:
            SetActionMode(6);
            break;
    }
}

void Em205Ogre::vfunc64() {
    atn::Vector3 rotation = mRotation;
    float distance = 0.0f;
    float moveRate = 1.0f;
    float speed = MAX(fn_8012DB04(&mStatus), 0.5f);
    if (mCtrlMode == 2) {
        switch (mActionMode) {
            case 6:
                fn_805A4258();
                break;
            case 7:
                if (mActionTimer > mWaitFrame) {
                    mUnk14CC_80 = 1;
                }
                break;
            case 8:
            case 11: {
                fn_80126214(&mAIData.mPointMove);
                if (mAIData.mPointMove.mUnk2C != 0) {
                    mUnk14CC_80 = 1;
                }
                atn::Vector3 move = mAIData.mPointMove.mUnk58;
                distance = move.GetSquareLength();
                if (distance > 0.0001f) {
                    rotation = GetDirectionRotation(move.GetNormalize());
                } else {
                    rotation = mRotation;
                }
                if (mActionMode == 11) {
                    moveRate = 1.25f;
                }
                moveRate *= fn_8012DB04(&mStatus);
                break;
            }
        }
    } else if (mUnk560 == 4) {
        switch (mActionMode) {
            case 9: {
                rotation = GetDirectionRotation(mUnk14D8);
                if (mActionState >= 2) {
                    float moveSpeed = mMoveSpeed;
                    atn::Vector3 move(0.0f, 0.0f, 0.30769232f * moveSpeed);
                    atn::Matrix3x4 matrix;
                    PSMTXRotRad(matrix.m, 'y', mRotation.y);
                    PSMTXMultVec(matrix.m, (const Vec*)&move, (Vec*)&move);
                    float motionRate = mModel.mUnk350;
                    float step = atn::RenderConfig::instance_->mFrameStep * motionRate;
                    step *= speed;
                    mPosition += move * step;
                }
                mModel.SetMotionSpeed(0, speed);
                if (mActionState == 0) {
                    if (mModel.GetMotionFrame(0) >= 26.0f) {
                        mActionState++;
                        const db::Skill* skill = db::GetSkill(mSkillId);
                        BattleTask::instance_->Attack(0, 0, this, skill, BattleTask::instance_->GetHitId(), 0.0f, 30,
                                                      -1);
                        if (mUnk1514) {
                            GimmickCommon* gimmick =
                                GimmickManager::instance_ != 0 ? fn_803EEE10(GimmickManager::instance_, 1051, 1) : 0;
                            if (gimmick != 0) {
                                atn::Vector3 position = gimmick->Slot19();
                                position.y = gimmick->mPosition.y;
                                atn::EffectManager::instance_->GroupClear(this, 0, 1);
                                fn_80232B7C(this, 0);
                                atn::EffectManager::instance_->PlayEx(mUnk1514.get(), -1, 0, 0, &position, 0, 1.0f, 0,
                                                                      0, -1, 1);
                                atn::SoundHandle sound =
                                    atn::SE::Play("SE_DG010_014", gimmick->Slot19(), 1.5f, 0, -1);
                                fn_800CB6B0(&sound, 500.0f, 1);
                            }
                        }
                    }
                } else if (mActionState == 1) {
                    if (mModel.GetMotionFrame(0) >= 35.0f) {
                        if (mAIData.mTarget != 0) {
                            SetAttackDirection();
                        }
                        if (mUnk14D4 != 0) {
                            mModel.SetMotion(0, 349, 0.0f, 0, 1, 0.1f, 1);
                            mActionState++;
                        } else {
                            mActionState = -1;
                        }
                    }
                } else if (mActionState == 2) {
                    if (mModel.GetMotionFrame(0) >= 20.0f) {
                        mUnk14C8 = BattleTask::instance_->GetHitId();
                        mActionState++;
                    }
                } else if (mActionState == 3) {
                    const db::Skill* skill = db::GetSkill(mSwingSkillId);
                    float rate = MIN(MAX((mModel.GetMotionFrame(0) - 20.0f) / 7.0f, 0.0f), 1.0f);
                    float range = (float)M_PI;  // the swing covers half a turn
                    BattleTask::instance_->Attack(0, 0, this, skill, mUnk14C8, (float)M_PI / 2 - rate * range, 30, -1);
                    if (mModel.GetMotionFrame(0) >= 27.0f) {
                        mActionState++;
                    }
                } else if (!mModel.mMotionSets[0].mLoop) {
                    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                        mUnk14CC_80 = 1;
                    }
                } else {
                    mUnk14CC_80 = 1;
                }
                break;
            }
            case 10: {
                rotation = GetDirectionRotation(mUnk14D8);
                mModel.SetMotionSpeed(0, speed);
                if (mActionState == 0) {
                    if (mModel.GetMotionFrame(0) >= 20.0f) {
                        mActionState++;
                        const db::Skill* skill = db::GetSkill(mSpitSkillId);
                        atn::Vector3 position = mPosition + atn::Vector3(0.0f, 10.0f, 0.0f);
                        const atn::Matrix3x4* head = mModel.GetNodeMatrix("head");
                        if (head != 0) {
                            position = head->GetTranslation();
                        }
                        atn::Vector3 throwDirection = mUnk14D8;
                        if (mUnk14D4 != 0) {
                            throwDirection = mUnk14D4->mColliCapsule.GetEnd() - position;
                            if (!((float)__fabs(throwDirection.GetSquareLength()) < FLT_EPSILON)) {
                                PSVECNormalize((const Vec*)&throwDirection, (Vec*)&throwDirection);
                            }
                        }
                        BattleTask::instance_->Throw(this, skill, position, throwDirection, 0, 0, 0, 0.0f, 1.0f);
                    }
                } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mUnk14CC_80 = 1;
                }
                break;
            }
            default:
                mUnk14CC_80 = 1;
                break;
        }
    } else {
        fn_805A4258();
        return;
    }
    fn_8013CB68(distance, rotation, mMoveSpeed * moveRate, 0);
}

// Moves the collision to the nodes of the model.
void Em205Ogre::fn_802B98B0() {
    atn::Vector3 position = mPosition;
    const atn::Matrix3x4* reference = mModel.GetNodeMatrix("reference");
    if (reference != 0) {
        position = reference->GetTranslation();
    }
    mUnk620 = mUnk5B0;
    mUnk614 = position + mUnk5A4;
    mUnk614.y += mUnk620;
    atn::Vector3 start = mUnk614;
    if (mActionMode == 9 && mActionState >= 2) {
        const atn::Matrix3x4* left = mModel.GetNodeMatrix("leftfoot");
        const atn::Matrix3x4* right = mModel.GetNodeMatrix("rightfoot");
        if (left != 0 && right != 0) {
            start = (left->GetTranslation() + right->GetTranslation()) / 2.0f;
            start.y = mUnk614.y;
        }
    }
    atn::Vector3 end;
    int neck = mModel.GetNodeNoByName("neck", 0);
    if (neck > -1) {
        end = mModel.mUnk008.mNodeMtx[neck].GetTranslation();
        end.y -= 1.0f;
    } else {
        end = start;
        end.y += mUnk5B4 - 2.0f * mUnk620;
    }
    mColliCapsule.Set(start, end, mUnk620);
    mUnk1420 = 1.2f * (end.y - start.y + 2.0f * mUnk620);
}

void Em205Ogre::SetMindows(atn::MindowsFolder* folder) {
    char name[0x100];
    sprintf(name, "Em205 Ogre[%d]", mUnk58);
    fn_805A5224(mUnk1508.CreateFolder(folder, name));
}

// Looks for the nearest healing circle that applies to the ogre.
void Em205Ogre::fn_802B9C5C() {
    float nearest = 1e16f;
    mHealCircle = 0;
    if (SkillEffectManager::instance_ != 0) {
        for (unsigned int i = 0; i < 32; i++) {
            SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
            if (effect != 0 && effect->IsActive() && fn_8021A984(effect->mSkill) && fn_80599C94(effect, this)) {
                float distance = Length(effect->mPosition - mPosition) - 0.75f * effect->GetRadius();
                if (distance < nearest) {
                    mHealCircle = effect;
                    nearest = distance;
                }
            }
        }
    }
}

void Em205Ogre::InitDamageSphere() {
    DamageSphere sphere;
    mDamageSpheres.clear();
    sphere.mRadius = mUnk5B0;
    sphere.mPosition = mPosition + mUnk5A4;
    sphere.mPosition.y += sphere.mRadius;
    mDamageSpheres.push_back(sphere);
    mDamageSpheres.push_back(sphere);
    mUnk12A8_20 = 0;
}

void Em205Ogre::UpdateDamageSphere() {
    if (mDamageSpheres.size() < 2) {
        return;
    }
    mDamageSpheres[0].mRadius = mColliCapsule.mShape.mRadius;
    mDamageSpheres[0].mPosition = mColliCapsule.mShape.mStart;
    mDamageSpheres[1].mRadius = 0.5f * mColliCapsule.mShape.mRadius;
    mDamageSpheres[1].mPosition = mColliCapsule.mShape.mEnd;
    mDamageSpheres[1].mPosition.y += 0.5f * mColliCapsule.mShape.mRadius;
}

bool Em205Ogre::GetWallSlashTarget(atn::Vector3& target) const {
    if (mActionMode == 2) {
        return false;
    }
    target = mDamageSpheres[1].mPosition;
    return true;
}

boost::function<void()> Em205Ogre::GetSpecialWallSlashFunc(CharaTask* chara) {
    atn::Vector3 target;
    GetWallSlashTarget(target);
    atn::Vector3 direction = static_cast<chr::ControlMoveCursor*>(chara->mControl.get())->GetUnk14();
    return boost::bind(&CharaTask::SetProgramControl, chara,
                       new (MEMORY_TAG_0, "", "", 0) chr::ControlWallSlash(chara, target, &direction));
}

Em205Ogre::~Em205Ogre() {}
