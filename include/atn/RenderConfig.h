#pragma once
#ifndef ATN_RENDERCONFIG_H
#define ATN_RENDERCONFIG_H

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

// Settings of the "Render" debug folder, sizeof 0x424 (0x800B95C4), constructor 0x800B9618.
// Only the members used so far are listed.
class RenderConfig {
public:
    static RenderConfig* instance_;  // 0x8087EFA8

    // Inline; large functions call the weak copies at 0x802F0990 and 0x802F0988. The names are descriptive.
    static RenderConfig* GetInstance() { return instance_; }
    float GetFrameStep() const { return mFrameStep; }

    unsigned char mUnk000[0x1D0];  // +0x000, unknown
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
    ColorMatrixParam mColorMatrix;  // +0x324
    unsigned char mUnk374[0x30];   // +0x374, unknown
    float mFrameStep;              // +0x3A4, 1 at normal speed; the name is descriptive
    unsigned char mUnk3A8[0x7C];   // +0x3A8, unknown
};

}  // namespace atn

#endif  // ATN_RENDERCONFIG_H
