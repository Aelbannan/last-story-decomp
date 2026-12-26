#pragma once
#ifndef ATN_POSTFXRAIN_H
#define ATN_POSTFXRAIN_H

#include "atn/IPostFx.h"
#include "atn/RenderConfig.h"
#include "atn/SimpleArray.h"
#include "atn/Texture.h"
#include "atn/Vector2.h"

namespace atn {

// Drops of rain on the lens and shimmering air, sizeof 0xE8.
class PostFxRain : public IPostFx {
public:
    // Drop on the lens, sizeof 0x1C. Its constructor is 0x800B0A44.
    struct Drop {
        Vector2 mPosition;  // +0x00: in pixels
        Vector2 mSize;      // +0x08
        float mAlpha;       // +0x10
        float mTime;        // +0x14
        int mState;         // +0x18: 0 is free, 1 stays where it is, 2 runs down
    };

    PostFxRain();                                // 0x800B089C
    virtual void Render(RenderManager* render);  // 0x800B105C

    bool fn_800B0A48() const;  // 0x800B0A48: is one of the two effects enabled
    void fn_800B0A70();        // 0x800B0A70: draws the drops
    void fn_800B0CD4();        // 0x800B0CD4: draws the shimmering air
    void fn_800B1554();        // 0x800B1554: removes the drops and switches both effects off
    void fn_800B1598();        // 0x800B1598: moves the drops, called every frame

private:
    RenderConfig::Rain mRain;                 // +0x04: approaches mRainSettings
    const RenderConfig::Rain* mRainSettings;  // +0x14: of the scene or of RenderConfig
    RenderConfig::Haze mHaze;                 // +0x18
    const RenderConfig::Haze* mHazeSettings;  // +0x54
    Vector2 mScroll;                          // +0x58
    GXTexObj mWarpTexture;                    // +0x60: directions in which the picture is moved
    SimpleArray<Drop> mDrops;                 // +0x80
    Texture mDropWarp;                        // +0x88: name from the file name
    Texture mHeatWaves;                       // +0xB8: name from the file name
};

}  // namespace atn

#endif  // ATN_POSTFXRAIN_H
