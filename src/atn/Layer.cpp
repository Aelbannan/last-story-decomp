#include "atn/GraphicsDevice.h"
#include "atn/IRender.h"
#include "atn/Matrix4x4.h"
#include "atn/RenderManager.h"

// The order of the virtual tables (0x80778F90) shows the order of the classes.
#include "atn/Layer3D.h"
#include "atn/Layer2D.h"
#include "atn/LayerPrerender.h"
#include "atn/LayerZPrePass.h"
#include "atn/Layer2D3D.h"

#include <revolution/GX.h>
#include <revolution/MTX.h>

extern "C" {
extern unsigned char lbl_8087EFB0;
}

namespace atn {

void Layer3D::vfunc3(RenderNode* list) {
    RenderManager* manager = RenderManager::instance_;
    for (RenderNode* node = list; node != 0; node = node->mNext) {
        if (node->mRender != 0) {
            if (node->mDepth <= -1e7f) {
                mDeferred.push_back(node);
            } else {
                node->mRender->Render(manager);
            }
        }
    }
}

void Layer3D::vfunc4(RenderNode* list) {
    RenderManager* manager = RenderManager::instance_;
    for (unsigned int i = 0; i < mDeferred.size(); i++) {
        mDeferred[i]->mRender->Render(manager);
    }
}

void Layer3D::vfunc5() {
    GraphicsDevice* device = GraphicsDevice::instance_;
    device->SetDefaultState();
    device->SetProjectionMatrixPerspective(RenderManager::instance_->mCamera.GetProjectionMtx());
    device->SetRenderState(STATE_TYPE_6, 0);
    device->SetRenderState(STATE_TYPE_8, 1);
    device->SetRenderState(STATE_TYPE_9, 2);
    device->SetRenderState(STATE_TYPE_10, 1);
    device->fn_800761A8();
    RenderManager::instance_->mUnk954 = mUnk14 & 1;
    mDeferred.clear();
}

void Layer3D::vfunc6() {
    RenderManager::instance_->mUnk954 = 0;
}

void Layer2D::vfunc3(RenderNode* list) {
    RenderManager* manager = RenderManager::instance_;
    for (RenderNode* node = list; node != 0; node = node->mNext) {
        node->mRender->Render(manager);
    }
}

// Orthographic projection; the name is descriptive.
static inline Matrix4x4 MakeOrthoMatrix(float left, float right, float top, float bottom, float near, float far) {
    Matrix4x4 matrix;
    C_MTXOrtho(matrix.m, top, bottom, left, right, near, far);
    return matrix;
}

void Layer2D::vfunc5() {
    GraphicsDevice* device = GraphicsDevice::instance_;
    device->SetDefaultState();
    Matrix4x4 projection;
    float farClip = -100.0f;
    projection = MakeOrthoMatrix(0.0f, device->GetWidth(), 0.0f, device->GetHeight(), 0.0f, farClip);
    device->SetProjectionMatrixOrtho(projection);
    device->SetRenderState(STATE_TYPE_6, 0);
    device->SetRenderState(STATE_TYPE_8, 0);
    device->SetRenderState(STATE_TYPE_9, 7);
    device->SetRenderState(STATE_TYPE_10, 0);
    device->SetRenderState(STATE_TYPE_4, 4);
    device->SetRenderState(STATE_TYPE_5, 5);
}

void Layer2D::vfunc6() {}

void LayerPrerender::vfunc3(RenderNode* list) {
    RenderManager* manager = RenderManager::instance_;
    for (RenderNode* node = list; node != 0; node = node->mNext) {
        node->mRender->VFunc04(manager);
    }
}

void LayerPrerender::vfunc5() {}

void LayerPrerender::vfunc6() {}

void LayerZPrePass::vfunc5() {
    Layer3D::vfunc5();
    GraphicsDevice* device = GraphicsDevice::instance_;
    lbl_8087EFB0 = 1;
    device->SetRenderState(STATE_TYPE_11, 0);
    device->SetRenderState(STATE_TYPE_8, 1);
    device->SetRenderState(STATE_TYPE_9, 2);
    device->SetRenderState(STATE_TYPE_10, 1);
    device->fn_800761A8();
}

void LayerZPrePass::vfunc6() {
    lbl_8087EFB0 = 0;
    RenderManager::instance_->mUnk954 = 0;
}

void Layer2D3D::vfunc5() {
    Layer3D::vfunc5();
    GXSetColorUpdate(GX_FALSE);
    int width = GraphicsDevice::instance_->GetWidth();
    int height = GraphicsDevice::instance_->GetHeight();
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, GX_TF_Z16, GX_FALSE);
    GXCopyTex(RenderManager::instance_->mDepthBuffer, GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
}

}  // namespace atn
