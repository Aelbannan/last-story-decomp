#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWCOLLIOBJECT_H
#define ATN_DRAWHELPER_COMDRAWCOLLIOBJECT_H

#include "atn/IRender.h"

namespace atn {
namespace DrawHelper {

class ComDrawColliObject : public IRender {
public:
    virtual ~ComDrawColliObject();
    virtual void Render(RenderParam* pParam);
    unsigned char pad0[8];  // +0x04
    int mField0C;              // +0x0C
    int mField10;              // +0x10
    int mField14;              // +0x14
};

}  // namespace DrawHelper
}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWCOLLIOBJECT_H
