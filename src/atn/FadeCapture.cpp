#include "atn/FadeCapture.h"

namespace atn {

FadeCapture::~FadeCapture() {
}

bool FadeCapture::Query() {
    return true;
}

void FadeCapture::LoopExecute() {
}

void FadeCapture::Draw() {
    unsigned int color;
    float t;
    unsigned int startColor;
    unsigned int endColor;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;

    if (mTask48 == 0) {
        return;
    }
    if (mTime4C < mStart58) {
        color = mColorStart6C;
    } else if (mTime4C < mStart58 + mDuration54) {
        startColor = mColorStart6C;
        endColor = mColorEnd70;
        t = (float)(unsigned int)(mTime4C - mStart58) / (float)(unsigned int)mDuration54;
        r = (unsigned char)((1.0f - t) * (float)(unsigned int)((startColor >> 24) & 0xFF) + t * (float)(unsigned int)((endColor >> 24) & 0xFF));
        g = (unsigned char)((1.0f - t) * (float)(unsigned int)((startColor >> 16) & 0xFF) + t * (float)(unsigned int)((endColor >> 16) & 0xFF));
        b = (unsigned char)((1.0f - t) * (float)(unsigned int)((startColor >> 8) & 0xFF) + t * (float)(unsigned int)((endColor >> 8) & 0xFF));
        a = (unsigned char)((1.0f - t) * (float)(unsigned int)(startColor & 0xFF) + t * (float)(unsigned int)(endColor & 0xFF));
        color = ((unsigned int)r << 24) | ((unsigned int)g << 16) | ((unsigned int)b << 8) | (unsigned int)a;
    } else {
        color = mColorEnd70;
    }
    FadeCaptureDraw(gFadeGlobal, color, &mMember7C, mFloat74);
}

} // namespace atn
