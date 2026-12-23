#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMONO_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMONO_H

#include "atn/DrawHelper/ComDrawTexture.h"

namespace atn {

// The same in shades of gray, sizeof 0x14.
class DrawHelper::ComDrawTextureMono : public ComDrawTexture {
public:
    virtual void Render(RenderManager* pParam);  // 0x80066098
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMONO_H
