#include "HomingBullet.h"

#include <math.h>

#include "BattleTask.h"
#include "CharaTask.h"
#include "EventHookList.h"
#include "GameTask.h"
#include "PlayerManager.h"
#include "ReplayBuffer.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "chr/ControlAttack.h"
#include "db/Database.h"

HomingBullet::HomingBullet() {}

void HomingBullet::vfunc8(const BulletParam& param, const atn::Vector3& position, const atn::Vector3& direction,
                          CharaTask* owner, const HomingParam& homing, unsigned int flags) {
    mUnk84 = 0;
    mOwner = owner;
    mUnk8C = 0;
    mUnk90 = owner->mType;
    mHoming = homing;
    float speed = homing.mSpeed;
    ShootMain(param, position, direction, homing.mHitId > 0 ? homing.mHitId : -1, flags, 0, speed);
    mUnkC4 = 0.0f;
    if (GameTask::Order()->mReplayBuffer != 0) {
        ReplayBulletCommand command;
        command.mType = ReplayBulletCommand::TYPE_FIRE_HOMING;
        command.mParam = param;
        command.mPosition = position;
        command.mDirection = direction;
        command.mOwner = mOwner;
        command.mUnk3C = 0;
        command.mBullet = this;
        GameTask::Order()->mReplayBuffer->AddBulletCommand(command);
    }
    BulletEvent event;
    event.mOwner = owner;
    event.mSkill = param.mSkill->mId;
    event.mPosition = position;
    event.mDirection = direction;
    event.mFlags = flags;
    event.mHoming = &mHoming;
    EventHookList::GetInstance()->Call(12, this, &event);
}

void HomingBullet::vfunc1(int record, int arg1) {
    int isFirst = (mFlags & 4) == 0;
    Bullet::vfunc1(0, arg1);
    if (isFirst) {
        if (GameTask::Order()->mReplayBuffer != 0) {
            ReplayBulletCommand command;
            command.mType = ReplayBulletCommand::TYPE_END_HOMING;
            command.mBullet = this;
            GameTask::Order()->mReplayBuffer->AddBulletCommand(command);
        }
    }
}

void HomingBullet::vfunc2() {
    float step = atn::RenderConfig::instance_->mFrameSpeed;
    if (mUnk94 >= 0.0f) {
        mUnk94 -= step;
        if (mUnk94 <= 0.0f) {
            vfunc1(1, 0);
        }
        return;
    }
    if (mUnk78 >= mParam.mSkill->mEffect.mDistance) {
        vfunc1(1, 0);
        return;
    }
    mUnk14 = mPosition;
    mPosition += mVelocity * step;
    mUnk78 += mSpeed * step;
    if (mHoming.mTarget == 0) {
        vfunc1(1, 0);
        return;
    }
    if (mHoming.IsActive()) {
        if (mHoming.mUnk18 > 0.0f) {
            mVelocity = mVelocity.GetNormalize() * mSpeed;
            mHoming.mUnk18 -= step;
        } else {
            atn::Vector3 goal = (mHoming.mTarget->mColliCapsule.GetStart() + mHoming.mTarget->mColliCapsule.GetEnd()) * 0.5f;
            if (mHoming.mUnk1C != 0) {
                const atn::Matrix3x4* matrix = mHoming.mTarget->mModel.GetNodeMtx(mHoming.mUnk1C);
                if (matrix != 0) {
                    goal = matrix->GetTranslation();
                }
            }
            atn::Vector3 to = goal - mPosition;
            float distance = to.GetLength();
            to.Normalize();
            atn::Vector3 direction = mVelocity;
            float speed = direction.GetLength();
            direction.Normalize();
            float dot = direction.Dot(to);
            if (dot >= cosf(mUnkC4)) {
                mVelocity = to * mSpeed;
                mUnkC4 = 0.0f;
            } else {
                atn::Vector3 axis = to.Cross(direction);
                if (!axis.IsZero()) {
                    direction.Transform(atn::RotMatrix(axis, -mUnkC4));
                }
                mVelocity = direction * mSpeed;
                mUnkC4 = MIN(mHoming.mUnk10, mUnkC4 + mHoming.mUnk10 * 0.1f);
            }
            if ((mFlags & 0x400000) == 0x400000 && distance < 1.5f * speed) {
                vfunc1(1, 0);
                return;
            }
        }
        mHoming.mUnk14 -= step;
        mSpeed += mHoming.mUnk04 * step;
        float limit = mHoming.mUnk0C + mParam.mSkill->mEffect.mBulletSpeed;
        if (mSpeed > limit) {
            mSpeed = limit;
        }
    }
    UpdateMatrix();
    if ((mFlags & 0x200000) != 0x200000) {
        if (mUnk84 == 0) {
            if (mParam.mSkill->mUnk02 == 6) {
                CheckMapHit();
            } else {
                CheckHits();
            }
        } else if (mUnk84 == 1) {
            CheckMapHitEffect();
        }
    }
}

void HomingBullet::vfunc3(const atn::Matrix3x4* matrix) {
    mMatrix = *matrix;
}

void HomingBullet::vfunc4() {}

void HomingBullet::fn_80441E8C(const atn::Vector3& direction, CharaTask* owner, CharaTask* target) {
    mUnk84 = 0;
    mOwner = owner;
    mUnk8C = 0;
    mUnk90 = owner->mType;
    mHoming.mTarget = target;
    mVelocity = direction * mSpeed;
    mUnk78 = 0.0f;
    mHoming.mUnk14 = 300.0f;
    mHoming.mUnk18 = 5.0f;
    mFlags &= ~0x200000;
    UpdateMatrix();
}

int HomingBullet::vfunc5(CharaTask* chara, const atn::Vector3& position) {
    if ((mFlags & 0x100) == 0x100 && chara->IsUnkD() && (chara->mGuard || chara->mType != 0)) {
        atn::Vector3 direction = mVelocity;
        direction.y = 0.0f;
        direction.Normalize();
        int type = chara->GetMagicGuardType(mOwner, mParam.mSkill, position, direction);
        if (type != 0) {
            atn::Vector3 textPosition;
            if (chara->GetDamageSphere(0) != 0) {
                textPosition = chara->GetDamageSphere(0)->mPosition;
            } else {
                textPosition = chara->mPosition;
            }
            textPosition += atn::Vector3(0.0f, 15.0f, 0.0f);
            unsigned int flags = 0x80008;
            Battle::ApplyResult result;
            result.mKind = 1;
            BattleTask::instance_->PopupDamage(result, textPosition, mOwner, chara, flags, 0);
            if (type == 2) {
                int condition = 0x2F;
                if (chara->IsPlayer()) {
                    condition = 0x2E;
                }
                BattleTask::instance_->fn_8010CF28(condition, chara, mOwner);
                chara->SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlHitBackBullet(chara, -mVelocity, this));
                mVelocity.Set(0.0f, 0.55f, 0.0f);
                mPosition = chara->mPosition + chara->GetFront() * 8.0f;
                mPosition.y += 13.0f;
                mHoming.mUnk14 = 0.0f;
                UpdateMatrix();
                mFlags |= 0x200000;
            } else if (type == 4) {
                CharaTask* target = mOwner;
                if (PlayerManager::instance_ != 0 && PlayerManager::instance_->GetCharaTop() != 0) {
                    target = PlayerManager::instance_->GetCharaTop();
                }
                if (target != 0) {
                    atn::Vector3 back = mVelocity;
                    back.y = 0.0f;
                    back.Normalize();
                    back.Transform(atn::RotMatrixY((float)M_PI));
                    back.y = 0.3f;
                    back.Normalize();
                    mHoming.mSpeed = 1.5f;
                    mHoming.mUnk18 = 0.0f;
                    mHoming.mUnk04 = 0.18f;
                    mHoming.mUnk10 = 0.03f * (float)M_PI;
                    mHoming.mUnk14 = 300.0f;
                    mHoming.mUnk0C = 2.3f;
                    float angle = 90.0f;
                    for (int i = 0; i < 2; i++) {
                        if (i % 2 == 0) {
                            mHoming.mTarget = target;
                        } else {
                            mHoming.mTarget = mOwner;
                        }
                        atn::Vector3 way(5.0f, 0.0f, 1.0f);
                        way.Transform(atn::RotMatrixZ(atn::math::DegreeToRadian(angle * i)));
                        way.Transform(atn::EulerMatrix(atn::GetRotationFromDirection(back)));
                        atn::Vector3 start = position + back * 5.0f;
                        int skillId = 1517;
                        if (mParam.mSkill->mAttributes[0] > 0.5f) {
                            skillId = 1517;
                        } else if (mParam.mSkill->mAttributes[1] > 0.5f) {
                            skillId = 1518;
                        } else if (mParam.mSkill->mAttributes[3] > 0.5f) {
                            skillId = 1519;
                        } else if (mParam.mSkill->mAttributes[4] > 0.5f) {
                            skillId = 1520;
                        }
                        BattleTask::Order()->Throw(chara, db::GetSkill(skillId), start, way, &mHoming, 0, 0, 0.0f, 1.0f);
                    }
                    if (chara->mBoss == 1 && GameTask::instance_ != 0 && GameTask::instance_->GetLocalFlag(204) == 0) {
                        GameTask::instance_->SetLocalFlag(204, 1);
                    }
                    atn::SE::Play("SE_DG036_015", 1.0f, 0, -1);
                    vfunc1(1, 0);
                }
            } else {
                int condition = 8;
                if (chara->IsPlayer()) {
                    condition = 7;
                }
                BattleTask::instance_->fn_8010CF28(condition, chara, mOwner);
                atn::Vector3 back = mVelocity;
                back.Normalize();
                back.x *= -1.0f;
                back.z *= -1.0f;
                back.y = type == 3 ? 0.01f : 1.0f;
                back.Normalize();
                back *= mVelocity.GetLength();
                mVelocity = back;
                mPosition = position;
                mFlags |= 0x200;
                mHoming.mUnk14 = 0.0f;
                UpdateMatrix();
                if (type == 1) {
                    float power = BattleTask::instance_->fn_8010B250(
                        mParam.mSkill->mEffect.mPower - chara->mStatus.mBaseParam.mPowerResist, 0);
                    atn::Vector3 speed = direction * power * 5.0f;
                    chara->StartControlGuard(speed, mOwner, 0.1f);
                    atn::SE::Play("SE_BTCOM_015", position, 2.0f, 0, -1);
                }
            }
            return 1;
        }
    }
    return 0;
}

void HomingBullet::vfunc6(CharaTask* chara, const atn::Vector3& position, atn::Vector3 direction) {
    mOwner->GetTargetPosition(2);
    mHoming.mTarget = mOwner;
    mHoming.mSpeed = 0.5f * mSpeed;
    BattleTask::instance_->Throw(chara, mParam.mSkill, position, direction, &mHoming, 0, 0, 0.0f, 1.0f);
}

CharaTask* HomingBullet::vfunc7() {
    return mHoming.mTarget;
}
