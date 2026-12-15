#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTUREMASKMONO_H
#define ATN_DRAWHELPER_COMDRAWTEXTUREMASKMONO_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawTextureMaskMono : public IRender {
public:
    virtual ~ComDrawTextureMaskMono();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTUREMASKMONO_H
