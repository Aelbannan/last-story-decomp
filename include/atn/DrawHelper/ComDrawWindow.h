#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWWINDOW_H
#define ATN_DRAWHELPER_COMDRAWWINDOW_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawWindow : public IRender {
public:
    virtual ~ComDrawWindow();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWWINDOW_H
