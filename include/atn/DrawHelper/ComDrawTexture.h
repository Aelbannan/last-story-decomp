#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWTEXTURE_H
#define ATN_DRAWHELPER_COMDRAWTEXTURE_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawTexture : public IRender {
public:
    virtual ~ComDrawTexture();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWTEXTURE_H
