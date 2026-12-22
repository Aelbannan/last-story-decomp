#pragma once
#ifndef ATN_IRENDER_H
#define ATN_IRENDER_H

#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"

namespace atn {

class Scene;

// Argument of IRender::Render / VFunc04, sizeof 0x54968 (allocated at 0x800BC798).
// This is the atn::RenderManager singleton: atn::Layer passes the pointer at 0x8087EFB4
// (0x800B326C). It keeps the name RenderParam because symbols.txt mangles that name.
// Only the members that are used so far are listed; the class continues past +0x300.
struct RenderParam {
    unsigned char mUnk000[0x10C];  // +0x000: unknown
    Vector3 mUnk10C;               // +0x10C
    Vector3 mUnk118;               // +0x118: mUnk118 - mUnk10C is the view direction (0x801829B4)
    unsigned char mUnk124[0x38];   // +0x124: unknown
    Matrix3x4 mPosMtx;             // +0x15C: passed to GXLoadPosMtxImm
    unsigned char mUnk18C[0x78];   // +0x18C: unknown
    unsigned char mUnk204[0xF4];   // +0x204: starts with the frustum tested by 0x8004FF58
    int mKind;                     // +0x2F8: index of the layer being drawn
    Scene* mScene;                 // +0x2FC: scene used when the model has none
};

class IRender {
public:
    virtual ~IRender() {}
    virtual int VFunc01() { return 2; }
    virtual void Render(RenderParam* pParam);
    virtual int VFunc03() { return 1; }
    virtual void VFunc04(RenderParam* pParam) {}
    virtual void VFunc05() {}
};

}  // namespace atn

#endif  // ATN_IRENDER_H
