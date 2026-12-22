#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMASKMONO_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMASKMONO_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawTextureMaskMono : public IRender {
public:
    virtual ~ComDrawTextureMaskMono();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMASKMONO_H
