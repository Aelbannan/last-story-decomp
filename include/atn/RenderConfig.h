#pragma once
#ifndef ATN_RENDERCONFIG_H
#define ATN_RENDERCONFIG_H

namespace atn {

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
    unsigned char mUnk1D4[0x6C];   // +0x1D4, unknown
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
    float mUnk324[20];             // +0x324, color matrix parameters (0x50 bytes, see Event::ColorMatrixParam)
    unsigned char mUnk374[0x30];   // +0x374, unknown
    float mFrameStep;              // +0x3A4, 1 at normal speed; the name is descriptive
    unsigned char mUnk3A8[0x7C];   // +0x3A8, unknown
};

}  // namespace atn

#endif  // ATN_RENDERCONFIG_H
