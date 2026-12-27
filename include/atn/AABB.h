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

// Smaller and larger components of two vectors. Inline asm: the copies of MinMax in the game use fixed registers too.
inline void MinVector(register Vector3* out, register const Vector3* a, register const Vector3* b) {
    asm {
        psq_lu f0, 0(a), 0, 0
        lfs f1, 8(a)
        psq_lu f2, 0(b), 0, 0
        lfs f3, 8(b)
        ps_sub f4, f0, f2
        fsub f5, f1, f3
        ps_sel f6, f4, f2, f0
        fsel f7, f5, f3, f1
        psq_stu f6, 0(out), 0, 0
        stfs f7, 8(out)
    }
}

inline void MaxVector(register Vector3* out, register const Vector3* a, register const Vector3* b) {
    asm {
        psq_lu f0, 0(a), 0, 0
        lfs f1, 8(a)
        psq_lu f2, 0(b), 0, 0
        lfs f3, 8(b)
        ps_sub f4, f0, f2
        fsub f5, f1, f3
        ps_sel f6, f4, f0, f2
        fsel f7, f5, f1, f3
        psq_stu f6, 0(out), 0, 0
        stfs f7, 8(out)
    }
}

// sizeof 0x18 (AABBTree node 0x80045D7C, union 0x80070C98, volume 0x8006FDD8).
class AABB {
public:
    AABB() {}
    AABB(const Vector3& min, const Vector3& max) : mMin(min), mMax(max) {}  // inlined in 0x8008F5F8
    AABB(const AABB& other) { *this = other; }  // inlined in 0x804AA490

    // Do the two boxes touch. Inlined in 0x800500FC, the name is descriptive.
    bool IsCrossing(const AABB& box) const {
        if (box.mMin.x > mMax.x || mMin.x > box.mMax.x || box.mMin.y > mMax.y || mMin.y > box.mMax.y ||
            box.mMin.z > mMax.z || mMin.z > box.mMax.z) {
            return false;
        }
        return true;
    }

    Vector3 GetCenter() const { return (mMax - mMin) * 0.5f + mMin; }  // inlined in 0x80070B60, the name is descriptive

    void fn_8004F45C(const Vector3* points, int num);  // 0x8004F45C: box around the points
    // 0x8006FAB0: does the line cross the box, which may be behind the origin of the line. distance is measured in
    // lengths of the direction.
    bool fn_8006FAB0(float* distance, const Vector3& origin, const Vector3& direction) const;
    float fn_8006FDD8() const;                     // 0x8006FDD8: volume
    void fn_8006FE08(unsigned int color) const;    // 0x8006FE08: draws the edges
    AABB fn_8006FEBC() const;                      // 0x8006FEBC: box in world space to box on the screen
    AABB fn_800704DC() const;                      // 0x800704DC: the same from view space
    bool fn_800709F4(const Sphere& sphere) const;  // 0x800709F4: whether the center of the sphere is in the box
    bool fn_80070A70(const AABB& box) const;       // 0x80070A70: whether a corner of the other box is in this one
    AABB fn_80070B60(float scale) const;           // 0x80070B60: scaled around its center
    AABB fn_80070C98(const AABB& box) const;       // 0x80070C98: box around both
    AABB fn_8008F5F8(const Matrix3x4& matrix) const;  // weak at 0x8008F5F8: box around the transformed box

    // Inlined eight times in 0x8008F5F8; the numbers of the corners give the order of its table. The name is descriptive.
    Vector3 GetCorner(int no) const {
        return Vector3(no & 1 ? mMin.x : mMax.x, no & 2 ? mMin.y : mMax.y, no & 4 ? mMin.z : mMax.z);
    }
    Vector3 mMin;  // +0x00
    Vector3 mMax;  // +0x0C
};

inline AABB AABB::fn_8008F5F8(const Matrix3x4& matrix) const {
    Vector3 corners[8];
    corners[0] = GetCorner(0);
    corners[1] = GetCorner(1);
    corners[2] = GetCorner(2);
    corners[3] = GetCorner(3);
    corners[4] = GetCorner(4);
    corners[5] = GetCorner(5);
    corners[6] = GetCorner(6);
    corners[7] = GetCorner(7);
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
