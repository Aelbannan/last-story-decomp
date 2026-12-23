#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMASKMONO_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMASKMONO_H

#include "atn/DrawHelper/ComDrawTextureMask.h"

namespace atn {

// The same in shades of gray without a blend mode, sizeof 0x1C.
class DrawHelper::ComDrawTextureMaskMono : public ComDrawTextureMask {
public:
    virtual void Render(RenderManager* pParam);  // 0x80066A74
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMASKMONO_H
