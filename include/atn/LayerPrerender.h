#pragma once
#ifndef ATN_LAYERPRERENDER_H
#define ATN_LAYERPRERENDER_H

#include "atn/IRenderLayer.h"

namespace atn {

// Layer "Prerender", sizeof 0x14 (allocation in 0x800BC874). Primary vtable 0x80779010.
class LayerPrerender : public IRenderLayer {
public:
    LayerPrerender() : IRenderLayer("Prerender", -1, -1) {}
    virtual ~LayerPrerender() {}              // slot 0 0x800B38B8
    virtual void vfunc2(RenderNode* list) {}  // slot 2 0x800B3874
    virtual void vfunc3(RenderNode* list);    // slot 3 0x800B35F8
    virtual void vfunc5();                    // slot 5 0x800B3654
    virtual void vfunc6();                    // slot 6 0x800B3658
};

}  // namespace atn

#endif  // ATN_LAYERPRERENDER_H
