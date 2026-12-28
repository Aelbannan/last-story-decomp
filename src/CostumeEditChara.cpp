#include "CostumeEditChara.h"

#include "CharaTask.h"
#include "EquipItemData.h"
#include "Event/Actor.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "Protector.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"

CostumeEditChara* CostumeEditChara::SetTask(atn::Task* parent, CharaTask* chara, int playerType) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) CostumeEditChara(parent, chara, playerType);
    }
    return 0;
}

CostumeEditChara::CostumeEditChara(atn::Task* parent, CharaTask* chara, int playerType)
    : atn::Task(parent),
      mUnk80(0.0f, 0.0f, 0.0f),
      mUnk8C(0.0f, 0.0f, 0.0f),
      mUnk98(1.0f, 1.0f, 1.0f),
      mUnkA4(1, 32),
      mUnk474(0) {
    mUnk4C = playerType;
    mUnk4A0 = atn::constant::VEC3_ZERO;
    mMoveTarget = atn::constant::VEC3_ZERO;
    mUnk488 = atn::constant::VEC3_ZERO;
    mUnk494 = mUnk4A0;
    mUnk48 = chara;
    mUnk50.SetIdentity();
    if (mUnk48 == 0) {
        mUnk474 = atn::D2A_TaskInstanceBase<32, 8>::SetTask(this, "data/d2anime/equip_face.d2a");
        mUnk474->SetTaskPause(1);
    }
    mUnkA4.LoadRequest("/map/cosedit/hk_shadow1.model", 0);
}

CostumeEditChara::~CostumeEditChara() {}

bool CostumeEditChara::Query() {
    if (IsChildTaskAllQueried()) {
        if (mUnk48 != 0) {
            mUnk48->mModel.SetActiveSetNum(1);
            mUnk48->mModel.SetMotionWeight(0, 1.0f);
            mUnk48->mModel.SetMotionSpeed(0, 1.0f);
            mUnk48->mModel.SetMotion(0, 2, 1.0f, 1, 0, 0.1f, 1);
            mUnk48->mModel.SetMatrix(mUnk50);
            mUnk48->mModel.UpdateMotion(1);
            mUnk48->fn_80148B38(
                (atn::RenderManager::instance_->GetCamera().GetPosition() - atn::GetTranslation(mUnk50))
                    .GetSquareLength());
            mUnk48->mModel.CalcMatrixStack(0);
            mUnk48->SetBrightness(0);
            mUnk48->ClearUpperRandomMotion();
            mUnk48->ClearTwist();
            mUnk48->mSightControl.ClearTarget(1.0f);
            mUnk48->mSightControl.Update();
        }
        if (mUnk474 != 0) {
            mUnk474->SetTaskPause(0);
            mUnk474->SetStep(-2.0f);
            mUnk474->SetLoop(0);
            mUnk474->SetTimer(0.0f);
            mUnk474->FreezeTask();
        }
        return true;
    }
    return false;
}

void CostumeEditChara::LoopExecute() {
    mUnk494 = atn::Lerp(mUnk494, mUnk4A0, 0.3f);
    mUnk488 = atn::Lerp(mUnk488, mMoveTarget, 0.3f);
    mUnk80 = mUnk488 + mUnk494;
    if (mUnk48 != 0) {
        mUnk50 = atn::TransMatrix(mUnk80);
        mUnk50.RotateYXZ(mUnk8C);
        mUnk50.Scale(mUnk98);
        mUnk48->mModel.SetMatrix(mUnk50);
        mUnk48->mModel.ResetLodNo();
        mUnk48->mModel.UpdateMotion(1);
        mUnk48->mModel.CalcMatrixStack(0);
        mUnk48->fn_80148B38(
            (atn::RenderManager::instance_->GetCamera().GetPosition() - atn::GetTranslation(mUnk50)).GetSquareLength());
        if (!mUnkA4.IsLoading()) {
            mUnkA4.SetMatrix(mUnk50);
            mUnkA4.CalcMatrixStack(0);
        }
        if (!IsAtTarget() || mUnk478 == 0) {
            mUnk48->SetProtectorVisible(0);
        }
    }
    if (mUnk474 != 0) {
        if (IsAtTarget() && mUnk478 != 0) {
            mUnk474->SetStep(2.0f);
        } else {
            mUnk474->SetStep(-2.0f);
        }
        atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(mUnk80);
        screen.y = 220.0f;
        atn::Vector2 ofs = MenuCommonTask::GetInstance()->mEquipFaceOfs;
        atn::Vector2 scl = MenuCommonTask::GetInstance()->mEquipFaceScl;
        mUnk474->SetVariablePos("BasePos", screen.x + ofs.x, 0);
        mUnk474->SetVariablePos("BasePos", screen.y + ofs.y, 1);
        mUnk474->SetVariablePos("BasePos", scl.x, 2);
        mUnk474->SetVariablePos("BasePos", scl.y, 3);
        SetFaceTexture(mUnk474, mUnk4C, 4, 2);
        if (!mUnkA4.IsLoading()) {
            atn::Matrix3x4 mtx;
            mtx.SetIdentity();
            mtx.SetTranslation(mMoveTarget);
            mUnkA4.SetMatrix(mtx);
            mUnkA4.CalcMatrixStack(0);
        }
    }
}

void CostumeEditChara::Draw() {
    if (mUnk478 != 0) {
        if (mUnk48 != 0) {
            mUnk48->mModel.ClearAttribute(atn::ModelBase::ATTRIBUTE_80000);
            for (unsigned int i = 0; i < Event::Actor::fn_800119B8(); i++) {
                if (mUnk48->mProtectorParts.begin()[i] != 0) {
                    mUnk48->mProtectorParts.begin()[i]->mModel.ClearAttribute(atn::ModelBase::ATTRIBUTE_80000);
                }
            }
            mUnk48->mModel.fn_80417F1C(atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
            mUnk48->mModel.DrawRegister();
            boost::array<Protector*, 8>& parts = mUnk48->mProtectorParts;
            for (unsigned int i = 0; i < 8; i++) {
                Protector* part = parts[i];
                if (part != 0 && mUnk48->IsPartVisible(i)) {
                    part->DrawModel();
                }
            }
            for (unsigned int i = 0; i < 4; i++) {
                EquipItemData* equip = mUnk48->GetProtector(i);
                if (equip != 0 && equip->GetUnk3DC_80()) {
                    equip->refresh();
                }
            }
        }
        if (!mUnkA4.IsLoading()) {
            mUnkA4.DrawRegister();
        }
    }
    if (mUnk474 != 0) {
        if (mUnk478 != 0) {
            mUnk474->MeltTask();
        } else {
            mUnk474->FreezeTask();
        }
    }
}

void CostumeEditChara::End() {}

void CostumeEditChara::SetMoveTarget(atn::Vector3 position) {
    mMoveTarget = position;
}

void CostumeEditChara::SetPosition(atn::Vector3 position) {
    mUnk488 = position;
    mMoveTarget = position;
}

void CostumeEditChara::SetRotation(atn::Vector3 rotation) {
    mUnk8C = rotation;
}

bool CostumeEditChara::IsAtTarget() {
    return (mUnk488 - mMoveTarget).GetSquareLength() < 900.0f;
}

void CostumeEditChara::Show(atn::Vector3 rotation, atn::Vector3 scale) {
    SetTaskPause(0);
    if (mUnk48 != 0) {
        mUnk8C = rotation;
        mUnk98 = scale;
        mUnk48->mModel.SetActiveSetNum(1);
        mUnk48->mModel.SetMotionWeight(0, 1.0f);
        mUnk48->mModel.SetMotionSpeed(0, 0.0f);
        mUnk48->mModel.SetMotion(0, 115, 0.0f, 0, 1, 0.1f, 1);
    }
}

void CostumeEditChara::StartWalk(atn::Vector3 target, atn::Vector3 position) {
    SetTaskPause(0);
    MeltTask();
    SetUnk488(target);
    SetMoveTarget(position);
    if (mUnk48 != 0) {
        mUnk48->mModel.SetMotionSpeed(0, 1.0f);
        mUnk48->mModel.SetMotion(0, 2, 1.0f, 1, 1, 0.1f, 1);
    }
}
