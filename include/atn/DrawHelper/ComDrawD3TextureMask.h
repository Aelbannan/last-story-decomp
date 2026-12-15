#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWD3TEXTUREMASK_H
#define ATN_DRAWHELPER_COMDRAWD3TEXTUREMASK_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawD3TextureMask : public IRender {
public:
    virtual ~ComDrawD3TextureMask();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWD3TEXTUREMASK_H
