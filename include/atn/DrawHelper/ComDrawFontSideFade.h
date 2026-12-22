#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWFONTSIDEFADE_H
#define ATN_DRAWHELPER_COMDRAWFONTSIDEFADE_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawFontSideFade : public IRender {
public:
    virtual ~ComDrawFontSideFade();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWFONTSIDEFADE_H
