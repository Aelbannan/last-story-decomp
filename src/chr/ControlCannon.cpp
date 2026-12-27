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
    mOwner->SetUnk560(0x20);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x6C, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 2.0f);
    mOwner->fn_801446F0();
}

int ControlCannonLift::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    if (mOwner->mUnk1208 == 0) {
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
                int seq = mUnk08->GetUnk524();
                if (seq == -2) {
                    if (mUnk08->GetUnk520() == lbl_8087F628->GetMyId()) {
                        ok = true;
                    } else {
                        fail = true;
                    }
                } else if (seq != -1) {
                    int state = lbl_8087F610->fn_804F5E3C(seq);
                    if (state == 0) {
                        release = false;
                    } else if (state == 1) {
                        int* data = lbl_8087F610->fn_804F5B0C(mUnk08->GetUnk524());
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
                    lbl_8087F610->fn_804F5CA0(mUnk08->GetUnk524());
                    mUnk0E = false;
                }
            }
            if (fail == true) {
                mUnk0C = false;
                mOwner->mUnk1208 = 0;
                return 1;
            }
            if (ok == true) {
                mOwner->mUnk1208 = mUnk08;
                gmk::ScriptParam param;
                param.mState = 2;
                param.mUnk10 = mOwner;
                mUnk08->ScriptTrigger(&param);
            }
        } else if (model->GetMotionFrame(0) >= 15.0f && mOwner->mUnk1208 == 0) {
            mOwner->mUnk1208 = mUnk08;
            gmk::ScriptParam param;
            param.mState = 2;
            param.mUnk10 = mOwner;
            mUnk08->ScriptTrigger(&param);
        }
    } else {
        if (mOwner->IsPlayer() && Config::GetInstance()->GetKeyInput().fn_801240B4(0x20)) {
            mUnk0C = true;
        } else {
            mUnk0C = false;
        }
    }
    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0) - 8.0f) {
        if (lbl_8087F610 != 0) {
            if (mOwner->mUnk1208 != 0) {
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
    if (lbl_8087F610 != 0 && mOwner->mUnk1208 == 0) {
        if (mUnk0E == true) {
            lbl_8087F610->fn_804F5CA0(mUnk08->GetUnk524());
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

ControlCannonThrow::ControlCannonThrow(CharaTask* owner, const atn::Vector3& a, float b)
    : ControlBase(owner), mUnk08(a), mUnk14(b) {
    mOwner->SetUnk560(0x22);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x70, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    mOwner->fn_801446F0();
}

int ControlCannonThrow::VFunc01() {
    atn::Model* model = mOwner->GetModel();
    if (model->GetMotionFrame(0) >= 10.0f && mOwner->mUnk1208 != 0) {
        if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetCurrentMap() != 0 &&
            GameTask::GetInstance()->GetCurrentMap()->GetMapId() == 11 &&
            GameTask::GetInstance()->GetCurrentMap()->GetMapSubId() == 3) {
            Em208Queen* queen = (Em208Queen*)EnemyManager::GetInstance()->FindByField58(4);
            if (queen != 0 && queen->fn_802CCA0C()) {
                atn::Vector3 pos =
                    queen->GetPosition() + sUnk807C7BD0.fn_8010F6FC(atn::RotMatrixY(queen->GetDirection().y));
                if ((pos - mUnk08).fn_8000D3A4() < mUnk14) {
                    gmk::ScriptParam param;
                    param.mState = 6;
                    param.mUnk14 = pos;
                    param.mUnk10 = mOwner;
                    param.mUnk04 = 50;
                    mOwner->GetUnk1208()->ScriptTrigger(&param);
                    mOwner->mUnk1208 = 0;
                    return 0;
                }
            }
        }
        gmk::ScriptParam param;
        param.mState = 5;
        param.mUnk10 = mOwner;
        param.mUnk14 = mUnk08;
        mOwner->GetUnk1208()->SetUnk520(0xFF);
        mOwner->GetUnk1208()->ScriptTrigger(&param);
        mOwner->mUnk1208 = 0;
    } else if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
        return 1;
    }
    if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetCurrentMap() != 0 &&
        GameTask::GetInstance()->GetCurrentMap()->GetMapId() == 11 &&
        GameTask::GetInstance()->GetCurrentMap()->GetMapSubId() == 3) {
        Em208Queen* queen = (Em208Queen*)EnemyManager::GetInstance()->FindByField58(4);
        if (queen != 0 && queen->fn_802CCA0C()) {
            atn::Vector3 pos =
                queen->GetPosition() + sUnk807C7BD0.fn_8010F6FC(atn::RotMatrixY(queen->GetDirection().y));
            if ((pos - mUnk08).fn_8000D3A4() < mUnk14) {
                queen->mUnk1544 = 1;
            }
        }
    }
    return 0;
}

ControlCannonTarget::ControlCannonTarget(CharaTask* owner) : ControlMoveCursor(owner), mUnk2C(0) {
    mOwner->SetUnk560(0x21);
    atn::Model* model = mOwner->GetModel();
    model->SetUnk34C(1);
    model->SetUnk20(0, 1.0f);
    model->SetMotion(0, 0x6F, 0.0f, 0, 0, 0.1f, 1);
    model->SetMotionSpeed(0, 1.0f);
    mUnk08 = mOwner->GetPosition() + mOwner->fn_8014052C() * 30.0f;
    mUnk28 = mOwner->GetUnk1208()->fn_803FB830();
    mOwner->SetSkill(0);
    mOwner->mUnkF60.mUnk0C = mUnk08;
    mOwner->mUnkF60.mUnk18 = mUnk28;
}

int ControlCannonTarget::VFunc01() {
    int result = 0;
    if (mOwner->IsPlayer()) {
        bool hasQueen = false;
        ControlMoveCursor::UnkParam param;
        if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetCurrentMap() != 0 &&
            GameTask::GetInstance()->GetCurrentMap()->GetMapId() == 11 &&
            GameTask::GetInstance()->GetCurrentMap()->GetMapSubId() == 3) {
            Em208Queen* queen = (Em208Queen*)EnemyManager::GetInstance()->FindByField58(4);
            if (queen != 0 && queen->fn_802CCA0C()) {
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
        if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetCurrentMap() != 0 &&
            GameTask::GetInstance()->GetCurrentMap()->GetMapId() == 11 &&
            GameTask::GetInstance()->GetCurrentMap()->GetMapSubId() == 3) {
            Em208Queen* queen = (Em208Queen*)EnemyManager::GetInstance()->FindByField58(4);
            if (queen != 0 && queen->fn_802CCA0C()) {
                atn::Vector3 pos =
                    queen->GetPosition() + sUnk807C7BD0.fn_8010F6FC(atn::RotMatrixY(queen->GetDirection().y));
                if ((pos - mUnk08).fn_8000D3A4() < mUnk28) {
                    queen->mUnk1544 = 1;
                }
            }
        }
        if (Config::GetInstance()->GetKeyInput().fn_801231D0(0x21)) {
            mUnk2C = 1;
            result = 1;
        } else if (Config::GetInstance()->GetKeyInput().fn_801231D0(0x1F)) {
            mOwner->fn_801750FC();
            result = 1;
        }
    }
    mOwner->SetSkill(0);
    mOwner->mUnkF60.mUnk0C = mUnk08;
    mOwner->mUnkF60.mUnk18 = mUnk28;
    return result;
}

boost::function<void()> ControlCannonTarget::VFunc02() const {
    if (mUnk2C != 0) {
        return boost::bind(&CharaTask::fn_8017518C, mOwner);
    }
    return ControlBase::VFunc02();
}

}  // namespace chr
