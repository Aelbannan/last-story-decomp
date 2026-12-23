#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWFONTSIDEFADE_H
#define ATN_DRAWHELPER_COMDRAWFONTSIDEFADE_H

#include "atn/DrawHelper/ComDrawFont.h"

namespace atn {

// Text that fades at the left and the right side, sizeof 0x7C. The member names are descriptive.
class DrawHelper::ComDrawFontSideFade : public ComDrawFont {
public:
    virtual void Render(RenderManager* pParam);  // 0x800678BC

    float mLeft;       // +0x70: visible area
    float mAreaWidth;  // +0x74
    float mFade;       // +0x78: part of the width that fades
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWFONTSIDEFADE_H
