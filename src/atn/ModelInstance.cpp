#include "atn/ModelInstance.h"

#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"

extern "C" {
extern atn::Matrix3x4* lbl_8087EF40;
void fn_8009F4AC(atn::ModelInstance* pInstance, atn::ModelBase* pModel);
}  // extern "C"

extern "C" void fn_8009F444(atn::ModelInstance* pInstance, atn::ModelBase* pModel) {
    fn_8009F4AC(pInstance, pModel);
}

extern "C" void fn_8009F448(atn::ModelInstance* pInstance, atn::ModelBase* pModel) {
    (void)pInstance;
    for (int i = 0; i < pModel->mUnk008.mNodeMtx.size(); i++) {
        pModel->mUnk008.mNodeMtx[i] = lbl_8087EF40[i];
    }
}

namespace atn {

ModelInstance::ModelInstance(ModelInstanceEntry* entry)
    : mEntry(entry) {
    mMtx.SetIdentity();
    mLodNo = 0;
    mScene = 0;
    mAttributes = 0;
    mUnk70 = 1.0f;
    mUnk74.x = 0.0f;
    mUnk74.y = 0.0f;
    mLightMap = 0;
    mUnk80 = 0;
    if (lbl_8087EF40 == 0) {
        lbl_8087EF40 = new (MEMORY_TAG_6, "", "", 0) Matrix3x4[256];
    }
    mFlag.mAll = 0;
    mEntry->AddRef();
}

ModelInstance::~ModelInstance() {
    mEntry->Release();
}

int ModelInstance::VFunc01() {
    return 1;
}

int ModelInstance::VFunc03(const Matrix3x4* matrix, const Vector3* position, const Frustum* frustum, AABB* box) {
    return 1;
}

void ModelInstance::VFunc05() {}

void ModelInstance::VFunc04(RenderManager* pParam) {
    if (mEntry->mModel.mLoadStep == 8) {
        if (mFlag.mBit7 != 0) {
            if (atn::RenderConfig::instance_->mUnk1D0 != 0) {
                mFlag.mBit7 = pParam->fn_800C0A50(mAABB) & 1;
            }
        }
    }
}

void ModelInstance::Render(RenderManager* pParam) {
    ModelBase* pModel = &mEntry->mModel;
    switch (pParam->mKind) {
    case 0:
        if (mFlag.mBit6 == 0) {
            return;
        }
        break;
    case 4:
        if (mFlag.mBit5 == 0) {
            return;
        }
        break;
    case 6:
    case 8:
        if (mFlag.mBit7 == 0) {
            return;
        }
        break;
    default:
        break;
    }

    if (pModel->mLoadStep == 8) {
        pModel->mAttributes |= mAttributes;
        pModel->mUnk008.mMtx = mMtx;
        pModel->mSwapParamPack = ModelBase::SwapParamPack(&fn_8009F444, &fn_8009F448, this, pModel);
        pModel->mUnk008.mLodNo = mLodNo;
        if (pModel->mUnk008.mLodNo >= pModel->mLodNum) {
            pModel->mUnk008.mLodNo = pModel->mLodNum - 1;
        }
        if (pModel == &mEntry->mModel) {
            Scene* pScene = pModel->mScene;
            if (pScene == 0) {
                pScene = atn::RenderManager::instance_->mScene;
            }
            mPrevScene = pScene;
            if (mScene == 0) {
                mScene = atn::RenderManager::instance_->fn_800C122C(mSphere);
            }
            pModel->mScene = mScene;
        }
    }

    pModel->Render(pParam);
    pModel->mSwapParamPack = ModelBase::SwapParamPack();
    if (pModel == &mEntry->mModel) {
        pModel->mScene = mPrevScene;
    }
    pModel->mAttributes &= ~mAttributes;
}

}  // namespace atn
