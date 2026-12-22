#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMONO_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMONO_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawTextureMono : public IRender {
public:
    virtual ~ComDrawTextureMono();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMONO_H
