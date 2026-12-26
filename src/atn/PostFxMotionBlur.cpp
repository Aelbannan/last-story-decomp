#include "atn/PostFxMotionBlur.h"

#include "atn/Color.h"
#include "atn/DrawHelper.h"
#include "atn/GraphicsDevice.h"
#include "atn/MemoryManager.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"

#include <math.h>
#include <revolution/GX.h>

namespace atn {

PostFxMotionBlur::PostFxMotionBlur()
    : mFrameNo(-1), mFrameNum(0), mUnk9C(0.0f), mUnkA0(1.0f), mIsEnabled(0), mFade(0.0f), mDivisor(0) {
    for (int i = 0; i < 4; i++) {
        mBuffers[i] = 0;
    }
    fn_800AFEBC(2);
}

void PostFxMotionBlur::fn_800AFEBC(int divisor) {
    if (mDivisor == divisor) {
        return;
    }
    mDivisor = divisor;
    int width = GraphicsDevice::GetInstance()->GetWidth() / divisor;
    int height = GraphicsDevice::GetInstance()->GetHeight() / divisor;
    for (int i = 0; i < 4; i++) {
        if (mBuffers[i] != 0) {
            MemoryManager::Instance()->Free(mBuffers[i]);
        }
        unsigned long size = GXGetTexBufferSize(width, height, GX_TF_RGB565, GX_FALSE, 0);
        mBuffers[i] = MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_6, "", "", 0, 0);
        GXInitTexObj(&mFrames[i], mBuffers[i], width, height, GX_TF_RGB565, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&mFrames[i], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
    mFrameNo = -1;
    mFrameNum = 0;
}

void PostFxMotionBlur::Render(RenderManager* render) {
    if (mIsEnabled != RenderConfig::GetInstance()->GetMotionBlur().mUnk00) {
        mIsEnabled = RenderConfig::GetInstance()->GetMotionBlur().mUnk00;
        if (RenderConfig::GetInstance()->GetMotionBlur().mUnk00 != 0) {
            mFade = RenderConfig::GetInstance()->GetMotionBlur().mUnk14 != 0 ? 1.0f : 0.0f;
        } else {
            mFade = RenderConfig::GetInstance()->GetMotionBlur().mUnk18 != 0 ? 1.0f : 0.0f;
        }
    } else {
        if (mFade > 0.0f) {
            mFade -= RenderConfig::GetInstance()->GetMotionBlur().mUnk00 != 0 ? RenderConfig::GetInstance()->GetMotionBlur().mUnk1C
                                                                      : RenderConfig::GetInstance()->GetMotionBlur().mUnk20;
        }
        if (RenderConfig::GetInstance()->GetMotionBlur().mUnk00 == 0 && mFade <= 0.0f) {
            mFrameNo = -1;
            mFrameNum = 0;
            return;
        }
    }
    mUnkA0 = RenderConfig::GetInstance()->GetMotionBlur().mUnk0C;
    mUnk9C = RenderConfig::GetInstance()->GetMotionBlur().mUnk10;

    // Weights of the current picture and of the frames before it; the sum is 1.
    float weights[5];
    float sum = 0.0f;
    for (int i = 0; i < mFrameNum + 1; i++) {
        float x = i;
        float a = powf(x, mUnkA0);
        float b = powf(x, mUnk9C);
        weights[i] = (1.0f + b) / (1.0f + a);
        sum += weights[i];
    }
    float scale = 1.0f / sum;
    for (int i = 0; i < mFrameNum + 1; i++) {
        weights[i] *= scale;
    }
    if (mFade > 0.0f) {
        float fadeSum = 0.0f;
        for (int i = 0; i < mFrameNum + 1; i++) {
            if (mIsEnabled != 0) {
                weights[i] = Lerp(i == 0 ? 1.0f : 0.0f, weights[i], 1.0f - mFade);
            } else {
                weights[i] = Lerp(weights[i], i == 0 ? 1.0f : 0.0f, 1.0f - mFade);
            }
            fadeSum += weights[i];
        }
        float fadeScale = 1.0f / fadeSum;
        for (int i = 0; i < mFrameNum + 1; i++) {
            weights[i] *= fadeScale;
        }
    }

    RenderManager::instance_->fn_800C0508(1);
    int screenWidth = GraphicsDevice::GetInstance()->GetWidth();
    int screenHeight = GraphicsDevice::GetInstance()->GetHeight();
    int frameNo = (mFrameNo + 1) % 4;
    int width = screenWidth / mDivisor;
    int height = screenHeight / mDivisor;
    GXSetNumTexGens(1);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTevDirect(GX_TEVSTAGE0);
    GraphicsDevice::instance_->fn_800763FC(&RenderManager::instance_->mFrameBuffer.mTexObj, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GraphicsDevice::instance_->fn_80075F58(0, 0, width, height);
    RenderManager::instance_->fn_800BFB70();
    GXSetTexCopySrc(0, 0, width, height);
    GXSetTexCopyDst(width, height, GX_TF_RGB565, GX_FALSE);
    GXCopyTex(mBuffers[frameNo], GX_TRUE);

    GXSetNumTexGens(1);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTevDirect(GX_TEVSTAGE0);
    GraphicsDevice::instance_->fn_800763FC(&RenderManager::instance_->mFrameBuffer.mTexObj, 0);
    GraphicsDevice::instance_->fn_80075DEC();
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ZERO, GX_LO_COPY);
    Color color(weights[0], weights[0], weights[0], 1.0f);
    RenderManager::instance_->fn_800BFC18(0.0f, 0.0f, color);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_COPY);
    for (int i = 0; i < mFrameNum; i++) {
        color.r = weights[i + 1];
        color.g = weights[i + 1];
        color.b = weights[i + 1];
        GraphicsDevice::instance_->fn_800763FC(&mFrames[(mFrameNo - i + 4) % 4], 0);
        RenderManager::instance_->fn_800BFC18(0.0f, 0.0f, color);
    }

    if (RenderConfig::GetInstance()->GetMotionBlur().mUnk04 != 0) {
        float x = 16.0f;
        float y = screenHeight - screenHeight / 4.0f - 32.0f;
        float width = (screenWidth - 32.0f - 64.0f) / 4.0f;
        for (int i = 0; i < mFrameNum; i++) {
            DrawHelper::instance_->DrawD2(x, y, 0.0f, width, 0.7f * width, 0xFFFFFFFF,
                                          &mFrames[(mFrameNo - i + 4) % 4], false);
            x += 16.0f + width;
        }
        DrawHelper::instance_->DrawD2(x, y, 0.0f, width, 0.7f * width, 0xFFFFFFFF, &mFrames[frameNo], false);
    }
    if (RenderConfig::GetInstance()->GetMotionBlur().mUnk08 == 0) {
        mFrameNo = (mFrameNo + 1) % 4;
        mFrameNum = mFrameNum + 1 > 3 ? 3 : mFrameNum + 1;
    }
}

}  // namespace atn
