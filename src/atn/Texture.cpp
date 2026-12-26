#include "atn/Texture.h"

#include "atn/GraphicsDevice.h"
#include "atn/MemoryManager.h"

#include <string.h>

namespace atn {

Texture::Texture() : mBuffer(0), mIsCreated(0), mUnk2D(GX_CLAMP), mUnk2E(GX_CLAMP), mUnk2F(0) {
    memset(&mTexObj, 0xBAD0F00D, sizeof(mTexObj));
}

Texture::~Texture() {
    fn_800D58A4();
}

void Texture::fn_800D58A4() {
    mHandle.Release();
    mIsCreated = 0;
    if (mBuffer != 0) {
        MemoryManager::Instance()->Free(mBuffer);
        mBuffer = 0;
    }
}

void Texture::LoadRequest(const char* name) {
    mHandle.VFunc01(name);
    mIsCreated = 0;
}

void Texture::fn_800D594C(const char* name) {
    mHandle.fn_80473FCC(name);
    mIsCreated = 0;
    if (mHandle.GetState() == 3) {
        mIsCreated = 1;
        mHandle.fn_80478158(&mTexObj, (GXTexWrapMode)mUnk2D, (GXTexWrapMode)mUnk2E);
    }
}

int Texture::IsLoading() {
    if (mHandle.IsLoading()) {
        return 1;
    }
    if (mIsCreated == 0 && mHandle.GetState() == 3) {
        mIsCreated = 1;
        mHandle.fn_80478158(&mTexObj, (GXTexWrapMode)mUnk2D, (GXTexWrapMode)mUnk2E);
    }
    return 0;
}

int Texture::CreateResolveTexture() {
    int width = GraphicsDevice::instance_->GetWidth();
    int height = GraphicsDevice::instance_->GetHeight();
    return fn_800D5B58(width, height, GX_TF_RGB565, 0, "");
}

int Texture::fn_800D5B58(int width, int height, int format, int mipLevelNum, const char* name) {
    if (mBuffer != 0) {
        fn_800D58A4();
    }
    mUnk2F = mipLevelNum;
    unsigned int size = GXGetTexBufferSize(width, height, format, mipLevelNum > 1, mipLevelNum);
    mBuffer = MemoryManager::Instance()->AllocFromMem2(size, 32, MEMORY_TAG_6, "", "", 0, 0);
    GXInitTexObj(&mTexObj, mBuffer, width, height, (GXTexFmt)format, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&mTexObj, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    mIsCreated = 1;
    return 1;
}

}  // namespace atn
