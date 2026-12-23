#pragma once
#ifndef ATN_LAYERSHADOW_H
#define ATN_LAYERSHADOW_H

#include "atn/AABB.h"
#include "atn/Camera.h"
#include "atn/Layer3D.h"

namespace atn {

// Layer "Shadow", sizeof 0x500 (allocation in 0x800BC874). Primary vtable 0x807791A0.
class LayerShadow : public Layer3D {
public:
    LayerShadow();                          // 0x800B6BEC
    virtual ~LayerShadow();                 // slot 0 0x800B955C
    virtual void vfunc2(RenderNode* list);  // slot 2 0x800B79E4
    virtual void vfunc5();                  // slot 5 0x800B8964
    virtual void vfunc6();                  // slot 6 0x800B8F40

private:
    AABB mBounds;  // +0x5C, volume that is rendered (0x800B808C)
    Camera mUnk074;               // +0x074, copy of the camera of the RenderManager
    Camera mUnk268;               // +0x268, computed by 0x800B7090 and copied to +0x318 of the RenderManager
    unsigned char* mUnk45C;       // +0x45C, texture memory (0x800B89D4)
    unsigned char mUnk460[0xA0];  // +0x460: starts with a GXTexObj (0x800B89E8)
};

}  // namespace atn

#endif  // ATN_LAYERSHADOW_H
