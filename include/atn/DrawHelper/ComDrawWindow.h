#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWWINDOW_H
#define ATN_DRAWHELPER_COMDRAWWINDOW_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawWindow : public IRender {
public:
    virtual ~ComDrawWindow();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWWINDOW_H
