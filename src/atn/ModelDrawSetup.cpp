// The rest of the class ModelDraw. It is a file of its own: its constants begin at 0x80880C70, 8-byte aligned behind four
// bytes of padding, and 15.0f there follows no constant of ModelDraw.cpp. The name of the file is descriptive.
#include "atn/ModelDraw.h"

#include "atn/LightList.h"
#include "atn/MatrixUtil.h"
#include "atn/ModelChunk.h"
#include "atn/ModelMaterialSet.h"
#include "atn/NodeChunk.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"

namespace atn {

ModelDraw::ModelDraw(const LH_Model* model, const Matrix3x4* matrix, const Matrix3x4* drawMtx,
                     const Matrix3x4* nodeMtx, const Color* color, const ModelMaterialSet* materialSet,
                     const SimpleArray<int>* materialNo, Sphere sphere, const int* remap, unsigned int attributes,
                     Scene* scene, const ModelProjection* projection, SwapParamPack swapParamPack)
    : mMode(-1), mAttributes(attributes), mModel(model), mMtx(matrix), mDrawMtx(drawMtx), mNodeMtx(nodeMtx),
      mColor(color), mMaterialSet(materialSet), mMaterialNo(materialNo), mUnk28(0), mSphere(sphere), mRemap(remap),
      mNodeVisible(0), mUnk48(0), mMaterialVisible(0), mUnk50(0), mUnk54(0), mIsUnk1C4(0), mUnk5C(0), mScene(scene),
      mSwapParamPack(swapParamPack), mProjection(projection) {
    mChunk = mModel->fn_80475DF8();
    Vector3 scale = GetScale(*mMtx);
    mMaxScale = MAX(scale.x, MAX(scale.y, scale.z));
    if (mSphere.mRadius < 15.0f || TestAttribute(ModelBase::ATTRIBUTE_4)) {
        mUnk28 = 1;
    }
    mLights = lbl_8087EEF8->fn_8007A36C(mSphere.mCenter, mSphere.mRadius, mScene);
}

void ModelDraw::fn_8009E448(const NodeChunk* node) {
    int hasShadow = 1;
    if ((TestAttribute(ModelBase::ATTRIBUTE_8) && RenderConfig::instance_->mShadow.mEnabled) ||
        RenderConfig::instance_->mSelfShadow) {
        // Outside of the frustum of the shadow.
        if (RenderConfig::instance_->mCullShadowShaders && !RenderManager::instance_->mUnk318.mFrustum.fn_8004FF58(mSphere)) {
            hasShadow = 0;
        }
    }
    for (int i = 0; i < mUnk54; i++) {
        const NodeChunk* child = mChunk->mNodes[mUnk50[i]];
        int nodeNo = mRemap != 0 ? mRemap[child->mNodeNo] : child->mNodeNo;
        if (!mNodeVisible[nodeNo]) {
            continue;
        }
        if (mUnk48 && !(child->mName[0] == 'o' && child->mName[1] == 'p' && child->mName[2] == '_')) {
            continue;
        }
        for (int j = 0; j < child->mUnk70; j++) {
            fn_8009D58C(child, &child->mMeshes[j], hasShadow);
        }
    }
}

}  // namespace atn
