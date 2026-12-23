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

// Smaller and larger components of v and of a box so far. Inline asm: the seven copies in 0x8008F5F8 use these fixed
// registers. The name is descriptive.
inline void MinMax(register Vector3* outMin, register Vector3* outMax,
                   register const Vector3* src, register const Vector3* min,
                   register const Vector3* max) {
    asm {
        psq_lu f0, 0(src), 0, 0
        lfs f1, 8(src)
        psq_lu f2, 0(min), 0, 0
        lfs f3, 8(min)
        psq_lu f4, 0(max), 0, 0
        lfs f5, 8(max)
        ps_sub f6, f0, f2
        fsub f7, f1, f3
        ps_sub f8, f0, f4
        fsub f9, f1, f5
        ps_sel f6, f6, f2, f0
        fsel f7, f7, f3, f1
        ps_sel f8, f8, f0, f4
        fsel f9, f9, f1, f5
        psq_stu f6, 0(outMin), 0, 0
        stfs f7, 8(outMin)
        psq_stu f8, 0(outMax), 0, 0
        stfs f9, 8(outMax)
    }
}

// sizeof 0x18 (AABBTree node 0x80045D7C, union 0x80070C98, volume 0x8006FDD8).
class AABB {
public:
    AABB() {}
    AABB(const Vector3& min, const Vector3& max) : mMin(min), mMax(max) {}  // inlined in 0x8008F5F8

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
    MinMax(&min, &max, &corners[1], &min, &max);
    MinMax(&min, &max, &corners[2], &min, &max);
    MinMax(&min, &max, &corners[3], &min, &max);
    MinMax(&min, &max, &corners[4], &min, &max);
    MinMax(&min, &max, &corners[5], &min, &max);
    MinMax(&min, &max, &corners[6], &min, &max);
    MinMax(&min, &max, &corners[7], &min, &max);
    return AABB(min, max);
}

}  // namespace atn

#endif  // ATN_AABB_H
