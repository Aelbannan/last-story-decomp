#include "atn/IRender.h"
#include "atn/Layer2D.h"
#include "atn/Layer2D3D.h"
#include "atn/Layer2DBlur.h"
#include "atn/Layer3D.h"
#include "atn/LayerOcclusionCPU.h"
#include "atn/LayerPrerender.h"
#include "atn/LayerZPrePass.h"
#include "atn/RenderManager.h"

extern "C" {
extern unsigned char lbl_8087EFB0;
}

namespace atn {

Layer2DBlur::Layer2DBlur() : Layer2D("Blur2D") {}

void Layer2DBlur::vfunc5() {
    Layer2D::vfunc5();
}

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

void Layer3D::vfunc6() {
    RenderManager::instance_->mUnk954 = 0;
}

void Layer2D::vfunc3(RenderNode* list) {
    RenderManager* manager = RenderManager::instance_;
    for (RenderNode* node = list; node != 0; node = node->mNext) {
        node->mRender->Render(manager);
    }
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

void LayerZPrePass::vfunc6() {
    lbl_8087EFB0 = 0;
    RenderManager::instance_->mUnk954 = 0;
}

LayerOcclusionCPU::~LayerOcclusionCPU() {
    for (int i = 0; i < 5; i++) {
        delete[] mDepth[i];
    }
}

void LayerOcclusionCPU::vfunc2(RenderNode* list) {
    if (list == 0) {
        for (int i = 0; i < 5; i++) {
            int count = (32 >> i) * (32 >> i);
            for (int j = 0; j < count; j++) {
                mDepth[i][j] = 1.0f;
            }
        }
    }
}

}  // namespace atn
