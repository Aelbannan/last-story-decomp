#include "atn/PostFxManager.h"

#include "atn/MemoryManager.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"

#include <revolution/GX.h>
#include <revolution/OS.h>

static unsigned long sUnk8087EF88;
atn::PostFxManager* lbl_8087EF8C;

namespace atn {

const unsigned long BUFFER_SIZE = 0x8CA00;

PostFxManager* PostFxManager::fn_800A8FF0(Task* parent) {
    lbl_8087EF8C = new (MEMORY_TAG_6, "", "", 0) PostFxManager(parent);
    return lbl_8087EF8C;
}

bool PostFxManager::Query() {
    return IsChildTaskAllQueried();
}

void PostFxManager::LoopExecute() {}

void PostFxManager::Draw() {
    mGodRay.fn_800AEF68();
    mColorMatrix.fn_800AA8DC();
    mGamma.fn_800AD340();
    mRain.fn_800B1598();
    fn_800A9558();
}

PostFxManager::PostFxManager(Task* parent)
    : Task(parent),
      mAllocator(MemoryManager::Instance()->AllocFromMem2(BUFFER_SIZE, 0x20, MEMORY_TAG_6, "", "", 0, 0), BUFFER_SIZE),
      mLayer(14) {}

PostFxManager::~PostFxManager() {}

void PostFxManager::fn_800A9558() {
    if (RenderConfig::instance_->mBloom.mEnabled != 0) {
        float depth = RenderConfig::instance_->mBloomDepth;
        RenderManager::instance_->AddRender(&mBloom, mLayer, depth);
    }
    if (mGodRay.fn_800AEF4C()) {
        RenderManager::instance_->AddRender(&mGodRay, 14, 0.0f);
    }
    if (RenderConfig::instance_->mDof.mEnabled != 0) {
        float depth = RenderConfig::instance_->mDofDepth;
        RenderManager::instance_->AddRender(&mDof, 14, depth);
    }
    RenderManager::instance_->AddRender(&mMotionBlur, 14, 0.0f);
    if (RenderConfig::instance_->mColorMatrix.mEnabled != 0) {
        RenderManager::instance_->AddRender(&mColorMatrix, mLayer, mColorMatrix.mCurrent.mPriority);
    }
    RenderManager::instance_->AddRender(&mGamma, 14, RenderConfig::instance_->mGamma.mPriority);
    if (mRain.fn_800B0A48()) {
        RenderManager::instance_->AddRender(&mRain, 14, 0.0f);
    }
    if (RenderConfig::instance_->mDamage.mEnabled != 0) {
        RenderManager::instance_->AddRender(&mDamage, 14, 0.0f);
    }
    mAllocator.Clear();
}

unsigned char* PostFxManager::AllocTextureBuffer(int width, int height, int format) {
    unsigned long size = GXGetTexBufferSize(width, height, format, GX_FALSE, 0);
    unsigned char* buffer = mAllocator.Alloc(size, 0x20, MEMORY_TAG_6, "TempPostFxTexture");
    DCInvalidateRange(buffer, size);
    return buffer;
}

void PostFxManager::fn_800A9788() {
    mAllocator.Clear();
}

void PostFxManager::fn_800A9794() {
    unsigned long size = mAllocator.GetCapacity() - mAllocator.GetFreeSize();
    sUnk8087EF88 = sUnk8087EF88 > size ? sUnk8087EF88 : size;
    mAllocator.Clear();
}

void PostFxManager::fn_800A97C4() {
    mColorMatrix.fn_800AAE20();
    mRain.fn_800B1554();
}

}  // namespace atn
