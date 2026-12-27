#include "atn/PostFxRain.h"

#include "Random.h"
#include "atn/Color.h"
#include "atn/DrawHelper.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/PostFxManager.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"

#include <algorithm>
#include <math.h>
#include <revolution/GX.h>

static inline float Min(float a, float b) {
    return a <= b ? a : b;
}

static inline float Max(float a, float b) {
    return a >= b ? a : b;
}

namespace atn {

// Color of the form 0xAARRGGBB. The name is descriptive.
static inline GXColor ArgbToGXColor(unsigned int argb) {
    GXColor result;
    result.r = argb >> 16;
    result.g = argb >> 8;
    result.b = argb;
    result.a = argb >> 24;
    return result;
}

PostFxRain::PostFxRain() : mRainSettings(0), mHazeSettings(0), mScroll(0.0f, 0.0f) {
    mDrops.Create(256);
    for (unsigned int i = 0; i < mDrops.size(); i++) {
        mDrops[i].mState = 0;
    }
    mHeatWaves.SetWrap(GX_REPEAT, GX_REPEAT);
    mHeatWaves.fn_800D594C("heat_waves01.texture");
    mDropWarp.fn_800D594C("drop_warp.texture");
    mRain.mUnk0C = 0.0f;
    mRain.mUnk08 = 0.0f;
    mHaze.mWarp = 0.0f;
}

bool PostFxRain::fn_800B0A48() const {
    return mRain.mUnk00 != 0 || mHaze.mEnabled != 0;
}

void PostFxRain::fn_800B0A70() {
    GXInvalidateTexAll();
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    Matrix3x4 matrix;
    matrix.SetIdentity();
    GXLoadTexMtxImm(matrix.m, GX_TEXMTX0, GX_MTX_2x4);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GraphicsDevice::instance_->fn_800763FC(&mDropWarp.mTexObj, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    for (unsigned int i = 0; i < mDrops.size(); i++) {
        const Drop& drop = mDrops[i];
        if (drop.mState != 0) {
            int x = drop.mPosition.x;
            int y = drop.mPosition.y;
            int width = drop.mSize.x;
            int height = drop.mSize.y;
            GraphicsDevice::instance_->fn_80075F58(x, y, width, height);
            RenderManager::instance_->fn_800BFC18(0.0f, 0.0f, Color(1.0f, 1.0f, 1.0f, drop.mAlpha * mRain.mUnk08));
        }
    }
    GraphicsDevice::instance_->fn_80075DEC();
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
}

void PostFxRain::fn_800B0CD4() {
    GXInvalidateTexAll();
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetNumIndStages(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    Vector2 scale;
    scale = mHazeSettings->mScale;
    mScroll += mHazeSettings->mScroll;
    if (mScroll.y > scale.y) {
        mScroll.y -= scale.y;
    }
    if (mScroll.x > scale.x) {
        mScroll.x -= scale.x;
    }
    Matrix3x4 matrix = ScaleMatrix(scale.x, scale.y, 1.0f);
    matrix.SetTranslation(mScroll.x, mScroll.y, 0.0f);
    GXLoadTexMtxImm(matrix.m, GX_TEXMTX0, GX_MTX_2x4);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GraphicsDevice::instance_->fn_800763FC(&mHeatWaves.mTexObj, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_COPY);
    const RenderConfig::Haze* settings = mHazeSettings;
    Color colors[4] = {
        Color(1.0f, 1.0f, 1.0f, mHaze.mWarp * settings->mFade.x),
        Color(1.0f, 1.0f, 1.0f, mHaze.mWarp * settings->mFade.y),
        Color(1.0f, 1.0f, 1.0f, mHaze.mWarp * settings->mFade.z),
        Color(1.0f, 1.0f, 1.0f, mHaze.mWarp * settings->mFade.w),
    };
    GraphicsDevice::instance_->fn_80075F58(settings->mPosition.x, settings->mPosition.y, settings->mSize.x,
                                           settings->mSize.y);
    RenderManager::instance_->fn_800BFCB4(0.0f, 0.0f, colors[0], colors[1], colors[2], colors[3],
                                          GraphicsDevice::GetInstance()->GetWidth(), GraphicsDevice::GetInstance()->GetHeight());
    GraphicsDevice::instance_->fn_80075DEC();
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
}

void PostFxRain::Render(RenderManager* render) {
    if (!fn_800B0A48()) {
        return;
    }
    int screenWidth = GraphicsDevice::GetInstance()->GetWidth();
    int screenHeight = GraphicsDevice::GetInstance()->GetHeight();
    int width = screenWidth >> 1;
    int height = screenHeight >> 1;
    unsigned char* buffer = PostFxManager::GetInstance()->fn_800A96AC(screenWidth, screenHeight, GX_TF_I8);
    GXInitTexObj(&mWarpTexture, buffer, width, height, GX_TF_I8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&mWarpTexture, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXPixModeSync();
    GXSetCopyClear(ArgbToGXColor(0x7F7F7F7F), 0xFFFFFF);
    RenderManager::instance_->fn_800C0508(1);
    unsigned int clearColor = GraphicsDevice::instance_->mClearColor;
    GXSetCopyClear(ArgbToGXColor(clearColor), 0xFFFFFF);
    fn_800B0CD4();
    fn_800B0A70();
    GXSetTexCopySrc(0, 0, (u16)width * 2, (u16)height * 2);
    GXSetTexCopyDst(width, height, GX_CTF_R8, GX_TRUE);
    GXCopyTex(buffer, GX_TRUE);
    GXPixModeSync();
    GXInvalidateTexAll();

    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetNumTexGens(1);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumIndStages(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(2);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1);
    Matrix3x4 matrix;
    matrix.SetIdentity();
    GXLoadTexMtxImm(matrix.m, GX_TEXMTX1, GX_MTX_2x4);
    GXLoadTexMtxImm(matrix.m, GX_TEXMTX0, GX_MTX_2x4);
    GXSetIndTexOrder(GX_INDTEXSTAGE0, GX_TEXCOORD1, GX_TEXMAP1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GraphicsDevice::instance_->fn_800763FC(&RenderManager::instance_->mFrameBuffer.mTexObj, 0);
    GraphicsDevice::instance_->fn_800763FC(&mWarpTexture, 1);
    GXSetTevIndWarp(GX_TEVSTAGE0, GX_INDTEXSTAGE0, GX_TRUE, GX_FALSE, GX_ITM_0);
    float indMatrix[2][3];
    indMatrix[0][0] = 1.0f;
    indMatrix[0][1] = 0.0f;
    indMatrix[0][2] = 0.0f;
    indMatrix[1][0] = 0.0f;
    indMatrix[1][1] = 1.0f;
    indMatrix[1][2] = 0.0f;
    // GX takes values from -1 to 1 and an exponent.
    int scale = 0;
    bool isFirst = true;
    bool isScaled;
    do {
        isScaled = false;
        float max = indMatrix[0][0];
        for (int row = 0; row < 2; row++) {
            for (int column = 0; column < 3; column++) {
                max = std::max(max, indMatrix[row][column]);
            }
        }
        if (max >= 1.0f || max < -1.0f) {
            for (int row = 0; row < 2; row++) {
                for (int column = 0; column < 3; column++) {
                    indMatrix[row][column] *= 0.5f;
                }
            }
            isScaled = true;
            if (!isFirst) {
                scale++;
            }
            isFirst = false;
        }
    } while (isScaled);
    GXSetIndTexMtx(GX_ITM_0, indMatrix, scale);
    GraphicsDevice::instance_->fn_80075DEC();
    RenderManager::instance_->fn_800BFB70();
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);

    if (RenderConfig::instance_->mRain.mUnk04 != 0 || RenderConfig::instance_->mHaze.mDebug != 0) {
        DrawHelper::instance_->DrawD2(16.0f, 16.0f, 0.0f, screenWidth / 3.0f, screenHeight / 3.0f, 0xFFFFFFFF,
                                      &mWarpTexture, false);
    }
}

void PostFxRain::fn_800B1554() {
    mRain.mUnk0C = 0.0f;
    mRain.mUnk08 = 0.0f;
    mHaze.mWarp = 0.0f;
    for (unsigned int i = 0; i < mDrops.size(); i++) {
        mDrops[i].mState = 0;
    }
}

void PostFxRain::fn_800B1598() {
    RenderManager* render = RenderManager::GetInstance();
    mRainSettings = &RenderConfig::GetInstance()->mRain;
    mHazeSettings = &RenderConfig::GetInstance()->mHaze;
    const Scene* scene = render->fn_800C1424();
    if (scene->mUnk1E0 != 0) {
        mRainSettings = &scene->mUnk1E4;
    }
    if (scene->mUnk1F4 != 0) {
        mHazeSettings = &scene->mUnk1F8;
    }

    float rainWarp = mRainSettings->mUnk00 != 0 ? mRainSettings->mUnk08 : 0.0f;
    float rainRate = mRainSettings->mUnk00 != 0 ? mRainSettings->mUnk0C : 0.0f;
    if (mRain.mUnk00 == 0) {
        mRain.mUnk00 = mRainSettings->mUnk00;
    } else if (mRainSettings->mUnk00 == 0) {
        mRain.mUnk00 = mRain.mUnk08 > 0.0f;
    }
    float hazeWarp = mHazeSettings->mEnabled != 0 ? mHazeSettings->mWarp : 0.0f;
    if (mHaze.mEnabled == 0) {
        mHaze.mEnabled = mHazeSettings->mEnabled;
    } else if (mHazeSettings->mEnabled == 0) {
        mHaze.mEnabled = mHaze.mWarp > 0.0f;
    }
    if (!fn_800B0A48()) {
        return;
    }

    float difference = rainWarp - mRain.mUnk08;
    if (fabsf(difference) < 0.01f) {
        mRain.mUnk08 = rainWarp;
    } else {
        mRain.mUnk08 = 0.97f * mRain.mUnk08 + 0.03f * difference;
    }
    if (fabsf(rainRate - mRain.mUnk0C) < 0.01f) {
        mRain.mUnk0C = rainRate;
    } else {
        mRain.mUnk0C = 0.97f * mRain.mUnk0C + 0.03f * rainRate;
    }
    if (fabsf(hazeWarp - mHaze.mWarp) < 0.01f) {
        mHaze.mWarp = hazeWarp;
    } else {
        mHaze.mWarp = 0.97f * mHaze.mWarp + 0.03f * hazeWarp;
    }

    // New drops. A rate above 1 gives more than one in a frame.
    float rate = mRain.mUnk0C;
    do {
        if (GetRandom(0.0f, 1.0f) < rate) {
            for (unsigned int i = 0; i < mDrops.size(); i++) {
                Drop& drop = mDrops[i];
                if (drop.mState == 0) {
                    drop.mState = 1;
                    drop.mPosition.x = GetRandom(0.0f, GraphicsDevice::GetInstance()->GetWidth());
                    drop.mPosition.y = GetRandom(0.0f, GraphicsDevice::GetInstance()->GetHeight());
                    drop.mSize.y = drop.mSize.x = GetRandom(10.0f, 64.0f);
                    drop.mTime = GetRandom(0.0f, 1.0f);
                    drop.mAlpha = 1.0f;
                    break;
                }
            }
        }
        rate -= 1.0f;
    } while (rate > 0.0f);

    for (unsigned int i = 0; i < mDrops.size(); i++) {
        Drop& drop = mDrops[i];
        if (drop.mState == 0) {
            continue;
        }
        drop.mTime += 1.0f / 30.0f;
        if (drop.mState == 1) {
            if (drop.mTime > 0.8f) {
                drop.mTime = 0.0f;
                drop.mState = 2;
            }
        } else if (drop.mState == 2) {
            drop.mAlpha *= 0.92f;
            float speed = drop.mTime / 5.0f;
            drop.mPosition.y += 2.0f * (speed * speed);
            float width = drop.mSize.x;
            drop.mSize.x = Max(0.98f * width, 12.0f);
            drop.mPosition.x -= 0.5f * (drop.mSize.x - width);
            drop.mSize.y = Min(1.04f * drop.mSize.y, 256.0f);
            if (drop.mAlpha < 0.01f) {
                drop.mState = 0;
            }
        }
    }
}

}  // namespace atn
