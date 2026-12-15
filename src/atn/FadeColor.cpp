#include "atn/FadeColor.h"

namespace atn {

FadeColor::~FadeColor() {
}

bool FadeColor::Query() {
    return true;
}

void FadeColor::LoopExecute() {
}

void FadeColor::Draw() {
    unsigned int color;
    unsigned int startColor;
    unsigned int endColor;
    float t;
    float field3C;
    float field40;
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

    if (mPtr78 != 0) {
        gFadeGlobal->mFieldA0 = 0x13;
    }
    field3C = (float)gFadeGlobal2->mField3C;
    field40 = (float)gFadeGlobal2->mField40;
    FadeColorDrawGlobal(gFadeGlobal, color, 0.0f, 0.0f, mFloat74, field3C, field40);
    if (mPtr78 != 0) {
        gFadeGlobal->mFieldA0 = 0x12;
    }
}

} // namespace atn
