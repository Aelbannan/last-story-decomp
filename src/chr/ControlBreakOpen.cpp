#include "chr/ControlBreakOpen.h"

#include <math.h>

#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "chr/ControlExtern.h"

namespace chr {

ControlBreakOpen::ControlBreakOpen(CharaTask* owner, GimmickCommon* gimmick)
    : ControlBase(owner), mStep(0), mGimmick(gimmick), mRestPressCount(20) {
    owner->SetCtrlModeSub(CharaTask::CTRL_SUB_BREAK_OPEN);
    atn::Model* model = mOwner->GetModel();
    model->SetActiveSetNum(1);
    model->SetMotionWeight(0, 1.0f);
    model->SetMotion(0, 0x237, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    GameCamera::FixProgramParam param;
    param.mPosition.Set(-20.0f, 3.0f, -15.0f);
    param.mTarget.Set(0.0f, 10.0f, 5.0f);
    param.mAngleOfView = (float)M_PI / 4.0f;
    param.mPlayerOffset = 1;
    GameTask::Order()->GetCamera().mFixProgramParam = param;
    GameTask::Order()->GetCamera().SetMode(GameCamera::MODE_18);
}

int ControlBreakOpen::Execute() {
    atn::Model* model = mOwner->GetModel();
    switch (mStep) {
    case 0:
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            model->SetMotion(0, 0x238, 0.0f, 1, 0, 0.1f, 1);
            gmk::ScriptParam param;
            param.mState = 2;
            mGimmick->ScriptTrigger(&param);
            mStep = 1;
        }
        break;
    case 1:
        GameUI::instance_->mIsEventButtonShown = 1;
        if (Config::instance_->GetKeyInput().Press(CharaPadData::ACTION_DECIDE) != 0) {
            mRestPressCount--;
            if (mRestPressCount <= 0) {
                model->SetMotion(0, 0x239, 0.0f, 0, 0, 0.1f, 1);
                gmk::ScriptParam param;
                param.mState = 3;
                mGimmick->ScriptTrigger(&param);
                mStep = 2;
            }
        }
        break;
    case 2:
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            return 1;
        }
        break;
    }
    return 0;
}

void ControlBreakOpen::Cancel() {
    if (mStep < 2) {
        gmk::ScriptParam param;
        param.mState = 1;
        mGimmick->ScriptTrigger(&param);
    }
}

}  // namespace chr
