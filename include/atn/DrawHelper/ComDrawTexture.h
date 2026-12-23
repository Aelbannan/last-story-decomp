#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTURE_H
#define ATN_DRAWHELPER_COMDRAWTEXTURE_H

#include "atn/DrawHelper/DrawCommand.h"

namespace atn {

// Textured rectangle, sizeof 0x14. The member names are descriptive.
class DrawHelper::ComDrawTexture : public DrawCommand {
public:
    virtual void Render(RenderManager* pParam);  // 0x8006533C

    Vertex* mVertices;    // +0x08: four
    GXTexObj* mTexture;   // +0x0C
    bool mBlend;          // +0x10
    bool mZWrite;         // +0x11
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTURE_H
