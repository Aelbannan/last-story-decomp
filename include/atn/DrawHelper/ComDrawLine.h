#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWLINE_H
#define ATN_DRAWHELPER_COMDRAWLINE_H

#include "atn/DrawHelper/DrawCommand.h"

namespace atn {

// Vertices without a texture: lines and filled shapes, sizeof 0x1C. The member names are descriptive.
class DrawHelper::ComDrawLine : public DrawCommand {
public:
    virtual void Render(RenderManager* pParam);  // 0x80065060

    LineVertex* mVertices;   // +0x08
    GXPrimitive mPrimitive;  // +0x0C
    int mNumPrimitives;      // +0x10
    int mNumVertices;        // +0x14
    bool mZWrite;            // +0x18
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWLINE_H
