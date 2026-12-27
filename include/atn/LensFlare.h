#pragma once
#ifndef ATN_LENSFLARE_H
#define ATN_LENSFLARE_H

#include "atn/Color.h"
#include "atn/IRender.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SimpleArray.h"
#include "atn/Texture.h"
#include "atn/Vector3.h"

namespace atn {

// Constructor 0x80077160.
class LensFlare : public IRender {
public:
    // Element of mUnk18, sizeof 0x1C, constructor 0x80077418.
    struct Unk18 {
        Unk18() {}

        int mType;        // +0x00, "Type"
        float mSize;      // +0x04, "Size"
        float mPosition;  // +0x08, "Position"
        Color mColor;     // +0x0C, "Color"
    };

    LensFlare(int type, int count, const Vector3& position, float radius);  // 0x80077160
    virtual ~LensFlare();                                                   // slot 0, 0x8007741C
    virtual void Render(RenderManager* render);                             // slot 2, 0x80077548
    virtual int VFunc03(const Matrix3x4* matrix, const Vector3* position, const Frustum* frustum, AABB* box);
    virtual void VFunc04(RenderManager* render);

    int CheckChildren();  // 0x800774D4
    void DebugDraw();     // 0x80077534

private:
    static void fn_8007786C(const Vector3& center, const Vector3& axisU, const Vector3& axisV, const Color& color);
    void fn_80078938(float rate);

public:
    int mUnk04;                 // +0x04
    Vector3 mPosition;          // +0x08
    float mRadius;              // +0x14
    SimpleArray<Unk18> mUnk18;  // +0x18
    Texture mChild20[6];        // +0x20
    MindowsScopePtr mMindows;   // +0x140
};

}  // namespace atn

#endif  // ATN_LENSFLARE_H
