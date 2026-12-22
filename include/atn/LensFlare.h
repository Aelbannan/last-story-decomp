#pragma once
#ifndef ATN_LENSFLARE_H
#define ATN_LENSFLARE_H

#include "atn/IRender.h"
#include "atn/MindowsScopePtr.h"
#include "atn/PostFxChild.h"
#include "atn/SimpleArray.h"

namespace atn {

// Constructor 0x80077160.
class LensFlare : public IRender {
public:
    // Element of mUnk18, sizeof 0x1C, constructor 0x80077418.
    struct Unk18 {
        Unk18() {}

        float mUnk00[7];  // +0x00
    };

    virtual ~LensFlare();                                                 // slot 0, 0x8007741C
    virtual int VFunc01();
    virtual void Render(RenderManager* render);
    virtual int VFunc03(const Matrix3x4* matrix, const Vector3* position, const RenderFrustum* frustum, AABB* box);
    virtual void VFunc04(RenderManager* render);

    int CheckChildren();  // 0x800774D4
    void DebugDraw();     // 0x80077534

private:
    char mUnk04[0x14];          // +0x04
    SimpleArray<Unk18> mUnk18;  // +0x18
    PostFxChild mChild20[6];    // +0x20
    MindowsScopePtr mMindows;   // +0x140
};

}  // namespace atn

#endif  // ATN_LENSFLARE_H
