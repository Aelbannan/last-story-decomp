#include "chr/ControlCannon.h"

#include <boost/bind.hpp>
#include <math.h>

#include "Config.h"
#include "Em208Queen.h"
#include "EnemyManager.h"
#include "EventHookList.h"
#include "GameTask.h"
#include "MP/Manager2.h"
#include "MP/ManagerMP.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "atn/MatrixUtil.h"
#include "gmk/Cannonball.h"

// 0x807C7BD0, a point relative to the queen
static const atn::Vector3 sUnk807C7BD0(3.882f, 98.679f, 10.846f);

namespace chr {

ControlCannonLift::ControlCannonLift(CharaTask* owner, gmk::Cannonball* ball)
    : ControlBase(owner), mUnk08(ball), mUnk0C(true), mUnk0D(false), mUnk0E(false) {
    mOwner->SetCtrlModeSub(0x20);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x6C, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 2.0f);
    mOwner->fn_801446F0();
}

int ControlCannonLift::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    if (mOwner->mCannonball == 0) {
        if (lbl_8087F610 != 0) {
            bool ok = false;
            bool fail = false;
            if (!mUnk0D) {
                mUnk0D = true;
                if (mUnk08->GetUnk520() == 0xFF) {
                    gmk::ScriptParam param;
                    param.mState = 2;
                    param.mUnk10 = mOwner;
                    param.mUnk08 = -1;
                    EventHookList::GetInstance()->Call(11, mUnk08, &param);
                    mUnk08->SetUnk520(lbl_8087F628->GetMyId());
                } else {
                    fail = true;
                }
                mUnk0E = true;
            } else {
                bool release = true;
                int seq = mUnk08->mUnk524;
                if (seq == -2) {
                    if (mUnk08->GetUnk520() == lbl_8087F628->GetMyId()) {
                        ok = true;
                    } else {
                        fail = true;
                    }
                } else if (seq != -1) {
                    int state = lbl_8087F610->GetPendingState(seq);
                    if (state == 0) {
                        release = false;
                    } else if (state == 1) {
                        int* data = lbl_8087F610->GetPendingData(mUnk08->mUnk524);
                        if (data != 0 && data[0] == mUnk08->GetId() && data[1] == mUnk08->GetNo()) {
                            ok = true;
                        } else {
                            fail = true;
                        }
                    } else {
                        fail = true;
                    }
                }
                if (release == true) {
                    lbl_8087F610->ReleasePending(mUnk08->mUnk524);
                    mUnk0E = false;
                }
            }
            if (fail == true) {
                mUnk0C = false;
                mOwner->mCannonball = 0;
                return 1;
            }
            if (ok == true) {
                mOwner->mCannonball = mUnk08;
                gmk::ScriptParam param;
                param.mState = 2;
                param.mUnk10 = mOwner;
                mUnk08->ScriptTrigger(&param);
            }
        } else if (model->GetMotionFrame(0) >= 15.0f && mOwner->mCannonball == 0) {
            mOwner->mCannonball = mUnk08;
            gmk::ScriptParam param;
            param.mState = 2;
            param.mUnk10 = mOwner;
            mUnk08->ScriptTrigger(&param);
        }
    } else {
        if (mOwner->IsPlayer() && Config::Order()->GetKeyInput().On(0x20)) {
            mUnk0C = true;
        } else {
            mUnk0C = false;
        }
    }
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 8.0f) {
        if (lbl_8087F610 != 0) {
            if (mOwner->mCannonball != 0) {
                return 1;
            }
        } else {
            return 1;
        }
    }
    return 0;
}

boost::function<void()> ControlCannonLift::VFunc02() const {
    if (mUnk0C) {
        return boost::bind(&CharaTask::SetProgramControl, mOwner,
                           new (MEMORY_TAG_1, "", "", 0) ControlCannonTarget(mOwner));
    }
    return ControlBase::VFunc02();
}

void ControlCannonLift::VFunc05() {
    if (lbl_8087F610 != 0 && mOwner->mCannonball == 0) {
        if (mUnk0E == true) {
            lbl_8087F610->ReleasePending(mUnk08->mUnk524);
            mUnk0E = false;
        }
        gmk::ScriptParam param;
        param.mState = 3;
        param.mUnk10 = mOwner;
        param.mUnk08 = -1;
        param.mUnk14 = mUnk08->GetPosition();
        param.mUnk14.y += 2.0f;
        int enabled = EventHookList::GetInstance()->GetEnabled();
        EventHookList::GetInstance()->SetEnabled(1);
        EventHookList::GetInstance()->Call(11, mUnk08, &param);
        EventHookList::GetInstance()->SetEnabled(enabled);
    }
}

ControlCannonThrow::ControlCannonThrow(CharaTask* owner, const atn::Vector3& target, float radius)
    : ControlBase(owner), mUnk08(target), mUnk14(radius) {
    mOwner->SetCtrlModeSub(0x22);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x70, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    mOwner->fn_801446F0();
}

int ControlCannonThrow::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    if (model->GetMotionFrame(0) >= 10.0f && mOwner->mCannonball != 0) {
        if (GameTask::Order() != 0 && GameTask::Order()->GetCurrentMap() != 0 &&
            GameTask::Order()->GetCurrentMap()->GetMapId() == 11 &&
            GameTask::Order()->GetCurrentMap()->GetMapSubId() == 3) {
            Em208Queen* queen = (Em208Queen*)EnemyManager::Order()->FindByField58(4);
            if (queen != 0 && queen->IsEating()) {
                atn::Vector3 pos =
                    queen->GetPosition() + sUnk807C7BD0.GetTransformed(atn::RotMatrixY(queen->GetDirection().y));
                if ((pos - mUnk08).GetLength() < mUnk14) {
                    gmk::ScriptParam param;
                    param.mState = 6;
                    param.mUnk14 = pos;
                    param.mUnk10 = mOwner;
                    param.mUnk04 = 50;
                    mOwner->GetCannonball()->ScriptTrigger(&param);
                    mOwner->mCannonball = 0;
                    return 0;
                }
            }
        }
        gmk::ScriptParam param;
        param.mState = 5;
        param.mUnk10 = mOwner;
        param.mUnk14 = mUnk08;
        mOwner->GetCannonball()->SetUnk520(0xFF);
        mOwner->GetCannonball()->ScriptTrigger(&param);
        mOwner->mCannonball = 0;
    } else if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        return 1;
    }
    if (GameTask::Order() != 0 && GameTask::Order()->GetCurrentMap() != 0 &&
        GameTask::Order()->GetCurrentMap()->GetMapId() == 11 &&
        GameTask::Order()->GetCurrentMap()->GetMapSubId() == 3) {
        Em208Queen* queen = (Em208Queen*)EnemyManager::Order()->FindByField58(4);
        if (queen != 0 && queen->IsEating()) {
            atn::Vector3 pos =
                queen->GetPosition() + sUnk807C7BD0.GetTransformed(atn::RotMatrixY(queen->GetDirection().y));
            if ((pos - mUnk08).GetLength() < mUnk14) {
                queen->mUnk1544 = 1;
            }
        }
    }
    return 0;
}

ControlCannonTarget::ControlCannonTarget(CharaTask* owner) : ControlMoveCursor(owner), mUnk2C(0) {
    mOwner->SetCtrlModeSub(0x21);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x6F, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    mUnk08 = mOwner->GetPosition() + mOwner->GetFront() * 30.0f;
    mUnk28 = mOwner->GetCannonball()->fn_803FB830();
    mOwner->SetSkill(0);
    mOwner->mSkillPlace.mTarget = mUnk08;
    mOwner->mSkillPlace.mRadius = mUnk28;
}

int ControlCannonTarget::VFunc01() {
    int result = 0;
    if (mOwner->IsPlayer()) {
        bool hasQueen = false;
        ControlMoveCursor::RaisedArea param;
        if (GameTask::Order() != 0 && GameTask::Order()->GetCurrentMap() != 0 &&
            GameTask::Order()->GetCurrentMap()->GetMapId() == 11 &&
            GameTask::Order()->GetCurrentMap()->GetMapSubId() == 3) {
            Em208Queen* queen = (Em208Queen*)EnemyManager::Order()->FindByField58(4);
            if (queen != 0 && queen->IsEating()) {
                param.mUnk00 = queen->GetPosition();
                param.mUnk0C = mUnk28;
                param.mUnk10 = sUnk807C7BD0.y;
                hasQueen = true;
            }
        }
        if (hasQueen) {
            fn_801C3458(&param, 30.0f, 450.0f, 2.0f * (float)M_PI);
        } else {
            fn_801C3458(0, 30.0f, 450.0f, 2.0f * (float)M_PI);
        }
        if (GameTask::Order() != 0 && GameTask::Order()->GetCurrentMap() != 0 &&
            GameTask::Order()->GetCurrentMap()->GetMapId() == 11 &&
            GameTask::Order()->GetCurrentMap()->GetMapSubId() == 3) {
            Em208Queen* queen = (Em208Queen*)EnemyManager::Order()->FindByField58(4);
            if (queen != 0 && queen->IsEating()) {
                atn::Vector3 pos =
                    queen->GetPosition() + sUnk807C7BD0.GetTransformed(atn::RotMatrixY(queen->GetDirection().y));
                if ((pos - mUnk08).GetLength() < mUnk28) {
                    queen->mUnk1544 = 1;
                }
            }
        }
        if (Config::Order()->GetKeyInput().Press(0x21)) {
            mUnk2C = 1;
            result = 1;
        } else if (Config::Order()->GetKeyInput().Press(0x1F)) {
            mOwner->fn_801750FC();
            result = 1;
        }
    }
    mOwner->SetSkill(0);
    mOwner->mSkillPlace.mTarget = mUnk08;
    mOwner->mSkillPlace.mRadius = mUnk28;
    return result;
}

boost::function<void()> ControlCannonTarget::VFunc02() const {
    if (mUnk2C != 0) {
        return boost::bind(&CharaTask::StartCannonThrow, mOwner);
    }
    return ControlBase::VFunc02();
}

}  // namespace chr
