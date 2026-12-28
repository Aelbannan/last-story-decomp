#include "chr/ControlAttack.h"

#include <math.h>
#include <stdlib.h>

#include "BattleTask.h"
#include "GameBgm.h"
#include "GameVoice.h"
#include "HomingBullet.h"
#include "MP/Manager2.h"
#include "SetConfig.h"
#include "BattleEffSe.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "chr/ControlExtern.h"
#include "db/Skill.h"

namespace chr {

static const char* const sSoundNames[] = {
    "SE_BTCOM_001", "SE_BTCOM_001_2", "SE_BTCOM_001_3", "SE_BTCOM_078", "SE_BTCOM_102", "SE_SP011_001", "SE_SP011_002",
};

// First frame and speed of an attack motion for each 100 points of a status value.
struct MotionRate {
    float mFrame;
    float mSpeed;
};

static const MotionRate sMotionRate[] = {
    {0.0f, 1.0f}, {0.0f, 1.1f}, {0.0f, 1.2f}, {0.0f, 1.3f}, {0.0f, 1.4f}, {0.0f, 1.5f},
};

inline void ControlAttackBase::SetHitTimes() {
    atn::Model& model = *mOwner->GetModel();
    mUnk08 = fn_802097C4(model.GetMotion(model.GetMotionNo(0))->mHandle.GetName());
}

inline float ControlAttackBase::GetStartFrame() const {
    int level = MIN(5, MAX(0, mOwner->mStatus.mBaseParam.mAgi / 100));
    float frame = sMotionRate[level].mFrame;
    return frame * MIN(1.0f, mOwner->mModel.GetMotionSpeed(0));
}

int ControlAttackBase::VFunc07() {
    CharaTask* owner = mOwner;
    if (GetHitTimes() != 0) {
        float frame = owner->mModel.GetMotionFrame(0);
        for (int i = 0; i < mUnk08->mCount; i++) {
            if (mUnk08->mStart[i] <= frame && frame <= mUnk08->mEnd[i]) {
                return 1;
            }
        }
    } else {
        if (owner->mCtrlModeSub == 4 || owner->mCtrlModeSub == 5) {
            return owner->mModel.GetMotionFrame(0) >= 9.0f && owner->mModel.GetMotionFrame(0) <= 11.0f;
        } else if (owner->mCtrlModeSub == 8) {
            return owner->mModel.GetMotionFrame(0) >= 9.0f && owner->mModel.GetMotionFrame(0) <= 11.0f;
        } else if (owner->mCtrlModeSub == 7) {
            return owner->mModel.GetMotionFrame(0) >= 27.0f && owner->mModel.GetMotionFrame(0) <= 29.0f;
        } else if (owner->mCtrlModeSub == 11) {
            return owner->mModel.GetMotionFrame(0) >= 22.0f && owner->mModel.GetMotionFrame(0) <= 28.0f;
        } else {
            return owner->mModel.GetMotionFrame(0) >= 16.0f && owner->mModel.GetMotionFrame(0) <= 18.0f;
        }
    }
    return 0;
}

float ControlAttackBase::VFunc06() {
    CharaTask* owner = mOwner;
    if (GetHitTimes() != 0) {
        return mUnk08->mEnd[mUnk08->mCount - 1];
    }
    if (owner->mCtrlModeSub == 4 || owner->mCtrlModeSub == 5) {
        return 11.0f;
    } else if (owner->mCtrlModeSub == 8) {
        return 11.0f;
    } else if (owner->mCtrlModeSub == 7) {
        return 29.0f;
    } else if (owner->mCtrlModeSub == 11) {
        return 28.0f;
    } else {
        return 18.0f;
    }
}

int ControlAttackBase::VFunc08() const {
    CharaTask* owner = mOwner;
    if (mUnk08 != 0) {
        float frame = owner->mModel.GetMotionFrame(0);
        for (int i = 0; i < mUnk08->mCount; i++) {
            if (mUnk08->mStart[i] - 10.0f <= frame &&
                frame <= mUnk08->mStart[i]) {
                return 1;
            }
        }
    } else {
        if (owner->mCtrlModeSub == 4 || owner->mCtrlModeSub == 5) {
            return -1.0f <= owner->mModel.GetMotionFrame(0) && owner->mModel.GetMotionFrame(0) <= 9.0f;
        } else if (owner->mCtrlModeSub == 8) {
            return -1.0f <= owner->mModel.GetMotionFrame(0) && owner->mModel.GetMotionFrame(0) <= 9.0f;
        } else if (owner->mCtrlModeSub == 7) {
            return 17.0f <= owner->mModel.GetMotionFrame(0) && owner->mModel.GetMotionFrame(0) <= 27.0f;
        } else if (owner->mCtrlModeSub == 11) {
            return 12.0f <= owner->mModel.GetMotionFrame(0) && owner->mModel.GetMotionFrame(0) <= 22.0f;
        } else {
            return 6.0f <= owner->mModel.GetMotionFrame(0) && owner->mModel.GetMotionFrame(0) <= 16.0f;
        }
    }
    return 0;
}

int ControlAttackBase::VFunc10() {
    CharaTask* owner = mOwner;
    if (GetHitTimes() != 0) {
        float frame = owner->mModel.GetMotionFrame(0);
        for (int i = 0; i < GetHitTimes()->mCount; i++) {
            if (GetHitTimes()->mStart[i] <= frame && frame <= GetHitTimes()->mEnd[i]) {
                return i;
            }
        }
    }
    return 0;
}

int ControlAttackBase::VFunc09() {
    if (GetHitTimes() != 0) {
        return mUnk08->mCount;
    }
    return 1;
}

int ControlAttackBase::VFunc11() {
    if (GetHitTimes() != 0) {
        return mUnk08->mUnk28[VFunc10()];
    }
    return 0;
}

int ControlAttackBase::VFunc12(int a) {
    if (a != 0) {
        if (GetHitTimes() != 0) {
            return mUnk08->mUnk48[VFunc10()];
        }
        return -1;
    }
    if (GetHitTimes() != 0) {
        return mUnk08->mUnk38[VFunc10()];
    }
    return -1;
}

float ControlAttackBase::VFunc22() const {
    const CharaStatus& status = mOwner->mStatus;
    int level = MIN(5, MAX(0, status.mBaseParam.mAgi / 100));
    const MotionRate& rate = sMotionRate[level];
    float speed = rate.mSpeed;
    if (status.CheckCondition(0x40)) {
        speed *= MAX(0.3f, 1.0f - mOwner->GetStoneTimeRate());
    }
    if (status.CheckCondition(0x8000)) {
        speed *= 0.5f;
    }
    speed *= status.GetMotionSpeedRate();
    if ((mOwner->mStatus.mSkillFlags & 0x2000) == 0x2000) {
        speed *= BattleTask::instance_->fn_8010CA34();
    }
    if (SetConfig::instance_->mController.mAttackType != 0 && lbl_8087F610 != 0) {
        speed *= 0.85f;
    }
    return speed;
}

ControlAttack::ControlAttack(CharaTask* owner, const atn::Vector3& direction) : ControlAttackBase(owner, direction) {
    mOwner->mCtrlModeSub = 4;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, VFunc22());
    int motion = mOwner->mBaseMotions[19];
    if (mOwner->GetHide() != 0) {
        motion = mOwner->mBaseMotions[24];
        mUnk10 = mOwner->GetFront();
    } else {
        atn::Vector3 rotation(mOwner->GetDirection());
        atn::Vector3 ownerFront(mOwner->GetFront());
        float dot = direction.Dot(ownerFront);
        float front = cosf((float)M_PI / 180.0f * 35.0f);
        float back = cosf((float)M_PI / 180.0f * 70.0f);
        if (model.GetMotion(0x158) != 0) {
            if (dot > front) {
                int random = rand() % 2;
                int index = 20;
                if (random == 0) {
                    index = 19;
                }
                bool isUnk = false;
                if (mOwner->mType == 0 && SetConfig::instance_->mController.mAttackType != 0) {
                    isUnk = true;
                }
                int charaId = mOwner->mCharaId;
                if (charaId == 700022 || charaId == 700023) {
                    isUnk = false;
                }
                bool isUnkMotion = isUnk && mOwner->mSubArms == 0;
                if (isUnkMotion) {
                    motion = 0x162;
                } else {
                    motion = mOwner->mBaseMotions[index];
                }
            } else if (dot < -back) {
                float angle = atn::GetRotationFromDirection(direction).y;
                if (atn::NormalizeAngle(angle - rotation.y) > 0.0f) {
                    motion = 0x15A;
                } else {
                    motion = 0x15B;
                }
            } else {
                float angle = atn::GetRotationFromDirection(direction).y;
                if (atn::NormalizeAngle(angle - rotation.y) > 0.0f) {
                    motion = 0x158;
                } else {
                    motion = 0x159;
                }
            }
        }
    }
    model.SetMotion(0, motion, 0.0f, 0, 1, 0.2f, 1);
    model.SetMotionFrame(0, GetStartFrame());
    if (mOwner->mType == 0) {
        switch (mOwner->mCharaId) {
            case 700022: {
                int motionNo = model.GetMotionNo(0);
                if (motionNo == 0x156 || motionNo == 0x157) {
                    model.SetMotionFrame(0, 15.0f);
                }
                break;
            }
            case 700023: {
                int motionNo = model.GetMotionNo(0);
                if (motionNo == 0x156 || motionNo == 0x157) {
                    model.SetMotionFrame(0, 48.0f);
                }
                break;
            }
        }
    }
    BattleTask::instance_->fn_80106878(mOwner);
    SetHitTimes();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0, 0, 1.0f, 10.0f);
    }
}

int ControlAttack::VFunc01() {
    if (mOwner->mArmsNo < 0) {
        return 1;
    }
    atn::Model& model = *mOwner->GetModel();
    float frame = model.GetMotionFrame(0);
    float speed = model.GetMotionSpeed(0);
    if (frame < 6.0f && 6.0f <= frame + speed) {
        atn::SE::Play(sSoundNames[rand() % 3], mOwner->GetPosition(), 1.0f, 0, -1);
    }
    float move = 0.0f;
    if (mOwner->IsPlayer() && SetConfig::instance_->mController.mAttackType != 0 &&
        (model.GetMotionNo(0) == 0x162 || model.GetMotionNo(0) == 0x163)) {
        if (model.GetMotionFrame(0) > 4.0f && model.GetMotionFrame(0) <= 16.0f) {
            move = 1.0f;
        } else if (model.GetMotionFrame(0) > model.GetMotionEndFrame(0) - 3.0f) {
            mOwner->mInertia = 0.0f;
        }
    }
    if (mOwner->mType == 0 && mOwner->mCharaId == 700022 &&
        (model.GetMotionNo(0) == 0x156 || model.GetMotionNo(0) == 0x157)) {
        if (model.GetMotionFrame(0) < 72.0f) {
            if (model.GetMotionFrame(0) > 50.0f) {
                move = 1.0f;
            } else {
                move = 0.65f;
            }
        }
    }
    if (VFunc07() != 0 && mUnk0C == 0) {
        mUnk0C = 1;
    }
    mOwner->ControlActionSub(move, atn::GetRotationFromDirection(mUnk10), 1.0f, 0);
    mOwner->SetTwist(0.0f, 0.0f);
    return 0;
}

ControlAttackNext::ControlAttackNext(CharaTask* owner, const atn::Vector3& direction) : ControlAttackBase(owner, direction) {
    mOwner->mCtrlModeSub = 5;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, VFunc22());
    int motion = mOwner->mBaseMotions[19];
    if (mOwner->GetHide() != 0) {
        motion = mOwner->mBaseMotions[24];
    } else {
        atn::Vector3 rotation(mOwner->GetDirection());
        atn::Vector3 ownerFront(mOwner->GetFront());
        float dot = direction.Dot(ownerFront);
        float front = cosf((float)M_PI / 180.0f * 35.0f);
        float back = cosf((float)M_PI / 180.0f * 70.0f);
        bool isUnk = mOwner->IsPlayer() && !SetConfig::instance_->fn_801231B8();
        if (mOwner->GetCharaId() == 700022 || mOwner->GetCharaId() == 700023) {
            isUnk = false;
        }
        if (model.GetMotion(0x158) != 0) {
            if (dot > front) {
                int motionNo = model.GetMotionNo(0);
                if (motionNo == mOwner->mBaseMotions[19] || motionNo == 0x162) {
                    bool isUnkMotion = isUnk && mOwner->mSubArms == 0;
                    if (isUnkMotion) {
                        motion = 0x163;
                    } else {
                        motion = mOwner->mBaseMotions[20];
                    }
                } else {
                    bool isUnkMotion = isUnk && mOwner->mSubArms == 0;
                    motion = 0x162;
                    if (!isUnkMotion) {
                        motion = mOwner->mBaseMotions[19];
                    }
                }
            } else if (dot < -back) {
                float angle = atn::GetRotationFromDirection(direction).y;
                if (atn::NormalizeAngle(angle - rotation.y) > 0.0f) {
                    motion = 0x15A;
                } else {
                    motion = 0x15B;
                }
            } else {
                float angle = atn::GetRotationFromDirection(direction).y;
                if (atn::NormalizeAngle(angle - rotation.y) > 0.0f) {
                    motion = 0x158;
                } else {
                    motion = 0x159;
                }
            }
        }
    }
    model.SetMotion(0, motion, 0.0f, 0, 1, 0.2f, 1);
    model.SetMotionFrame(0, GetStartFrame());
    if (mOwner->mType == 0) {
        switch (mOwner->mCharaId) {
            case 700022:
                if (model.GetMotionNo(0) == 0x156 || model.GetMotionNo(0) == 0x157) {
                    model.SetMotionFrame(0, 15.0f);
                }
                break;
            case 700023:
                if (model.GetMotionNo(0) == 0x156 || model.GetMotionNo(0) == 0x157) {
                    model.SetMotionFrame(0, 48.0f);
                }
                break;
        }
    }
    BattleTask::instance_->fn_80106878(mOwner);
    SetHitTimes();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0, 0, 1.0f, 10.0f);
    }
}

int ControlAttackNext::VFunc01() {
    if (mOwner->mArmsNo < 0) {
        return 1;
    }
    atn::Model& model = *mOwner->GetModel();
    float frame = model.GetMotionFrame(0);
    float speed = model.GetMotionSpeed(0);
    if (frame < 6.0f && 6.0f <= frame + speed) {
        atn::SE::Play(sSoundNames[rand() % 3], mOwner->GetPosition(), 1.0f, 0, -1);
    }
    float move = 0.0f;
    if (mOwner->IsPlayer() && SetConfig::instance_->mController.mAttackType != 0 &&
        (model.GetMotionNo(0) == 0x162 || model.GetMotionNo(0) == 0x163)) {
        if (model.GetMotionFrame(0) > 4.0f && model.GetMotionFrame(0) <= 16.0f) {
            move = 1.0f;
        } else if (model.GetMotionFrame(0) > model.GetMotionEndFrame(0) - 3.0f) {
            mOwner->mInertia = 0.0f;
        }
    }
    if (mOwner->mType == 0 && mOwner->mCharaId == 700022 &&
        (model.GetMotionNo(0) == 0x156 || model.GetMotionNo(0) == 0x157)) {
        if (model.GetMotionFrame(0) < 72.0f) {
            if (model.GetMotionFrame(0) > 50.0f) {
                move = 1.0f;
            } else {
                move = 0.65f;
            }
        }
    }
    if (VFunc07() != 0 && mUnk0C == 0) {
        mUnk0C = 1;
    }
    mOwner->ControlActionSub(move, atn::GetRotationFromDirection(mUnk10), 1.0f, 0);
    mOwner->SetTwist(0.0f, 0.0f);
    return 0;
}

ControlAttackSetup::ControlAttackSetup(CharaTask* owner, int time) : ControlBase(owner), mUnk08((float)time) {
    mOwner->mCtrlModeSub = 0xC;
    atn::Model& model = mOwner->mModel;
    const CharaStatus& status = mOwner->mStatus;
    float speed = 1.0f;
    if (status.CheckCondition(0x40)) {
        speed *= MAX(0.3f, 1.0f - mOwner->GetStoneTimeRate());
    }
    if (status.CheckCondition(0x8000)) {
        speed *= 0.5f;
    }
    speed *= status.GetMotionSpeedRate();
    if ((mOwner->mStatus.mSkillFlags & 0x2000) == 0x2000) {
        speed *= BattleTask::instance_->fn_8010CA34();
    }
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, speed);
    model.SetMotion(0, 0x173, 0.0f, 0, 0, 0.1f, 1);
}

int ControlAttackSetup::VFunc01() {
    float step = atn::RenderConfig::instance_->mFrameSpeed;
    mUnk08 = mUnk08 - step;
    CharaTask* owner = mOwner;
    atn::Model& model = owner->mModel;
    if (owner->mModel.GetMotionFrame(0) > model.GetMotionEndFrame(0)) {
        model.SetMotion(0, 0x174, 0.0f, 1, 0, 0.1f, 1);
    }
    return 0;
}

ControlDashAttack::ControlDashAttack(CharaTask* owner, const atn::Vector3& target)
    : ControlAttackBase(owner, owner->GetFront()), mUnk1C(target) {
    mOwner->mCtrlModeSub = 6;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, mOwner->mBaseMotions[21], 0.0f, 0, 0, 0.1f, 1);
    mUnk28 = mOwner->GetPosition();
    mUnk10 = (mUnk1C - mUnk28).GetNormalize();
    SetHitTimes();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

int ControlDashAttack::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float move = 0.0f;
    float speed = 1.0f;
    if ((mOwner->GetPosition() - mUnk1C).GetLength() >= mOwner->mStatus.mBaseParam.mRange - 5.0f &&
        model.GetMotionFrame(0) < 23.0f) {
        move = 1.0f;
        speed *= 1.5f;
    }
    if (VFunc07() != 0 && mUnk0C == 0) {
        mUnk0C = 1;
    }
    mOwner->ControlActionSub(move, atn::GetRotationFromDirection(mUnk10), speed, 0);
    mOwner->SetTwist(0.0f, 0.0f);
    return 0;
}

ControlJumpAttack::ControlJumpAttack(CharaTask* owner, const atn::Vector3& target, const atn::Vector3& move)
    : ControlAttackBase(owner, owner->GetFront()), mUnk1C(target), mUnk34(move) {
    mOwner->mCtrlModeSub = 7;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, mOwner->mBaseMotions[23], 0.0f, 0, 0, 0.1f, 1);
    mUnk28 = mOwner->GetPosition();
    mUnk10 = (target - mUnk28).GetNormalize();
    SetHitTimes();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

int ControlJumpAttack::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float move = 0.0f;
    float speed = 1.0f;
    if (model.GetMotionFrame(0) <= 9.0f) {
        atn::Vector3 position(mOwner->GetPosition());
        position.y += 1.0f;
        position.x += mUnk34.x / 9.0f;
        position.z += mUnk34.z / 9.0f;
        mOwner->SetPosition(position);
        return 0;
    }
    if (model.GetMotionFrame(0) < 25.0f) {
        move = 1.0f;
        speed *= 1.5f;
    }
    if (VFunc07() != 0 && mUnk0C == 0) {
        mUnk0C = 1;
    }
    mOwner->ControlActionSub(move, atn::GetRotationFromDirection(mUnk10), speed, 0);
    mOwner->SetTwist(0.0f, 0.0f);
    return 0;
}

atn::Vector3 ControlJumpAttack::VFunc03() const {
    CharaTask* owner = mOwner;
    atn::Vector3 position(owner->mPosition);
    float frame = owner->mModel.GetMotionFrame(0);
    if (frame <= 20.0f) {
        position.y = mUnk28.y;
    } else if (frame <= 30.0f) {
        position.y = owner->mPosition.y + (30.0f - frame) / 10.0f * (mUnk28.y - owner->mPosition.y);
    }
    return position;
}

ControlJumpAttack2::ControlJumpAttack2(CharaTask* owner, const atn::Vector3& target, const atn::Vector3& move)
    : ControlAttackBase(owner, owner->GetFront()), mUnk1C(target), mUnk34(move) {
    mOwner->mCtrlModeSub = 7;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 0x15C, 0.0f, 0, 0, 0.1f, 1);
    mUnk28 = mOwner->GetPosition();
    mUnk10 = (target - mUnk28).GetNormalize();
    SetHitTimes();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0x20, 0, 1.0f, 10.0f);
    }
}

int ControlJumpAttack2::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float move = 0.0f;
    float speed = 1.0f;
    if (model.GetMotionFrame(0) <= 9.0f) {
        atn::Vector3 position(mOwner->GetPosition());
        position.y += 1.0f;
        position.x += mUnk34.x / 5.0f;
        position.z += mUnk34.z / 5.0f;
        mOwner->SetPosition(position);
        return 0;
    }
    if (model.GetMotionFrame(0) <= 15.0f) {
        atn::Vector3 position(mOwner->GetPosition());
        position.x += mUnk34.x / 5.0f;
        position.z += mUnk34.z / 5.0f;
        mOwner->SetPosition(position);
        return 0;
    }
    if (model.GetMotionFrame(0) < 31.0f) {
        move = 1.0f;
        speed *= 1.7f;
    }
    if (VFunc07() != 0 && mUnk0C == 0) {
        mUnk0C = 1;
    }
    mOwner->ControlActionSub(move, atn::GetRotationFromDirection(mUnk10), speed, 0);
    mOwner->SetTwist(0.0f, 0.0f);
    return 0;
}

atn::Vector3 ControlJumpAttack2::VFunc03() const {
    CharaTask* owner = mOwner;
    atn::Vector3 position(owner->mPosition);
    float frame = owner->mModel.GetMotionFrame(0);
    if (frame <= 20.0f) {
        position.y = mUnk28.y;
    } else if (frame <= 30.0f) {
        position.y = owner->mPosition.y + (30.0f - frame) / 10.0f * (mUnk28.y - owner->mPosition.y);
    }
    return position;
}

ControlMultiAttack::ControlMultiAttack(CharaTask* owner, const atn::Vector3& direction)
    : ControlAttackBase(owner, direction) {
    mOwner->mCtrlModeSub = 9;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x161, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, VFunc22());
    model.SetMotionFrame(0, GetStartFrame());
    BattleTask::instance_->fn_80106878(mOwner);
    SetHitTimes();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 2, 0, 1.0f, 10.0f);
    }
}

int ControlMultiAttack::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (lbl_8087F610 == 0 && mOwner->mType == 0) {
        if (model.GetMotionFrame(0) >= 11.0f && model.GetMotionFrame(0) <= 16.0f) {
            atn::RenderConfig::instance_->mFrameSpeed = 0.5f;
        } else {
            atn::RenderConfig::instance_->mFrameSpeed = 1.0f;
        }
    }
    mOwner->ControlActionSub(0.0f, atn::GetRotationFromDirection(mUnk10), 1.0f, 0);
    mOwner->SetTwist(0.0f, 0.0f);
    return 0;
}

void ControlMultiAttack::VFunc05() { atn::RenderConfig::instance_->mFrameSpeed = 1.0f; }

ControlSideWallAttack::ControlSideWallAttack(CharaTask* owner, const atn::Vector3& direction)
    : ControlAttackBase(owner, direction) {
    mOwner->mCtrlModeSub = 9;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x164, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, VFunc22());
    model.SetMotionFrame(0, GetStartFrame());
    SetHitTimes();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 2, 0, 1.0f, 10.0f);
    }
}

int ControlSideWallAttack::VFunc01() {
    atn::Model& model = mOwner->mModel;
    bool isMoving = 4.0f <= model.GetMotionFrame(0) && model.GetMotionFrame(0) < 13.0f;
    float move = isMoving ? 1.0f : 0.0f;
    mOwner->ControlActionSub(move, atn::GetRotationFromDirection(mUnk10), 0.6f, 0);
    mOwner->SetTwist(0.0f, 0.0f);
    return 0;
}

ControlGuardCounter::ControlGuardCounter(CharaTask* owner, const atn::Vector3& direction)
    : ControlAttackBase(owner, owner->GetFront()), mUnk1C(0) {
    mOwner->mCtrlModeSub = 0xA;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x1D2, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, VFunc22());
    mOwner->fn_801446F0();
    if (direction.GetSquareLength() > 0.0001f) {
        mUnk10 = (-direction).GetNormalize();
    } else {
        mUnk10 = mOwner->GetFront();
    }
    SetHitTimes();
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 2, 0, 1.0f, 10.0f);
    }
    atn::SE::Play(sSoundNames[3], mOwner->GetPosition(), 1.0f, 0, -1);
}

int ControlGuardCounter::VFunc01() {
    int result = 0;
    atn::Model* model = mOwner->GetModel();
    bool isMoving = model->GetMotionFrame(0) >= 15.0f && model->GetMotionFrame(0) <= 30.0f;
    float speed = isMoving ? 0.2f : 0.0f;
    mOwner->ControlActionSub(1.0f, atn::GetRotationFromDirection(mUnk10), speed, 0);
    mOwner->SetTwist(0.0f, 0.0f);
    if (model->GetMotionFrame(0) >= 12.0f) {
        if (mUnk1C == 0) {
            result = 1;
        } else if (lbl_8087F610 == 0 && mOwner->mType == 0) {
            if (model->GetMotionFrame(0) >= 18.0f) {
                atn::RenderConfig::instance_->mFrameSpeed = 1.0f;
            } else {
                atn::RenderConfig::instance_->mFrameSpeed = 0.5f;
            }
        }
    }
    if (VFunc07() != 0 && mUnk0C == 0) {
        mUnk0C = 1;
    }
    return result;
}

void ControlGuardCounter::VFunc05() { atn::RenderConfig::instance_->mFrameSpeed = 1.0f; }

ControlHitBackBullet::ControlHitBackBullet(CharaTask* owner, const atn::Vector3& direction, HomingBullet* bullet)
    : ControlAttackBase(owner, direction) {
    mOwner->mCtrlModeSub = 0x80;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x1D2, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, VFunc22());
    model.SetMotionFrame(0, 5.0f);
    mOwner->fn_801446F0();
    mOwner->SetRotation(atn::Vector3(0.0f, atn::GetRotationFromDirection(direction).y, 0.0f));
    SetHitTimes();
    if (!mUnk1C.full()) {
        mUnk1C.push_back(bullet);
    }
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 2, 0, 1.0f, 10.0f);
    }
    atn::SE::Play(sSoundNames[4], mOwner->GetPosition(), 1.0f, 0, -1);
}

int ControlHitBackBullet::VFunc01() {
    int result = 0;
    atn::Model& model = *mOwner->GetModel();
    if (VFunc07() != 0) {
        atn::Vector3 forward(mOwner->GetFront());
        for (unsigned int i = 0; i < mUnk1C.size(); i++) {
            CharaTask* target = mUnk1C[i]->GetOwner();
            atn::Vector3 center((target->mColliCapsule.GetStart() + target->mColliCapsule.GetEnd()) * 0.5f);
            atn::Vector3 direction(center - mUnk1C[i]->GetPosition());
            direction.Normalize();
            mUnk1C[i]->fn_80441E8C(direction, mOwner, target);
            if (mUnk1C[i]->GetParam().mSkill != 0) {
                const char* name = fn_800EFF04(mUnk1C[i]->GetParam().mSkill->mEffectId);
                if (name != 0) {
                    atn::SE::Play(name, mUnk1C[i]->GetPosition(), 1.0f, 0, -1);
                }
            }
        }
        mUnk1C.clear();
        if (mUnk0C == 0) {
            mUnk0C = 1;
        }
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

void ControlHitBackBullet::VFunc05() {
    for (unsigned int i = 0; i < mUnk1C.size(); i++) {
        mUnk1C[i]->vfunc1(1, 0);
    }
}

ControlSwapAttack::ControlSwapAttack(CharaTask* owner, CharaTask* target)
    : ControlAttackBase(owner, owner->GetFront()), mUnk1C(target) {
    mOwner->mCtrlModeSub = 8;
    atn::Model& model = mOwner->mModel;
    model.SetMotion(0, 0x1D2, 0.0f, 0, 0, 0.1f, 1);
    SetHitTimes();
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotion(0, 0x62, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mOwner->fn_801446F0();
    mUnk10 = mUnk1C->GetPosition() - mOwner->GetPosition();
    mUnk10.y = 0.0f;
    mUnk10.Normalize();
    mUnk38 = 0.0f;
    mUnk20 = mOwner->GetPosition();
    mUnk2C = mOwner->GetDirection();
    mOwner->mVelocity = mUnk10 * 2.0f;
    if (GameVoice::instance_ != 0 && rand() % 2 == 0) {
        GameVoice::instance_->PlayBattleVoice(mOwner, 0, 0, 1.0f, 10.0f);
    }
}

int ControlSwapAttack::VFunc01() {
    atn::Model& model = mOwner->mModel;
    mUnk38 += atn::RenderConfig::instance_->GetFrameStep();
    float speed = 1.0f;
    float move = mUnk38 < 20.0f ? 1.0f : 0.0f;
    atn::Vector3 direction(atn::GetRotationFromDirection(mUnk10));
    if (mUnk38 >= 23.0f && model.GetMotionNo(0) != 0x1D2) {
        model.SetMotion(0, 0x1D2, 0.0f, 0, 1, 0.05f, 1);
        model.SetMotionFrame(0, 14.0f);
    }
    if (!(model.GetMotionFrame(0) >= model.GetMotionEndFrame(0) - 1.0f)) {
        atn::Vector3 position(mOwner->GetPosition());
        atn::Vector3 rotation(mOwner->GetDirection());
        atn::Vector3 velocity(mOwner->mVelocity);
        atn::Vector3 oldRotation(rotation);
        if (mUnk38 <= 19.0f) {
            position.y += 0.47368422f;
            velocity.y = 0.0f;
        } else {
            rotation = direction;
        }
        atn::Vector3 way(mUnk1C->GetPosition() - mUnk20);
        way.y = 0.0f;
        if (mUnk38 < 15.0f) {
            mOwner->SetPosition(position + way / 15.0f);
        } else {
            mOwner->SetPosition(position);
            mOwner->SetRotation(rotation);
            mOwner->mVelocity = velocity;
            mOwner->fn_8013CB68(speed, direction, move * mOwner->mMoveSpeed, 1);
        }
        if (mUnk38 > 15.0f) {
            rotation = mUnk2C;
            float angle = atn::NormalizeAngle(atn::GetRotationFromDirection(-mUnk10).y - mUnk2C.y);
            rotation.y += angle * MIN(1.0f, (mUnk38 - 15.0f) / 15.0f);
            mOwner->SetRotation(rotation);
        } else {
            mUnk2C = mOwner->GetDirection();
        }
        return 0;
    }
    return 1;
}

void ControlSwapAttack::VFunc05() {}

ControlAttackLastOne::ControlAttackLastOne(CharaTask* owner, const atn::Vector3& direction, CharaTask* target, int kind,
                                           const db::Skill* skill)
    : ControlAttackBase(owner, direction),
      mUnk24(false),
      mUnk25(false),
      mUnk28(0),
      mUnk2C(kind),
      mUnk30(skill),
      mUnk34(target) {
    mOwner->mCtrlModeSub = 0x8D;
    atn::Model& model = mOwner->mModel;
    model.mActiveSetNum = 1;
    model.mMotionSets[0].mWeight = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    switch (mUnk2C) {
        case 9:
            model.SetMotion(0, 0x16E, 0.0f, 0, 1, 0.1f, 1);
            break;
        case 10:
        case 12:
            model.SetMotion(0, 0x16F, 0.0f, 0, 1, 0.1f, 1);
            break;
        case 11:
            model.SetMotion(0, 0x170, 0.0f, 0, 1, 0.1f, 1);
            break;
    }
    BattleTask::instance_->fn_80106878(mOwner);
    SetHitTimes();
    mUnk1C = BattleTask::instance_->GetHitId();
    mUnk20 = 0;
    mOwner->SetSkill(db::GetSkill(0xE3));
}

int ControlAttackLastOne::VFunc01() {
    atn::Model& model = mOwner->mModel;
    float move = 0.0f;
    float speed = 1.0f;
    int result = 0;
    float frame = model.GetMotionFrame(0);
    if (frame >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    if (frame >= 28.0f) {
        if (mOwner->mType == 0 && lbl_8087F610 == 0) {
            float step = MIN(1.0f, 0.2f + atn::RenderConfig::instance_->GetFrameStep());
            atn::RenderConfig::instance_->SetFrameStep(step);
        }
        if (mUnk24 && !mUnk25) {
            mUnk25 = true;
            if (mOwner->mType == 0 && GameBgm::instance_ != 0) {
                GameBgm::instance_->fn_8037D49C(GameBgm::instance_->mUnkE0, 30);
            }
        }
    } else if (frame >= 23.0f) {
        if (mOwner->mType == 0 && lbl_8087F610 == 0) {
            float step = MAX(0.2f, atn::RenderConfig::instance_->GetFrameStep() - 0.2f);
            atn::RenderConfig::instance_->SetFrameStep(step);
        }
        if (!mUnk24) {
            mUnk24 = true;
            if (mOwner->mType == 0 && GameBgm::instance_ != 0) {
                GameBgm::instance_->fn_8037D49C(0.4f, 10);
            }
        }
    } else if (frame >= 9.0f) {
        move = 0.7f;
    }
    if (VFunc07() != 0) {
        if (mUnk20 < VFunc10()) {
            mUnk1C = BattleTask::instance_->GetHitId();
            mUnk20 = VFunc10();
        }
        if (mUnk0C == 0) {
            mUnk0C = 1;
            if (mUnk28 == 0) {
                atn::SE::Play(sSoundNames[5], 1.0f, 0, -1);
            } else {
                atn::SE::Play(sSoundNames[6], 1.0f, 0, -1);
            }
            mUnk28++;
        }
    } else if (mUnk0C != 0) {
        mOwner->SetSkill(mUnk30);
        mUnk0C = 0;
        if (mUnk28 == 1 && GameVoice::instance_ != 0) {
            GameVoice::instance_->PlayBattleVoice(mOwner, 2, 0, 1.0f, 10.0f);
        }
    }
    if (mUnk2C == 11 && model.GetMotionFrame(0) < 100.0f) {
        move = 0.7f;
        speed = 0.15f;
    }
    atn::Vector3 direction(mUnk10);
    if (mUnk34 != 0) {
        direction = mUnk34->GetPosition() - mOwner->GetPosition();
        direction.Normalize();
    }
    mOwner->ControlActionSub(move, atn::GetRotationFromDirection(direction), speed, 0);
    mOwner->SetTwist(0.0f, 0.0f);
    return result;
}

void ControlAttackLastOne::VFunc05() {
    atn::RenderConfig::instance_->mFrameSpeed = 1.0f;
    if (mUnk24 && !mUnk25 && GameBgm::instance_ != 0) {
        GameBgm::instance_->fn_8037D49C(GameBgm::instance_->mUnkE0, 30);
    }
}

}  // namespace chr
