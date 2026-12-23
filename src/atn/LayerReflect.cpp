#include "atn/LayerReflect.h"

#include "atn/DrawHelper.h"
#include "atn/GraphicsDevice.h"
#include "atn/RenderConfig.h"

#include <revolution/GX.h>

namespace atn {

// From 0xAARRGGBB; the name is descriptive.
static inline GXColor ArgbToGXColor(unsigned int argb) {
    GXColor color;
    color.r = argb >> 16;
    color.g = argb >> 8;
    color.b = argb;
    color.a = argb >> 24;
    return color;
}

LayerReflect::LayerReflect() : Layer3D("Reflect", 3, -0x1B, 1) {
    mTexture.fn_800D5B58(GraphicsDevice::instance_->mWidth / 2, GraphicsDevice::instance_->mHeight / 2, GX_TF_RGB565, 0,
                         "ReflectionTexture");
    GXInitTexObjLOD(&mTexture.mTexObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
}

void LayerReflect::vfunc5() {
    GraphicsDevice* device = GraphicsDevice::instance_;
    Layer3D::vfunc5();
    int height = GXGetTexObjHeight(&mTexture.mTexObj);
    int width = GXGetTexObjWidth(&mTexture.mTexObj);
    device->fn_80075F58(0, 0, width, height);
}

void LayerReflect::vfunc6() {
    GraphicsDevice* device = GraphicsDevice::instance_;
    int width = GXGetTexObjWidth(&mTexture.mTexObj);
    int height = GXGetTexObjHeight(&mTexture.mTexObj);
    unsigned char* buffer = mTexture.mBuffer;
    GXSetCopyClear(ArgbToGXColor(device->mClearColor), 0xFFFFFF);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(buffer, GX_TRUE);
    GXPixModeSync();
    Layer3D::vfunc6();
    GraphicsDevice::instance_->fn_80075DEC();
    if (RenderConfig::instance_->mViewReflection != 0) {
        DrawHelper::instance_->DrawD2(
            32.0f, (float)(GraphicsDevice::instance_->mHeight - GraphicsDevice::instance_->mHeight / 4) - 16.0f, 0.0f,
            GraphicsDevice::instance_->mWidth / 4.0f, GraphicsDevice::instance_->mHeight / 4.0f, 0xFFFFFFFF, &mTexture,
            false);
    }
}

LayerReflect::~LayerReflect() {}

}  // namespace atn
