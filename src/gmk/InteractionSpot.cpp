#include "gmk/InteractionSpot.h"
#include "CharaTask.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "NpcManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"

namespace gmk {

InteractionSpot* InteractionSpot::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) InteractionSpot(parent, point);
    }
    return 0;
}

InteractionSpot::~InteractionSpot() {
}

bool InteractionSpot::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        return true;
    }
    return false;
}

inline int InteractionSpot::GetNearestPoint(const CharaTask* chara) const {
    float dist0 = (mUnk114[0]->mPosition - chara->mPosition).GetSquareLength();
    float dist1 = (mUnk114[1]->mPosition - chara->mPosition).GetSquareLength();
    return dist0 <= dist1 ? 0 : 1;
}

void InteractionSpot::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.y = mPoint->mRotationY;
    GameScene* scene = GameTask::instance_->GetScene();
    mUnk114[0] = scene->FindInteractionPoint(mPoint->mIntParams[0]);
    mUnk114[1] = scene->FindConnectSecond(mUnk114[0]);
    if (mUnk114[1] == 0) {
        mUnk114[1] = scene->FindConnectFirst(mUnk114[0]);
    }
    mUnk10C = scene->fn_803C1560(mUnk114[0]->mPosition, 0, 0, 0, -1.0f, 1);
    fn_8042952C(0);
}

void InteractionSpot::LoopExecute() {
    bool cancel = !Slot22();
    if (!cancel) {
        cancel = (atn::RenderManager::instance_->mCamera.mPosition - mPosition).GetSquareLength() > 250000.0f;
    }
    if (cancel) {
        if (mUnk108 != 0) {
            fn_8042952C(11);
        }
        return;
    }

    switch (mUnk108) {
    case 0:
        mUnk110++;
        if (mPoint->mUnk7C != 0 && mUnk110 > mPoint->mIntParams[1]) {
            fn_8042952C(1);
        }
        break;
    case 1:
        if (mUnkF8[0] == 0) {
            mUnkF8[0] = fn_8042917C(0);
        }
        if (mUnkF8[0] != 0) {
            mUnk11C = GetNearestPoint(mUnkF8[0]);
            mUnkF8[0]->fn_80170F20(mUnk114[mUnk11C]->mPosition, 0x48, mRotation.y, 3.0f);
            mUnkF8[0]->mAIData.mUnkE0_8000 = 1;
            fn_8042952C(2);
        }
        break;
    case 2:
        if (mUnkF8[0]->mCtrlMode == 6) {
            fn_8042952C(11);
        } else if (mUnkF8[0]->mPointMove.mUnk2C != 0) {
            mUnk11C = !mUnk11C;
            mUnkF8[0]->fn_80170F20(mUnk114[mUnk11C]->mPosition, 0x48, mRotation.y, 3.0f);
            fn_8042952C(3);
        } else {
            int nearest = GetNearestPoint(mUnkF8[0]);
            if (mUnk11C != nearest) {
                mUnk11C = nearest;
                mUnkF8[0]->fn_80170F20(mUnk114[mUnk11C]->mPosition, 0x48, mRotation.y, 3.0f);
            }
        }
        break;
    case 3:
        if (mUnkF8[0]->mPointMove.mUnk2C != 0 || mUnkF8[0]->mCtrlMode == 6) {
            fn_8042952C(11);
        }
        break;
    }
}

// Removed by the linker. Reconstructed from the constant 1.0f at 0x8088670C, which stands between those of LoopExecute
// and 0x8042917C, and from MeetingSpot::SetCharaMotion, which stands at the same place there. That one
// has its 0.1f behind the 1.0f, here it is missing, so the blend time is an argument. The name and body are not proven.
void InteractionSpot::SetCharaMotion(int index, int motionNo, float frame, int loop, float blend) {
    mUnkF8[index]->SetControlMode(9);
    mUnkF8[index]->mModel.SetUnk34C(1);
    mUnkF8[index]->mModel.SetUnk20(0, 1.0f);
    mUnkF8[index]->mModel.SetMotionSpeed(0, 1.0f);
    mUnkF8[index]->mModel.SetMotion(0, motionNo, frame, loop, 0, blend, 1);
}

CharaTask* InteractionSpot::fn_8042917C(CharaTask* exclude) {
    float bestDistSq = 2500.0f;
    CharaTask* best = 0;
    GameScene* scene = GameTask::instance_->mUnk10D8;

    for (NpcTask* npc = NpcManager::instance_->GetHead(); npc != 0; npc = npc->GetNext()) {
        if (npc == exclude) {
            continue;
        }
        if (exclude != 0 && npc->mCharaId == exclude->mCharaId) {
            continue;
        }
        if (npc == mUnk100[0] || npc == mUnk100[1]) {
            continue;
        }
        if (npc->mAIData.mUnkE0_8000) {
            continue;
        }
        if (npc->mCtrlMode != 2) {
            continue;
        }
        if (!npc->IsUnkA() || npc->IsDeleteRequestedTask()) {
            continue;
        }
        bool matched = false;
        for (unsigned int i = 4; i < 8; i++) {
            int id = mPoint->mIntParams[i];
            if (id == npc->GetCharaId()) {
                matched = true;
                break;
            }
            if (id == 0 && i == 4) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            continue;
        }
        if (npc->mAIData.mPointMove.mUnk00 <= 0) {
            continue;
        }
        if (scene->GetNextPoint(npc->mAIData.mPointMove.mUnk00, mUnk10C) <= 0) {
            continue;
        }
        int nearest = GetNearestPoint(npc);
        atn::Vector3 diff = mUnk114[nearest]->mPosition - npc->mPosition;
        float distSq = diff.GetSquareLength();
        if (distSq < 22500.0f && distSq > bestDistSq) {
            diff.fn_800F7FF0();
            atn::Vector3 dir = npc->fn_8014052C();
            if (diff.fn_801A03E8(dir) > 0.70710677f) {
                bestDistSq = distSq;
                best = npc;
            }
        }
    }
    return best;
}

void InteractionSpot::fn_8042952C(int state) {
    mUnk108 = state;
    mUnk110 = 0;

    switch (state) {
    case 11:
        for (int i = 0; i < 2; i++) {
            if (mUnkF8[i] != 0) {
                mUnkF8[i]->fn_8015495C(0, 1, 1, 1);
                if (mUnkF8[i]->mCtrlMode == 6) {
                    if (mUnkF8[i]->mType == 0) {
                        mUnkF8[i]->mPrevCtrlMode = 1;
                    } else {
                        mUnkF8[i]->mPrevCtrlMode = 2;
                    }
                } else {
                    mUnkF8[i]->fn_8016EB48(0, 0, 0);
                }
                mUnkF8[i]->mAIData.mUnkE0_8000 = 0;
            }
            mUnk100[i] = mUnkF8[i];
            mUnkF8[i] = 0;
        }
        fn_8042952C(0);
        break;
    }
}

void InteractionSpot::Draw() {
}

int InteractionSpot::ScriptTrigger(ScriptParam* param) {
    int value;

    if (param == 0) {
        return 0;
    }
    value = param->mState;
    if ((unsigned int)(value - 1) <= 1) {
        mState = value;
    }
    return mState;
}

bool InteractionSpot::Slot22() {
    bool ret;

    ret = false;
    if (mState == 2 && mPoint->mUnk7C != 0) {
        ret = true;
    }
    return ret;
}

} // namespace gmk
