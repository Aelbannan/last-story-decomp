#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTURE_H
#define ATN_DRAWHELPER_COMDRAWTEXTURE_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawTexture : public IRender {
public:
    virtual ~ComDrawTexture();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTURE_H
