// FadeCommon, FadeColor and FadeCapture are one original file: both Draw functions use the constants at 0x80731408 and
// 0x80880A0C, and 0x8006A250 and FadeCapture::SetTask the strings at 0x80731450.
#include "atn/FadeCommon.h"

#include "MemoryTag.h"
#include "atn/DrawHelper.h"
#include "atn/FadeColor.h"
#include "atn/FadeCapture.h"
#include "atn/GraphicsDevice.h"
#include "atn/RenderManager.h"

namespace atn {

FadeCommon::~FadeCommon() {}

void FadeCommon::fn_8006A0F4() {
    if (mActive != 0) {
        mTime += mStep;
    }
    if (!fn_8006A204()) {
        return;
    }
    if (mStep > 0) {
        mTime = mDuration + mStart + mHold;
    } else {
        mTime = 0;
    }
    if (mPauseAtEnd != 0) {
        SetTaskPause(1);
    }
    if (mFlagAtEnd != 0) {
        FreezeTask();
    }
    if (mDeleteAtEnd != 0) {
        DeleteTask();
    }
    mActive = 0;
}

int FadeCommon::fn_8006A204() const {
    if (mStep > 0) {
        return mTime >= mDuration + mStart + mHold;
    }
    return mTime <= 0;
}

FadeColor* FadeColor::fn_8006A250(Task* parent, int duration, unsigned int colorStart, unsigned int colorEnd) {
    return new (MEMORY_TAG_12, "", "", 0) FadeColor(parent, duration, colorStart, colorEnd);
}

FadeColor::~FadeColor() {}

void FadeColor::Draw() {
    if (mActive != 0) {
        unsigned int color = GetColor();
        if (mUnk78 != 0) {
            DrawHelper::instance_->mUnkA0 = 19;
        }
        DrawHelper::instance_->DrawD2Rect(0.0f, 0.0f, mDepth, GraphicsDevice::instance_->GetWidth(),
                                          GraphicsDevice::instance_->GetHeight(), color);
        if (mUnk78 != 0) {
            DrawHelper::instance_->mUnkA0 = 18;
        }
    }
}

FadeCapture::FadeCapture(Task* parent, int duration, unsigned int colorStart, unsigned int colorEnd, int isOwnBuffer)
    : FadeCommon(parent, duration, colorStart, colorEnd), mUnk78(14), mUnkAC(0) {
    if (isOwnBuffer) {
        mMember7C.fn_800D5B58(GraphicsDevice::instance_->GetWidth(), GraphicsDevice::instance_->GetHeight(), 6, 0,
                              "ResolveTexture");
    } else {
        mMember7C.CreateResolveTexture();
    }
}

FadeCapture* FadeCapture::SetTask(Task* parent, int duration, unsigned int colorStart, unsigned int colorEnd,
                                  int isOwnBuffer) {
    return new (MEMORY_TAG_12, "", "", 0) FadeCapture(parent, duration, colorStart, colorEnd, isOwnBuffer);
}

FadeCapture::~FadeCapture() {}

bool FadeCapture::Query() {
    return true;
}

void FadeCapture::Draw() {
    if (mActive != 0) {
        DrawHelper::instance_->fn_8005ED6C(mDepth, GetColor(), &mMember7C.mTexObj);
    }
}

void FadeCapture::fn_8006A900() {
    RenderManager::instance_->AddResolveTexture(&mMember7C, mUnk78);
    mUnkAC = 1;
}

}  // namespace atn
