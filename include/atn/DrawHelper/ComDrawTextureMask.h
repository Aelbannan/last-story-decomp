#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawTextureMask : public IRender {
public:
    virtual ~ComDrawTextureMask();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H
