#pragma once
#ifndef ATN_IRENDER_H
#define ATN_IRENDER_H

#include "atn/RenderManager.h"

namespace atn {

class AABB;
class Frustum;

class IRender {
public:
    virtual ~IRender() {}
    virtual int VFunc01() { return 2; }
    virtual void Render(RenderManager* pParam) = 0;
    // Visibility test (RenderManager 0x800B8000 and ModelBase 0x8008FA24): the second argument is a position, the
    // third the frustum tested by 0x8004FF58, the last an optional output box. The first type is inferred.
    virtual int VFunc03(const Matrix3x4* matrix, const Vector3* position, const Frustum* frustum, AABB* box) {
        return 1;
    }
    virtual void VFunc04(RenderManager* pParam) {}
    virtual void VFunc05() {}
};

}  // namespace atn

#endif  // ATN_IRENDER_H
