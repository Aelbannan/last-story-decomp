#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWLINE_H
#define ATN_DRAWHELPER_COMDRAWLINE_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawLine : public IRender {
public:
    virtual ~ComDrawLine();
    virtual void Render(RenderManager* pParam);
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWLINE_H
