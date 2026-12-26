#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWCOLLIOBJECT_H
#define ATN_DRAWHELPER_COMDRAWCOLLIOBJECT_H

#include "atn/DrawHelper/DrawCommand.h"

namespace atn {

// Collision shapes, sizeof 0x18. The member names are descriptive.
class DrawHelper::ComDrawColliObject : public DrawCommand {
public:
    virtual void Render(RenderManager* pParam);  // 0x80067EB8

    int mUnk08;    // +0x08: not used by Render
    int mField0C;  // +0x0C
    int mField10;  // +0x10
    ColliObject* mObject;  // +0x14
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWCOLLIOBJECT_H
