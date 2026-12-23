#pragma once
#ifndef ATN_AABB_H
#define ATN_AABB_H

#include "atn/Matrix3x4.h"
#include "atn/Sphere.h"
#include "atn/Vector3.h"

#include <revolution/MTX.h>

// Not declared in revolution/MTX.h.
extern "C" void PSMTXMultVecArray(const Mtx matrix, const Vec* src, Vec* dst, u32 count);  // 0x805F9420

namespace atn {

// Component by component, inlined in 0x8008F5F8 with paired singles. The names are descriptive.
inline void Maximize(Vector3& max, const Vector3& v) {
    max.x = v.x - max.x >= 0.0f ? v.x : max.x;
    max.y = v.y - max.y >= 0.0f ? v.y : max.y;
    max.z = v.z - max.z >= 0.0f ? v.z : max.z;
}

inline void Minimize(Vector3& min, const Vector3& v) {
    min.x = v.x - min.x >= 0.0f ? min.x : v.x;
    min.y = v.y - min.y >= 0.0f ? min.y : v.y;
    min.z = v.z - min.z >= 0.0f ? min.z : v.z;
}

// sizeof 0x18 (AABBTree node 0x80045D7C, union 0x80070C98, volume 0x8006FDD8).
class AABB {
public:
    AABB() {}
    AABB(const Vector3& min, const Vector3& max) : mMin(min), mMax(max) {}  // inlined in 0x8008F5F8
    explicit AABB(const Sphere& sphere) { Set(sphere); }  // inlined in 0x8008FA24

    // Box around a sphere. Inlined in 0x8008D78C, the name is descriptive.
    void Set(const Sphere& sphere) {
        mMin = sphere.mCenter - Vector3(sphere.mRadius, sphere.mRadius, sphere.mRadius);
        mMax = sphere.mCenter + Vector3(sphere.mRadius, sphere.mRadius, sphere.mRadius);
    }

    // Inlined in 0x8008FA24, the name is descriptive.
    void Clear() {
        mMin = Vector3(1e16f, 1e16f, 1e16f);
        mMax = Vector3(-1e16f, -1e16f, -1e16f);
    }

    // Do the two boxes touch. Inlined in 0x800500FC, the name is descriptive.
    bool IsCrossing(const AABB& box) const {
        if (box.mMin.x > mMax.x || mMin.x > box.mMax.x || box.mMin.y > mMax.y || mMin.y > box.mMax.y ||
            box.mMin.z > mMax.z || mMin.z > box.mMax.z) {
            return false;
        }
        return true;
    }

    void fn_8004F45C(const Vector3* points, int num);  // 0x8004F45C: box around the points
    bool fn_800709F4(const Sphere& sphere) const;  // 0x800709F4: whether the sphere touches the box
    AABB fn_80070C98(const AABB& box) const;       // 0x80070C98: box around both
    void fn_8006FE08(unsigned int color) const;    // 0x8006FE08: draws the edges
    AABB fn_8008F5F8(const Matrix3x4& matrix) const;  // weak at 0x8008F5F8: box around the transformed box

    Vector3 mMin;  // +0x00
    Vector3 mMax;  // +0x0C
};

inline AABB AABB::fn_8008F5F8(const Matrix3x4& matrix) const {
    Vector3 corners[8];
    corners[0] = Vector3(mMax.x, mMax.y, mMax.z);
    corners[1] = Vector3(mMin.x, mMax.y, mMax.z);
    corners[2] = Vector3(mMax.x, mMin.y, mMax.z);
    corners[3] = Vector3(mMin.x, mMin.y, mMax.z);
    corners[4] = Vector3(mMax.x, mMax.y, mMin.z);
    corners[5] = Vector3(mMin.x, mMax.y, mMin.z);
    corners[6] = Vector3(mMax.x, mMin.y, mMin.z);
    corners[7] = Vector3(mMin.x, mMin.y, mMin.z);
    PSMTXMultVecArray(matrix.m, (const Vec*)corners, (Vec*)corners, 8);
    Vector3 max = corners[0];
    Vector3 min = corners[0];
    for (int i = 1; i < 8; i++) {
        Maximize(max, corners[i]);
        Minimize(min, corners[i]);
    }
    return AABB(min, max);
}

}  // namespace atn

#endif  // ATN_AABB_H
