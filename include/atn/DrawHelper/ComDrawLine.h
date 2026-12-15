#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWLINE_H
#define ATN_DRAWHELPER_COMDRAWLINE_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawLine : public IRender {
public:
    virtual ~ComDrawLine();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWLINE_H
