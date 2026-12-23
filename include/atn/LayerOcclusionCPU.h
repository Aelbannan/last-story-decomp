#pragma once
#ifndef ATN_LAYEROCCLUSIONCPU_H
#define ATN_LAYEROCCLUSIONCPU_H

#include "atn/IRenderLayer.h"

namespace atn {

// Layer "OcclusionCPU", sizeof 0x30 (allocation in 0x800BC874). Primary vtable 0x807790B0.
class LayerOcclusionCPU : public IRenderLayer {
public:
    LayerOcclusionCPU();                    // 0x800B3A94
    virtual ~LayerOcclusionCPU();           // slot 0 0x800B3C3C
    virtual void vfunc2(RenderNode* list);  // slot 2 0x800B3F40, resets every level when the list is empty
    virtual void vfunc3(RenderNode* list);  // slot 3 0x800B3CC8
    virtual void vfunc5();                  // slot 5 0x800B4054
    virtual void vfunc6();                  // slot 6 0x800B4134

    int fn_800B5994(const AABB& box) const;           // 0x800B5994: is the box hidden
    float fn_800B6218(const Vector3& position) const;  // 0x800B6218

private:
    float* mDepth[5];  // +0x14, square depth maps with sides 32, 16, 8, 4 and 2, filled with 1.0f
    int mUnk28;        // +0x28, not touched by the constructor
    int mUnk2C;        // +0x2C, set to 1 when slot 3 found an occluder, cleared by slot 5
};

}  // namespace atn

#endif  // ATN_LAYEROCCLUSIONCPU_H
