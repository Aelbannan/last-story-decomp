#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWFONT_H
#define ATN_DRAWHELPER_COMDRAWFONT_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawFont : public IRender {
public:
    virtual ~ComDrawFont();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWFONT_H
