#include "chr/ControlCdn.h"

#include <boost/bind.hpp>

#include "BattleTask.h"
#include "Config.h"
#include "GameTextList.h"
#include "MemoryTag.h"
#include "TownTask.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlDamage.h"
#include "chr/ControlExtern.h"
#include "db/CharaParam.h"
#include "revolution/mtx.h"

namespace chr {

// Durations of the dizzy state. Set from integers: the compiler then keeps them as variables, as the game does
// (0x80881F68). Names unknown.
static const float PIYO_TIME = 150;
static const float PIYO_TIME_LONG = 450;

// Inlined, name unknown: the same test as in ChaseManager.cpp.
static inline bool HasUnkC48(const CharaTask* chara) { return chara->mUnk12A4_80 && chara->mUnkC48 != 0; }

ControlCdnStone::ControlCdnStone(CharaTask* owner, int a)
    : ControlBase(owner), mUnk08(0.0f, 0.0f, 0.0f), mUnk24(a) {
    mOwner->mActionMode = 3;
    mOwner->mUnk560 = 0x30;
    mOwner->mStatus.SetCondition(0x40, 0);
    mOwner->mUnkF94 = 0;
    mOwner->mUnk12A7_20 = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (HasUnkC48(mOwner)) {
        mOwner->fn_80154344();
    }
    if (mOwner->mUnk12A7_40) {
        mOwner->fn_80155DAC(0);
    }
    mOwner->fn_80164DCC(1);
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

int ControlCdnStone::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (mOwner->mType == 0) {
        if (Config::instance_->mUnk48C.fn_8012476C(0x22)) {
            mUnk20 -= 14;
            if (mUnk14.y <= 0.0f) {
                atn::Matrix3x4 matrix;
                PSMTXRotRad(matrix.m, 'y', (float)M_PI);
                PSMTXMultVec(matrix.m, (const Vec*)&mUnk14, (Vec*)&mUnk14);
                mUnk14.y = 6.0f;
                BattleTask::instance_->fn_80107860(&model, &model);
            }
        }
        if (mUnk14.y > 0.0f) {
            mUnk14.y -= 1.0f;
            float rate;
            if (mUnk14.y > 3.0f) {
                rate = (3.0f - mUnk14.y) / 3.0f;
            } else {
                rate = mUnk14.y / 3.0f;
            }
            mUnk08.x = mUnk14.x * rate;
            mUnk08.y = 0.0f;
            mUnk08.z = mUnk14.z * rate;
        } else {
            mUnk08 = atn::Vector3(0.0f, 0.0f, 0.0f);
        }
        mOwner->mUnkF88 = mUnk08;
    }
    if (mOwner->mType != 2 || (mOwner->mUnk54C & 0x2000) != 0x2000) {
        mOwner->fn_8013CB68(0.0f, mOwner->mRotation, 1.0f, 0);
        if ((mOwner->mStatus.mUnk0C & 0x20) == 0x20) {
            return 1;
        }
    }
    if (mUnk24 == 0) {
        mUnk20--;
    }
    if (mUnk20 <= 0) {
        return 1;
    }
    return 0;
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
        BattleTask::instance_->fn_80101524(mOwner->mPosition, mOwner->mRotation, 0x40, 0, mOwner);
    }
}

ControlCdnParalyzed::ControlCdnParalyzed(CharaTask* owner) : ControlBase(owner) {
    mOwner->mActionMode = 4;
    mOwner->mUnk560 = 0x32;
    mOwner->mStatus.SetCondition(0x80, 0);
    mOwner->mUnk12A7_20 = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (HasUnkC48(mOwner)) {
        mOwner->fn_80154344();
    }
    if (mOwner->mUnk12A7_40) {
        mOwner->fn_80155DAC(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x1DC, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    BattleTask::instance_->fn_801076D0(&model, &model);
}

int ControlCdnParalyzed::VFunc01() { return 0; }

void ControlCdnParalyzed::VFunc05() {
    if (mOwner != 0 && BattleTask::instance_ != 0) {
        mOwner->mStatus.ClearCondition(0x80);
        BattleTask::instance_->fn_80107798(&mOwner->mModel, 1);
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
    BattleTask::instance_->fn_80107798(&mOwner->mModel, 1);
    atn::SE::Play("SE_BTCOM_074", mOwner->mPosition, 1.0f, 0, -1);
}

int ControlCdnRestoreParalyzed::VFunc01() { return 1; }

ControlCdnBetray::ControlCdnBetray(CharaTask* owner, int a, int b) : ControlBase(owner), mUnk08(a), mUnk0C(b) {
    mOwner->mActionMode = 0;
    if (mUnk0C != 0) {
        mOwner->mUnk560 = 0x35;
        if (mOwner->mType == 2 && TownTask::instance_ == 0) {
            mOwner->mStatus.fn_80133130(0x10000, 450, 0);
        } else {
            mOwner->mStatus.SetCondition(0x10000, 0);
        }
    } else {
        mOwner->mUnk560 = 0x34;
        mOwner->mStatus.SetCondition(0x100, 0);
    }
    mOwner->fn_8016DA4C();
    wchar_t buffer[64];
    atn::swprintf(buffer, lbl_8087F1E4->GetText(27), mOwner->GetIdTable()->mName);
    BattleTask::instance_->fn_80109828(buffer);
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, mUnk0C != 0 ? 0x72 : 0x40, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (mUnk0C != 0) {
        BattleTask::instance_->fn_80107A78(&model, &model);
    } else {
        BattleTask::instance_->fn_801077A8(&model, &model);
    }
    atn::SE::Play("SE_BTCOM_075", mOwner->mPosition, 1.0f, 0, -1);
    BattleTask::instance_->fn_801028E4(0, mOwner, 0);
}

int ControlCdnBetray::VFunc01() {
    atn::Model& model = mOwner->mModel;
    if (mUnk0C != 0) {
        if ((mOwner->mStatus.mUnk0C & 0x10000) != 0x10000) {
            return 1;
        }
    } else {
        if ((mOwner->mStatus.mUnk0C & 0x100) != 0x100) {
            BattleTask::instance_->fn_80107850(&model);
            return 1;
        }
    }
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        if (mOwner->mCharaId == 1) {
            mOwner->fn_80154654(mOwner->mUnkC50, 0x238D);
        }
        mOwner->fn_8015495C(0, 1, 1, 1);
        mOwner->mAIData.mTarget = 0;
        if (mOwner->mType == 0) {
            mOwner->mUnkF84 = Config::instance_->mUnk068;
        }
        mOwner->SetUnkF14(mUnk08);
        return 1;
    }
    return 0;
}

boost::function<void()> ControlCdnBetray::VFunc02() const {
    if (mOwner->mType == 0) {
        return boost::bind(&CharaTask::SetControlMode, mOwner, CharaTask::CONTROL_MODE_2);
    }
    return boost::bind(&CharaTask::SetControlMode, mOwner, mOwner->mPrevCtrlMode);
}

void ControlCdnBetray::VFunc05() {
    if (mOwner != 0) {
        mOwner->fn_8015495C(0, 1, 1, 1);
        if (!mOwner->GetStatus()->fn_8013A16C(0x20) &&
            ((mUnk0C != 0 && mOwner->GetStatus()->fn_8013A16C(0x10000)) ||
             (mUnk0C == 0 && mOwner->GetStatus()->fn_8013A16C(0x100)))) {
            mOwner->mAIData.mTarget = 0;
            mOwner->SetUnkF14(mUnk08);
        }
    }
}

ControlCdnSleep::ControlCdnSleep(CharaTask* owner) : ControlBase(owner), mUnk08(0), mUnk0C(0) {
    mOwner->mUnk560 = 0x6A;
    mOwner->mStatus.SetCondition(0x10, 0);
    mOwner->mUnk12A7_20 = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (HasUnkC48(mOwner)) {
        mOwner->fn_80154344();
    }
    if (mOwner->mUnk12A7_40) {
        mOwner->fn_80155DAC(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 7, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80107FD8(&model, &model);
    }
}

ControlCdnSleep::~ControlCdnSleep() {
    mOwner->mStatus.ClearCondition(0x10);
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_80108080(&mOwner->mModel);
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
    atn::Model* model = mOwner->GetModel();
    model->mUnk34C = 1;
    model->mMotionSets[0].mUnk20 = 1.0f;
    model->SetMotion(0, 8, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    if (BattleTask::GetInstance() != 0) {
        BattleTask::GetInstance()->fn_80108080(model);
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

ControlCdnPiyo::ControlCdnPiyo(CharaTask* owner, const atn::Vector3& direction, int a, int b)
    : ControlBase(owner), mUnk0C(a), mUnk10(b) {
    mUnk08 = 0;
    mOwner->mActionMode = 0;
    mOwner->mUnk560 = 0x36;
    mOwner->mStatus.SetCondition(0x4000, 0);
    mOwner->mUnk12A7_20 = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (mOwner->mUnk12A7_40) {
        mOwner->fn_80155DAC(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, b != 0 ? 0x1E1 : 0x35, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mUnk14 = direction;
    if (!(atn::fn_80011220(direction.GetSquareLength()) < FLT_EPSILON)) {
        mUnk20 = atn::fn_80011034(-direction);
        mUnk14.fn_800F7FF0();
    } else {
        mUnk20 = mOwner->mRotation;
        mUnk14 = -mOwner->fn_8014052C();
    }
    if (mUnk0C <= 0.0f) {
        mUnk0C = mUnk10 != 0 ? PIYO_TIME_LONG : PIYO_TIME;
    }
    mOwner->fn_801446F0();
    if (BattleTask::instance_ != 0) {
        BattleTask::instance_->fn_801079C0(&model, &model);
    }
}

ControlCdnPiyo::~ControlCdnPiyo() {
    mOwner->mStatus.ClearCondition(0x4000);
    BattleTask* effect = BattleTask::instance_;
    atn::Model* model = &mOwner->mModel;
    if (effect != 0) {
        effect->fn_80107A68(model);
    }
}

int ControlCdnPiyo::VFunc01() {
    int result = 0;
    mUnk0C -= atn::RenderConfig::instance_->GetFrameStep();
    atn::Model& model = mOwner->mModel;
    if (mOwner->mType == 0) {
        if (Config::instance_->mUnk48C.fn_8012476C(0x22)) {
            mUnk0C -= 14.0f * atn::RenderConfig::instance_->GetFrameStep();
        }
    }
    switch (mUnk08) {
    case 0:
        if (mUnk10 != 0) {
            mOwner->mUnk6B8 = mUnk14 * (13.0f / 45.0f);
        } else {
            mOwner->mUnk6B8 = mUnk14;
        }
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            mUnk08 = 1;
            model.mUnk34C = 1;
            model.mMotionSets[0].mUnk20 = 1.0f;
            model.SetMotion(0, 0x1E2, 0.0f, 1, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
        }
        break;
    case 1:
        mOwner->mUnk6B8 = atn::Vector3(0.0f, 0.0f, 0.0f);
        if (mUnk0C < 0.0f || (mOwner->mStatus.mUnk0C & 0x4000) != 0x4000) {
            result = 1;
        }
        break;
    }
    mOwner->ControlActionSub(0.0f, mUnk20, 1.0f, 0);
    return result;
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

ControlCdnPsycho::ControlCdnPsycho(CharaTask* owner, int a)
    : ControlBase(owner), mUnk08(0), mUnk0C(210.0f), mUnk10(a) {
    mOwner->mUnk560 = 0x38;
    mOwner->mStatus.SetCondition(0x20000, 0);
    mOwner->mUnk12A7_20 = 0;
    mOwner->fn_8016DA4C();
    if (mOwner->mUnk12A4_80) {
        mOwner->fn_801539E0();
    }
    if (mOwner->mUnk12A7_40) {
        mOwner->fn_80155DAC(0);
    }
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    mUnk08 = 1;
    model.SetMotion(0, 0x1E4, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
    mOwner->fn_801446F0();
}

ControlCdnPsycho::~ControlCdnPsycho() { mOwner->mStatus.ClearCondition(0x20000); }

int ControlCdnPsycho::VFunc01() {
    atn::Model& model = mOwner->mModel;
    int result = 0;
    mUnk0C -= atn::RenderConfig::instance_->GetFrameStep();
    if (mOwner->mType == 0) {
        if (Config::instance_->mUnk48C.fn_8012476C(0x22)) {
            mUnk0C -= 9.0f * atn::RenderConfig::instance_->GetFrameStep();
        }
    }
    switch (mUnk08) {
    case 0:
        if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
            mUnk08 = 1;
            model.mUnk34C = 1;
            model.mMotionSets[0].mUnk20 = 1.0f;
            model.SetMotion(0, 0x1E2, 0.0f, 1, 0, 0.1f, 1);
            model.SetMotionSpeed(0, 1.0f);
        }
        break;
    case 1:
        mOwner->mUnk6B8 = atn::Vector3(0.0f, 0.0f, 0.0f);
        if (mUnk0C < 0.0f) {
            result = 1;
        }
        break;
    }
    return result;
}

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

}  // namespace chr
