#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawTextureMask : public IRender {
public:
    virtual ~ComDrawTextureMask();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMASK_H
