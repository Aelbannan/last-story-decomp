#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMONO_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMONO_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawTextureMono : public IRender {
public:
    virtual ~ComDrawTextureMono();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMONO_H
