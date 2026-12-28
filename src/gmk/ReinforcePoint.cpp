#include "gmk/ReinforcePoint.h"

#include "CharaTask.h"
#include "Config.h"
#include "EnemyManager.h"
#include "EventHookList.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameUI.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "atn/Color.h"
#include "atn/MatrixUtil.h"

namespace gmk {

ReinforcePoint* ReinforcePoint::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) ReinforcePoint(parent, point);
    }
    return 0;
}

bool ReinforcePoint::Query() {
    if (CheckCommonState() == 0) {
        int state = 1;
        if ((mPoint->mIntParams[2] & 1) == 1) {
            state = 2;
        }
        ScriptParam param(state);
        ScriptTrigger(&param);
        return true;
    }
    return false;
}

void ReinforcePoint::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.y = mPoint->mRotationY;
    switch (mPoint->mIntParams[0]) {
        case 2:
            mUnkF8 = EnemyManager::instance_->FindByField58(mPoint->mIntParams[1]);
            break;
        case 3:
            mUnkF8 = PlayerManager::instance_->FindByField58(mPoint->mIntParams[1]);
            break;
    }
    if (mUnkF8 != 0) {
        mUnkF8->mUnk54C |= 0x80000;
    }
    mUnk100 = (mPoint->mIntParams[2] >> 1) & 1;
}

void ReinforcePoint::LoopExecute() {
    if (mUnkF8 == 0 || mUnkF8->mUnk12A7_04 || !Slot22()) {
        if (mUnkF8 != 0 && mUnkF8->fn_8013C404(0x80000)) {
            mUnkF8->mUnk54C &= ~0x80000;
        }
        return;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 8) {
        return;
    }
    if (mUnkF8->IsUnkI() && mUnk108 == 0) {
        mUnk108 = 1;
        mUnk104++;
    }
    if (mPoint->mIntParams[5] > 0 && mUnk10C >= mPoint->mIntParams[5]) {
        mUnk10C = 0;
        ScriptParam param(1);
        ScriptTrigger(&param);
        return;
    }
    if (mUnkF8->mUnk12A6_80) {
        mUnk100 = 0;
        if (mUnkFC > 0 || mPoint->mIntParams[3] <= 0) {
            mUnkFC--;
            if (mUnkFC <= 0) {
                if (mUnkF8->mUnk1418 >= 30 || !mUnkF8->IsFreezeTask()) {
                    mUnk100 = 1;
                } else {
                    mUnkFC = 1;
                }
            }
        } else {
            mUnkFC = mPoint->mIntParams[3];
        }
    }
    if (mUnk100 != 0) {
        mUnk100 = 0;
        mUnk108 = 0;
        bool changed = false;
        mUnkF8->mUnk12A6_80 = 0;
        mUnkF8->GetModel()->fn_80417F1C(atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
        if (mState == 3) {
            if (!mUnkF8->fn_8013C404(0x10000000)) {
                mUnkF8->fn_803396EC(0x10000000);
                mUnkF8->mStatus.mGrowth.mUnk08 += 8.0f;
                changed = true;
            }
        } else {
            if (mUnkF8->fn_8013C404(0x10000000)) {
                mUnkF8->ClearUnk54C(0x10000000);
                mUnkF8->mStatus.mGrowth.mUnk08 -= 8.0f;
                changed = true;
            }
        }
        if (Config::instance_->mCurrentLevel == 3 && mUnkF8->fn_8017CB2C()) {
            if (!mUnkF8->fn_8013C404(0x800000)) {
                mUnkF8->mUnk54C |= 0x800000;
                mUnkF8->mStatus.mGrowth.mUnk08 += Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAddBoss;
                mUnkF8->mStatus.mGrowth.mUnk10 += 1000.0f;
                mUnkF8->mStatus.mGrowth.mUnk14 += 1000.0f;
                changed = true;
            }
        } else {
            if (mUnkF8->fn_8013C404(0x800000)) {
                mUnkF8->mUnk54C &= ~0x800000;
                mUnkF8->mStatus.mGrowth.mUnk08 -= Config::instance_->mDifficulty[Config::instance_->mCurrentLevel].mLevelAddBoss;
                mUnkF8->mStatus.mGrowth.mUnk10 -= 1000.0f;
                mUnkF8->mStatus.mGrowth.mUnk14 -= 1000.0f;
                changed = true;
            }
        }
        if (changed) {
            mUnkF8->mStatus.CalcNakedParam();
            mUnkF8->mStatus.CalcBaseParam();
        }
        mUnkF8->fn_80176ACC();
        mUnkF8->SetTaskPause(0);
        if (mUnkF8->GetUnk12A4_02()) {
            mUnkF8->mUnk12A4_02 = 0;
        }
        mUnkF8->mStatus.ResetHpMp();
        mUnkF8->mStatus.mUnk224 = mUnkF8->mStatus.mUnkE8.mUnk98;
        mUnkF8->mActionMode = 0;
        mUnkF8->fn_8015495C(0, 1, 1, 1);
        mUnkF8->mAIData.fn_8011BE54();
        atn::Vector3 offset(0.0f, 0.0f, mPoint->mFloatParams[0]);
        offset.fn_80011410(atn::RotMatrixY(mPoint->mRotationY));
        mUnkF8->mPosition = mPoint->mPosition - offset;
        mUnkF8->mRotation = atn::Vector3(0.0f, mPoint->mRotationY, 0.0f);
        if (mPoint->mIntParams[4] == 0) {
            mUnkF8->StartAppear(mPosition - offset, offset);
        } else if (mPoint->mIntParams[4] == 2) {
            PlayerTask* target;
            if (mPoint->mIntParams[6] <= 0) {
                target = PlayerManager::instance_->GetCharaTop();
            } else {
                target = PlayerManager::instance_->FindByField58(mPoint->mIntParams[6]);
            }
            if (target != 0) {
                mUnkF8->fn_801644D4(mPosition, target);
            }
        } else if (mPoint->mIntParams[4] == 3) {
            atn::Vector3 start = mPoint->mPosition;
            atn::Vector3 end = mPoint->mPosition;
            const gs::WarpPoint* point = 0;
            if (GameTask::instance_->GetScene() != 0) {
                point = GameTask::instance_->GetScene()->FindPoint(mPoint->mIntParams[6]);
            }
            if (point != 0) {
                start = point->mPosition;
            }
            offset = end - start;
            mUnkF8->StartAppear(start, offset);
        } else {
            mUnkF8->StartAppearEnd(45, 1.0f);
        }
        mUnkF8->Update();
        mUnk10C++;
        if (GameUI::instance_ != 0 && mState == 3) {
            GameUI::instance_->fn_803E598C(1, 30, 0);
        }
        EventHookList::GetInstance()->Call(10, this, mUnkF8);
    }
}

int ReinforcePoint::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    int state = param->mState;
    if (state >= 1 && state <= 3) {
        mState = state;
        if (mUnkF8 != 0) {
            if (state >= 2) {
                mUnkF8->mUnk54C |= 0x80000;
            } else {
                mUnkF8->mUnk54C &= ~0x80000;
            }
        }
    }
    return mState;
}

bool ReinforcePoint::Slot22() {
    return mState >= 2 && mPoint->mUnk7C != 0;
}

int ReinforcePoint::Slot23(int arg) {
    switch (arg) {
        case 0:
            return mUnk104;
        case 9:
            if (mUnkF8 != 0) {
                return mUnkF8->mUnk58;
            }
            return 0;
        default:
            return 0;
    }
}

ReinforcePoint::~ReinforcePoint() {}

}  // namespace gmk
