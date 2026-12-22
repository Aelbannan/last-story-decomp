#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREADD_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREADD_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawTextureAdd : public IRender {
public:
    virtual ~ComDrawTextureAdd();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREADD_H
