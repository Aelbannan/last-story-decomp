#include "chr/ControlShoot.h"

#include "GameTask.h"
#include "MP/Manager2.h"
#include "chr/ControlExtern.h"
#include "revolution/mtx.h"


class Singleton8087F120;

extern "C" {
extern Singleton8087F120* lbl_8087F120;

int fn_80134168(const CharaStatus* status, int effect, int);
void fn_801EA0B4(Singleton8087F120*);
void fn_800F8574(BattleTask* battle, CharaTask* owner, const db::Skill* skill, const atn::Vector3* position,
                 const atn::Vector3* direction, float, int, float, int flags, int);
}

namespace chr {

// Motion speed of a shot with full and with no mUnk94, in multiplayer and in the story.
static float sSpeedMinMulti = 1.0f;
static float sSpeedMaxMulti = 1.3f;
static float sSpeedMin = 1.0f;
static float sSpeedMax = 1.5f;

// Motion numbers, names descriptive.
enum { MOTION_SHOOT_FROM_25 = 0x17D, MOTION_SHOOT_FROM_26 = 0x17E };

// Inlined, name descriptive.
static inline int HasPushBack(const db::Skill* skill) { return skill != 0 ? (skill->mUnkAC & 0x20) != 0 : 0; }

ControlShoot::ControlShoot(CharaTask* owner, int skillId, const atn::Vector3& position, const atn::Vector3& direction)
    : ControlBase(owner), mSkill(db::GetSkill(skillId)), mUnk0C(position), mUnk18(direction), mUnk28(1) {
    mOwner->mUnk560 = 0x62;
    atn::Model& model = mOwner->mModel;
    int pushBack = HasPushBack(mSkill);
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    mUnk24 = model.mMotionSets[0].mMotionNo;
    switch (mUnk24) {
    case 0x25:
    case 0x26:
        model.SetMotion(0, mUnk24 == 0x25 ? MOTION_SHOOT_FROM_25 : MOTION_SHOOT_FROM_26, 1.0f, 0, 1, 0.1f, 1);
        if (pushBack) {
            atn::Vector3 push(0.0f, 0.0f, -2.0f);
            atn::Matrix3x4 matrix;
            PSMTXRotRad(matrix.m, 'y', mOwner->mRotation.y);
            PSMTXMultVec(matrix.m, (const Vec*)&push, (Vec*)&push);
            CharaTask* chara = mOwner;
            chara->mUnk6B8 = push;
        }
        break;
    case 0x1A9:
        model.SetMotion(0, 0x17F, 1.0f, 0, 1, 0.1f, 1);
        break;
    case 0x1AA:
        model.SetMotion(0, 0x180, 1.0f, 0, 1, 0.1f, 1);
        break;
    case 0x189:
        model.SetMotion(0, 0x181, 1.0f, 0, 1, 0.1f, 1);
        break;
    case 0x18A:
        model.SetMotion(0, 0x182, 1.0f, 0, 1, 0.1f, 1);
        break;
    case 0x18B:
        model.SetMotion(0, 0x183, 1.0f, 0, 1, 0.1f, 1);
        break;
    case 0x18C:
        model.SetMotion(0, 0x184, 1.0f, 0, 1, 0.1f, 1);
        break;
    default:
        model.SetMotion(0, 0x17D, 1.0f, 0, 1, 0.1f, 1);
        break;
    }
    int scaleSpeed = 1;
    if (mOwner->mUnk12A7_40 != 0) {
        switch (mOwner->mCharaId) {
        case 700022:
            model.SetMotion(0, 0x25, 1.0f, 0, 1, 0.1f, 1);
            scaleSpeed = 0;
            model.SetMotionFrame(0, 50.0f);
            model.SetMotionSpeed(0, 1.0f);
            break;
        case 700023:
            model.SetMotion(0, 0x25, 1.0f, 0, 1, 0.1f, 1);
            scaleSpeed = 0;
            model.SetMotionFrame(0, 34.0f);
            model.SetMotionSpeed(0, 1.0f);
            break;
        }
    }
    if (mSkill->mId >= 0x148 && mSkill->mId <= 0x14A) {
        fn_800F8574(BattleTask::instance_, mOwner, mSkill, &mUnk0C, &mUnk18, 0.0f, 0, 1.0f, 0xA00000, 0);
        GameTask* game = GameTask::instance_;
        game->SetGlobalFlag(0xCF7, game->GetGlobalFlag(0xCF7) + 1, 0);
    } else if (mSkill->mId == 0x144) {
        fn_800F8574(BattleTask::instance_, mOwner, mSkill, &mUnk0C, &mUnk18, 0.0f, 0, 1.0f, 0x40, 0);
    } else if (mOwner->mCharaId == 700023) {
        fn_800F8574(BattleTask::instance_, mOwner, mSkill, &mUnk0C, &mUnk18, 0.0f, 0, 1.0f, 0, 0);
        {
            atn::Matrix3x4 matrix;
            PSMTXRotRad(matrix.m, 'y', 0.471239f);
            atn::Vector3 direction(mUnk18);
            PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
            fn_800F8574(BattleTask::instance_, mOwner, mSkill, &mUnk0C, &direction, 0.0f, 0, 1.0f, 0, 0);
        }
        {
            atn::Matrix3x4 matrix;
            PSMTXRotRad(matrix.m, 'y', -0.471239f);
            atn::Vector3 direction(mUnk18);
            PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
            fn_800F8574(BattleTask::instance_, mOwner, mSkill, &mUnk0C, &direction, 0.0f, 0, 1.0f, 0, 0);
        }
    } else {
        fn_800F8574(BattleTask::instance_, mOwner, mSkill, &mUnk0C, &mUnk18, 0.0f, 0, 1.0f, 0, 0);
    }
    CharaStatus& status = mOwner->mStatus;
    int value = status.mUnkE8.mUnk94;
    if (lbl_8087F610 != 0) {
        value -= 100;
    }
    float rate = MAX(0.0f, MIN(1.0f, 1.0f - 0.001f * value));
    float speed = 1.0f;
    if (scaleSpeed) {
        if (lbl_8087F610 != 0) {
            speed = sSpeedMinMulti + (1.0f - rate) * (sSpeedMaxMulti - sSpeedMinMulti);
        } else {
            speed = sSpeedMin + (1.0f - rate) * (sSpeedMax - sSpeedMin);
        }
    }
    if (fn_80134168(&status, 0x43, -1) > 0) {
        speed *= fn_80134168(&mOwner->mStatus, 0x43, -1) / 10.0f;
    }
    model.SetMotionSpeed(0, speed);
    int wait = MAX(0, (int)(mSkill->mUnk68 * rate));
    if (mOwner->mType == 0) {
        wait = MIN(40, wait);
    }
    if (fn_80134168(&mOwner->mStatus, 0x43, -1) > 0) {
        wait = wait / (fn_80134168(&mOwner->mStatus, 0x43, -1) / 10.0f);
    }
    CharaTask* chara = mOwner;
    chara->mUnk640 = chara->mUnk644 = wait;
    mOwner->mUnk12AA_01 = 0;
    if (mOwner->mType == 0) {
        fn_801EA0B4(lbl_8087F120);
    }
    mOwner->mUnkFB0 = 0;
    mOwner->mUnkFB4 = mSkill->mUnk48 + mOwner->GetUnkFB4();
    if (mOwner->mUnkFB4 >= mOwner->mStatus.mUnkE8.mUnk20) {
        mOwner->mUnkFB0 = rate * mOwner->mStatus.mUnkE8.mUnk24;
        mOwner->mUnkFB4 = 0;
    }
    if (pushBack && mOwner->mType == 0 && GameTask::instance_ != 0) {
        GameTask::instance_->SetShake(2, 0.0f, 1.0f);
    }
}

int ControlShoot::VFunc01() {
    atn::Model& model = mOwner->mModel;
    int motionNo = model.mMotionSets[0].mMotionNo;
    if (motionNo == 0x17D || motionNo == 0x17E) {
        mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 0);
    }
    int finished = model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
    if (mOwner->mCharaId == 700022 && mOwner->mUnk12A7_40 != 0) {
        finished = model.GetMotionFrame(0) >= 60.0f;
    }
    if (finished) {
        model.SetMotion(0, mUnk24, 0.0f, 0, 0, 0.1f, 1);
        if (mOwner->mUnk12A7_40 != 0) {
            switch (mOwner->mCharaId) {
            case 700022:
                model.SetMotionFrame(0, 50.0f);
                model.SetMotionSpeed(0, 0.0f);
                break;
            case 700023:
                model.SetMotionFrame(0, 34.0f);
                model.SetMotionSpeed(0, 0.0f);
                break;
            }
        }
        return 1;
    }
    return 0;
}

}  // namespace chr
