#pragma once
#ifndef ATN_FRUSTUM_H
#define ATN_FRUSTUM_H

#include "atn/AABB.h"
#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"

namespace atn {

// Names from LastWorld_tools.rso: atn::Plane2, atn::Frustum. The member names are descriptive.

// sizeof 0x10.
class Plane2 {
public:
    Vector3 mNormal;  // +0x00
    float mDistance;  // +0x0C, -(normal . point) (0x8004F87C)
};

// View volume of a camera, sizeof 0xF4. Filled by 0x8004F50C (perspective: matrix, angle, aspect, near, far) and
// 0x8004F5B8 (matrix, orthographic flag, six distances).
class Frustum {
public:
    Matrix3x4 mMtx;          // +0x00, view matrix
    int mOrtho;              // +0x30, 0 = perspective
    float mNear;             // +0x34, stored negated
    float mFar;              // +0x38, stored negated
    Plane2 mViewPlanes[4];   // +0x3C, side planes in view space (0x8004F738, 0x8004F7DC)
    AABB mBounds;            // +0x7C, box around the eight corners in world space (0x8004FAD8)
    Plane2 mWorldPlanes[6];  // +0x94, planes in world space
};

}  // namespace atn

#endif  // ATN_FRUSTUM_H
