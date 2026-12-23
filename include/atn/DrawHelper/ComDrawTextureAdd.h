#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREADD_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREADD_H

#include "atn/DrawHelper/DrawCommand.h"

namespace atn {

// The same with a blend mode, sizeof 0x18. The member names are descriptive.
class DrawHelper::ComDrawTextureAdd : public DrawCommand {
public:
    virtual void Render(RenderManager* pParam);  // 0x800656C8

    Vertex* mVertices;    // +0x08: four
    GXTexObj* mTexture;   // +0x0C
    bool mBlend;          // +0x10
    bool mZWrite;         // +0x11
    int mBlendMode;       // +0x14
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREADD_H
