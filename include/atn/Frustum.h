#pragma once
#ifndef ATN_FRUSTUM_H
#define ATN_FRUSTUM_H

#include <float.h>
#include <math.h>

#include "atn/AABB.h"
#include "atn/Matrix3x4.h"
#include "atn/Vector3.h"

namespace atn {

struct ColliSegment;

// Names from LastWorld_tools.rso: atn::Plane2, atn::Frustum. The member names are descriptive.

// sizeof 0x10.
class Plane2 {
public:
    Plane2() {}
    Plane2(const Vector3& normal, float distance) {  // inlined in 0x800C1A1C
        SetNormal(normal);
        mDistance = distance;
    }
    Plane2(const Vector3& normal, const Vector3& point) {
        float d = -(point.x * normal.x + point.y * normal.y + point.z * normal.z);
        mNormal.Set(normal.x, normal.y, normal.z);
        mDistance = d;
    }

    // Read by the reflection in 0x800C2C20; the names are descriptive.
    const Vector3& GetNormal() const { return mNormal; }
    float GetDistance() const { return mDistance; }
    void SetNormal(const Vector3& normal) { mNormal = normal; }  // the name is descriptive

    // Plane through three points. Inlined in 0x8004F5B8, the name is descriptive.
    void Set(const Vector3& point0, const Vector3& point1, const Vector3& point2) {
        Vector3 edge1 = point1 - point0;
        Vector3 edge2 = point2 - point0;
        Vector3 normal = edge1.fn_8013C394(edge2);
        mNormal = normal.GetNormalize();
        mDistance = -mNormal.fn_801A03E8(point0);
    }

    // Distance of the point from the plane, negative behind it. The name is descriptive.
    float GetSide(const Vector3& point) const {
        return mNormal.x * point.x + mNormal.y * point.y + mNormal.z * point.z + mDistance;
    }

    // Where the line crosses the plane, infinite if it is parallel. Inlined in 0x80054038; the name is descriptive.
    Vector3 GetIntersection(const Vector3& start, const Vector3& end) const {
        Vector3 normal(mNormal.x, mNormal.y, mNormal.z);
        float startSide = normal.fn_801A03E8(start);
        float endSide = normal.fn_801A03E8(end);
        float distance = startSide - endSide;
        if (fabsf(distance) < FLT_EPSILON) {
            unsigned int infinity = 0x7F800000;
            return Vector3(*(float*)&infinity, *(float*)&infinity, *(float*)&infinity);
        }
        float scale = 1.0f / distance;
        float side = GetSide(start);
        float rate = side * scale;
        Vector3 move = end - start;
        return move * rate + start;
    }

    Vector3 mNormal;  // +0x00
    float mDistance;  // +0x0C, -(normal . point) (0x8004F87C)
};

// View volume of a camera, sizeof 0xF4. Filled by 0x8004F50C (perspective: matrix, angle, aspect, near, far) and
// 0x8004F5B8 (matrix, orthographic flag, six distances).
class Frustum {
public:
    // Perspective from the full angle in y direction.
    void fn_8004F50C(const Matrix3x4& matrix, float angle, float aspect, float near, float far);  // 0x8004F50C
    // The four distances belong to the near plane; farScale is the size of the far plane in relation to it.
    void fn_8004F5B8(const Matrix3x4& matrix, int isOrtho, float top, float bottom, float left, float right, float near,
                     float far, float farScale);  // 0x8004F5B8
    // Is the shape at least partly inside. The third returns 2 if all of the box is inside and 1 for a part.
    int fn_8004FF58(const Sphere& sphere) const;  // 0x8004FF58
    int fn_800500FC(const AABB& box) const;       // 0x800500FC
    int fn_800502A8(const AABB& box) const;       // 0x800502A8
    // 0x80050420: cuts the line at the planes, false if nothing is left of it.
    bool fn_80050420(const ColliSegment& line, ColliSegment* result) const;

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
