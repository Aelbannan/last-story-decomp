#pragma once
#ifndef ATN_RENDERMANAGER_H
#define ATN_RENDERMANAGER_H

#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"

namespace atn {

class IRender;
class Scene;

// Sizeof 0x54968 (allocated at 0x800BC798). Also the argument of IRender::Render and VFunc04.
// Only the members used so far are listed.
class RenderManager {
public:
    // Queues an object for the given layer; the float is its sort depth.
    void AddRender(IRender* render, int layer, float depth);  // 0x800BDB58
    Vector3 GetScreenPosition(const Vector3& position) const;  // 0x800BFAC8

    static RenderManager* instance_;  // 0x8087EFB4

    unsigned char mUnk000[0x10C];  // +0x000: unknown
    Vector3 mUnk10C;               // +0x10C, camera position
    Vector3 mUnk118;               // +0x118: mUnk118 - mUnk10C is the view direction (0x801829B4)
    unsigned char mUnk124[0x38];   // +0x124: unknown
    Matrix3x4 mPosMtx;             // +0x15C: passed to GXLoadPosMtxImm
    unsigned char mUnk18C[0x78];   // +0x18C: unknown
    unsigned char mUnk204[0xF4];   // +0x204: starts with the frustum tested by 0x8004FF58
    int mKind;                     // +0x2F8: index of the layer being drawn
    Scene* mScene;                 // +0x2FC: scene used when the model has none
    unsigned char mUnk300[0x654];  // +0x300: unknown
    int mUnk954;                   // +0x954: cleared after the 3D and the depth layer
};

}  // namespace atn

#endif  // ATN_RENDERMANAGER_H
