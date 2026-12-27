#include "atn/VideoTHP.h"

#include <revolution/GX.h>
#include <revolution/OS.h>

#include "atn/AudioDevice.h"
#include "atn/File.h"
#include "atn/GraphicsDevice.h"
#include "atn/IRenderLayer.h"
#include "atn/MemoryManager.h"
#include "atn/RenderManager.h"

atn::VideoTHP* lbl_8087F010;

namespace atn {

VideoTHP::VideoTHP(const char* name) : mName(name), mFrame(0), mScale(1.0f, 1.16f), mOffset(0.0f, -32.0f) {
    MindowsFolder* folder = mMindows.CreateFolder(FileGetLeaf(name).c_str());
    folder->AddVector2("Scale", &mScale, 0.1f, 100.0f, 0.01f, 0, 0);
    folder->AddVector2("Offset", &mOffset, -640.0f, 640.0f, 0.5f, 0, 0);
}

VideoTHP::~VideoTHP() {
    VFunc07();
}

void VideoTHP::VFunc06() {
    THPSimpleInit(1);
    THPSimpleOpen(mName.c_str());
    THPSimpleGetVideoInfo(&mVideoInfo);
    THPSimpleGetAudioInfo(&mAudioInfo);

    unsigned int size = THPSimpleCalcNeedMemory();
    mBuffer = MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_6, "", "", 0, 0);
    if (mBuffer == 0) {
        OSPanic("atn_video_thp.cpp", 0x35, "Can't allocate the memory\n");
    }
    THPSimpleSetBuffer(mBuffer);
    mUnk08 = STATE_READY;
    lbl_8087F010 = this;
}

void VideoTHP::VFunc07() {
    if (mUnk08 != STATE_CLOSED) {
        if (mUnk08 == STATE_PLAY || mUnk08 == STATE_STOP) {
            THPSimpleAudioStop();
            THPSimpleLoadStop();
        }
        THPSimpleClose();
        THPSimpleQuit();
        MemoryManager::Instance()->Free(mBuffer);
        mUnk08 = STATE_CLOSED;
        lbl_8087F010 = 0;
    }
}

void VideoTHP::VFunc08() {
    RenderManager::instance_->AddRender(this, 18, mUnk10);
}

void VideoTHP::Render(RenderManager* pParam) {
    switch (mUnk08) {
        case STATE_START:
            THPSimplePreLoad(1);
            THPSimpleAudioStart();
            if (AudioDevice::GetInstance() != 0) {
                THPSimpleSetOutputMode(AudioDevice::GetInstance()->fn_800499D0() != 3);
            }
            mUnk08 = STATE_PLAY;
            mFrame = 0;
            // fall through
        case STATE_PLAY:
            if (mFrame >= THPSimpleGetTotalFrame() - 1) {
                mUnk1C = 1;
            }
            if (mUnk0C == 0 && mFrame >= THPSimpleGetTotalFrame() - 1) {
                mUnk08 = STATE_STOP;
            } else {
                THPSimpleDecode(0);
                break;
            }
            // fall through
        case STATE_STOP:
            THPSimpleAudioStop();
            THPSimpleLoadStop();
            mUnk08 = STATE_READY;
            // fall through
        case STATE_READY:
            return;
    }

    GraphicsDevice* device = GraphicsDevice::instance_;
    int screenWidth = device->mWidth;
    int screenHeight = device->mHeight;
    int viHeight = device->mRenderMode.viHeight;
    float ratio = (float)screenHeight / (float)viHeight;
    int x;
    int y;
    int width;
    int height;
    if (mUnk04 == LAYOUT_CENTER) {
        width = mVideoInfo.xSize;
        height = mVideoInfo.ySize;
        x = (int)(mPosition.x - (float)(mVideoInfo.xSize / 2));
        y = (int)(mPosition.y - (float)(mVideoInfo.ySize / 2));
    } else if (mUnk04 == LAYOUT_FIT || mUnk04 == LAYOUT_FULL) {
        if (device->mIsWide) {
            x = 0;
            y = 0;
            width = screenWidth;
            height = screenHeight;
        } else {
            if (mUnk04 == LAYOUT_FIT) {
                int safeHeight = screenHeight - 64;
                height = safeHeight;
                width = (int)((float)safeHeight * ((float)(screenWidth * 48 / 36) / ratio) / (float)screenHeight);
            } else {
                height = screenHeight;
                width = screenWidth * 48 / 36;
            }
            x = (screenWidth - width) / 2;
            y = (screenHeight - height) / 2;
        }
    } else {
        if (device->mIsWide) {
            height = 416;
            x = 0;
            y = (int)(0.5f * ((float)screenHeight - (float)height));
            width = screenWidth;
        } else {
            int safeHeight = screenHeight - 64;
            height = safeHeight;
            y = 32;
            width = (int)((float)(screenWidth * safeHeight / (screenHeight * 36 / 48)) / ratio);
            x = (screenWidth - width) / 2;
        }
    }
    mFrame = THPSimpleDrawCurrentFrame(&device->mRenderMode, x, y, width, height);
    GXDrawDone();
    RenderManager::instance_->GetLayer(18)->vfunc5();
}

void VideoTHP::VFunc04(RenderManager* pParam) {}

void VideoTHP::VFunc13(int frame, float volume) {
    THPSimpleSetVolume((int)(127.0f * volume), frame * 1000 / 30);
}

int VideoTHP::VFunc12() {
    return THPSimpleGetVolume();
}

int VideoTHP::VFunc10() {
    return mFrame;
}

int VideoTHP::VFunc11() {
    return THPSimpleGetTotalFrame();
}

float VideoTHP::VFunc09() {
    return THPSimpleGetFrameRate();
}

}  // namespace atn
