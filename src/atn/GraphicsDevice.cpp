#include "atn/GraphicsDevice.h"

#include "MemoryTag.h"
#include "atn/Camera.h"
#include "atn/Color.h"
#include "atn/DrawHelper.h"
#include "atn/ITextureCacheManager.h"
#include "atn/LayerShadow.h"
#include "atn/Light.h"
#include "atn/Material.h"
#include "atn/Matrix3x4.h"
#include "atn/Matrix4x4.h"
#include "atn/MatrixUtil.h"
#include "atn/MemoryManager.h"
#include "atn/ModelDraw.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/Scene.h"
#include "atn/TextureCacheManager4x128.h"
#include "atn/TextureCacheManager8x32.h"
#include "atn/Unk800D5C84.h"

#include <math.h>
#include <revolution/GX.h>
#include <revolution/OS.h>
#include <revolution/SC.h>
#include <revolution/VI.h>
#include <revolution/vi/vi3in1.h>
#include <string.h>

extern "C" {
unsigned long GXResetOverflowCount();
}

namespace atn {

static TextureCacheManager8x32 sTextureCache8x32;    // 0x807C6C08
static TextureCacheManager4x128 sTextureCache4x128;  // 0x807C6DB4

// Pictures that the GPU has not finished, from the frame buffer demo of the SDK ("frb-triple").
#define QUEUE_SIZE 5
#define QUEUE_EMPTY QUEUE_SIZE

struct QueueItem {
    void* mWritePtr;            // +0x00: end of the commands
    int mUnk04;                 // +0x04
    unsigned char* mFrameBuffer;         // +0x08
    unsigned short mDrawToken;  // +0x0C
};

struct Queue {
    QueueItem mEntries[QUEUE_SIZE];  // +0x00
    unsigned short mTop;             // +0x50: the newest one
    unsigned short mBottom;          // +0x52
};

static OSThreadQueue sWaitingThreads;       // 0x807C6F60
static Queue sQueue;                        // 0x807C6F68
static unsigned short sDrawToken = 1;       // 0x8087D738
static int sGamma = 10;                     // 0x8087D73C
static bool sBreakPointSet;                 // 0x8087EED8
static bool sPictureWaits;                  // 0x8087EED9
static bool sPictureShown;                  // 0x8087EEDA
static unsigned short sShownToken;          // 0x8087EEDC

GraphicsDevice* GraphicsDevice::instance_;

static Unk800C16C0* sLight0;  // 0x8087EEE8: arguments of the last call of 0x80074EC8
static Unk800C16C0* sLight1;  // 0x8087EEEC

static inline BOOL IsQueueEmpty() {
    return sQueue.mTop == QUEUE_EMPTY;
}

static inline void Enqueue(void* writePtr, unsigned short drawToken, unsigned char* frameBuffer) {
    BOOL enabled = OSDisableInterrupts();
    if (sQueue.mTop == QUEUE_EMPTY) {
        sQueue.mTop = sQueue.mBottom = 0;
    } else {
        sQueue.mTop = (sQueue.mTop + 1) % QUEUE_SIZE;
        if (sQueue.mTop == sQueue.mBottom) {
            OSPanic("atn_graphics_device.cpp", 1019, "queue overflow");
        }
    }
    QueueItem& item = sQueue.mEntries[sQueue.mTop];
    item.mWritePtr = writePtr;
    item.mUnk04 = 0;
    item.mFrameBuffer = frameBuffer;
    item.mDrawToken = drawToken;
    OSRestoreInterrupts(enabled);
}

static inline void Dequeue() {
    if (sQueue.mTop == QUEUE_EMPTY) {
        OSPanic("atn_graphics_device.cpp", 1032, "queue underflow");
    }
    if (sQueue.mBottom == sQueue.mTop) {
        sQueue.mTop = QUEUE_EMPTY;
    } else {
        sQueue.mBottom = (sQueue.mBottom + 1) % QUEUE_SIZE;
    }
}

static inline QueueItem GetQueueFront() {
    if (sQueue.mTop == QUEUE_EMPTY) {
        OSPanic("atn_graphics_device.cpp", 1051, "queue_top: queue empty");
    }
    return sQueue.mEntries[sQueue.mBottom];
}

static inline unsigned int GetQueueLength() {
    if (sQueue.mTop == QUEUE_EMPTY) {
        return 0;
    }
    if (sQueue.mTop >= sQueue.mBottom) {
        return (unsigned int)(sQueue.mTop - sQueue.mBottom) + 1;
    }
    return (unsigned int)(sQueue.mTop + QUEUE_SIZE - sQueue.mBottom) + 1;
}

// Goes to the next picture of the queue.
static inline void NextPicture() {
    Dequeue();
    OSWakeupThread(&sWaitingThreads);
    if (IsQueueEmpty()) {
        GXDisableBreakPt();
        sBreakPointSet = false;
    } else {
        QueueItem item = GetQueueFront();
        GXEnableBreakPt(item.mWritePtr);
    }
}

// Has this state another value. The name is descriptive.
static inline unsigned int GetChange(const RenderState& a, const RenderState& b, StateType type) {
    switch (type) {
    case STATE_TYPE_0:
        return (a.mAlphaTest != b.mAlphaTest) << STATE_TYPE_0;
    case STATE_TYPE_1:
        return (a.mAlphaFunc != b.mAlphaFunc) << STATE_TYPE_1;
    case STATE_TYPE_2:
        return (a.mAlphaRef != b.mAlphaRef) << STATE_TYPE_2;
    case STATE_TYPE_3:
        return (a.mBlend != b.mBlend) << STATE_TYPE_3;
    case STATE_TYPE_4:
        return (a.mBlendSrc != b.mBlendSrc) << STATE_TYPE_4;
    case STATE_TYPE_5:
        return (a.mBlendDst != b.mBlendDst) << STATE_TYPE_5;
    case STATE_TYPE_6:
        return (a.mCullBack != b.mCullBack) << STATE_TYPE_6;
    case STATE_TYPE_7:
        return (a.mFog != b.mFog) << STATE_TYPE_7;
    case STATE_TYPE_8:
        return (a.mDepthTest != b.mDepthTest) << STATE_TYPE_8;
    case STATE_TYPE_9:
        return (a.mDepthFunc != b.mDepthFunc) << STATE_TYPE_9;
    case STATE_TYPE_10:
        return (a.mDepthWrite != b.mDepthWrite) << STATE_TYPE_10;
    case STATE_TYPE_11:
        return (a.mUpdate != b.mUpdate) << STATE_TYPE_11;
    }
    return 0;
}

static inline Matrix3x4 ZeroMatrix() {
    Matrix3x4 result;
    memset(&result, 0, sizeof(result));
    return result;
}

VertexDescriptor::VertexDescriptor(const GXVtxDescList* types, const GXVtxAttrFmtList* formats) {
    Set(types, formats);
}

int VertexDescriptor::fn_80071088(const VertexDescriptor* other) const {
    for (int i = 0; i < GX_VA_MAX_ATTR + 1; i++) {
        if (mFormats[i].attr != other->mFormats[i].attr || mFormats[i].compCnt != other->mFormats[i].compCnt ||
            mFormats[i].compType != other->mFormats[i].compType || mFormats[i].shift != other->mFormats[i].shift) {
            return 0;
        }
    }
    for (int i = 0; i < GX_VA_MAX_ATTR + 1; i++) {
        if (mTypes[i].attr != other->mTypes[i].attr || mTypes[i].type != other->mTypes[i].type) {
            return 0;
        }
    }
    return 1;
}

void GraphicsDevice::fn_80071220() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_6, "", "", 0) GraphicsDevice;
    }
}

GraphicsDevice::GraphicsDevice()
    : mWidth(0), mHeight(0), mIsWide(0), mClearColor(0xFF000000), mClearDepth(GX_CLEAR_Z_MAX), mFifo(0),
      mFifoBuffer(0), mOffset(0.0f, 0.0f), mViewportX(0), mViewportY(0), mViewportWidth(0),
      mViewportHeight(0), mFrameBuffers(), mDrawBuffer(0), mDisplayBuffer(0), mMaterial(0), mMaterialFlags(0),
      mProjection(0), mDescriptor(0), mTextureCache(0), mOldCallback(0) {}

int GraphicsDevice::fn_800713D4(int width, int height) {
    mWidth = width;
    mHeight = height;
    mViewportX = 0;
    mViewportY = 0;
    mViewportWidth = 0;
    mViewportHeight = 0;
    GXRenderModeObj* mode = 0;
    if (SCGetProgressiveMode() == 1 && VIGetDTVStatus() == 1) {
        unsigned int format = VIGetTvFormat();
        switch (format) {
        case VI_TVFORMAT_NTSC:
            mode = &GXNtsc480Prog;
            break;
        case VI_TVFORMAT_PAL:
        case VI_TVFORMAT_EURGB60:
            mode = &GXEurgb60Hz480Prog;
            break;
        case VI_TVFORMAT_MPAL:
            mode = &GXMpal480Prog;
            break;
        default:
            OSPanic("atn_graphics_device.cpp", 243, "invalid TV format\n");
            break;
        }
    } else {
        unsigned int format = VIGetTvFormat();
        switch (format) {
        case VI_TVFORMAT_NTSC:
            mode = &GXNtsc480Int;
            break;
        case VI_TVFORMAT_PAL:
            if (SCGetEuRgb60Mode() == 1) {
                mode = &GXEurgb60Hz480Int;
            } else {
                mode = &GXPal528Int;
            }
            break;
        case VI_TVFORMAT_EURGB60:
            mode = &GXEurgb60Hz480Int;
            break;
        case VI_TVFORMAT_MPAL:
            mode = &GXMpal480Int;
            break;
        default:
            OSPanic("atn_graphics_device.cpp", 264, "invalid TV format\n");
            break;
        }
    }
    mIsWide = SCGetAspectRatio();

    unsigned short frameBufferHeight = mode->xfbHeight;
    GXAdjustForOverscan(mode, &mRenderMode, 0, 16);
    mRenderMode.xfbHeight = frameBufferHeight;
    mRenderMode.viHeight = frameBufferHeight;
    mRenderMode.viYOrigin = 0;
    if (VIGetTvFormat() == VI_TVFORMAT_PAL) {
        mRenderMode.fbWidth = 640;
        mRenderMode.efbHeight = 448;
        mRenderMode.viYOrigin = mode->viYOrigin;
    }
    if (mIsWide != 0) {
        mRenderMode.viWidth = 680;
        mRenderMode.viXOrigin = (720 - mRenderMode.viWidth) / 2;
    } else if (mRenderMode.viTVmode == VI_TVMODE_NTSC_DS) {
        mRenderMode.viWidth = 654;
        mRenderMode.viXOrigin = (720 - mRenderMode.viWidth) / 2;
    } else {
        mRenderMode.viWidth = 658;
        mRenderMode.viXOrigin = (720 - mRenderMode.viWidth) / 2;
    }
    mWidth = mRenderMode.fbWidth;
    mHeight = mRenderMode.efbHeight;

    unsigned long size = ((mode->fbWidth + 15) & 0xFFF0) * mode->xfbHeight * 2;
    mFifoBuffer = MemoryManager::Instance()->fn_800838B8(0x80000, 0x20, MEMORY_TAG_1, "", "", 0);
    mFrameBuffers[0] = static_cast<unsigned char*>(
        MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_6, "", "", 0, 0));
    mFrameBuffers[1] = static_cast<unsigned char*>(
        MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_6, "", "", 0, 0));
    memset(mFifoBuffer, 0, 0x80000);
    memset(mFrameBuffers[0], 0, size);
    memset(mFrameBuffers[1], 0, size);
    mFifo = GXInit(mFifoBuffer, 0x80000);
    fn_80075DEC();

    unsigned short lineNum = GXSetDispCopyYScale(GXGetYScaleFactor(mRenderMode.efbHeight, mRenderMode.xfbHeight));
    GXSetDispCopySrc(0, 0, mRenderMode.fbWidth, mRenderMode.efbHeight);
    GXSetDispCopyDst(mRenderMode.fbWidth, lineNum);
    GXSetCopyFilter(mRenderMode.aa, mRenderMode.sample_pattern, GX_FALSE, mRenderMode.vfilter);
    GXSetDispCopyGamma(0);
    if (mRenderMode.aa) {
        GXSetPixelFmt(GX_PF_RGBA565_Z16, GX_ZC_LINEAR);
    } else {
        GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    }
    GXCopyDisp(mFrameBuffers[1], GX_TRUE);

    VIConfigure(&mRenderMode);
    VISetNextFrameBuffer(mFrameBuffers[0]);
    mDisplayBuffer = mFrameBuffers[1];
    mDrawBuffer = mFrameBuffers[0];
    VIFlush();
    VIWaitForRetrace();
    if (mRenderMode.viTVmode & 1) {
        VIWaitForRetrace();
    }
    VISetBlack(FALSE);

    sQueue.mTop = QUEUE_EMPTY;
    OSInitThreadQueue(&sWaitingThreads);
    VISetPreRetraceCallback(fn_80072D74);
    VISetPostRetraceCallback(fn_80072E08);
    GXSetBreakPtCallback(fn_80072BDC);
    return 1;
}

// The name is descriptive.
static inline GXColor ToGXColor(unsigned int argb) {
    GXColor color;
    color.r = argb >> 16;
    color.g = argb >> 8;
    color.b = argb;
    color.a = argb >> 24;
    return color;
}

void GraphicsDevice::fn_8007192C() {
    if (sGamma != RenderConfig::GetInstance()->mUnk034) {
        sGamma = RenderConfig::GetInstance()->mUnk034;
        VISetGamma((VIGamma)sGamma);
    }
    GXSetDispCopyGamma(RenderConfig::GetInstance()->mUnk030);
    GXSetCopyClear(ToGXColor(mClearColor), mClearDepth);
    fn_80075DEC();
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
}

void GraphicsDevice::fn_80071AFC() {
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetColorUpdate(GX_TRUE);
    GXFlush();

    void* readPtr;
    void* writePtr;
    GXGetCPUFifo(mFifo);
    GXGetFifoPtrs(mFifo, &readPtr, &writePtr);
    Enqueue(writePtr, sDrawToken, mDrawBuffer);
    if (!sBreakPointSet) {
        sBreakPointSet = true;
        GXEnableBreakPt(writePtr);
    }
    GXSetDrawSync(sDrawToken);

    unsigned char filter[GX_VFILTER_SZ];
    RenderConfig* config = RenderConfig::GetInstance();
    int sum = 0;
    for (int i = 0; i < GX_VFILTER_SZ; i++) {
        filter[i] = config->mVerticalFilter[i];
        sum += filter[i];
    }
    config->mVerticalFilterSum = sum;
    GXSetCopyFilter(GX_FALSE, 0, RenderConfig::GetInstance()->mUnk3AC, filter);
    GXCopyDisp(mDrawBuffer, GX_TRUE);
    GXFlush();
    sDrawToken++;
    mDrawBuffer = mDrawBuffer == mFrameBuffers[0] ? mFrameBuffers[1] : mFrameBuffers[0];
    GXResetOverflowCount();

    BOOL enabled = OSDisableInterrupts();
    while (GetQueueLength() > 1) {
        OSRestoreInterrupts(enabled);
        OSSleepThread(&sWaitingThreads);
        enabled = OSDisableInterrupts();
    }
    OSRestoreInterrupts(enabled);
}

void GraphicsDevice::fn_80071D60(int enable) {
    mUnkCC = enable;
}

void GraphicsDevice::SetProjectionMatrixPerspective(const Matrix4x4& matrix) {
    GXSetProjection(matrix.m, GX_PERSPECTIVE);
}

void GraphicsDevice::SetProjectionMatrixOrtho(const Matrix4x4& matrix) {
    GXSetProjection(matrix.m, GX_ORTHOGRAPHIC);
}

void GraphicsDevice::fn_80071D80(Texture* texture) {
    GXSetTexCopySrc(0, 0, mWidth, mHeight);
    GXSetTexCopyDst(mWidth, mHeight, GXGetTexObjFmt(&texture->mTexObj), GX_FALSE);
    GXCopyTex(texture->mBuffer, GX_FALSE);
    GXPixModeSync();
}

inline void GraphicsDevice::SetTextureCache(ITextureCacheManager* textureCache) {
    if (textureCache != 0) {
        GXTexRegionCallback callback = GXSetTexRegionCallback(fn_80076FD4);
        if (mTextureCache == 0) {
            mOldCallback = callback;
        }
    } else if (mOldCallback != 0) {
        GXSetTexRegionCallback(mOldCallback);
        mOldCallback = 0;
    }
    mTextureCache = textureCache;
}

void GraphicsDevice::SetDefaultState() {
    fn_80074EC8(0, 0, 0, 0, 0);
    mDescriptor = 0;
    fn_80075DEC();
    fn_8009BF3C(0, 0, 0, Color(1.0f, 1.0f, 1.0f, 1.0f));
    for (int i = 0; i < GX_MAX_TEXMAP; i++) {
        mTextures[i] = 0;
    }
    for (int i = 0; i < 8; i++) {
        mLights[i] = 0;
    }

    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX2, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX3, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD4, GX_TG_MTX2x4, GX_TG_TEX4, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD5, GX_TG_MTX2x4, GX_TG_TEX5, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD6, GX_TG_MTX2x4, GX_TG_TEX6, GX_IDENTITY);
    GXSetTexCoordGen(GX_TEXCOORD7, GX_TG_MTX2x4, GX_TG_TEX7, GX_IDENTITY);
    GXSetNumTexGens(1);
    GXClearVtxDesc();
    GXInvalidateVtxCache();

    GXSetLineWidth(6, 0);
    GXSetPointSize(6, 0);
    GXEnableTexOffsets(GX_TEXCOORD0, GX_FALSE, GX_FALSE);
    GXEnableTexOffsets(GX_TEXCOORD1, GX_FALSE, GX_FALSE);
    GXEnableTexOffsets(GX_TEXCOORD2, GX_FALSE, GX_FALSE);
    GXEnableTexOffsets(GX_TEXCOORD3, GX_FALSE, GX_FALSE);
    GXEnableTexOffsets(GX_TEXCOORD4, GX_FALSE, GX_FALSE);
    GXEnableTexOffsets(GX_TEXCOORD5, GX_FALSE, GX_FALSE);
    GXEnableTexOffsets(GX_TEXCOORD6, GX_FALSE, GX_FALSE);
    GXEnableTexOffsets(GX_TEXCOORD7, GX_FALSE, GX_FALSE);
    GXSetTexCoordScaleManually(GX_TEXCOORD0, GX_FALSE, 0, 0);
    GXSetTexCoordCylWrap(GX_TEXCOORD0, GX_FALSE, GX_FALSE);
    GXSetTexCoordScaleManually(GX_TEXCOORD1, GX_FALSE, 0, 0);
    GXSetTexCoordCylWrap(GX_TEXCOORD1, GX_FALSE, GX_FALSE);
    GXSetTexCoordScaleManually(GX_TEXCOORD2, GX_FALSE, 0, 0);
    GXSetTexCoordCylWrap(GX_TEXCOORD2, GX_FALSE, GX_FALSE);
    GXSetTexCoordScaleManually(GX_TEXCOORD3, GX_FALSE, 0, 0);
    GXSetTexCoordCylWrap(GX_TEXCOORD3, GX_FALSE, GX_FALSE);
    GXSetTexCoordScaleManually(GX_TEXCOORD4, GX_FALSE, 0, 0);
    GXSetTexCoordCylWrap(GX_TEXCOORD4, GX_FALSE, GX_FALSE);
    GXSetTexCoordScaleManually(GX_TEXCOORD5, GX_FALSE, 0, 0);
    GXSetTexCoordCylWrap(GX_TEXCOORD5, GX_FALSE, GX_FALSE);
    GXSetTexCoordScaleManually(GX_TEXCOORD6, GX_FALSE, 0, 0);
    GXSetTexCoordCylWrap(GX_TEXCOORD6, GX_FALSE, GX_FALSE);
    GXSetTexCoordScaleManually(GX_TEXCOORD7, GX_FALSE, 0, 0);
    GXSetTexCoordCylWrap(GX_TEXCOORD7, GX_FALSE, GX_FALSE);

    Matrix3x4 identity;
    identity.SetIdentity();
    GXLoadPosMtxImm(identity.m, GX_PNMTX0);
    GXLoadNrmMtxImm(identity.m, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXLoadTexMtxImm(identity.m, GX_IDENTITY, GX_MTX_3x4);
    GXLoadTexMtxImm(identity.m, GX_PTIDENTITY, GX_MTX_3x4);

    fn_80075DEC();
    GXSetCoPlanar(GX_FALSE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetClipMode(GX_CLIP_ENABLE);
    GXSetScissorBoxOffset(0, 0);

    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    const GXColor ambient0 = {0, 0, 0, 0};
    GXSetChanAmbColor(GX_COLOR0A0, ambient0);
    const GXColor material0 = {255, 255, 255, 255};
    GXSetChanMatColor(GX_COLOR0A0, material0);
    GXSetChanCtrl(GX_COLOR1A1, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    const GXColor ambient1 = {0, 0, 0, 0};
    GXSetChanAmbColor(GX_COLOR1A1, ambient1);
    const GXColor material1 = {255, 255, 255, 255};
    GXSetChanMatColor(GX_COLOR1A1, material1);
    GXInvalidateTexAll();
    switch (RenderConfig::GetInstance()->mCacheMode) {
    default:
        SetTextureCache(0);
        break;
    case 1:
        SetTextureCache(&sTextureCache8x32);
        break;
    case 2:
        SetTextureCache(&sTextureCache4x128);
        break;
    }

    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE4, GX_TEXCOORD4, GX_TEXMAP4, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE5, GX_TEXCOORD5, GX_TEXMAP5, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE6, GX_TEXCOORD6, GX_TEXMAP6, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE7, GX_TEXCOORD7, GX_TEXMAP7, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE8, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE9, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE10, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE11, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE12, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE13, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE14, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE15, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z8, 0);
    for (int i = 0; i < GX_MAX_TEVSTAGE; i++) {
        GXSetTevKColorSel((GXTevStageID)i, GX_TEV_KCSEL_1_4);
        GXSetTevKAlphaSel((GXTevStageID)i, GX_TEV_KASEL_1);
        GXSetTevSwapMode((GXTevStageID)i, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP3, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);
    for (int i = 0; i < GX_MAX_TEVSTAGE; i++) {
        GXSetTevDirect((GXTevStageID)i);
    }
    GXSetNumIndStages(0);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE1, GX_ITS_1, GX_ITS_1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE2, GX_ITS_1, GX_ITS_1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE3, GX_ITS_1, GX_ITS_1);

    const GXColor fogColor = {0, 0, 0, 0};
    GXSetFog(GX_FOG_NONE, fogColor, 0.0f, 1.0f, 0.1f, 1.0f);
    GXSetFogRangeAdj(GX_FALSE, 0, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetColorUpdate(GX_TRUE);
    GXSetAlphaUpdate(GX_TRUE);
    ::GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetZCompLoc(GX_TRUE);
    GXSetDither(GX_FALSE);
    GXSetDstAlpha(GX_FALSE, 0);

    mChanged.mBits = (1 << STATE_TYPE_NUM) - 1;
    mState.mAlphaTest = 0;
    mState.mAlphaFunc = 7;
    mState.mAlphaRef = 0;
    mState.mBlend = 1;
    mState.mBlendSrc = 4;
    mState.mBlendDst = 5;
    mState.mCullBack = 1;
    mState.mFog = 0;
    mState.mDepthTest = 1;
    mState.mDepthFunc = 2;
    mState.mDepthWrite = 1;
    mState.mUpdate = 3;
    fn_800761A8();
}

inline void GraphicsDevice::SetBlendFactors(int src, int dst) {
    mState.mBlendSrc = src;
    mChanged.mBits |= GetChange(mOldState, mState, STATE_TYPE_4);
    mState.mBlendDst = dst;
    mChanged.mBits |= GetChange(mOldState, mState, STATE_TYPE_5);
}

void GraphicsDevice::fn_80072914(int blend) {
    switch (blend) {
    case 0:
        SetBlendFactors(4, 5);
        break;
    case 1:
        SetBlendFactors(4, 1);
        break;
    case 2:
        SetBlendFactors(0, 2);
        break;
    case 3:
        SetBlendFactors(9, 1);
        break;
    case 4:
        SetBlendFactors(0, 5);
        break;
    case 5:
        SetBlendFactors(0, 3);
        break;
    }
}

void GraphicsDevice::fn_80072BDC() {
    QueueItem item = GetQueueFront();
    if (item.mFrameBuffer == instance_->mDisplayBuffer) {
        sPictureWaits = true;
    } else {
        NextPicture();
    }
}

void GraphicsDevice::fn_80072D74(unsigned long count) {
    GraphicsDevice* device = instance_;
    if (device->mUnkCC != 0 && (count & 1)) {
        VIFlush();
        return;
    }
    unsigned short token = GXReadDrawSync();
    if (token == (unsigned short)(sShownToken + 1)) {
        sShownToken = token;
        device->mDisplayBuffer =
            device->mDisplayBuffer == device->mFrameBuffers[0] ? device->mFrameBuffers[1] : device->mFrameBuffers[0];
        VISetNextFrameBuffer(instance_->mDisplayBuffer);
        VIFlush();
        sPictureShown = true;
    }
}

void GraphicsDevice::fn_80072E08(unsigned long count) {
    if (instance_->mUnkCC != 0 && (count & 1)) {
        return;
    }
    if (sPictureWaits && sPictureShown) {
        sPictureWaits = false;
        sPictureShown = false;
        NextPicture();
    }
}

// Stages and coordinates that a function for additional TEV stages needs. The name is descriptive.
struct TevUsage {
    int mModelCoordNum;      // +0x00
    int mCalcCoordNum;       // +0x04
    int mProjectedCoordNum;  // +0x08
    int mStageNum;           // +0x0C
    int mIndNum;             // +0x10
    int mSwapTableNum;       // +0x14
    int mKonstNum;           // +0x18
};

// Index of sTevUsages. The names are descriptive.
enum TevEffect {
    TEV_EFFECT_DEPTH_SHADOW = 0,   // 0x80073A6C
    TEV_EFFECT_RAMP_SHADOW = 1,    // 0x800742C8
    TEV_EFFECT_SIMPLE_SHADOW = 2,  // 0x800748D8
    TEV_EFFECT_LIGHT = 3,          // 0x80073194
    TEV_EFFECT_PROJECTION = 4      // 0x80074B24
};

static const TevUsage sTevUsages[] = {
    {0, 0, 2, 4, 0, 2, 1}, {0, 1, 1, 3, 0, 0, 1}, {0, 0, 1, 1, 0, 0, 0}, {0, 0, 1, 1, 0, 0, 0}, {0, 0, 1, 2, 0, 0, 0},
};

// What the TEV stages of a material use, so that others can be added. The names are descriptive.
class TevState {
public:
    TevState(const MaterialChunk* material, int fixedCoords);  // 0x80072F64

    bool CanAdd(int effect) const {
        if (mStageNum + sTevUsages[effect].mStageNum <= GX_MAX_TEVSTAGE &&
            mIndNum + sTevUsages[effect].mIndNum <= GX_MAX_INDTEXSTAGE &&
            CountBits(mSwapTables) + sTevUsages[effect].mSwapTableNum <= GX_MAX_TEVSWAP &&
            CountBits(mKonsts) + sTevUsages[effect].mKonstNum <= GX_MAX_KCOLOR) {
            if (mFixedCoords != 0) {
                return mModelCoordNum + sTevUsages[effect].mModelCoordNum <= 4 &&
                       mCalcCoordNum + sTevUsages[effect].mCalcCoordNum <= 2 &&
                       mProjectedCoordNum + sTevUsages[effect].mProjectedCoordNum <= 2;
            }
            return mTexMapNum + sTevUsages[effect].mModelCoordNum + sTevUsages[effect].mCalcCoordNum +
                       sTevUsages[effect].mProjectedCoordNum <=
                   GX_MAX_TEXCOORD;
        }
        return false;
    }

    int GetTexCoordNum() const {
        if (mFixedCoords != 0) {
            if (mProjectedCoordNum > 0) {
                return mProjectedCoordNum + 6;
            }
            if (mCalcCoordNum > 0) {
                return mCalcCoordNum + 4;
            }
            return mModelCoordNum;
        }
        return mModelCoordNum + (mCalcCoordNum + mProjectedCoordNum);
    }

    int AddStage() { return mStageNum++; }
    int AddTexMap() { return mTexMapNum++; }
    int AddCalcCoord() {
        if (mFixedCoords != 0) {
            return mCalcCoordNum++ + 4;
        }
        return mProjectedCoordNum + (mModelCoordNum + mCalcCoordNum++);
    }
    int AddProjectedCoord() {
        if (mFixedCoords != 0) {
            return mProjectedCoordNum++ + 6;
        }
        return mModelCoordNum + (mCalcCoordNum + mProjectedCoordNum++);
    }
    int AddSwapTable() { return AddBit(mSwapTables); }
    int AddKonst() { return AddBit(mKonsts); }

    int mFixedCoords;        // +0x00: 4 coordinates of the model, 2 calculated and 2 projected ones
    int mTexMapNum;          // +0x04
    int mModelCoordNum;      // +0x08
    int mCalcCoordNum;       // +0x0C
    int mProjectedCoordNum;  // +0x10
    int mStageNum;           // +0x14
    int mIndNum;             // +0x18
    int mSwapTables;         // +0x1C: one bit for each
    int mKonsts;             // +0x20: one bit for each

private:
    static int CountBits(int bits) {
        int count = 0;
        for (int i = 0; i < 4; i++) {
            if (bits & (1 << i)) {
                count++;
            }
        }
        return count;
    }
    static int AddBit(int& bits) {
        for (int i = 0; i < 4; i++) {
            if ((bits & (1 << i)) == 0) {
                bits |= 1 << i;
                return i;
            }
        }
        return 0;
    }
};

static void fn_80073194(TevState& state, int flags, Unk800C16C0* light);
static void fn_80073A6C(TevState& state, int flags);
static void fn_800742C8(TevState& state, int flags);
static void fn_800748D8(TevState& state, int flags);
static void fn_80074B24(TevState& state, const ModelBase::Unk208* projection, int flags);

TevState::TevState(const MaterialChunk* material, int fixedCoords)
    : mFixedCoords(fixedCoords), mTexMapNum(0), mModelCoordNum(0), mCalcCoordNum(0),
      mProjectedCoordNum(0), mStageNum(0), mIndNum(0), mSwapTables(0), mKonsts(0) {
    mTexMapNum = material->mTexMapNum;
    for (int i = 0; i < material->mTexCoordNum; i++) {
        switch (material->mTexMatrices[i]->mKind) {
        case 0:
            mModelCoordNum++;
            break;
        case 1:
        case 2:
        case 3:
            mCalcCoordNum++;
            break;
        case 4:
            mProjectedCoordNum++;
            break;
        }
    }
    mStageNum = material->mStageNum;
    mIndNum = material->mIndCount;
    mSwapTables = 1;
    mKonsts = 7;
    for (int i = 0; i < material->mStageNum; i++) {
        const TEVStage& stage = material->mStages[i];
        mSwapTables |= 1 << stage.mRasSwap;
        mSwapTables |= 1 << stage.mTexSwap;
        if (stage.mColor.mIn[0] == GX_CC_KONST || stage.mColor.mIn[1] == GX_CC_KONST ||
            stage.mColor.mIn[2] == GX_CC_KONST || stage.mColor.mIn[3] == GX_CC_KONST) {
            switch (stage.mColor.mKonstSel) {
            case GX_TEV_KCSEL_K0:
            case GX_TEV_KCSEL_K0_R:
            case GX_TEV_KCSEL_K0_G:
            case GX_TEV_KCSEL_K0_B:
            case GX_TEV_KCSEL_K0_A:
                mKonsts |= 1 << 0;
                break;
            case GX_TEV_KCSEL_K1:
            case GX_TEV_KCSEL_K1_R:
            case GX_TEV_KCSEL_K1_G:
            case GX_TEV_KCSEL_K1_B:
            case GX_TEV_KCSEL_K1_A:
                mKonsts |= 1 << 1;
                break;
            case GX_TEV_KCSEL_K2:
            case GX_TEV_KCSEL_K2_R:
            case GX_TEV_KCSEL_K2_G:
            case GX_TEV_KCSEL_K2_B:
            case GX_TEV_KCSEL_K2_A:
                mKonsts |= 1 << 2;
                break;
            case GX_TEV_KCSEL_K3:
            case GX_TEV_KCSEL_K3_R:
            case GX_TEV_KCSEL_K3_G:
            case GX_TEV_KCSEL_K3_B:
            case GX_TEV_KCSEL_K3_A:
                mKonsts |= 1 << 3;
                break;
            }
        }
        if (stage.mAlpha.mIn[0] == GX_CA_KONST || stage.mAlpha.mIn[1] == GX_CA_KONST ||
            stage.mAlpha.mIn[2] == GX_CA_KONST || stage.mAlpha.mIn[3] == GX_CA_KONST) {
            switch (stage.mAlpha.mKonstSel) {
            case GX_TEV_KASEL_K0_R:
            case GX_TEV_KASEL_K0_G:
            case GX_TEV_KASEL_K0_B:
            case GX_TEV_KASEL_K0_A:
                mKonsts |= 1 << 0;
                break;
            case GX_TEV_KASEL_K1_R:
            case GX_TEV_KASEL_K1_G:
            case GX_TEV_KASEL_K1_B:
            case GX_TEV_KASEL_K1_A:
                mKonsts |= 1 << 1;
                break;
            case GX_TEV_KASEL_K2_R:
            case GX_TEV_KASEL_K2_G:
            case GX_TEV_KASEL_K2_B:
            case GX_TEV_KASEL_K2_A:
                mKonsts |= 1 << 2;
                break;
            case GX_TEV_KASEL_K3_R:
            case GX_TEV_KASEL_K3_G:
            case GX_TEV_KASEL_K3_B:
            case GX_TEV_KASEL_K3_A:
                mKonsts |= 1 << 3;
                break;
            }
        }
    }
}

// 0x80073194: adds the picture that a light throws on the ground, for example the shadow of the clouds.
static void fn_80073194(TevState& state, int flags, Unk800C16C0* light) {
    if (light != 0 && 0.0f == light->mUnk0C.x && 0.0f == light->mUnk0C.y) {
        return;
    }
    GXTevStageID stage = (GXTevStageID)state.AddStage();
    GXTexMapID map = (GXTexMapID)state.AddTexMap();
    GXTexCoordID coord = (GXTexCoordID)state.AddProjectedCoord();
    int matrixId = GX_PTTEXMTX0 + map * 3;
    const Camera& camera = RenderManager::instance_->mCamera;
    GXSetTexCoordGen2(coord, GX_TG_MTX3x4, GX_TG_POS, GX_PNMTX0, GX_FALSE, matrixId);

    Texture* texture = &DrawHelper::instance_->mGray;
    Vector2 size(1.0f, 1.0f);
    Vector2 position(0.0f, 0.0f);
    Vector3 direction(0.0f, 0.0f, 0.0f);
    Vector3 offset(0.0f, 0.0f, 0.0f);
    float sine;
    float cosine;
    float angle = 0.0f;
    if (light != 0 && light->mUnk3C[light->mUnk44].IsValid()) {
        position = light->mUnk04;
        size = light->mUnk0C;
        texture = &light->mUnk3C[light->mUnk44];
        direction = light->mUnk24;
        angle = math::DegreeToRadian(light->mUnk1C);
        offset = light->mUnk30;
    }
    GraphicsDevice::GetInstance()->fn_800763C0(map, texture);

    Matrix3x4 matrix;
    Matrix3x4 rotation;
    cosine = cos(angle);
    sine = sin(angle);
    fn_800D5C84(rotation, 1.0f, 1.0f, sine, cosine, 0.0f, 0.0f);
    if (direction.GetSquareLength() < 0.001f) {
        // Straight from above.
        Matrix3x4 translation;
        translation.SetIdentity();
        translation.m[0][3] = -position.x - offset.x;
        translation.m[2][3] = -position.y - offset.z;
        Matrix3x4 scale;
        memset(&scale, 0, sizeof(scale));
        scale.m[0][0] = 2.0f / size.x;
        scale.m[1][2] = 2.0f / size.y;
        Matrix3x4 toTexture;
        memset(&toTexture, 0, sizeof(toTexture));
        toTexture.m[0][0] = 0.5f;
        toTexture.m[0][3] = 0.5f;
        toTexture.m[1][1] = 0.5f;
        toTexture.m[1][3] = 0.5f;
        toTexture.m[2][2] = 0.0f;
        toTexture.m[2][3] = 1.0f;
        matrix = rotation * (toTexture * (scale * (translation * camera.mInverseViewMtx)));
    } else {
        Camera lightCamera;
        lightCamera.SetProjection(Camera::CAM_PROJECTION_1);
        direction.fn_800F7FF0();
        Vector3 target = Vector3(position.x, 0.0f, position.y) + offset;
        Vector3 eye = target - direction * 100.0f;
        Vector3 up(0.0f, 1.0f, 0.0f);
        if (fabsf(direction.fn_801A03E8(Vector3(0.0f, 1.0f, 0.0f))) > 0.99f) {
            up = Vector3(0.0f, 0.0f, 1.0f);
            if (fabsf(direction.fn_801A03E8(Vector3(0.0f, 0.0f, 1.0f))) > 0.99f) {
                up = Vector3(1.0f, 0.0f, 0.0f);
            }
        }
        lightCamera.SetUpVector(up);
        lightCamera.SetPosition(eye);
        lightCamera.SetTarget(target);
        lightCamera.SetTop(position.y + 0.5f * size.y);
        lightCamera.SetBottom(position.y - 0.5f * size.y);
        lightCamera.SetLeft(position.x - 0.5f * size.x);
        lightCamera.SetRight(position.x + 0.5f * size.x);
        lightCamera.CalcMatrix();
        Matrix3x4 projection;
        projection.SetIdentity();
        fn_800D5E18(projection, lightCamera.GetTop(), lightCamera.GetBottom(), lightCamera.GetLeft(),
                    lightCamera.GetRight(), 0.5f, -0.5f, 0.5f, 0.5f);
        matrix = projection * (rotation * (lightCamera.mViewMtx * camera.mInverseViewMtx));
    }
    GXLoadTexMtxImm(matrix.m, matrixId, GX_MTX_3x4);

    GXSetTevSwapMode(stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(stage, coord, map, GX_COLOR_NULL);
    switch (light->mUnk00) {
    case 0:
        GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        break;
    case 1:
        GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
        break;
    case 2:
        GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_4, GX_TRUE, GX_TEVPREV);
        break;
    case 3:
        GXSetTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        break;
    case 4:
        GXSetTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_SUBHALF, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        break;
    case 5:
        GXSetTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        GXSetTevColorOp(stage, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        break;
    case 6:
        GXSetTevColorIn(stage, GX_CC_TEXC, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        GXSetTevColorOp(stage, GX_TEV_SUB, GX_TB_ADDHALF, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        break;
    }
    if (RenderConfig::GetInstance()->mDebugCoverage != 0) {
        GXSetTevColorIn(stage, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }
    GXSetTevDirect(stage);
    GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

// 0x80073A6C: adds the shadow of LayerShadow. It compares the depth from the light (the ramp of the RenderManager) with
// the one of the shadow texture.
static void fn_80073A6C(TevState& state, int flags) {
    GXTevSwapSel rampSwap = (GXTevSwapSel)state.AddSwapTable();
    GXTevSwapSel depthSwap = (GXTevSwapSel)state.AddSwapTable();
    GXTevKColorID konst = (GXTevKColorID)state.AddKonst();
    GXTevStageID stage0 = (GXTevStageID)state.AddStage();
    GXTevStageID stage1 = (GXTevStageID)state.AddStage();
    GXTevStageID stage2 = (GXTevStageID)state.AddStage();
    GXTevKColorSel konstSel = (GXTevKColorSel)(GX_TEV_KCSEL_K0 + konst);
    GXTevStageID stage3 = (GXTevStageID)-1;
    if (RenderConfig::GetInstance()->mShadowDebug == 0) {
        stage3 = (GXTevStageID)state.AddStage();
    }
    GXTexMapID rampMap = (GXTexMapID)state.AddTexMap();
    GXTexMapID depthMap = (GXTexMapID)state.AddTexMap();
    GXTexCoordID rampCoord = (GXTexCoordID)state.AddProjectedCoord();
    GXTexCoordID depthCoord = (GXTexCoordID)state.AddProjectedCoord();
    int rampMatrix = GX_PTTEXMTX0 + rampMap * 3;
    int depthMatrix = rampMatrix + 3;
    GXSetTevSwapModeTable(rampSwap, GX_CH_RED, GX_CH_ALPHA, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapModeTable(depthSwap, GX_CH_ALPHA, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);

    Color color = RenderConfig::GetInstance()->mShadow.mColor;
    GXColor shadowColor = color.ToGXColor();
    int mode = RenderConfig::GetInstance()->mShadow.mUnk04;
    Scene* scene = RenderManager::GetInstance()->mScene;
    if (scene->mUnk234 != 0) {
        shadowColor = scene->mShadow.mColor.ToGXColor();
        mode = scene->mShadow.mUnk04;
    }
    if (RenderConfig::GetInstance()->mShadowDebug != 0) {
        const GXColor red = {255, 0, 0, 255};
        shadowColor = red;
    }
    GXSetTevKColor(konst, shadowColor);
    GXSetTexCoordGen2(rampCoord, GX_TG_MTX3x4, GX_TG_POS, GX_PNMTX0, GX_FALSE, rampMatrix);
    GXSetTexCoordGen2(depthCoord, GX_TG_MTX3x4, GX_TG_POS, GX_PNMTX0, GX_FALSE, depthMatrix);
    GraphicsDevice::GetInstance()->fn_800763FC(&RenderManager::GetInstance()->mDepthRamp, rampMap);
    GraphicsDevice::GetInstance()->fn_800763FC(
        static_cast<LayerShadow*>(RenderManager::GetInstance()->mLayers[3])->GetDepthTexture(), depthMap);
    LayerShadow* layer = static_cast<LayerShadow*>(RenderManager::GetInstance()->mLayers[3]);
    GXLoadTexMtxImm(layer->GetRampMatrix().m, rampMatrix, GX_MTX_3x4);
    GXLoadTexMtxImm(layer->GetDepthMatrix().m, depthMatrix, GX_MTX_3x4);

    GXSetTevOrder(stage0, rampCoord, rampMap, GX_COLOR_NULL);
    GXSetTevColorIn(stage0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(stage0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
    GXSetTevSwapMode(stage0, GX_TEV_SWAP0, rampSwap);
    GXSetTevDirect(stage0);
    GXSetTevAlphaIn(stage0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(stage0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);

    GXSetTevOrder(stage1, depthCoord, depthMap, GX_COLOR_NULL);
    GXSetTevColorIn(stage1, GX_CC_C0, GX_CC_TEXC, GX_CC_ONE, GX_CC_ZERO);
    GXSetTevColorOp(stage1, GX_TEV_COMP_GR16_GT, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVREG1);
    GXSetTevSwapMode(stage1, GX_TEV_SWAP0, depthSwap);
    GXSetTevDirect(stage1);
    GXSetTevAlphaIn(stage1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(stage1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);

    if (RenderConfig::GetInstance()->mShadowDebug != 0) {
        GXSetTevKColorSel(stage2, konstSel);
        GXSetTevOrder(stage2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(stage2, GX_CC_CPREV, GX_CC_KONST, GX_CC_C1, GX_CC_ZERO);
        GXSetTevColorOp(stage2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevSwapMode(stage2, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevDirect(stage2);
        GXSetTevAlphaIn(stage2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevAlphaOp(stage2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    } else if (mode == 1) {
        GXSetTevKColorSel(stage2, konstSel);
        GXSetTevOrder(stage2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(stage2, GX_CC_ZERO, GX_CC_KONST, GX_CC_CPREV, GX_CC_CPREV);
        GXSetTevColorOp(stage2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
        GXSetTevSwapMode(stage2, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevDirect(stage2);
        GXSetTevAlphaIn(stage2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevAlphaOp(stage2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);

        GXSetTevOrder(stage3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(stage3, GX_CC_CPREV, GX_CC_C0, GX_CC_C1, GX_CC_ZERO);
        GXSetTevColorOp(stage3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevSwapMode(stage3, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevDirect(stage3);
        GXSetTevAlphaIn(stage3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevAlphaOp(stage3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    } else {
        GXSetTevKColorSel(stage2, konstSel);
        GXSetTevOrder(stage2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(stage2, GX_CC_ZERO, GX_CC_KONST, GX_CC_CPREV, GX_CC_ZERO);
        GXSetTevColorOp(stage2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
        GXSetTevSwapMode(stage2, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevDirect(stage2);
        GXSetTevAlphaIn(stage2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevAlphaOp(stage2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);

        GXSetTevOrder(stage3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(stage3, GX_CC_CPREV, GX_CC_C0, GX_CC_C1, GX_CC_ZERO);
        GXSetTevColorOp(stage3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevSwapMode(stage3, GX_TEV_SWAP0, GX_TEV_SWAP0);
        GXSetTevDirect(stage3);
        GXSetTevAlphaIn(stage3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
        GXSetTevAlphaOp(stage3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }
}

static inline Matrix3x4 GetNormalMatrix(const Matrix3x4& matrix) {
    Matrix3x4 result;
    PSMTXInvXpose(matrix.m, result.m);
    result.fn_8010F668();
    return result;
}

// 0x800742C8: adds a projected shadow that ends at the side of an object that is turned away from the light.
static void fn_800742C8(TevState& state, int flags) {
    GXTevStageID stage0 = (GXTevStageID)state.AddStage();
    GXTevStageID stage1 = (GXTevStageID)state.AddStage();
    GXTevStageID stage2 = (GXTevStageID)state.AddStage();
    GXTexMapID shadowMap = (GXTexMapID)state.AddTexMap();
    GXTexMapID rampMap = (GXTexMapID)state.AddTexMap();
    GXTexCoordID shadowCoord = (GXTexCoordID)state.AddProjectedCoord();
    GXTexCoordID rampCoord = (GXTexCoordID)state.AddCalcCoord();
    int shadowMatrix = GX_PTTEXMTX0 + shadowMap * 3;
    int rampMatrix = shadowMatrix + 3;

    Color color = RenderConfig::GetInstance()->mShadow.mColor;
    GXColor shadowColor = color.ToGXColor();
    int mode = RenderConfig::GetInstance()->mShadow.mUnk04;
    Scene* scene = RenderManager::GetInstance()->mScene;
    if (scene->mUnk234 != 0) {
        shadowColor = scene->mShadow.mColor.ToGXColor();
        mode = scene->mShadow.mUnk04;
    }
    if (RenderConfig::GetInstance()->mShadowDebug != 0) {
        const GXColor red = {255, 0, 0, 255};
        shadowColor = red;
    }
    GXSetTexCoordGen2(shadowCoord, GX_TG_MTX3x4, GX_TG_POS, GX_PNMTX0, GX_FALSE, shadowMatrix);
    GXSetTexCoordGen2(rampCoord, GX_TG_MTX3x4, GX_TG_NRM, GX_PNMTX1, GX_FALSE, rampMatrix);
    GraphicsDevice::GetInstance()->fn_800763FC(
        static_cast<LayerShadow*>(RenderManager::GetInstance()->mLayers[3])->GetShadowTexture(), shadowMap);
    GraphicsDevice::GetInstance()->fn_800763FC(&RenderManager::GetInstance()->mUnk530, rampMap);

    RenderManager* manager = RenderManager::GetInstance();
    Matrix3x4 projection;
    projection.SetIdentity();
    fn_800D5E18(projection, manager->mUnk318.GetTop(), manager->mUnk318.GetBottom(), manager->mUnk318.GetLeft(),
                manager->mUnk318.GetRight(), 0.5f, -0.5f, 0.5f, 0.5f);
    static Matrix3x4 sNormalToRamp = ZeroMatrix();
    sNormalToRamp.m[0][2] = 1.0f;
    sNormalToRamp.m[0][3] = 1.0f;
    Matrix3x4 inverseView = GetRotationMatrix(manager->mCamera.mInverseViewMtx);
    Matrix3x4 lightView = GetNormalMatrix(manager->mUnk318.mViewMtx);
    Matrix3x4 normalToRamp = sNormalToRamp * (lightView * inverseView);
    Matrix3x4 toShadow = projection * (manager->mUnk318.mViewMtx * manager->mCamera.mInverseViewMtx);
    GXLoadTexMtxImm(toShadow.m, shadowMatrix, GX_MTX_3x4);
    GXLoadTexMtxImm(normalToRamp.m, rampMatrix, GX_MTX_3x4);

    GXSetTevOrder(stage0, shadowCoord, shadowMap, GX_COLOR_NULL);
    GXSetTevColorIn(stage0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevColorOp(stage0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
    GXSetTevSwapMode(stage0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevDirect(stage0);
    GXSetTevAlphaIn(stage0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(stage0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);

    GXSetTevOrder(stage1, rampCoord, rampMap, GX_COLOR_NULL);
    GXSetTevColorIn(stage1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevColorOp(stage1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG0);
    GXSetTevSwapMode(stage1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevDirect(stage1);
    GXSetTevAlphaIn(stage1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(stage1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);

    GXSetTevOrder(stage2, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    if (mode == 1) {
        GXSetTevColorIn(stage2, GX_CC_CPREV, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    } else {
        GXSetTevColorIn(stage2, GX_CC_CPREV, GX_CC_ZERO, GX_CC_C0, GX_CC_ZERO);
    }
    GXSetTevColorOp(stage2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(stage2, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevDirect(stage2);
    GXSetTevAlphaIn(stage2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(stage2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

// 0x800748D8: adds a projected shadow in one stage.
static void fn_800748D8(TevState& state, int flags) {
    GXTevStageID stage = (GXTevStageID)state.AddStage();
    GXTexMapID map = (GXTexMapID)state.AddTexMap();
    GXTexCoordID coord = (GXTexCoordID)state.AddProjectedCoord();
    int matrixId = GX_PTTEXMTX0 + map * 3;
    GXSetTexCoordGen2(coord, GX_TG_MTX3x4, GX_TG_POS, GX_PNMTX0, GX_FALSE, matrixId);
    GraphicsDevice::GetInstance()->fn_800763FC(
        static_cast<LayerShadow*>(RenderManager::GetInstance()->mLayers[3])->GetShadowTexture(), map);

    RenderManager* manager = RenderManager::GetInstance();
    Matrix3x4 projection;
    projection.SetIdentity();
    fn_800D5E18(projection, manager->mUnk318.GetTop(), manager->mUnk318.GetBottom(), manager->mUnk318.GetLeft(),
                manager->mUnk318.GetRight(), 0.5f, -0.5f, 0.5f, 0.5f);
    Matrix3x4 matrix = projection * (manager->mUnk318.mViewMtx * manager->mCamera.mInverseViewMtx);
    GXLoadTexMtxImm(matrix.m, matrixId, GX_MTX_3x4);

    int mode = RenderConfig::GetInstance()->mShadow.mUnk04;
    Scene* scene = RenderManager::GetInstance()->mScene;
    if (scene->mUnk234 != 0) {
        mode = scene->mShadow.mUnk04;
    }
    GXSetTevOrder(stage, coord, map, GX_COLOR_NULL);
    if (mode == 1) {
        GXSetTevColorIn(stage, GX_CC_CPREV, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    } else {
        GXSetTevColorIn(stage, GX_CC_CPREV, GX_CC_ZERO, GX_CC_TEXC, GX_CC_ZERO);
    }
    GXSetTevColorOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(stage, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevDirect(stage);
    GXSetTevAlphaIn(stage, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevAlphaOp(stage, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

// 0x80074B24: mixes the result with a projected texture, the one of petrified characters if there is no other.
static void fn_80074B24(TevState& state, const ModelBase::Unk208* projection, int flags) {
    GXTevStageID stage0 = (GXTevStageID)state.AddStage();
    GXTevStageID stage1 = (GXTevStageID)state.AddStage();
    GXTexMapID map = (GXTexMapID)state.AddTexMap();
    GXTexCoordID coord = (GXTexCoordID)state.AddProjectedCoord();
    int matrixId = GX_PTTEXMTX0 + map * 3;
    GXSetTexCoordGen2(coord, GX_TG_MTX3x4, GX_TG_POS, GX_PNMTX0, GX_FALSE, matrixId);

    const Texture* texture = projection->mUnk04;
    if (texture == 0) {
        static Texture sPetrify;
        if (!sPetrify.IsValid()) {
            sPetrify.fn_800D594C("sys_petrify.texture");
            sPetrify.mUnk2D = GX_REPEAT;
            sPetrify.mUnk2E = GX_CLAMP;
        }
        texture = &sPetrify;
    }
    GraphicsDevice::GetInstance()->fn_800763C0(map, texture);

    const Camera& camera = RenderManager::GetInstance()->mCamera;
    Matrix3x4 light;
    light.SetIdentity();
    fn_800D5E18(light, projection->mCamera.GetTop(), projection->mCamera.GetBottom(),
                projection->mCamera.GetLeft(), projection->mCamera.GetRight(), 0.5f, -0.5f, 0.5f, 0.5f);
    Matrix3x4 matrix = light * (projection->mCamera.mViewMtx * camera.mInverseViewMtx);
    GXLoadTexMtxImm(matrix.m, matrixId, GX_MTX_3x4);

    GXSetTevOrder(stage0, coord, map, GX_COLOR0A0);
    GXSetTevColorIn(stage0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevColorOp(stage0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);
    GXSetTevSwapMode(stage0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevDirect(stage0);
    GXSetTevAlphaIn(stage0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevAlphaOp(stage0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVREG2);

    GXSetTevOrder(stage1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColorIn(stage1, GX_CC_CPREV, GX_CC_C2, GX_CC_A2, GX_CC_ZERO);
    GXSetTevColorOp(stage1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(stage1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevDirect(stage1);
    if (projection->mUnk00 & 1) {
        GXSetTevColorIn(stage1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        GXSetTevAlphaIn(stage1, GX_CA_ZERO, GX_CA_APREV, GX_CA_A2, GX_CA_ZERO);
    } else {
        GXSetTevAlphaIn(stage1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    }
    GXSetTevAlphaOp(stage1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

void GraphicsDevice::fn_80074EC8(const MaterialChunk* material, int flags, Unk800C16C0* light0, Unk800C16C0* light1,
                                 const ModelBase::Unk208* projection) {
    if (RenderConfig::GetInstance()->mDeltaShader != 0 && mMaterial != 0 && mMaterial == material &&
        mMaterialFlags == flags && ((flags & 8) == 0 || sLight1 == light1) && ((flags & 4) == 0 || sLight0 == light0) &&
        (projection == 0 || (flags & 0x20) == 0 || mProjection == projection)) {
        return;
    }
    mMaterial = material;
    mMaterialFlags = flags;
    sLight0 = light0;
    sLight1 = light1;
    mProjection = projection;
    if (material == 0) {
        sLight0 = 0;
        sLight1 = 0;
        return;
    }

    int fixedCoords = flags & 1;
    GXSetTevKColor(GX_KCOLOR3, material->mKonstColor);

    // Number of the coordinates that GX makes. Fixed coordinates begin at 0, 4 and 6.
    GXTexCoordID coords[GX_MAX_TEXCOORD];
    bool isUsed[GX_MAX_TEXCOORD];
    for (int i = 0; i < GX_MAX_TEXCOORD; i++) {
        isUsed[i] = false;
        coords[i] = GX_TEXCOORD_NULL;
    }
    if (fixedCoords != 0) {
        int modelCoord = 0;
        int calcCoord = 4;
        int projectedCoord = 6;
        for (int i = 0; i < material->mTexCoordNum; i++) {
            switch (material->mTexMatrices[i]->mKind) {
            case 0:
                isUsed[modelCoord] = true;
                coords[i] = (GXTexCoordID)modelCoord++;
                break;
            case 1:
            case 2:
            case 3:
                isUsed[calcCoord] = true;
                coords[i] = (GXTexCoordID)calcCoord++;
                break;
            case 4:
                isUsed[projectedCoord] = true;
                coords[i] = (GXTexCoordID)projectedCoord++;
                break;
            }
        }
        int num;
        for (num = GX_MAX_TEXCOORD; num > 0; num--) {
            if (isUsed[num - 1]) {
                break;
            }
        }
    } else {
        for (int i = 0; i < material->mTexCoordNum; i++) {
            coords[i] = (GXTexCoordID)i;
        }
    }

    int matrixId = GX_PTTEXMTX0;
    for (int i = 0; i < material->mTexCoordNum; i++) {
        MaterialChunk::TexMatrix matrix = *material->mTexMatrices[i];
        MaterialChunk::TexCoordGen gen = *material->mTexCoordGens[i];
        switch (matrix.mKind) {
        case 0:
            if (fixedCoords == 0) {
                GXSetTexCoordGen2(coords[i], (GXTexGenType)gen.mType, (GXTexGenSrc)gen.mSource, gen.mMatrix, GX_FALSE,
                                  GX_PTIDENTITY);
            } else {
                GXSetTexCoordGen2(coords[i], (GXTexGenType)gen.mType, (GXTexGenSrc)gen.mSource, GX_IDENTITY, GX_FALSE,
                                  matrixId);
                matrixId += 3;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            GXSetTexCoordGen2(coords[i], (GXTexGenType)gen.mType, (GXTexGenSrc)gen.mSource, gen.mMatrix,
                              matrix.mKind != 4, matrixId);
            matrixId += 3;
            break;
        }
    }

    GXSetNumChans(material->mChannelNum / 2);
    GXSetNumIndStages(material->mIndCount);
    if (material->mIndCount > 0) {
        for (int i = 0; i < material->mIndCount; i++) {
            MaterialChunk::IndStage ind = material->mIndStages[i];
            GXSetIndTexOrder((GXIndTexStageID)i, coords[ind.mTexCoord], (GXTexMapID)ind.mTexture);
            GXSetIndTexCoordScale((GXIndTexStageID)i, (GXIndTexScale)ind.mScaleS, (GXIndTexScale)ind.mScaleT);
        }
    }
    for (int i = 0; i < 3; i++) {
        GXSetTevSwapModeTable((GXTevSwapSel)i, (GXTevColorChan)material->mSwapTables[i].r,
                              (GXTevColorChan)material->mSwapTables[i].g, (GXTevColorChan)material->mSwapTables[i].b,
                              (GXTevColorChan)material->mSwapTables[i].a);
    }

    for (int i = 0; i < material->mStageNum; i++) {
        TEVStage stage = material->mStages[i];
        GXTevStageID stageId = (GXTevStageID)i;
        GXChannelID channel = GX_COLOR_NULL;
        switch (stage.mChannel) {
        case 0:
            channel = GX_COLOR_NULL;
            break;
        case 1:
            channel = GX_COLOR0A0;
            break;
        case 2:
            channel = GX_COLOR1A1;
            break;
        case 3:
            channel = GX_COLOR_ZERO;
            break;
        }
        if (stage.mTexMap == GX_TEXMAP_NULL || stage.mTexCoord == GX_TEXCOORD_NULL) {
            GXSetTevOrder(stageId, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, channel);
        } else {
            GXSetTevOrder(stageId, coords[stage.mTexCoord], (GXTexMapID)stage.mTexMap, channel);
        }
        GXSetTevSwapMode(stageId, (GXTevSwapSel)stage.mRasSwap, (GXTevSwapSel)stage.mTexSwap);
        GXSetTevColorIn(stageId, (GXTevColorArg)stage.mColor.mIn[0], (GXTevColorArg)stage.mColor.mIn[1],
                        (GXTevColorArg)stage.mColor.mIn[2], (GXTevColorArg)stage.mColor.mIn[3]);
        GXSetTevKColorSel(stageId, (GXTevKColorSel)stage.mColor.mKonstSel);
        GXSetTevColorOp(stageId, (GXTevOp)stage.mColor.mOp, (GXTevBias)stage.mColor.mBias,
                        (GXTevScale)stage.mColor.mScale, stage.mColor.mClamp, (GXTevRegID)stage.mColor.mReg);
        GXSetTevAlphaIn(stageId, (GXTevAlphaArg)stage.mAlpha.mIn[0], (GXTevAlphaArg)stage.mAlpha.mIn[1],
                        (GXTevAlphaArg)stage.mAlpha.mIn[2], (GXTevAlphaArg)stage.mAlpha.mIn[3]);
        GXSetTevKAlphaSel(stageId, (GXTevKAlphaSel)stage.mAlpha.mKonstSel);
        GXSetTevAlphaOp(stageId, (GXTevOp)stage.mAlpha.mOp, (GXTevBias)stage.mAlpha.mBias,
                        (GXTevScale)stage.mAlpha.mScale, stage.mAlpha.mClamp, (GXTevRegID)stage.mAlpha.mReg);
        GXSetTevIndirect(stageId, (GXIndTexStageID)stage.mIndirect.mStage, (GXIndTexFormat)stage.mIndirect.mFormat,
                         (GXIndTexBiasSel)stage.mIndirect.mBias, (GXIndTexMtxID)stage.mIndirect.mMatrix,
                         (GXIndTexWrap)stage.mIndirect.mWrapS, (GXIndTexWrap)stage.mIndirect.mWrapT,
                         stage.mIndirect.mAddPrev, stage.mIndirect.mUtcLod,
                         (GXIndTexAlphaSel)stage.mIndirect.mAlphaSel);
    }

    TevState state(material, fixedCoords);
    if (flags & ~1) {
        if (projection != 0 && (flags & 0x20)) {
            if (state.CanAdd(TEV_EFFECT_PROJECTION)) {
                fn_80074B24(state, projection, mMaterialFlags);
            } else {
                mMaterialFlags &= ~0x20;
            }
        }
        if (flags & 2) {
            if (state.CanAdd(TEV_EFFECT_DEPTH_SHADOW)) {
                fn_80073A6C(state, mMaterialFlags);
            } else {
                mMaterialFlags &= ~2;
            }
        } else if (flags & 0x10) {
            int effect = TEV_EFFECT_RAMP_SHADOW;
            if (RenderConfig::GetInstance()->mSimpleProject != 0) {
                effect = TEV_EFFECT_SIMPLE_SHADOW;
            }
            if (state.CanAdd(effect)) {
                if (effect == TEV_EFFECT_SIMPLE_SHADOW) {
                    fn_800748D8(state, mMaterialFlags);
                } else {
                    fn_800742C8(state, mMaterialFlags);
                }
            } else {
                mMaterialFlags &= ~0x10;
            }
        }
        if (flags & 4) {
            if (sLight0 != 0 && state.CanAdd(TEV_EFFECT_LIGHT)) {
                fn_80073194(state, mMaterialFlags, sLight0);
            } else {
                mMaterialFlags &= ~4;
            }
        }
        if (flags & 8) {
            if (sLight1 != 0 && state.CanAdd(TEV_EFFECT_LIGHT)) {
                fn_80073194(state, mMaterialFlags, sLight1);
            } else {
                mMaterialFlags &= ~8;
            }
        }
    }
    GXSetNumTexGens(state.GetTexCoordNum());
    GXSetNumTevStages(state.mStageNum);
}

void GraphicsDevice::fn_80075DEC() {
    fn_80075F58(0, 0, mWidth, mHeight);
}

void GraphicsDevice::fn_80075F58(int x, int y, int width, int height) {
    mViewportX = x;
    mViewportY = y;
    mViewportWidth = width;
    mViewportHeight = height;
    GXSetViewport(mOffset.x + mViewportX, mOffset.y + mViewportY, mViewportWidth + mOffset.x, mViewportHeight + mOffset.y,
                  0.0f, 1.0f);
    GXSetScissor(mOffset.x + mViewportX, mOffset.y + mViewportY, mViewportWidth + mOffset.x, mViewportHeight + mOffset.y);
}

void GraphicsDevice::fn_800760BC(int x, int y, int width, int height) {
    GXSetScissor(x, y, width, height);
}

void GraphicsDevice::fn_800760D0() {
    GXSetScissor(mViewportX, mViewportY, mViewportWidth, mViewportHeight);
}

int GraphicsDevice::fn_800760E8(int numVertices, int primitive) {
    switch (primitive) {
    case GX_POINTS:
        return numVertices;
    case GX_LINES:
        return numVertices / 2;
    case GX_LINESTRIP:
        return numVertices - 1;
    case GX_TRIANGLES:
        return numVertices / 3;
    case GX_TRIANGLESTRIP:
    case GX_TRIANGLEFAN:
        return numVertices - 2;
    case GX_QUADS:
        return numVertices / 4;
    }
    return 0;
}

void GraphicsDevice::fn_80076174(int enable) {
    if (enable != 0) {
        GXSetCopyFilter(mRenderMode.aa, mRenderMode.sample_pattern, GX_TRUE, mRenderMode.vfilter);
    } else {
        GXSetCopyFilter(GX_FALSE, 0, GX_FALSE, 0);
    }
}

static const GXCompare sCompares[] = {GX_NEVER,   GX_LESS,   GX_LEQUAL, GX_EQUAL,
                                      GX_GREATER, GX_GEQUAL, GX_NEQUAL, GX_ALWAYS};
static const GXBlendFactor sBlendFactors[] = {GX_BL_ZERO,     GX_BL_ONE,         GX_BL_SRCCLR,   GX_BL_INVSRCCLR,
                                              GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_BL_DSTALPHA, GX_BL_INVDSTALPHA,
                                              GX_BL_DSTCLR,   GX_BL_INVDSTCLR};
static const GXCullMode sCullModes[] = {GX_CULL_NONE, GX_CULL_BACK, GX_CULL_FRONT};

void GraphicsDevice::fn_800761A8() {
    for (int i = 0; i < STATE_TYPE_NUM; i++) {
        if ((mChanged.mBits & (1 << i)) == 0) {
            continue;
        }
        switch (i) {
        case STATE_TYPE_0:
        case STATE_TYPE_1:
        case STATE_TYPE_2:
            if (mState.mAlphaTest) {
                GXSetAlphaCompare(sCompares[mState.mAlphaFunc], mState.mAlphaRef, GX_AOP_AND, GX_ALWAYS, 0);
                GXSetZCompLoc(GX_FALSE);
            } else {
                GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
                GXSetZCompLoc(GX_TRUE);
            }
            mChanged.mBits &= ~(1 << STATE_TYPE_0);
            mChanged.mBits &= ~(1 << STATE_TYPE_1);
            mChanged.mBits &= ~(1 << STATE_TYPE_2);
            break;
        case STATE_TYPE_3:
        case STATE_TYPE_4:
        case STATE_TYPE_5:
            if (mState.mBlend) {
                GXSetBlendMode(GX_BM_BLEND, sBlendFactors[mState.mBlendSrc], sBlendFactors[mState.mBlendDst],
                               GX_LO_SET);
            } else {
                GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
            }
            mChanged.mBits &= ~(1 << STATE_TYPE_3);
            mChanged.mBits &= ~(1 << STATE_TYPE_4);
            mChanged.mBits &= ~(1 << STATE_TYPE_5);
            break;
        case STATE_TYPE_6:
            GXSetCullMode(sCullModes[mState.mCullBack]);
            break;
        case STATE_TYPE_7:
            break;
        case STATE_TYPE_8:
        case STATE_TYPE_9:
        case STATE_TYPE_10:
            ::GXSetZMode(mState.mDepthTest, sCompares[mState.mDepthFunc], mState.mDepthWrite);
            mChanged.mBits &= ~(1 << STATE_TYPE_8);
            mChanged.mBits &= ~(1 << STATE_TYPE_9);
            mChanged.mBits &= ~(1 << STATE_TYPE_10);
            break;
        case STATE_TYPE_11:
            GXSetAlphaUpdate(mState.mUpdate & 1);
            GXSetColorUpdate((mState.mUpdate >> 1) & 1);
            break;
        }
    }
    mOldState = mState;
    mChanged.mBits = 0;
}

void GraphicsDevice::fn_800763C0(int map, const Texture* texture) {
    const GXTexObj* object = 0;
    if (texture != 0) {
        object = &texture->mTexObj;
    }
    fn_800763FC(object, map);
}

void GraphicsDevice::fn_800763FC(const GXTexObj* texture, int map) {
    if (mTextures[map] != texture) {
        mTextures[map] = texture;
        if (texture != 0) {
            GXLoadTexObj(texture, (GXTexMapID)map);
        }
    }
}

void GraphicsDevice::fn_8007642C(int index, const Light* light) {
    if (mLights[index] == light) {
        return;
    }
    mLights[index] = light;
    if (light == 0) {
        return;
    }
    const Matrix3x4& view = RenderManager::GetInstance()->mCamera.mViewMtx;
    if (index == 0) {
        Vector3 position(0.0f, 0.0f, 0.0f);
        Vector3 direction(4.0f, 4.0f, 4.0f);
        direction.fn_800F7FF0();
        Vector3 lightDirection = light->mDirection;
        const GXColor white = {255, 255, 255, 255};
        Vector3 farPosition = -lightDirection * 1000000.0f;
        position = farPosition * view;
        direction = -lightDirection;
        direction.fn_800F7FF0();

        GXLightObj diffuse;
        GXLightObj highlight;
        GXInitLightColor(&diffuse, light->mColor.ToGXColor());
        GXInitLightPos(&diffuse, position.x, position.y, position.z);
        GXInitLightAttn(&diffuse, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        GXInitLightDistAttn(&diffuse, 1.0f, 0.07f, GX_DA_OFF);
        GXLoadLightObjImm(&diffuse, GX_LIGHT0);

        Matrix3x4 normalMatrix = GetRotationMatrix(view);
        PSMTXInverse(normalMatrix.m, normalMatrix.m);
        PSMTXTranspose(normalMatrix.m, normalMatrix.m);
        direction.fn_80011410(normalMatrix);
        direction.fn_800F7FF0();
        GXInitLightColor(&highlight, white);
        GXInitSpecularDir(&highlight, -direction.x, -direction.y, -direction.z);
        GXInitLightAttn(&highlight, 0.0f, 0.0f, 1.0f, 8.0f, 0.0f, -7.0f);
        GXLoadLightObjImm(&highlight, GX_LIGHT1);
    } else {
        GXLightObj object;
        light->fn_80079994(&object, view);
        GXLoadLightObjImm(&object, (GXLightID)(1 << index));
    }
}

void GraphicsDevice::SetRenderState(StateType type, int value) {
    switch (type) {
    case STATE_TYPE_0:
        mState.mAlphaTest = value;
        break;
    case STATE_TYPE_1:
        mState.mAlphaFunc = value;
        break;
    case STATE_TYPE_2:
        mState.mAlphaRef = value;
        break;
    case STATE_TYPE_3:
        mState.mBlend = value;
        break;
    case STATE_TYPE_4:
        mState.mBlendSrc = value;
        break;
    case STATE_TYPE_5:
        mState.mBlendDst = value;
        break;
    case STATE_TYPE_6:
        mState.mCullBack = value;
        break;
    case STATE_TYPE_7:
        mState.mFog = value;
        break;
    case STATE_TYPE_8:
        mState.mDepthTest = value;
        break;
    case STATE_TYPE_9:
        mState.mDepthFunc = value;
        break;
    case STATE_TYPE_10:
        mState.mDepthWrite = value;
        break;
    case STATE_TYPE_11:
        mState.mUpdate = value;
        break;
    }
    mChanged.mBits |= GetChange(mOldState, mState, type);
}

void GraphicsDevice::fn_80076A28(const RenderState& state) {
    mState = state;
    ChangedStates changed;
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_0);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_1);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_2);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_3);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_4);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_5);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_6);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_7);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_8);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_9);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_10);
    changed.mBits |= GetChange(mOldState, mState, STATE_TYPE_11);
    mChanged = changed;
}

void GraphicsDevice::fn_80076BE4(const VertexDescriptor* descriptor) {
    if (descriptor == 0) {
        mDescriptor = descriptor;
        return;
    }
    if (mDescriptor != descriptor) {
        mDescriptor = descriptor;
        GXClearVtxDesc();
        GXSetVtxDescv(descriptor->mTypes);
        GXSetVtxAttrFmtv(GX_VTXFMT0, descriptor->mFormats);
    }
}

int GraphicsDevice::fn_80076C44(const VertexDescriptor& descriptor) {
    int index = 0x100;
    for (int i = 0; i < 0x100; i++) {
        if (index == 0x100 && mDescriptors[i].mDescriptor == 0) {
            index = i;
        }
        if (mDescriptors[i].mDescriptor != 0 && descriptor.fn_80071088(mDescriptors[i].mDescriptor) != 0) {
            mDescriptors[i].mCount++;
            return i;
        }
    }
    mDescriptors[index].mDescriptor = new (MEMORY_TAG_6, "", "", 0) VertexDescriptor(descriptor);
    mDescriptors[index].mCount = 1;
    return index;
}

void GraphicsDevice::fn_80076F88(int index) {
    if (--mDescriptors[index].mCount <= 0) {
        delete mDescriptors[index].mDescriptor;
        mDescriptors[index].mDescriptor = 0;
    }
}

GXTexRegion* GraphicsDevice::fn_80076FD4(const GXTexObj* texture, GXTexMapID map) {
    return instance_->mTextureCache->GetEntry(texture, map);
}

float GraphicsDevice::GetAspect() const {
    return (mIsWide != 0 ? 16.0f / 9.0f : 4.0f / 3.0f) * ((float)mRenderMode.efbHeight / (float)mRenderMode.xfbHeight);
}

}  // namespace atn
