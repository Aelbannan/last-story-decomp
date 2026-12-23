#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWD3TEXTUREMASK_H
#define ATN_DRAWHELPER_COMDRAWD3TEXTUREMASK_H

#include "atn/DrawHelper/DrawCommand.h"

namespace atn {

// Textured shape in 3D, a second texture is its alpha, sizeof 0x24. The member names are descriptive.
class DrawHelper::ComDrawD3TextureMask : public DrawCommand {
public:
    virtual void Render(RenderManager* pParam);  // 0x80068164

    Vertex* mVertices;       // +0x08
    GXPrimitive mPrimitive;  // +0x0C
    int mNumPrimitives;      // +0x10
    int mNumVertices;        // +0x14
    Texture* mTexture;       // +0x18: can be null
    Texture* mMask;          // +0x1C
    int mZTest;              // +0x20
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWD3TEXTUREMASK_H
