#include "Bullet.h"

#include <boost/function.hpp>
#include <float.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "CharaTask.h"
#include "Config.h"
#include "EventHookList.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "NpcManager.h"
#include "NpcTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "Random.h"
#include "ReplayBuffer.h"
#include "SkillEffectManager.h"
#include "atn/ColliUtil.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/static_vector.h"
#include "db/Database.h"

extern "C" {
void fn_8023A098(atn::EffectManager* manager, const Bullet* key, int group, unsigned int flags);
void fn_8059B670(SkillEffectManager* manager, const db::Skill* skill, CharaTask* owner, CharaTask* target,
                 const atn::Vector3& position, const atn::Vector3& rotation, float scale,
                 const boost::function<void(SkillEffect*)>& callback);
}

static const char* const SE_NAMES[] = {"SE_BTCOM_006", "SE_BTCOM_007", "SE_BTCOM_016", "SE_SP015_001", "SE_BTCOM_102", 0};

Bullet::Bullet()
    : mFlags(0),
      mPosition(0.0f, 0.0f, 0.0f),
      mUnk14(0.0f, 0.0f, 0.0f),
      mVelocity(0.0f, 0.0f, 0.0f),
      mUnk78(0.0f),
      mUnk7C(0),
      mUnk84(0),
      mOwner(0),
      mUnk8C(0),
      mUnk94(-1.0f),
      mUnk9C(0) {
    mMatrix.SetIdentity();
}

Bullet::~Bullet() {}

void Bullet::fn_8010EE78(const BulletParam& param, const atn::Vector3& position, const atn::Vector3& direction,
                         CharaTask* owner, int hitId, unsigned int flags, float speed) {
    mUnk84 = 0;
    mOwner = owner;
    mUnk8C = 0;
    mUnk90 = owner->mType;
    fn_8010F018(param, position, direction, hitId, flags, 1, speed);
    BulletEvent event;
    event.mOwner = owner;
    event.mSkill = param.mSkill->mId;
    event.mPosition = position;
    event.mDirection = direction;
    event.mFlags = flags;
    event.mHoming = 0;
    EventHookList::Instance().Call(12, this, &event);
}

void Bullet::fn_8010EFC8(const BulletParam& param, const atn::Vector3& position, const atn::Vector3& direction,
                         SkillEffect* effect, int hitId, unsigned int flags, float speed) {
    mUnk84 = 1;
    mOwner = 0;
    mUnk8C = effect;
    fn_8010F018(param, position, direction, hitId, flags, 1, speed);
}

void Bullet::fn_8010EFF0(const BulletParam& param, const atn::Vector3& position, const atn::Vector3& direction,
                         int ownerType, int hitId, unsigned int flags, float speed) {
    mUnk84 = 0;
    mOwner = 0;
    mUnk8C = 0;
    mUnk90 = ownerType;
    fn_8010F018(param, position, direction, hitId, flags, 1, speed);
}

void Bullet::fn_8010F018(const BulletParam& param, const atn::Vector3& position, const atn::Vector3& direction,
                         int hitId, unsigned int flags, int arg5, float speed) {
    mFlags = flags | 0x10000;
    mParam = param;
    if (speed > 0.0f) {
        mSpeed = speed;
    } else {
        mSpeed = mParam.mSkill->mEffect.mUnk38;
    }
    mVelocity = direction * mSpeed;
    mPosition = position;
    mUnk14 = position;
    mUnk78 = 0.0f;
    mUnk9C = 0;
    fn_8010F4BC();
    atn::EffectManager::GetInstance()->SetUnkB8(3);
    if (param.mEff != 0) {
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::GetInstance()->PlayEx(param.mEff, -1, 5, &mMatrix, 0, 0, 1.0f, 0, 0, -1, 1);
    }
    atn::EffectManager::GetInstance()->SetUnkB8(0);
    if (hitId < 0) {
        mUnk7C = BattleTask::instance_->GetHitId();
    } else {
        mUnk7C = hitId;
    }
    mUnk94 = -1.0f;
    mUnk98 = param.mUnk10;
    if (param.mUnk10 > 0) {
        mFlags |= 0x40000;
    }
    if (arg5 != 0 && GameTask::GetInstance()->mReplayBuffer != 0) {
        ReplayBulletCommand command;
        command.mType = ReplayBulletCommand::TYPE_FIRE;
        command.mParam = param;
        command.mPosition = position;
        command.mDirection = direction;
        command.mOwner = mOwner;
        command.mUnk3C = mUnk8C;
        command.mBullet = this;
        GameTask::instance_->mReplayBuffer->fn_805706C4(command);
    }
}

void Bullet::fn_8010F26C(const BulletParam& param) {
    atn::EffectManager::GetInstance()->SetUnkB8(3);
    if (param.mEff != 0) {
        atn::eff::nbEffGroup(this, 0);
        atn::EffectManager::instance_->PlayEx(param.mEff, -1, 5, &mMatrix, 0, 0, 1.0f, 0, 0, -1, 1);
    }
    atn::EffectManager::GetInstance()->SetUnkB8(0);
}

void Bullet::vfunc1(int arg0, int arg1) {
    mFlags &= ~0x30000;
    mFlags |= 0x2000000;
    fn_8010F41C();
    if (arg0 != 0 && GameTask::instance_->mReplayBuffer != 0) {
        ReplayBulletCommand command;
        command.mType = ReplayBulletCommand::TYPE_END;
        command.mBullet = this;
        GameTask::instance_->mReplayBuffer->fn_805706C4(command);
    }
}

void Bullet::fn_8010F41C() {
    atn::EffectManager::GetInstance()->SetUnkB8(3);
    int clear = (mFlags & 0x40) != 0;
    atn::EffectManager::GetInstance()->GroupClear(this, 0, clear);
    atn::EffectManager::GetInstance()->GroupClear(this, 10, clear);
    atn::EffectManager::GetInstance()->GroupClear(this, 1, 1);
    atn::EffectManager::GetInstance()->GroupClear(this, 11, 1);
    atn::EffectManager::GetInstance()->SetUnkB8(0);
}

void Bullet::fn_8010F4BC() {
    if (mUnk94 >= 0.0f && (mFlags & 0x20) == 0x20 && mUnk9C != 0) {
        const atn::Matrix3x4* matrix = mUnk9C->GetModel()->GetNodeMatrix("spine");
        if ((mFlags & 0x80000) == 0x80000) {
            atn::Vector3 translation = matrix->GetTranslation();
            atn::Matrix3x4 rotation(*matrix);
            rotation.fn_8010F668();
            atn::Vector3 angle = atn::fn_80011034(atn::Vector3(0.0f, 0.0f, -1.0f).fn_8010F6FC(rotation));
            mMatrix.SetIdentity();
            mMatrix.fn_8010F67C(translation);
            mMatrix.Rotate(angle);
        } else if (matrix != 0) {
            atn::Matrix3x4 rotation(*matrix);
            atn::Vector3 position = mPosition.fn_8010F6FC(*matrix);
            rotation.fn_8010F668();
            atn::Vector3 direction = mVelocity.fn_8010F6FC(rotation);
            atn::Vector3 angle = atn::fn_80011034(direction.GetNormalize());
            mMatrix.SetIdentity();
            mMatrix.fn_8010F67C(position);
            mMatrix.Rotate(angle);
        }
    } else {
        atn::Vector3 angle = atn::fn_80011034(mVelocity.GetNormalize());
        mMatrix.SetIdentity();
        mMatrix.fn_8010F67C(mPosition);
        mMatrix.Rotate(angle);
    }
}

// Inlined in the two functions that use it; the name is descriptive.
inline void Bullet::Explode(const atn::Vector3& position, const atn::Vector3& direction) {
    atn::Vector3 rotation = atn::fn_80011034(direction);
    int hit = 0;
    if ((mFlags & 0x1000) == 0x1000) {
        BattleTask::GetInstance()->fn_800FB1BC(mOwner, mParam.mSkill, position, rotation, 0, 0, 1.0f);
    } else {
        hit = BattleTask::GetInstance()->Explode(mOwner, mParam.mSkill, mUnk7C, position, rotation, mParam.mUnk00, 0, 30,
                                                 -1, -1, mParam.mUnk18);
    }
    GameTask::instance_->fn_80373164(mOwner, position, hit);
}

void Bullet::vfunc2() {
    float step = atn::RenderConfig::instance_->mFrameStep;
    if (mUnk94 >= 0.0f) {
        mFlags |= 0x20000;
        fn_8010F4BC();
        mUnk94 -= step;
        if (mUnk94 <= 0.0f) {
            if ((mFlags & 0x100000) == 0x100000 && mParam.mUnk08 != 0) {
                atn::Vector3 position = mUnk9C != 0 ? atn::GetTranslation(mMatrix) : mPosition;
                atn::Vector3 direction =
                    mUnk9C != 0 ? atn::GetRotationMatrix(mMatrix) * atn::Vector3(0.0f, 0.0f, 1.0f) : mVelocity;
                Explode(position, direction);
            }
            vfunc1(1, 0);
        }
        return;
    }
    if (mUnk98 > 0) {
        fn_8010F4BC();
        mUnk98--;
        return;
    }
    if (mUnk78 >= mParam.mSkill->mEffect.mUnk30 || (mParam.mUnk14 > 1.0f && mUnk78 >= mParam.mUnk14)) {
        if ((mParam.mSkill->mUnkAC & 0x10000) == 0x10000 || (mParam.mUnk14 > 1.0f && mUnk78 >= mParam.mUnk14)) {
            atn::ColliEntry entry;
            entry.mPosition = entry.mUnk04 = mPosition;
            entry.mUnk1C = entry.mUnk28 = -mVelocity.GetNormalize();
            entry.mUnk00 = 1;
            fn_80110858(entry);
        }
        vfunc1(1, 0);
        return;
    }
    mUnk14 = mPosition;
    mPosition += mVelocity * step;
    mUnk78 += mSpeed * step;
    if ((mParam.mSkill->mUnk02 == 1 || mParam.mSkill->mUnk02 == 5) &&
        ((mParam.mSkill->mUnkAC & 0x8000) != 0x8000 || (mFlags & 0x10) != 0x10)) {
        mVelocity.y += step * (-98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030));
    }
    if ((mFlags & 0x800000) == 0x800000) {
        if (mVelocity.y < 0.0f) {
            mVelocity.y *= 0.8f;
        }
        mVelocity.y += 5.0f * (step * -(-98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030)));
    }
    fn_8010F4BC();
    if ((mFlags & 0x200000) != 0x200000) {
        if (mUnk84 == 0) {
            if (mParam.mSkill->mUnk02 == 6) {
                fn_801120B0();
            } else {
                fn_801100A0();
            }
        } else if (mUnk84 == 1) {
            fn_80112174();
        }
    }
}

void Bullet::vfunc3(const atn::Matrix3x4* matrix) {
    float step = atn::RenderConfig::instance_->mFrameStep;
    if (mUnk94 >= 0.0f) {
        mUnk94 -= step;
        if (mUnk94 <= 0.0f) {
            vfunc1(1, 0);
        }
        return;
    }
    mUnk14 = mPosition;
    mPosition += mVelocity * step;
    mUnk78 += mSpeed * step;
    if (mParam.mSkill->mUnk02 == 1 || mParam.mSkill->mUnk02 == 5) {
        mVelocity.y += -98.1f / (float)(Config::instance_->mUnk030 * Config::instance_->mUnk030);
    }
    fn_8010F4BC();
}

void Bullet::fn_801100A0() {
    if (SkillEffectManager::instance_ != 0 && fn_8021A8D0(mParam.mSkill) == 0) {
        SkillEffect* effect = SkillEffectManager::GetInstance()->fn_8059C5E0(0, 0, 0x400000);
        if (effect != 0 && effect->mOwner != 0 && mOwner != 0 && effect->mOwner->fn_8016F3D0(mOwner, 1) == 0) {
            atn::ColliSegment segment;
            segment.mStart = mUnk14;
            segment.mEnd = mPosition;
            atn::Sphere sphere;
            sphere.mCenter = effect->mPosition;
            sphere.mRadius = effect->GetRadius() * 1.1f;
            atn::ColliEntry entry;
            if ((segment.mStart - segment.mEnd).GetSquareLength() > 2.0f &&
                atn::fn_8005361C(&entry, segment, sphere) != 0) {
                atn::SE::Play(SE_NAMES[4], mOwner->GetPosition(), 0.75f, 0, -1);
                atn::Vector3 normal = entry.mPosition - sphere.mCenter;
                if (!(atn::fn_80011220(normal.GetSquareLength()) < FLT_EPSILON)) {
                    normal.fn_800F7FF0();
                }
                mVelocity.fn_8000D3A4();
                float dot = normal.fn_801A03E8(mVelocity);
                atn::Vector3 velocity = mVelocity - normal * 2.0f * dot;
                velocity += mVelocity * 0.75f;
                velocity += mVelocity.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f)) * (RANDOM_RATE() * 0.4f - 0.2f);
                velocity.fn_800F7FF0();
                velocity *= mVelocity.fn_8000D3A4();
                if ((mFlags & 0x400) == 0x400) {
                    vfunc6(effect->mOwner, entry.mPosition, velocity);
                    vfunc1(1, 0);
                } else {
                    mVelocity = velocity;
                    mPosition = entry.mPosition + mVelocity;
                    fn_8010F4BC();
                }
                return;
            }
            if ((mPosition - sphere.mCenter).GetSquareLength() < sphere.mRadius * sphere.mRadius) {
                atn::SE::Play(SE_NAMES[4], mOwner->GetPosition(), 0.75f, 0, -1);
                vfunc1(1, 0);
                return;
            }
        }
    }
    unsigned int mask = 6;
    if ((mFlags & 2) == 2) {
        mask |= 0x40000000;
    }
    if ((mFlags & 0x200) == 0x200) {
        mask |= 0x80000000;
    }
    if (mOwner != 0 && mOwner->mType == 3 && mUnk78 <= 4.0f * mSpeed) {
        mask |= 0x40000000;
    }
    atn::ColliEntry entry;
    const atn::ColliBase* ignore = &mOwner->mColliCapsule;
    if ((mParam.mSkill->mUnkAC & 0x8000) == 0x8000 && mUnk78 > mSpeed) {
        ignore = 0;
    }
    int hit;
    if ((mFlags & 0x10) == 0x10) {
        hit = lbl_8087EE98->fn_8004D388(&entry, mUnk14, mPosition - mUnk14, mParam.mSkill->mEffect.mUnk44, mask, ignore, 0);
    } else {
        hit = lbl_8087EE98->fn_8004ED34(&entry, mUnk14, mPosition, mask, ignore, 0);
    }
    if (hit != 0 && (mFlags & 0x800) == 0x800 && (entry.mUnk3C & 1) != 1 && (entry.mUnk3C & 2) != 2) {
        hit = 0;
    }
    if (hit != 0 && (mFlags & 0x2000) == 0x2000 && (entry.mUnk3C & 2) == 2 && entry.mOwner->GetOwner() != vfunc7()) {
        hit = 0;
    }
    if (hit != 0) {
        fn_80110858(entry);
    }
}

CharaTask* Bullet::vfunc7() {
    return 0;
}

void Bullet::vfunc6(CharaTask* chara, const atn::Vector3& position, atn::Vector3 direction) {
    atn::Vector3 target = mOwner->GetTargetPosition(2);
    direction = target - position;
    direction.GetNormalize();
    BattleTask::instance_->Throw(chara, mParam.mSkill, position, direction, 0, 0, 0, 0.0f, 1.0f);
}

// Inlined in the next function; the name is descriptive.
inline void Bullet::Stick(const atn::Matrix3x4& matrix) {
    atn::Matrix3x4 inverse = atn::GetInverse(matrix);
    mPosition.fn_80011410(inverse);
    if (mPosition.fn_8000D3A4() > 1.5f) {
        mPosition.fn_800F7FF0();
        mPosition *= 1.5f;
    }
    inverse.fn_8010F668();
    mVelocity.fn_80011410(inverse);
}

void Bullet::fn_80110858(const atn::ColliEntry& entry) {
    atn::Vector3 move = mPosition - mUnk14;
    atn::Vector3 direction(0.0f, 0.0f, 0.0f);
    if (move.IsZero()) {
        move.z = 1.0f;
    }
    direction = move.GetNormalize();
    int hit = 1;
    int type = 2;
    if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) == 2) {
        type = 0;
        mUnk9C = (CharaTask*)entry.mOwner->GetOwner();
        if (vfunc5(mUnk9C, entry.mPosition) != 0) {
            return;
        }
    } else if (entry.mOwner != 0 && (entry.mOwner->GetFlags() & 8) == 8) {
        if ((mFlags & 0x80) != 0x80 && (mParam.mUnk08 == 0 || (mParam.mUnk08 != 0 && mParam.mSkill->mEffect.mUnk4C == 0))) {
            int damage = mParam.mSkill->mEffect.mUnk08;
            if (mOwner != 0) {
                damage += (int)(mParam.mSkill->mEffect.mUnk14 * mOwner->mStatus.mUnkE8.mUnk00);
            }
            int power = mParam.mSkill->mEffect.mUnk28;
            GimmickDamageParam param;
            memset(&param, 0, sizeof(param));
            param.mUnk00 = damage;
            param.mUnk1C = direction;
            param.mUnk10 = entry.mPosition;
            param.mUnk2C = mParam.mSkill;
            param.mUnk28 = mOwner;
            GimmickCommon* gimmick = (GimmickCommon*)entry.mOwner->GetOwner();
            switch (gimmick->GetKind()) {
            case 1:
                if (power >= 2) {
                    int id = gimmick->mId % 1000;
                    if (id == 58 || id == 107 || id == 123) {
                        gimmick->Slot15(&param);
                    } else if (BattleTask::instance_ != 0 && !BattleTask::instance_->fn_8010D7B4(mParam.mSkill)) {
                        gimmick->Slot15(&param);
                    }
                    type = 2;
                }
                break;
            case 49:
                gimmick->Slot15(&param);
                type = 6;
                break;
            case 16:
            case 34:
            case 41:
            case 48:
                gimmick->Slot15(&param);
                type = 2;
                break;
            }
        }
    } else if (entry.mUnk28.y > 0.9f) {
        type = 3;
    }
    if (hit == 0) {
        return;
    }
    hit = mUnk9C != 0;
    atn::Vector3 position = entry.mPosition;
    atn::Vector3 rotation = atn::fn_80011034(entry.mUnk28);
    if ((mParam.mSkill->mUnkAC & 0x8000) == 0x8000) {
        if (mUnk9C == 0) {
            if ((mFlags & 0x10) == 0x10) {
                return;
            }
            if (entry.mUnk28.y > 0.9f) {
                mPosition = entry.mUnk04 + entry.mUnk28;
                mFlags |= 0x12;
                mVelocity.Set(0.0f, 0.0f, 1e-9f);
                mSpeed = 1.0f;
                mUnk78 = mParam.mSkill->mEffect.mUnk30 - 15.0f * (30.0f * mSpeed);
                fn_8010F4BC();
                atn::EffectManager::GetInstance()->SetUnkB8(3);
                atn::EffectManager::GetInstance()->fn_8023A108(this, 0, 1);
                atn::EffectManager::GetInstance()->fn_8023A108(this, 10, 1);
                atn::EffectManager::GetInstance()->GroupSetFlag(this, 0, 2);
                atn::EffectManager::GetInstance()->GroupSetFlag(this, 10, 2);
                atn::EffectManager::GetInstance()->SetUnkB8(0);
            } else {
                atn::Vector3 normal = entry.mUnk28.fn_801A03E8(mVelocity) * entry.mUnk28;
                atn::Vector3 tangent = mVelocity - normal;
                mVelocity = -normal * 0.2f + tangent * 0.2f;
                mSpeed = mVelocity.fn_8000D3A4();
                mPosition = entry.mUnk04 + entry.mUnk28;
            }
            return;
        }
        mFlags |= 0x200000;
        mFlags &= ~0x10;
        mFlags &= ~2;
        mVelocity.y = 0.0f;
        if (mVelocity.GetSquareLength() > 1.0f) {
            mVelocity *= -1.0f;
            mVelocity.fn_800F7FF0();
        } else {
            mVelocity = mUnk9C->fn_8014052C().CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f)) + mUnk9C->fn_8014052C();
            mVelocity.fn_800F7FF0();
        }
        mVelocity = (mVelocity + atn::Vector3(0.0f, 2.5f, 0.0f)) * 0.5f;
        mSpeed = mVelocity.fn_8000D3A4();
        mUnk78 = mParam.mSkill->mEffect.mUnk30 - 30.0f * mSpeed;
        type = -1;
        atn::EffectManager::GetInstance()->SetUnkB8(3);
        fn_8023A098(atn::EffectManager::instance_, this, 0, 2);
        fn_8023A098(atn::EffectManager::instance_, this, 10, 2);
        atn::EffectManager::GetInstance()->SetUnkB8(0);
    }
    if (mParam.mUnk08 != 0 && (mFlags & 0x80) != 0x80) {
        if (mParam.mSkill->mEffect.mUnk4C == 0) {
            Explode(position, entry.mUnk28);
        } else {
            mFlags |= 0x100024;
            atn::SE::Play(SE_NAMES[3], position, 1.0f, 0, -1);
            if (mUnk9C != 0 && (mFlags & 0x80) != 0x80 && mParam.mSkill->mEffect.mUnk5C > 0) {
                const db::Skill* skill = db::GetSkill(mParam.mSkill->mEffect.mUnk5C);
                int hitId = BattleTask::GetInstance()->GetHitId();
                int no = BattleTask::GetInstance()->fn_800FC1D0(mOwner, mUnk9C, skill, hitId, position, 0, mUnk90);
                BattleTask::GetInstance()->fn_800FDB20(mOwner, mUnk9C, no, skill, hitId, position,
                                                       (mPosition - mUnk14).GetNormalize(), mParam.mUnk00, 10);
            }
        }
    } else {
        if (mUnk9C != 0 && (mFlags & 0x80) != 0x80) {
            int no = BattleTask::GetInstance()->fn_800FC1D0(mOwner, mUnk9C, mParam.mSkill, mUnk7C, position, 0, mUnk90);
            if (no >= 0) {
                atn::Vector3 way = mPosition - mUnk14;
                if (way.IsZero()) {
                    way = mUnk9C->fn_8014052C();
                } else {
                    way.fn_800F7FF0();
                }
                type = BattleTask::GetInstance()->fn_800FDB20(mOwner, mUnk9C, no, mParam.mSkill, mUnk7C, position, way,
                                                              mParam.mUnk00, 10);
            }
            if ((mParam.mSkill->mUnkAC & 0x8000) == 0x8000) {
                type = -1;
            }
        }
        if (type != 0 && (mFlags & 0x1000000) == 0x1000000) {
            type = -1;
        }
        if (type >= 0) {
            atn::Vector3 angle = atn::fn_80011034(-direction);
            if (type == 0 && mUnk9C != 0 && mUnk9C->IsUnkI()) {
                BattleTask::GetInstance()->fn_80101434(position, angle, mParam.mSkill->mUnkC4, 1);
            } else {
                BattleTask::GetInstance()->fn_80101434(position, angle, mParam.mSkill->mUnkC4, type);
            }
            if (mParam.mSkill != 0 && mParam.mSkill->mUnkB0 == 1466) {
                atn::SE::Play(SE_NAMES[3], position, 1.0f, 0, -1);
            } else if (type == 0) {
                atn::SE::Play(SE_NAMES[0], position, 1.0f, 0, -1);
            } else if (type == 4) {
                atn::SE::Play(SE_NAMES[2], position, 1.0f, 0, -1);
            } else {
                atn::SE::Play(SE_NAMES[1], position, 1.0f, 0, -1);
            }
        }
        const db::Skill* skill = db::GetSkill(mParam.mSkill->mEffect.mUnk58);
        if (skill != 0 && fn_8021A960(skill) != 0 && (mFlags & 0x80) != 0x80) {
            fn_8059B670(SkillEffectManager::instance_, skill, mOwner, mUnk9C, position, rotation, 1.0f,
                        boost::function<void(SkillEffect*)>());
        }
        GameTask::instance_->fn_80373164(mOwner, entry.mUnk04, hit);
    }
    if ((mParam.mSkill->mUnkAC & 0x8000) != 0x8000 && mParam.mSkill->mUnk02 != 9) {
        if ((mFlags & 4) == 4) {
            if ((mFlags & 0x20) == 0x20) {
                mUnk94 = (float)mParam.mSkill->mEffect.mUnk4C;
            } else {
                mUnk94 = 30.0f;
            }
        } else {
            vfunc1(1, 0);
        }
    }
    if (mParam.mSkill->mUnk02 != 9) {
        mPosition = entry.mPosition;
    }
    if ((mFlags & 0x20) == 0x20) {
        if (mUnk9C != 0 && mUnk9C->IsUnkD() && mUnk9C->GetUnk12A5_40() != 1) {
            atn::Vector3 way = mPosition - mUnk14;
            if (atn::fn_80011220(way.GetSquareLength()) < FLT_EPSILON) {
                way.Set(0.0f, 0.0f, 0.1f);
            }
            mUnk9C->fn_8015076C(mUnk7C, way.GetNormalize() * mParam.mUnk00, position, 1, 0, 0);
        }
        mPosition = position;
        if (mUnk9C != 0) {
            const atn::Matrix3x4* matrix = mUnk9C->GetModel()->GetNodeMatrix("spine");
            if (matrix != 0) {
                Stick(*matrix);
            }
        }
    }
    if (GameVoice::instance_ != 0 && rand() % 2 == 0 && mParam.mSkill->mId >= 328 && mParam.mSkill->mId <= 330 &&
        GameTask::instance_ != 0 && !GameTask::instance_->fn_80375184() && mOwner != 0) {
        atn::static_vector<CharaTask*, 16> charas;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (charas.full()) {
                break;
            }
            if (player != mOwner && player->IsLoading() == 0 && !player->IsFreezeTask() && player->mUnk7C != 0 &&
                (player->mPosition - mOwner->mPosition).GetSquareLength() < 10000.0f) {
                charas.push_back(player);
            }
        }
        for (NpcTask* npc = NpcManager::instance_->GetHead(); npc != 0; npc = npc->GetNext()) {
            if (charas.full()) {
                break;
            }
            if (npc != mOwner && npc->IsLoading() == 0 && !npc->IsFreezeTask() && npc->mUnk7C != 0 &&
                (npc->mPosition - mOwner->mPosition).GetSquareLength() < 10000.0f) {
                charas.push_back(npc);
            }
        }
        if (!charas.empty()) {
            GameVoice::instance_->fn_803EAA7C(charas[rand() % charas.size()], 7, 10.0f);
        }
    }
    if (GameTask::instance_ != 0 && mParam.mSkill != 0 && (mParam.mSkill->mUnkAC & 0x40000) == 0x40000) {
        GameTask::instance_->SetShake(15, 1.0f, 1.0f);
    }
}

void Bullet::fn_801120B0() {
    unsigned int mask = 0x80000006;
    if ((mFlags & 2) == 2) {
        mask |= 0x40000000;
    }
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, mUnk14, mPosition, mask, 0, 0) != 0) {
        BattleTask::GetInstance()->fn_800FB4B0(mOwner, mParam.mSkill, mUnk7C, mPosition, 0, 30, -1, 1);
        vfunc1(1, 0);
    }
}

void Bullet::fn_80112174() {
    unsigned int mask = 0x80000006;
    if ((mFlags & 2) == 2) {
        mask |= 0x40000000;
    }
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, mUnk14, mPosition, mask, 0, 0) != 0) {
        mUnk8C->fn_8059A000(entry.mPosition);
        vfunc1(1, 0);
    }
}

int Bullet::vfunc5(CharaTask* chara, const atn::Vector3& position) {
    return 0;
}
