#include "chr/ControlCdn.h"

#include <boost/bind.hpp>

#include "BattleTask.h"
#include "MemoryTag.h"
#include "atn/SE.h"
#include "chr/ControlExtern.h"

namespace chr {

int ControlCdnRestoreStone::VFunc01() { return 1; }

int ControlCdnParalyzed::VFunc01() { return 0; }

void ControlCdnParalyzed::VFunc05() {
    if (mOwner != 0 && BattleTask::instance_ != 0) {
        mOwner->mStatus.ClearCondition(0x80);
        fn_80107798(BattleTask::instance_, &mOwner->mModel, 1);
    }
}

boost::function<void()> ControlCdnParalyzed::VFunc02() {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlCdnRestoreParalyzed(mOwner));
}

ControlCdnRestoreParalyzed::ControlCdnRestoreParalyzed(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x33;
    mOwner->mStatus.ClearCondition(0x80);
    fn_80107798(BattleTask::instance_, &mOwner->mModel, 1);
    atn::SE::Play("SE_BTCOM_074", mOwner->mPosition, 1.0f, 0, -1);
}

int ControlCdnRestoreParalyzed::VFunc01() { return 1; }

boost::function<void()> ControlCdnBetray::VFunc02() {
    if (mOwner->mType == 0) {
        return boost::bind(&CharaTask::SetControlMode, mOwner, CharaTask::CONTROL_MODE_2);
    }
    return boost::bind(&CharaTask::SetControlMode, mOwner, mOwner->mPrevCtrlMode);
}

void ControlCdnBetray::VFunc05() {
    if (mOwner == 0) {
        return;
    }
    fn_8015495C(mOwner, 0, 1, 1, 1);
    const CharaStatus& status = mOwner->mStatus;
    if ((status.mUnk0C & 0x20) != 0x20 && ((mUnk0C != 0 && (status.mUnk0C & 0x10000) == 0x10000) ||
                                           (mUnk0C == 0 && (status.mUnk0C & 0x100) == 0x100))) {
        mOwner->mAIData.mTarget = 0;
        int a = mUnk08;
        mOwner->mUnkF18 = mOwner->mUnkF14;
        mOwner->mUnkF14 = a;
    }
}

ControlCdnSleep::~ControlCdnSleep() {
    mOwner->mStatus.ClearCondition(0x10);
    if (BattleTask::instance_ != 0) {
        fn_80108080(BattleTask::instance_, &mOwner->mModel);
    }
}

int ControlCdnSleep::VFunc01() { return 0; }

boost::function<void()> ControlCdnSleep::VFunc02() {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlCdnRestoreSleep(mOwner));
}

ControlCdnRestoreSleep::ControlCdnRestoreSleep(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x6B;
    mOwner->mStatus.ClearCondition(0x10);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 8, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (BattleTask::instance_ != 0) {
        fn_80108080(BattleTask::instance_, &model);
    }
}

int ControlCdnRestoreSleep::VFunc01() {
    atn::Model& model = mOwner->mModel;
    return model.GetMotionFrame(0) >= model.GetMotionEndFrame(0);
}

boost::function<void()> ControlCdnRestoreSleep::VFunc02() {
    if (mOwner->mPrevCtrlMode == 7) {
        return ControlBase::VFunc02();
    }
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

ControlCdnPiyo::~ControlCdnPiyo() {
    mOwner->mStatus.ClearCondition(0x4000);
    BattleTask* effect = BattleTask::instance_;
    atn::Model* model = &mOwner->mModel;
    if (effect != 0) {
        fn_80107A68(effect, model);
    }
}

boost::function<void()> ControlCdnPiyo::VFunc02() { return boost::bind(&CharaTask::fn_801684A0, mOwner); }

ControlCdnRestorePiyo::ControlCdnRestorePiyo(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x37;
    mOwner->mStatus.ClearCondition(0x4000);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x1E3, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlCdnRestorePiyo::VFunc01() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

boost::function<void()> ControlCdnRestorePiyo::VFunc02() {
    if (mOwner->mPrevCtrlMode == 7) {
        return ControlBase::VFunc02();
    }
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

ControlCdnPsycho::~ControlCdnPsycho() { mOwner->mStatus.ClearCondition(0x20000); }

boost::function<void()> ControlCdnPsycho::VFunc02() { return boost::bind(&CharaTask::fn_80168B1C, mOwner); }

ControlCdnRestorePsycho::ControlCdnRestorePsycho(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x39;
    mOwner->mStatus.ClearCondition(0x20000);
}

int ControlCdnRestorePsycho::VFunc01() { return 1; }

boost::function<void()> ControlCdnRestorePsycho::VFunc02() {
    if (mOwner->mPrevCtrlMode == 7) {
        return ControlBase::VFunc02();
    }
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlCdnStone::~ControlCdnStone() {}

ControlCdnBetray::~ControlCdnBetray() {}

}  // namespace chr
