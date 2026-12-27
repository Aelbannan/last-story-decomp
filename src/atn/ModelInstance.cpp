#include "atn/ModelInstance.h"

#include <float.h>
#include <math.h>
#include <revolution/MTX.h>

#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"

extern "C" {
atn::Matrix3x4* lbl_8087EF40;  // 0x8087EF40: 256 matrices, shared by all instances
void fn_8009F444(atn::ModelInstance* pInstance, atn::ModelBase* pModel);
void fn_8009F448(atn::ModelInstance* pInstance, atn::ModelBase* pModel);
void fn_8009F4AC(atn::ModelInstance* pInstance, atn::ModelBase* pModel);
}  // extern "C"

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

void ModelInstance::fn_8009E6EC(int arg) {
    (void)arg;
    const Sphere& sphere = mSphere;
    PushScene(mEntry->mModel);
    mEntry->mModel.mAttributes &= 0x42030;
    mEntry->mModel.SetAttribute(mAttributes);

    mFlag.mBit7 = 1;
    if (!RenderManager::instance_->mCamera.mFrustum.fn_8004FF58(sphere)) {
        mFlag.mBit7 = 0;
    }

    mFlag.mBit5 = 0;
    Sphere reflected;
    {
        ModelInstanceEntry* entry = mEntry;
        if (entry->mModel.IsReflected() && entry->mModel.TestAttribute(ModelBase::ATTRIBUTE_400)) {
            reflected.mCenter = sphere.mCenter * entry->mModel.GetScene()->mUnk124;
            reflected.mRadius = sphere.mRadius;
            if (RenderManager::instance_->mCamera.mFrustum.fn_8004FF58(reflected)) {
                mFlag.mBit5 = 1;
            }
        }
    }

    mFlag.mBit6 = 0;
    if (mFlag.mBit7 == 0 && mFlag.mBit5 == 0) {
        return;
    }

    RenderManager::instance_->AddRender(this, 2, 0.0f);
    if (mEntry->mModel.TestAttribute(ModelBase::ATTRIBUTE_4) && mFlag.mBit7 != 0) {
        RenderManager::instance_->AddRender(this, 3, mEntry->mModel.mUnk098);
    }

    {
        ModelBase& model = mEntry->mModel;
        if (model.IsReflected()) {
            if ((model.GetAttributes() & ModelBase::ATTRIBUTE_400) == ModelBase::ATTRIBUTE_400) {
                if (mFlag.mBit5 != 0) {
                    const Plane2& plane = model.GetScene()->mUnk154;
                    if (plane.mNormal.fn_801A03E8(reflected.mCenter) + plane.mDistance < reflected.mRadius) {
                        RenderManager::instance_->AddRender(this, 4, mEntry->mModel.mUnk098);
                    }
                }
            } else if (mFlag.mBit7 != 0) {
                RenderManager::instance_->AddRender(this, 4, model.mUnk098);
            }
        }
    }

    if (mFlag.mBit7 != 0) {
        if (mEntry->mModel.TestAttribute(ModelBase::ATTRIBUTE_10)) {
            RenderManager::instance_->AddRender(this, 8, mEntry->mModel.mUnk098);
        }
        if (mEntry->mModel.TestAttribute(ModelBase::ATTRIBUTE_20)) {
            RenderManager::instance_->AddRender(this, 6, mEntry->mModel.mUnk098);
        }
    }

    if (mEntry->mModel.TestAttribute(ModelBase::ATTRIBUTE_2000)) {
        RenderManager::instance_->AddRender(this, 9, mEntry->mModel.mUnk098);
    }

    if (mEntry->mModel.TestAttribute(ModelBase::ATTRIBUTE_40000)) {
        RenderManager::instance_->mUnk54960 = 1;
    }

    if (mFlag.mBit6 != 0) {
        RenderManager::instance_->AddRender(this, 0, 0.0f);
    }
}

void ModelInstance::fn_8009EB20() {
    if (mEntry->mModel.mLodNum > 1) {
        const Camera& camera = RenderManager::instance_->mCamera;
        float distance = (mSphere.mCenter - camera.mPosition).fn_8000D3A4() - mSphere.mRadius;
        distance = MAX(0.0f, distance);
        for (mLodNo = mEntry->mModel.mLodNum - 1; mLodNo != 0; mLodNo--) {
            float lodDistance = mEntry->mModel.mLod[mLodNo].mUnk0C;
            if (fabsf(lodDistance) < FLT_EPSILON) {
                lodDistance = RenderConfig::instance_->mLodDistance[mLodNo - 1];
            }
            if (lodDistance <= distance) {
                break;
            }
        }
    }
}

inline void ModelInstance::BeginRender(ModelBase* pModel) {
    if (pModel->mLoadStep == 8) {
        pModel->SetAttribute(mAttributes);
        pModel->mUnk008.mMtx = mMtx;
        pModel->mSwapParamPack = ModelBase::SwapParamPack(&fn_8009F444, &fn_8009F448, this, pModel);
        int lodNo = mLodNo;
        pModel->mUnk008.mLodNo = lodNo;
        if (lodNo >= pModel->mLodNum) {
            pModel->mUnk008.mLodNo = pModel->mLodNum - 1;
        }
        if (pModel == &mEntry->mModel) {
            PushScene(*pModel);
        }
    }
}

inline void ModelInstance::EndRender(ModelBase* pModel) {
    ModelBase::SwapParamPack empty;
    pModel->mSwapParamPack = empty;
    if (pModel == &mEntry->mModel) {
        pModel->mScene = mPrevScene;
    }
    pModel->ClearAttribute((ModelBase::ATTRIBUTE_FLAG)mAttributes);
}

inline void ModelInstance::RenderModel(ModelBase* pModel, RenderManager* pParam) {
    BeginRender(pModel);
    pModel->Render(pParam);
    EndRender(pModel);
}

void ModelInstance::Render(RenderManager* pParam) {
    ModelBase* pModel = &mEntry->mModel;
    switch (pParam->GetKind()) {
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

    RenderModel(pModel, pParam);
}

void ModelInstance::fn_8009EE30(const Matrix3x4& matrix) {
    Matrix3x4& mtx = mMtx;
    mtx = matrix;
    Vector3 scale = GetScale(mtx);
    float maxScale = MAX(scale.x, MAX(scale.y, scale.z));
    if (!mEntry->fn_8009FFCC()) {
        mSphere.mCenter = mEntry->mModel.mBoundCenter;
        mSphere.mRadius = mEntry->mModel.mBoundRadius;
        mSphere.mCenter.fn_80011410(mtx);
        mSphere.mRadius *= maxScale * GetModel()->GetUnk0AC();
        if (mEntry->mModel.fn_8000DD04() != 0) {
            mAABB.mMin = mEntry->mModel.fn_8000DD04()->GetMin();
            mAABB.mMax = mEntry->mModel.fn_8000DD04()->GetMax();
            mAABB = mAABB.fn_8008F5F8(mtx);
            mAABB = mAABB.fn_80070B60(GetModel()->GetUnk0AC());
        }
    }
}

}  // namespace atn

extern "C" void fn_8009F444(atn::ModelInstance* pInstance, atn::ModelBase* pModel) {
    fn_8009F4AC(pInstance, pModel);
}

// Inlined in 0x8009F448 (register use), like 0x8009F444 calls 0x8009F4AC. The name is descriptive.
inline void atn::ModelInstance::RestoreNodeMatrices(ModelBase* pModel) {
    Matrix3x4* nodeMtx = pModel->mUnk008.mNodeMtx.GetData();
    for (int i = 0; i < pModel->mUnk008.mNodeMtx.size(); i++) {
        nodeMtx[i] = lbl_8087EF40[i];
    }
}

extern "C" void fn_8009F448(atn::ModelInstance* pInstance, atn::ModelBase* pModel) {
    pInstance->RestoreNodeMatrices(pModel);
}

extern "C" void fn_8009F4AC(atn::ModelInstance* pInstance, atn::ModelBase* pModel) {
    atn::Matrix3x4 mtx = pInstance->mMtx;
    if ((pInstance->mAttributes & atn::ModelBase::ATTRIBUTE_400) == atn::ModelBase::ATTRIBUTE_400 &&
        atn::RenderManager::instance_->mKind == 4) {
        mtx = atn::RenderManager::instance_->mScene->mUnk124 * mtx;
    }
    atn::Matrix3x4* nodeMtx = &pModel->mUnk008.mNodeMtx[0];
    for (int i = 0; i < pModel->mUnk008.mNodeMtx.size(); i++) {
        lbl_8087EF40[i] = nodeMtx[i];
        nodeMtx[i] = pInstance->mUnk80 != 0 ? pInstance->mUnk80[i] : mtx * nodeMtx[i];
    }
    pModel->fn_80091684(atn::RenderManager::instance_->mCamera.mViewMtx,
                        pModel->mLod[pModel->mUnk008.mLodNo].mUnk10.GetData());
    if (pModel == &pInstance->mEntry->mModel && pInstance->mLightMap != 0) {
        pModel->fn_800954DC(pInstance->mLightMap, pInstance->mUnk74, pInstance->mUnk70);
    }
}

namespace atn {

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

int ModelInstance::VFunc01() {
    return 1;
}

}  // namespace atn
