#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawTextureMask : public IRender {
public:
    // The destructor at 0x800602A8 is the implicit one: 0x804ABA2C does not call it.
    virtual void Render(RenderManager* pParam);  // 0x80065B34

    // The names are descriptive, seen in 0x804ABA2C.
    int mCount;          // +0x04
    TextureVertex* mVertices;// +0x08
    GXTexObj* mTexture;  // +0x0C
    GXTexObj* mMask;     // +0x10
    bool mUnk14;         // +0x14
    int mUnk18;          // +0x18
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H
