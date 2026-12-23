#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H

#include "atn/DrawHelper/DrawCommand.h"

namespace atn {

// Textured rectangle, a second texture is its alpha, sizeof 0x1C. The member names are descriptive.
class DrawHelper::ComDrawTextureMask : public DrawCommand {
public:
    virtual void Render(RenderManager* pParam);  // 0x80065B34

    TextureVertex* mVertices;  // +0x08: four
    GXTexObj* mTexture;        // +0x0C
    GXTexObj* mMask;           // +0x10
    bool mZWrite;              // +0x14
    int mBlendMode;            // +0x18
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H
