#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWFONTSIDEFADE_H
#define ATN_DRAWHELPER_COMDRAWFONTSIDEFADE_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawFontSideFade : public IRender {
public:
    virtual ~ComDrawFontSideFade();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWFONTSIDEFADE_H
