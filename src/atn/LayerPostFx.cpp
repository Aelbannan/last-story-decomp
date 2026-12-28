#include "atn/LayerPostFx.h"

#include "atn/GraphicsDevice.h"
#include "atn/IRender.h"
#include "atn/PostFxManager.h"
#include "atn/RenderManager.h"

namespace atn {

LayerPostFx::LayerPostFx() : IRenderLayer("PostFX", -1, -1) {}

void LayerPostFx::vfunc3(RenderNode* list) {
    RenderManager* manager = RenderManager::instance_;
    for (; list != 0; list = list->mNext) {
        lbl_8087EF8C->ClearBuffers();
        list->mRender->Render(manager);
        lbl_8087EF8C->fn_800A9794();
    }
}

void LayerPostFx::vfunc5() {
    mUnk14 = GraphicsDevice::instance_->GetOffset();
    GraphicsDevice::instance_->SetOffset(Vector2(0.0f, 0.0f));
    GraphicsDevice::instance_->SetDefaultState();
    GraphicsDevice::instance_->SetCopyFilter(0);
    RenderManager::instance_->CopyDepth(0, GX_TF_Z16);
}

void LayerPostFx::vfunc6() {
    GraphicsDevice::instance_->SetOffset(mUnk14);
    GraphicsDevice::instance_->SetCopyFilter(1);
}

}  // namespace atn
