#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWCOLLIOBJECT_H
#define ATN_DRAWHELPER_COMDRAWCOLLIOBJECT_H

#include "atn/DrawHelper.h"
#include "atn/IRender.h"

namespace atn {

class DrawHelper::ComDrawColliObject : public IRender {
public:
    virtual ~ComDrawColliObject();
    virtual void Render(RenderManager* pParam);
    unsigned char pad0[8];  // +0x04
    int mField0C;              // +0x0C
    int mField10;              // +0x10
    int mField14;              // +0x14
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWCOLLIOBJECT_H
