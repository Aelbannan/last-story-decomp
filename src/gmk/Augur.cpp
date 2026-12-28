#include "gmk/Augur.h"
#include "CharaTask.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "NpcManager.h"
#include "NpcTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"

#include <stdlib.h>

namespace gmk {

Augur* Augur::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Augur(parent, point);
    }
    return 0;
}

Augur::Augur(atn::Task* parent, const gs::GimmickPoint* point)
    : GimmickCommon(parent, point->mGimmickId, point->mNo),
      mPoint(point),
      mUnkFC(0),
      mUnk11C(0),
      mUnk120(0),
      mUnk124(0),
      mUnk128(0),
      mUnk148(0) {
    mState = 0;
    mLoadState = 1;
}

bool Augur::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        mUnkF8 = 2;
        return true;
    }
    return false;
}

void Augur::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.Set(0.0f, mPoint->mRotationY, 0.0f);
    atn::Vector3 offset(-7.0f, 0.0f, 6.0f);
    offset.Transform(atn::RotMatrixY(mRotation.y));
    GameScene* scene = GameTask::Order()->GetScene();
    mUnk104 = mPosition + offset;
    mUnk110 = mRotation;
    mUnk110.y = atn::NormalizeAngle(mUnk110.y + (float)M_PI / 2.0f);
    mUnk100 = scene->FindMovePoint(mUnk104, 0, 0, 0, -1.0f, 1);
    mUnk120 = 0;
    mUnk124 = 0;
    mUnk128 = 0;
    mState = 2;
    fn_8041EE28();
}

void Augur::fn_8041EE28() {
    mUnk11C = NpcManager::instance_->FindByField58(mPoint->mIntParams[0]);
    if (mUnk11C != 0) {
        if (mUnk11C->IsDeleteRequestedTask() || !mUnk11C->IsQueriedTask() || mUnk11C->IsDeletedTask()) {
            mUnk11C = 0;
        }
    }
    if (mUnk11C != 0) {
        mUnk11C->SetControlMode(10);
        mUnk11C->mPointFlags |= 1;
        mUnk11C->mUnk54C |= 0x1000000;
        mUnk11C->mPosition = mPosition;
        mUnk11C->mRotation = mRotation;
        fn_8041F6A4(STATE_2);
        mUnk11C->CalcBaseMatrix();
        mUnk11C->mModel.ClearAttribute(atn::ModelBase::ATTRIBUTE_40);
        mUnk11C->mModel.SetMotionBlend(0, 1.0f);
        mUnk11C->mModel.UpdateMotion(1);
        mUnk11C->mModel.CalcMatrixStack(0);
    }
}

void Augur::LoopExecute() {
    if (mUnk11C != 0 && mUnk11C->IsDeleteRequestedTask()) {
        mUnk11C = 0;
        if (mUnk120 != 0 && !mUnk120->IsDeleteRequestedTask()) {
            mUnk120->fn_8015495C(0, 1, 1, 1);
            mUnk120->fn_8016EB48(0, 0, 0);
            if (mUnk120->IsUnkF()) {
                mUnk120->mAIData.mUnkE0_8000 = 0;
                mUnk120->mPointFlags &= ~1;
                mUnk120->mUnk54C &= ~0x1000000;
            }
            mUnk120 = 0;
            mUnk124 = 0;
            mUnk128 = 0;
        }
        return;
    }
    if (mUnk11C == 0) {
        fn_8041EE28();
        if (mUnk11C == 0) {
            return;
        }
    }
    if (mState == 1) {
        return;
    }
    if ((atn::RenderManager::instance_->mCamera.mPosition - GetPosition()).GetSquareLength() > 250000.0f && mUnkF8 == STATE_2) {
        return;
    }
    switch (mUnkF8) {
    case STATE_2:
        if (mUnk120 == 0) {
            mUnk120 = fn_8041F434(mUnk124);
        }
        if (mUnk120 != 0) {
            fn_8041F6A4(STATE_3);
        }
        break;
    case STATE_3:
        if (mUnk120->mPointMove.mUnk2C != 0) {
            fn_8041F6A4(STATE_4);
        }
        break;
    case STATE_4: {
        mUnk120->SetPosition(mUnk120->GetPosition() + mUnk12C);
        mUnk120->SetRotation(mUnk120->GetDirection() + mUnk138);
        atn::Model* model = mUnk120->GetModel();
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            fn_8041F6A4(STATE_5);
        }
        break;
    }
    case STATE_5: {
        if (mUnk120->IsUnkF()) {
            atn::Model* model = mUnk11C->GetModel();
            if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
                int r = rand() % 100;
                fn_8041F6A4(r > mPoint->mIntParams[1] ? STATE_6 : STATE_7);
            }
        }
        break;
    }
    case STATE_6:
    case STATE_7: {
        mUnk120->SetPosition(mUnk120->GetPosition() + mUnk12C);
        mUnk120->SetRotation(mUnk120->GetDirection() + mUnk138);
        atn::Model* model = mUnk120->GetModel();
        if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
            fn_8041F6A4(STATE_8);
        } else {
            mUnkFC--;
        }
        break;
    }
    }
}

int Augur::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    fn_8041F6A4(mState);
    return mState;
}

bool Augur::Slot22() {
    return mState != 1 && mPoint->mUnk7C != 0;
}

CharaTask* Augur::fn_8041F434(CharaTask* exclude) {
    CharaTask* result = 0;
    float maxDistSq = 0.0f;
    for (NpcTask* npc = NpcManager::instance_->GetCharaTop(); npc != 0; npc = npc->GetNext()) {
        if (npc == exclude) {
            continue;
        }
        if (exclude != 0 && mUnk128 == npc->mCharaId) {
            continue;
        }
        if (npc->mAIData.mUnkE0_8000 != 0) {
            continue;
        }
        if (npc->mCtrlMode != 2) {
            continue;
        }
        if (!npc->IsUnkA() || npc->IsDeleteRequestedTask()) {
            continue;
        }
        bool found = false;
        for (unsigned int i = 4; i < 8; i++) {
            int id = mPoint->mIntParams[i];
            if (id == npc->GetCharaId()) {
                found = true;
                break;
            }
            if (id == 0 && i == 4) {
                found = true;
                break;
            }
        }
        if (!found) {
            continue;
        }
        if (npc->mAIData.mPointMove.mNow <= 0) {
            continue;
        }
        if (GameTask::instance_->mUnk10D8->GetNextPoint(npc->mAIData.mPointMove.mNow, mUnk100) <= 0) {
            continue;
        }
        atn::Vector3 diff = npc->mPosition - mPosition;
        float distSq = diff.GetSquareLength();
        if (distSq < 6400.0f && distSq > maxDistSq) {
            maxDistSq = distSq;
            result = npc;
        }
    }
    return result;
}

void Augur::fn_8041F6A4(int state) {
    mUnkF8 = state;
    switch (state) {
    case STATE_9:
        if (mUnk120 != 0) {
            mUnk120->fn_8015495C(0, 1, 1, 1);
            mUnk120->fn_8016EB48(0, 0, 0);
            if (mUnk120->IsUnkF()) {
                mUnk120->mAIData.mUnkE0_8000 = 0;
                mUnk120->mPointFlags &= ~1;
                mUnk120->mUnk54C &= ~0x1000000;
            }
            mUnk120 = 0;
        }
        mUnk120 = PlayerManager::instance_->GetCharaTop();
        fn_8041F6A4(STATE_4);
        break;
    case STATE_2:
        if (mUnk11C != 0) {
            CharaTask* chara = mUnk11C;
            chara->mModel.SetUnk34C(1);
            chara->mModel.SetUnk20(0, 1.0f);
            chara->mModel.SetMotionSpeed(0, 1.0f);
            chara->mModel.SetMotion(0, 0x9C, 0.0f, 1, 0, 0.1f, 1);
        }
        break;
    case STATE_3:
        mUnk120->MoveToPosition(mUnk104, 0, mUnk110.y, -1.0f);
        mUnk120->mAIData.mUnkE0_8000 = 1;
        break;
    case STATE_4: {
        SetMotion(mUnk120->GetModel(), 0x9D, 0);
        mUnk12C = mPosition - mUnk120->GetPosition();
        mUnk12C *= 1.0f / mUnk120->GetModel()->GetMotionEndFrame(0);
        mUnk138 = mRotation - mUnk120->GetDirection();
        mUnk138.x = atn::NormalizeAngle(mUnk138.x);
        mUnk138.y = atn::NormalizeAngle(mUnk138.y);
        mUnk138.z = atn::NormalizeAngle(mUnk138.z);
        mUnk138 *= 1.0f / mUnk120->GetModel()->GetMotionEndFrame(0);
        mUnk120->SetControlMode(10);
        mUnk120->ClearTwist();
        if (mUnk120->IsUnkF()) {
            mUnk120->mPointFlags |= 1;
            mUnk120->mUnk54C |= 0x1000000;
        }
        break;
    }
    case STATE_5: {
        SetMotion(mUnk11C->GetModel(), 0x96, mUnk120->IsPlayer());
        SetMotion(mUnk120->GetModel(), 0x99, mUnk120->IsPlayer());
        mUnk120->mPosition = mPosition;
        mUnk120->mRotation = mRotation;
        break;
    }
    case STATE_6: {
        SetMotion(mUnk11C->GetModel(), 0x97, 0);
        SetMotion(mUnk120->GetModel(), 0x9A, 0);
        atn::Vector3 offset(7.0f, 0.0f, 17.0f);
        offset.Transform(atn::RotMatrixY(mRotation.y));
        mUnk12C = offset;
        mUnk12C *= 1.0f / mUnk120->GetModel()->GetMotionEndFrame(0);
        mUnk138.Set(0.0f, (float)M_PI / 2.0f, 0.0f);
        mUnk138 *= 1.0f / mUnk120->GetModel()->GetMotionEndFrame(0);
        mUnkFC = 45;
        break;
    }
    case STATE_7: {
        SetMotion(mUnk11C->GetModel(), 0x98, 0);
        SetMotion(mUnk120->GetModel(), 0x9B, 0);
        atn::Vector3 offset(9.0f, 0.0f, 11.0f);
        offset.Transform(atn::RotMatrixY(mRotation.y));
        mUnk12C = offset;
        mUnk12C *= 1.0f / mUnk120->GetModel()->GetMotionEndFrame(0);
        mUnk138.Set(0.0f, (float)M_PI / 2.0f, 0.0f);
        mUnk138 *= 1.0f / mUnk120->GetModel()->GetMotionEndFrame(0);
        mUnkFC = 120;
        break;
    }
    case STATE_8:
        mUnk124 = mUnk120;
        mUnk128 = mUnk120->mCharaId;
        mUnk120->fn_8015495C(0, 1, 1, 1);
        mUnk120->fn_8016EB48(0, 0, 0);
        if (mUnk120->IsUnkF()) {
            mUnk120->mAIData.mUnkE0_8000 = 0;
            mUnk120->mPointFlags &= ~1;
            mUnk120->mUnk54C &= ~0x1000000;
        }
        mUnk120 = 0;
        fn_8041F6A4(STATE_2);
        break;
    }
}

Augur::~Augur() {}

}  // namespace gmk
