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

    // Inlined in 0x80073A6C, 0x800742C8 and 0x800748D8; the names are descriptive.
    GXTexObj* GetShadowTexture() { return &mUnk460; }
    GXTexObj* GetDepthTexture() { return &mUnk480; }
    const Matrix3x4& GetRampMatrix() const { return mUnk4A0; }
    const Matrix3x4& GetDepthMatrix() const { return mUnk4D0; }

private:
    AABB mBounds;  // +0x5C, volume that is rendered (0x800B808C)
    Camera mUnk074;               // +0x074, copy of the camera of the RenderManager
    Camera mUnk268;               // +0x268, computed by 0x800B7090 and copied to +0x318 of the RenderManager
    unsigned char* mUnk45C;       // +0x45C, texture memory (0x800B89D4)
    GXTexObj mUnk460;             // +0x460 (0x800B89E8)
    GXTexObj mUnk480;             // +0x480 (0x80073A6C)
    Matrix3x4 mUnk4A0;            // +0x4A0: texture matrix for the depth ramp of the RenderManager
    Matrix3x4 mUnk4D0;            // +0x4D0: texture matrix for mUnk480
};

}  // namespace atn

#endif  // ATN_LAYERSHADOW_H
