#pragma once
#ifndef ATN_LAYERREFLECT_H
#define ATN_LAYERREFLECT_H

#include "atn/Texture.h"
#include "atn/Layer3D.h"

namespace atn {

// Layer "Reflect", sizeof 0x8C (allocation in 0x800BC874). Primary vtable 0x80779160.
class LayerReflect : public Layer3D {
public:
    LayerReflect();             // 0x800B68BC
    virtual ~LayerReflect();    // slot 0 0x800B6B90
    virtual void vfunc5();      // slot 5 0x800B6994
    virtual void vfunc6();      // slot 6 0x800B6A00

    Texture& GetTexture() { return mTexture; }  // inlined in 0x8049D974, name descriptive

private:
    // +0x5C, "ReflectionTexture", half the size of the frame buffer. The texture class (constructor 0x800D5738,
    // GXTexObj at its start) has no known name; FadeCapture.h has it under a placeholder name.
    Texture mTexture;
};

}  // namespace atn

#endif  // ATN_LAYERREFLECT_H
