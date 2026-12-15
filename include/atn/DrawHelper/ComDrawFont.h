#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWFONT_H
#define ATN_DRAWHELPER_COMDRAWFONT_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawFont : public IRender {
public:
    virtual ~ComDrawFont();
    virtual void Render(RenderParam* pParam);
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWFONT_H
