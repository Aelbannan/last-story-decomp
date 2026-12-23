#pragma once
#ifndef ATN_LAYER3D_H
#define ATN_LAYER3D_H

#include "atn/IRenderLayer.h"
#include "atn/static_vector.h"

namespace atn {

// Layers "3D Outline", "3D Object", "3D Alpha", "Effect" and "3D Debug", sizeof 0x5C (allocations in 0x800BC874).
// Primary vtable 0x8077906C.
class Layer3D : public IRenderLayer {
public:
    Layer3D(const char* name, int arg2, int arg3, int arg4)
        : IRenderLayer(name, arg2, arg3), mUnk14(arg4) {}
    virtual ~Layer3D() {}                     // slot 0 0x800B3878
    virtual void vfunc2(RenderNode* list) {}  // slot 2 0x800B3870
    virtual void vfunc3(RenderNode* list);    // slot 3 0x800B326C
    virtual void vfunc4(RenderNode* list);    // slot 4 0x800B3328
    virtual void vfunc5();                    // slot 5 0x800B33A8
    virtual void vfunc6();                    // slot 6 0x800B3454

protected:
    int mUnk14;                                // +0x14, bit 0 goes to RenderManager::mUnk954 (0x800B3430)
    static_vector<RenderNode*, 16> mDeferred;  // +0x18, entries of depth -1e7 or less: drawn by slot 4
};

}  // namespace atn

#endif  // ATN_LAYER3D_H
