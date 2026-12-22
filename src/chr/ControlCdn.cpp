#include "chr/ControlCdn.h"

#include <boost/bind.hpp>

#include "BattleTask.h"
#include "MemoryTag.h"
#include "atn/SE.h"
#include "chr/ControlDamage.h"
#include "chr/ControlExtern.h"
#include "revolution/mtx.h"

extern "C" void fn_80101524(BattleTask* effects, const atn::Vector3& position, const atn::Vector3& rotation,
                            unsigned int condition, unsigned int oldCondition, CharaTask* chara);
extern "C" void fn_80164DCC(CharaTask* chara, int a);

namespace chr {

// Inlined, name unknown: the same test as in ChaseManager.cpp.
static inline bool HasUnkC48(const CharaTask* chara) { return chara->mUnk12A4_80 && chara->mUnkC48 != 0; }

ControlCdnStone::ControlCdnStone(CharaTask* owner, int a)
    : ControlBase(owner), mUnk08(0.0f, 0.0f, 0.0f), mUnk24(a) {
    mOwner->mActionMode = 3;
    mOwner->mUnk560 = 0x30;
    mOwner->mStatus.SetCondition(0x40, 0);
    mOwner->mUnkF94 = 0;
    mOwner->mUnk12A7_20 = 0;
    fn_8016DA4C(mOwner);
    if (mOwner->mUnk12A4_80) {
        fn_801539E0(mOwner);
    }
    if (HasUnkC48(mOwner)) {
        fn_80154344(mOwner);
    }
    if (mOwner->mUnk12A7_40) {
        fn_80155DAC(mOwner, 0);
    }
    fn_80164DCC(mOwner, 1);
    atn::Matrix3x4 matrix;
    PSMTXRotRad(matrix.m, 'y', mOwner->mRotation.y - 1.5707964f);
    atn::Vector3 direction;
    direction = atn::Vector3(0.0f, 0.0f, 0.25f);
    PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
    mUnk14 = direction;
    mUnk14.y = 0.0f;
    mOwner->mModel.SetMotionSpeed(0, 0.0f);
    mUnk20 = 450;
    if (a == 0) {
        atn::SE::Play("SE_BTCOM_071", mOwner->mPosition, 1.0f, 0, -1);
    }
}

boost::function<void()> ControlCdnStone::VFunc02() const {
    if (mOwner != 0 && (mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
        mOwner->SetDead();
        atn::Vector3 direction(0.0f, 0.0f, -0.01f);
        atn::Matrix3x4 matrix;
        PSMTXRotRad(matrix.m, 'y', mOwner->mRotation.y);
        PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_0, "", "", 0) ControlKnockdown(mOwner, direction, -1, 0));
    }
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlCdnRestoreStone(mOwner));
}

int ControlCdnRestoreStone::VFunc01() { return 1; }

inline ControlCdnRestoreStone::ControlCdnRestoreStone(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x31;
    mOwner->mStatus.ClearCondition(0x40);
    mOwner->mUnkF94 = -1;
    mOwner->mModel.SetMotionSpeed(0, 0.0f);
    if (BattleTask::instance_ != 0) {
        fn_80101524(BattleTask::instance_, mOwner->mPosition, mOwner->mRotation, 0x40, 0, mOwner);
    }
}

int ControlCdnParalyzed::VFunc01() { return 0; }

void ControlCdnParalyzed::VFunc05() {
    if (mOwner != 0 && BattleTask::instance_ != 0) {
        mOwner->mStatus.ClearCondition(0x80);
        fn_80107798(BattleTask::instance_, &mOwner->mModel, 1);
    }
}

boost::function<void()> ControlCdnParalyzed::VFunc02() const {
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

boost::function<void()> ControlCdnBetray::VFunc02() const {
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

boost::function<void()> ControlCdnSleep::VFunc02() const {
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

boost::function<void()> ControlCdnRestoreSleep::VFunc02() const {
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

boost::function<void()> ControlCdnPiyo::VFunc02() const { return boost::bind(&CharaTask::fn_801684A0, mOwner); }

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

boost::function<void()> ControlCdnRestorePiyo::VFunc02() const {
    if (mOwner->mPrevCtrlMode == 7) {
        return ControlBase::VFunc02();
    }
    return boost::bind(&CharaTask::fn_8016EB48, mOwner, false, false, false);
}

ControlCdnPsycho::~ControlCdnPsycho() { mOwner->mStatus.ClearCondition(0x20000); }

boost::function<void()> ControlCdnPsycho::VFunc02() const { return boost::bind(&CharaTask::fn_80168B1C, mOwner); }

ControlCdnRestorePsycho::ControlCdnRestorePsycho(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x39;
    mOwner->mStatus.ClearCondition(0x20000);
}

int ControlCdnRestorePsycho::VFunc01() { return 1; }

boost::function<void()> ControlCdnRestorePsycho::VFunc02() const {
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
