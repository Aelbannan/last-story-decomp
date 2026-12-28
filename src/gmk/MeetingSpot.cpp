#include "gmk/MeetingSpot.h"
#include "CharaTask.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include <math.h>

namespace gmk {

// Motion numbers, names descriptive. The game picks between two of them with branches, which it does for enum
// constants but not for plain numbers.
enum {
    MOTION_75 = 0x75,
    MOTION_76 = 0x76,
    MOTION_77 = 0x77,
    MOTION_78 = 0x78,
    MOTION_79 = 0x79,
    MOTION_7A = 0x7A,
    MOTION_7B = 0x7B,
    MOTION_7C = 0x7C,
    MOTION_7D = 0x7D,
    MOTION_7E = 0x7E,
    MOTION_7F = 0x7F,
    MOTION_80 = 0x80,
    MOTION_81 = 0x81,
    MOTION_82 = 0x82,
    MOTION_83 = 0x83,
};

MeetingSpot* MeetingSpot::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MeetingSpot(parent, point);
    }
    return 0;
}

bool MeetingSpot::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        return true;
    }
    return false;
}

void MeetingSpot::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.y = mPoint->mRotationY;
    if (mPoint->mIntParams[3] == 1 || mPoint->mIntParams[3] == 4) {
        mRotation.y = atn::NormalizeAngle((float)M_PI + mRotation.y);
    }
    mUnk10C = GameTask::instance_->mUnk10D8->fn_803C1560(mPosition, 0, 0, 0, -1.0f, 1);
    fn_803FD328(0);
}

void MeetingSpot::LoopExecute() {
    bool cancel = !Slot22();
    if (!cancel) {
        cancel = (atn::RenderManager::instance_->mCamera.mPosition - mPosition).GetSquareLength() > 250000.0f;
    }
    if (!cancel && mPoint->mIntParams[3] == 1 && mUnk108 < 7) {
        PlayerTask* player = PlayerManager::instance_->GetCharaTop();
        if (player->mCtrlMode == 6 && player->mUnk560 == 0x3D) {
            atn::Vector3 pos = player->mPosition;
            if ((pos - mPosition).GetSquareLengthXZ() < 49.0f) {
                cancel = true;
            }
        }
    }
    if (cancel) {
        if (mUnk108 != 0) {
            fn_803FD328(10);
        }
        return;
    }

    for (int i = 0; i < 2; i++) {
        if (mUnkF8[i] != 0) {
            if ((mUnkF8[i]->mCtrlMode == 6 && mUnkF8[i]->mUnk560 == 0x44) || mUnkF8[i]->fn_8016D3F8()) {
                switch (mUnk108) {
                case 3:
                case 4:
                    fn_803FD328(10);
                    return;
                case 5:
                    if (i == 0) {
                        fn_803FD328(10);
                    }
                    return;
                case 6:
                case 7:
                    fn_803FD328(10);
                    return;
                case 8:
                case 9:
                    fn_803FD328(10);
                    return;
                }
            }
        }
    }

    switch (mUnk108) {
    case 0:
        mUnk110++;
        if (mPoint->mUnk7C != 0 && mUnk110 > mPoint->mIntParams[0]) {
            fn_803FD328(1);
        }
        break;
    case 1:
        if (mUnkF8[0] == 0) {
            mUnkF8[0] = fn_803FD0A0(0);
        }
        if (mUnkF8[0] != 0) {
            mUnkF8[0]->fn_80170F20(mPosition, 0, mRotation.y, -1.0f);
            mUnkF8[0]->mAIData.mUnkE0_8000 = 1;
            fn_803FD328(2);
        }
        break;
    case 2:
        if (mUnkF8[0]->mPointMove.mUnk2C != 0) {
            fn_803FD328(3);
        }
        break;
    case 3: {
        atn::Model* model = mUnkF8[0]->GetModel();
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            fn_803FD328(4);
        }
        break;
    }
    case 4:
        if (mUnkF8[1] == 0) {
            mUnkF8[1] = fn_803FD0A0(mUnkF8[0]);
        }
        if (mUnkF8[1] != 0) {
            atn::Vector3 offset;
            float rotY;
            switch (mPoint->mIntParams[3]) {
            case 2:
            case 3:
                offset.Set(15.0f, 0.0f, 0.0f);
                rotY = mRotation.y;
                break;
            case 1:
                offset.Set(-15.0f, 0.0f, 0.0f);
                rotY = mRotation.y;
                break;
            case 4:
                offset.Set(0.0f, 0.0f, -15.0f);
                rotY = mRotation.y;
                break;
            default:
                offset.Set(0.0f, 0.0f, 15.0f);
                rotY = atn::NormalizeAngle((float)M_PI + mRotation.y);
                break;
            }
            offset.fn_80011410(atn::RotMatrixY(mRotation.y));
            mUnkF8[1]->fn_80170F20(mPosition + offset, 0, rotY, -1.0f);
            mUnkF8[1]->mAIData.mUnkE0_8000 = 1;
            fn_803FD328(5);
        } else {
            mUnk110++;
            if (mUnk110 > 900) {
                fn_803FD328(9);
            }
        }
        break;
    case 5:
        if (mUnkF8[1]->mPointMove.mUnk2C != 0) {
            fn_803FD328(6);
        } else {
            mUnk110++;
            if (mUnk110 > 900) {
                fn_803FD328(9);
            }
        }
        break;
    case 6: {
        atn::Model* model = mUnkF8[1]->GetModel();
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            fn_803FD328(7);
        }
        break;
    }
    case 7:
        mUnk110++;
        if (mUnk110 > mPoint->mIntParams[1]) {
            if (mPoint->mIntParams[1] != 0 || mUnk110 > 300) {
                fn_803FD328(8);
            }
        }
        break;
    case 8: {
        atn::Model* model = mUnkF8[1]->GetModel();
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            fn_803FD328(9);
        }
        break;
    }
    case 9: {
        atn::Model* model = mUnkF8[0]->GetModel();
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            fn_803FD328(10);
        }
        break;
    }
    }
}

void MeetingSpot::SetCharaMotion(int index, int motionNo, float frame, int loop) {
    mUnkF8[index]->SetControlMode(9);
    mUnkF8[index]->mModel.SetUnk34C(1);
    mUnkF8[index]->mModel.SetUnk20(0, 1.0f);
    mUnkF8[index]->mModel.SetMotionSpeed(0, 1.0f);
    mUnkF8[index]->mModel.SetMotion(0, motionNo, frame, loop, 0, 0.1f, 1);
}

CharaTask* MeetingSpot::fn_803FD0A0(CharaTask* exclude) {
    float maxDistSq = 6400.0f;
    float bestDistSq = 0.0f;
    CharaTask* best = 0;

    for (NpcTask* npc = NpcManager::instance_->GetCharaTop(); npc != 0; npc = npc->GetNext()) {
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
        if (GameTask::instance_->mUnk10D8->GetNextPoint(npc->mAIData.mPointMove.mUnk00, mUnk10C) <= 0) {
            continue;
        }
        float distSq = (npc->mPosition - mPosition).GetSquareLength();
        if (distSq < maxDistSq && distSq > bestDistSq) {
            bestDistSq = distSq;
            best = npc;
        }
    }
    return best;
}

void MeetingSpot::fn_803FD328(int state) {
    mUnk108 = state;
    mUnk110 = 0;

    switch (state) {
    case 3:
        switch (mPoint->mIntParams[3]) {
        case 0:
        case 2:
            fn_803FD328(4);
            break;
        case 1:
            SetCharaMotion(0, MOTION_78, 0.0f, 0);
            break;
        case 3:
            SetCharaMotion(0, MOTION_7E, 0.0f, 0);
            break;
        case 4:
            SetCharaMotion(0, MOTION_81, 0.0f, 0);
            break;
        }
        break;
    case 4:
        if (mPoint->mIntParams[2] > 1) {
            switch (mPoint->mIntParams[3]) {
            case 0:
                SetCharaMotion(0, 2, 0.0f, 1);
                break;
            case 2:
                SetCharaMotion(0, 2, 0.0f, 1);
                break;
            case 1: {
                SetCharaMotion(0, MOTION_79, 1.0f, 1);
                atn::Vector3 rot;
                rot = mUnkF8[0]->mRotation;
                rot.y = atn::NormalizeAngle((float)M_PI + rot.y);
                mUnkF8[0]->mRotation = rot;
                break;
            }
            case 3:
                SetCharaMotion(0, MOTION_7F, 0.0f, 1);
                break;
            case 4: {
                SetCharaMotion(0, MOTION_82, 1.0f, 1);
                atn::Vector3 rot;
                rot = mUnkF8[0]->mRotation;
                rot.y = atn::NormalizeAngle((float)M_PI + rot.y);
                mUnkF8[0]->mRotation = rot;
                break;
            }
            }
        } else {
            fn_803FD328(7);
        }
        break;
    case 6:
        switch (mPoint->mIntParams[3]) {
        case 0:
        case 2:
        case 4:
            fn_803FD328(7);
            break;
        case 1:
            SetCharaMotion(1, MOTION_78, 0.0f, 0);
            break;
        case 3:
            SetCharaMotion(1, MOTION_7E, 0.0f, 0);
            break;
        }
        break;
    case 7:
        for (int i = 0; i < 2; i++) {
            if (mUnkF8[i] != 0) {
                switch (mPoint->mIntParams[3]) {
                case 0:
                    if (mPoint->mIntParams[2] == 1) {
                        SetCharaMotion(i, MOTION_75, 0.0f, 1);
                    } else {
                        SetCharaMotion(i, i == 0 ? MOTION_76 : MOTION_77, 0.0f, 1);
                    }
                    break;
                case 2:
                    SetCharaMotion(i, MOTION_7D, 0.0f, 1);
                    break;
                case 1:
                    SetCharaMotion(i, i == 0 ? MOTION_7B : MOTION_7C, 0.0f, 0);
                    if (i == 1) {
                        atn::Vector3 rot = mUnkF8[0]->mRotation;
                        rot.y = atn::NormalizeAngle((float)M_PI + rot.y);
                        mUnkF8[i]->mRotation = rot;
                    }
                    break;
                case 3:
                    SetCharaMotion(i, MOTION_7F, 0.0f, 0);
                    break;
                case 4:
                    if (i == 1) {
                        SetCharaMotion(i, MOTION_76, 0.0f, 0);
                    }
                    break;
                }
            }
        }
        break;
    case 8:
        if (mUnkF8[1] != 0) {
            switch (mPoint->mIntParams[3]) {
            case 0:
            case 2:
            case 4:
                fn_803FD328(9);
                break;
            case 1:
                SetCharaMotion(1, MOTION_7A, 0.0f, 0);
                break;
            case 3:
                SetCharaMotion(1, MOTION_80, 0.0f, 0);
                break;
            }
        } else {
            fn_803FD328(9);
        }
        break;
    case 9:
        if (mUnkF8[0] != 0) {
            switch (mPoint->mIntParams[3]) {
            case 0:
            case 2:
                fn_803FD328(10);
                break;
            case 1:
                SetCharaMotion(0, MOTION_7A, 0.0f, 0);
                break;
            case 3:
                SetCharaMotion(0, MOTION_80, 0.0f, 0);
                break;
            case 4:
                SetCharaMotion(0, MOTION_83, 0.0f, 0);
                break;
            }
        } else {
            fn_803FD328(10);
        }
        break;
    case 10:
        for (int i = 0; i < 2; i++) {
            if (mUnkF8[i] != 0) {
                mUnkF8[i]->fn_8015495C(0, 1, 1, 1);
                if ((mUnkF8[i]->mCtrlMode == 6 && mUnkF8[i]->mUnk560 == 0x44) || mUnkF8[i]->fn_8016D3F8()) {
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
        fn_803FD328(0);
        break;
    }
}

void MeetingSpot::Draw() {}

int MeetingSpot::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 1:
    case 2:
        mState = param->mState;
        break;
    }
    return mState;
}

bool MeetingSpot::Slot22() {
    return mState == 2 && mPoint->mUnk7C != 0;
}

MeetingSpot::~MeetingSpot() {}

}  // namespace gmk
