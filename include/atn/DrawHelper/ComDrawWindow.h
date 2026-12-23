#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWWINDOW_H
#define ATN_DRAWHELPER_COMDRAWWINDOW_H

#include "atn/DrawHelper/DrawCommand.h"

namespace atn {

// Frame of a window, first the four corners, then the four sides, sizeof 0x38. The member names are descriptive.
class DrawHelper::ComDrawWindow : public DrawCommand {
public:
    virtual void Render(RenderManager* pParam);  // 0x800685E4

    TextureVertex* mVertices[8];  // +0x08
    GXTexObj* mCornerTexture;     // +0x28
    GXTexObj* mSideTexture;       // +0x2C
    bool mZWrite;                 // +0x30
    int mBlendMode;               // +0x34
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWWINDOW_H
