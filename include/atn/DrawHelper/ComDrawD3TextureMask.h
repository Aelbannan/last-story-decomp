#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWD3TEXTUREMASK_H
#define ATN_DRAWHELPER_COMDRAWD3TEXTUREMASK_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawD3TextureMask : public IRender {
public:
    virtual ~ComDrawD3TextureMask();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWD3TEXTUREMASK_H
