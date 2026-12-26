#pragma once
#ifndef ATN_DRAWHELPER_COMDRAWCOLLITREE_H
#define ATN_DRAWHELPER_COMDRAWCOLLITREE_H

#include "atn/DrawHelper/DrawCommand.h"

namespace atn {

// Collision mesh, sizeof 0x18. The member names are descriptive.
class DrawHelper::ComDrawColliTree : public DrawCommand {
public:
    virtual void Render(RenderManager* pParam);  // 0x80067FFC

    int mUnk08;    // +0x08: not used by Render
    int mField0C;  // +0x0C
    int mField10;  // +0x10
    ColliTree* mTree;  // +0x14
};

}  // namespace atn

#endif  // ATN_DRAWHELPER_COMDRAWCOLLITREE_H
