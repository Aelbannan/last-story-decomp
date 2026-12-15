#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREADD_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREADD_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawTextureAdd : public IRender {
public:
    virtual ~ComDrawTextureAdd();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREADD_H
