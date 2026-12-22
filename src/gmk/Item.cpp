#include "gmk/Item.h"
#include "EventHookList.h"
#include "MP/ManagerMP.h"
#include "MemoryTag.h"
#include "PlayerManager.h"

extern "C" bool CheckCommonTask__13GimmickCommonFv(atn::Task* task);  // atn::Task::IsChildTaskAllQueried
extern "C" float PSVECDotProduct(const Vec* a, const Vec* b);

namespace gmk {

Item* Item::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Item(parent, point);
    }
    return 0;
}

bool Item::Query() {
    if (CheckCommonTask__13GimmickCommonFv(this)) {
        mState = 2;
        mDropItem->SetTaskPause(0);
        return true;
    }
    return false;
}

void Item::LoopExecute() {
    if (GetCurrentModel() != 0) {
        Update(*GetCurrentModel(), 1);
    }

    int isHost = 1;
    if (lbl_8087F628 != 0 && lbl_8087F628->GetMyId() != lbl_8087F628->GetHostId()) {
        isHost = 0;
    }
    if (mState == 2) {
        if (mPoint->mUnk7C != 0) {
            if (mDropItem->mUnk190 != 0 && mDropItem->Slot22()) {
                mUnkE8 = 6;
                mUnkEC = 0;
            }
            if (isHost) {
                if (!mDropItem->Slot22()) {
                    if (mDropItem->IsFreezeTask()) {
                        mDropItem->MeltTask();
                    }
                    ScriptParam param(3);
                    mDropItem->ScriptTrigger(&param);
                }
                if (mDropItem->mState == 5) {
                    ScriptParam param(3);
                    ScriptTrigger(&param);
                }
            }
        } else if (isHost) {
            if (mDropItem->Slot22()) {
                ScriptParam param(6);
                mDropItem->ScriptTrigger(&param);
            }
        }
    } else if (isHost) {
        if (mDropItem->Slot22() && mDropItem->mState < 5) {
            ScriptParam param(6);
            mDropItem->ScriptTrigger(&param);
        }
        if (mTimer > 0 && --mTimer <= 0) {
            ScriptParam param(2);
            ScriptTrigger(&param);
        }
    }
}

void Item::Draw() {
    if (Slot22()) {
        if (GetCurrentModel() != 0) {
            fn_803ED774(GetCurrentModel());
        }
    }
}

void Item::Slot6() {}

int Item::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 1:
    case 2:
        mState = param->mState;
        break;
    case 3:
        mState = param->mState;
        mTimer = mPoint->mIntParams[2];
        break;
    }
    EventHookList::Instance().Call(11, this, param);
    return param->mState;
}

void Item::fn_803FC65C() {
    if (mDropItem != 0) {
        mDropItem->Slot24(mPoint->mIntParams[0], 0);
    }
    mTimer = mPoint->mIntParams[2];
}

bool Item::Slot22() {
    bool result = false;
    if (mState == 2 && mPoint->mUnk7C != 0) {
        result = true;
    }
    return result;
}

bool Item::Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg) {
    if (Slot22() && arg == 0 && PlayerManager::instance_->GetHead()->mCharaId != 700023) {
        atn::Vector3 diff = mDropItem->mPosition - position;
        float length = diff.GetSquareLength();
        if (length > 0.0001f && length < 225.0f) {
            PSVECNormalize((const Vec*)&diff, (Vec*)&diff);
            return PSVECDotProduct((const Vec*)&direction, (const Vec*)&diff) >= 0.5f || (length < 4.0f ? true : false);
        }
    }
    return false;
}

void Item::Slot17(atn::Task* chara) {
    if (Slot22()) {
        mDropItem->mUnk194 = 1;
    }
}

void Item::fn_803FC870() {
    mDropItem->mUnk198 = 1;
}

}  // namespace gmk
