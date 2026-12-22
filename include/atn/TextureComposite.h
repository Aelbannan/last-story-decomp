#pragma once
#ifndef ATN_TEXTURECOMPOSITE_H
#define ATN_TEXTURECOMPOSITE_H

#include "atn/IRender.h"
#include "std/vector.h"

namespace atn {

class TextureComposite : public IRender {
public:
    virtual ~TextureComposite();  // slot 0, 0x800D71D4
    virtual int VFunc01();
    virtual void Render(RenderManager* render);
    virtual int VFunc03(const Matrix3x4* matrix, const Vector3* position, const RenderFrustum* frustum, AABB* box);
    virtual void VFunc04(RenderManager* render);

    void Setup(int arg2, int arg3);  // 0x800D7254

private:
    int mField04;                 // +0x04
    int mField08;                 // +0x08
    int mField0C;                 // +0x0C
    char mPad10[0x4];             // +0x10
    std::vector<int> mUnk14;      // +0x14, element type unknown
};

}  // namespace atn

#endif  // ATN_TEXTURECOMPOSITE_H
