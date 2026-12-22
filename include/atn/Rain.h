#pragma once
#ifndef ATN_RAIN_H
#define ATN_RAIN_H

#include "atn/AABB.h"
#include "atn/IRender.h"
#include "atn/SimpleVector.h"

namespace atn {

// Constructor 0x800B1B28.
class Rain : public IRender {
public:
    // Element of mUnk08, sizeof 0x18, constructor 0x800B23C4 (empty).
    struct Unk08 {
        Unk08() {}

        float mUnk00[6];  // +0x00
    };

    virtual ~Rain();                             // slot 0, 0x800B1BAC
    virtual int VFunc01();
    virtual void Render(RenderManager* render);  // slot 2, 0x800B1C30
    virtual int VFunc03(const Matrix3x4* matrix, const Vector3* position, const RenderFrustum* frustum,
                        AABB* box);               // slot 3, 0x800B2E18
    virtual void VFunc04(RenderManager* render);  // slot 4, 0x800B2E28
    void DebugDraw();                             // 0x800B1C1C

private:
    char mUnk04[0x4];            // +0x04
    SimpleVector<Unk08> mUnk08;  // +0x08
    char mUnk14[0x1C];           // +0x14
    AABB mBox;                   // +0x30, tested against the frustum
};

}  // namespace atn

#endif  // ATN_RAIN_H
