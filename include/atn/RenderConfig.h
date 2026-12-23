#pragma once
#ifndef ATN_RENDERCONFIG_H
#define ATN_RENDERCONFIG_H

#include "atn/Color.h"
#include "atn/Vector4.h"

namespace atn {

// Color matrix with its settings, sizeof 0x50. Event::ColorMatrixParam has the same layout but does not set the rows.
struct ColorMatrixParam {
    ColorMatrixParam() : mUnk00(0), mUnk44(0), mUnk48(0), mUnk4C(1.0f) {  // inlined at 0x8032DFCC
        mRow[0] = Vector4(1.0f, 0.0f, 0.0f, 0.0f);
        mRow[1] = Vector4(0.0f, 1.0f, 0.0f, 0.0f);
        mRow[2] = Vector4(0.0f, 0.0f, 1.0f, 0.0f);
        mRow[3] = Vector4(0.0f, 0.0f, 0.0f, 0.0f);
    }

    int mUnk00;       // +0x00, 1 = enabled
    Vector4 mRow[4];  // +0x04
    int mUnk44;       // +0x44
    int mUnk48;       // +0x48
    float mUnk4C;     // +0x4C
};

// Settings of the "Bloom" debug folder (0x800B9618), sizeof 0x80. The members have the names of that menu.
struct BloomParam {
    BloomParam()  // inlined at 0x804533E4
        : mEnabled(1), mDebug(0), mSize(3), mDarkSteps(3), mStrength(1), mStrengthScale(1.0f), mBlurWidth(1.25f),
          mBlurHeight(1.25f), mBlurAngle(0.0f) {
        mKernel[0] = 2.0f;
        mKernel[1] = 1.0f;
        mKernel[3] = 1.0f;
        mKernel[2] = 0.5f;
        mKernel[4] = 0.5f;
        mColor[0] = Color(1.0f, 1.0f, 1.0f, 1.0f);
        mColor[1] = Color(1.0f, 1.0f, 1.0f, 1.0f);
        mColor[2] = Color(1.0f, 1.0f, 1.0f, 1.0f);
        mBias[0] = 0;
        mBias[1] = 0;
        mBias[2] = 0;
        mScale[0] = 0;
        mScale[1] = 0;
        mScale[2] = 0;
    }

    int mEnabled;          // +0x00
    int mDebug;            // +0x04
    int mSize;             // +0x08
    int mDarkSteps;        // +0x0C
    int mStrength;         // +0x10
    float mStrengthScale;  // +0x14
    float mBlurWidth;      // +0x18
    float mBlurHeight;     // +0x1C
    float mBlurAngle;      // +0x20
    float mKernel[5];      // +0x24
    Color mColor[3];       // +0x38
    int mBias[3];          // +0x68
    int mScale[3];         // +0x74
};

// Settings of the "Render" debug folder, sizeof 0x424 (0x800B95C4), constructor 0x800B9618.
// Only the members used so far are listed.
class RenderConfig {
public:
    static RenderConfig* instance_;  // 0x8087EFA8

    // Inline; large functions call the weak copies at 0x802F0990 and 0x802F0988. The names are descriptive.
    static RenderConfig* GetInstance() { return instance_; }
    float GetFrameStep() const { return mFrameStep; }
    const BloomParam& GetBloom() const { return mBloom; }             // 0x80453DB4, the name is descriptive
    const ColorMatrixParam& GetUnk324() const { return mColorMatrix; } // 0x80373100

    unsigned char mUnk000[0x54];   // +0x000, unknown
    BloomParam mBloom;             // +0x054
    unsigned char mUnk0D4[0xFC];   // +0x0D4, unknown
    int mUnk1D0;                   // +0x1D0, if set, atn::ModelInstance tests its bounding box
    unsigned char mUnk1D4[0x48];   // +0x1D4, unknown
    float mUnk21C;                 // +0x21C, characters look at something up to this distance (0x80175D98)
    unsigned char mUnk220[0x20];   // +0x220, unknown
    // +0x240 to +0x260 are saved, cleared and restored together (0x80376254).
    int mUnk240;                   // +0x240, enables the effect
    int mUnk244;                   // +0x244
    int mUnk248;                   // +0x248
    float mUnk24C;                 // +0x24C
    float mUnk250;                 // +0x250
    int mUnk254;                   // +0x254
    int mUnk258;                   // +0x258
    float mUnk25C;                 // +0x25C
    float mUnk260;                 // +0x260
    unsigned char mUnk264[0xC0];   // +0x264, unknown
    ColorMatrixParam mColorMatrix; // +0x324
    unsigned char mUnk374[0x30];   // +0x374, unknown
    float mFrameStep;              // +0x3A4, 1 at normal speed; the name is descriptive
    unsigned char mUnk3A8[0x7C];   // +0x3A8, unknown
};

}  // namespace atn

#endif  // ATN_RENDERCONFIG_H
