#include "CopyRobotTask.h"

#include <math.h>
#include <string.h>

#include "Config.h"
#include "Inventory.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/File.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "db/CharaParam.h"
#include "db/MapTable.h"
#include "gs/NpcSetPoint.h"
#include "std/basic_string.h"

static const atn::Vector3 sForward(0.0f, 0.0f, 1.0f);  // 0x807C7CA0, name descriptive: direction z
static const atn::Vector3 sMirrorPosition(0.0f, 0.0f, 26.81f);  // 0x807C7CAC, name descriptive

static inline int ResolveCharaId(int charaId) {
    if (charaId >= 201750 && charaId <= 201759) {
        return db::GetCharaIdFromPlayerType(Inventory::instance_->mPlayerTypes[charaId % 10]);
    }
    switch (charaId) {
    case 201708:
        return 1;
    case 201709:
        return 100201;
    case 201722:
        return 100501;
    case 201723:
        return 100401;
    case 203922:
        return 100401;
    case 203923:
        return 100501;
    case 203924:
        return 100601;
    }
    return charaId;
}

CopyRobotTask::CopyRobotTask(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, ResolveCharaId(point->mCharaId)),
      mCopyMode(0),
      mCopyChara(0),
      mDoppelGanger(0),
      mExtraMotionSet(db::GetMotionIdFromMotionName) {
    mCharaFlags |= CHARA_FLAG_UNTARGETABLE;
    mBu016Efp.LoadRequest("/effect/ef_bu016.efp");
    mBu017Efp.LoadRequest("/effect/ef_bu017.efp");
    const db::CharaIdTable* table = db::GetCharaIdTableFromCharaId(point->mCharaId);
    std::string path("/database/chara/motion/");
    path += table->mMotionName;
    atn::FileChangeExtension(path, "mchr");
    mExtraMotionSet.LoadRequest(path.c_str());
}

CopyRobotTask::~CopyRobotTask() {}

bool CopyRobotTask::Query() {
    bool ready = true;
    if (IsLoading() || mExtraMotionSet.IsLoading() || mBu016Efp.IsLoading() || mBu017Efp.IsLoading()) {
        ready = false;
    }
    if (ready) {
        mExtraMotionSet.LoadMotion(mModel);
        return true;
    }
    return false;
}

void CopyRobotTask::LoopExecute() {
    if (!mDamageSpheres.empty()) {
        mDamageSpheres.clear();
    }
    if (mAIData.mBattleMode == 0) {
        Update();
        return;
    }
    UpdateStatus();
    switch (mCopyMode) {
    case 0:
        if (mCopyChara != 0) {
            if (mCopyChara->mArmsNo != mArmsNo) {
                ChangeArms(mCopyChara->mArmsNo, 0, 0);
            }
            mCharaFlags |= CHARA_FLAG_UNTARGETABLE;
            mModel.SetMatrix(mCopyChara->mModel.GetMatrix());
            mPosition = mCopyChara->mPosition;
            mRotation = mCopyChara->mRotation;
            mModel.SetMotion(0, mCopyChara->mModel.GetMotionNo(0), 0.0f, 1, 0, 0.1f, 1);
            memcpy(mModel.GetMotionBuffers(), mCopyChara->mModel.GetMotionBuffers(),
                   mModel.GetChunk()->mNodeCount * sizeof(atn::MotionBuffer));
            mModel.CalcMatrixStack(0);
            UpdateEquipModels((atn::RenderManager::instance_->GetCamera().GetPosition() - mPosition).GetSquareLength());
            UpdateCollision();
            mColliCapsule.ClearFlags(atn::ColliBase::FLAG_ACTIVE);
            UpdateDamageSphere();
        }
        break;
    case 1:
        if (mDoppelGanger != 0) {
            if (mArmsNo == 1) {
                ChangeArms(0, 0, 0);
            }
            mCharaFlags |= CHARA_FLAG_UNTARGETABLE;
            atn::Model* model = mDoppelGanger->GetModel();
            int count = model->GetActiveSetNum();
            mModel.SetActiveSetNum(count);
            for (int i = 0; i < count; i++) {
                mModel.SetMotionWeight(i, model->GetMotionWeight(i));
                mModel.SetMotionSpeed(i, model->GetMotionSpeed(i));
                mModel.SetMotionFrame(i, model->GetMotionFrame(i));
                mModel.SetMotion(i, model->GetMotionNo(i), 1.0f, model->mMotionSets[i].mLoop, 0, 0.1f, 1);
            }
            mPosition = mDoppelGanger->mPosition;
            mPosition.z = 2.0f * sMirrorPosition.z - mPosition.z;
            atn::Vector3 dir(0.0f, 0.0f, 1.0f);
            dir.Transform(atn::RotMatrixY(mDoppelGanger->mRotation.y));
            float angle = (float)acos(-1.0f * dir.Dot(sForward));
            if (dir.x < 0.0f) {
                angle *= -1.0f;
            }
            atn::Matrix3x4 rot = atn::RotMatrixY(angle);
            dir = atn::Vector3(0.0f, 0.0f, 1.0f) * rot;
            mRotation = atn::GetRotationFromDirection(dir);
            Update();
            mColliCapsule.ClearFlags(atn::ColliBase::FLAG_ACTIVE);
        }
        break;
    case 2:
    case 3:
        if (mDoppelGanger != 0) {
            if (mArmsNo == 1) {
                ChangeArms(0, 0, 0);
            }
            mCharaFlags |= CHARA_FLAG_UNTARGETABLE;
            atn::Model* model = mDoppelGanger->GetModel();
            int count = model->GetActiveSetNum();
            mModel.SetActiveSetNum(count);
            for (int i = 0; i < count; i++) {
                mModel.SetMotionWeight(i, model->GetMotionWeight(i));
                mModel.SetMotionSpeed(i, model->GetMotionSpeed(i));
                mModel.SetMotionFrame(i, model->GetMotionFrame(i));
                mModel.SetMotion(i, model->GetMotionNo(i), 0.0f, model->mMotionSets[i].mLoop, 0, 0.1f, 1);
            }
            mPosition = mDoppelGanger->mPosition;
            mRotation = mDoppelGanger->mRotation;
            Update();
            mColliCapsule.ClearFlags(atn::ColliBase::FLAG_ACTIVE);
        }
        break;
    }
}

void CopyRobotTask::Draw() {
    DrawRegister();
    if (Config::instance_->mDrawCharaColli != 0) {
        atn::DrawHelper::instance_->DrawFan(mPosition.x, mPosition.y + 3.0f, mPosition.z, mRotation.y, 0.0f, 12.0f,
                                            (float)(M_PI / 2), 20, 0xFFFF0000);
    }
}

void CopyRobotTask::Damaged(AttackInfo& info, int unused) {}

void CopyRobotTask::SetCopyMode(int mode) {
    if (mode == mCopyMode) {
        return;
    }
    mCopyMode = mode;
    atn::EffectManager::instance_->SetKind(2);
    atn::EffectManager::instance_->GroupClear(this, 100, 1);
    if (mCopyMode == 1 || mCopyMode == 2) {
        atn::eff::nbEffGroup(this, 100);
        atn::EffectManager::instance_->PlayEfp(mBu016Efp, &mModel, 1.0f);
        if (mCopyMode == 1) {
            atn::EffectManager::instance_->GroupSetFlag(this, 100, atn::eff::Emitter::FLAG_REFLECT_ONLY);
            atn::EffectManager::instance_->GroupSetFlag(this, 100, atn::eff::Emitter::FLAG_REFLECT);
        }
    }
    atn::EffectManager::instance_->SetKind(0);
}
