#pragma once
#ifndef ATN_COLLIUTIL_H
#define ATN_COLLIUTIL_H

#include "atn/ColliBase.h"
#include "atn/ColliBox.h"

namespace atn {

// Squared distances. The nearest points are stored if the pointer is not null.
float fn_80050900(const Vector3& point, const ColliRay& ray, Vector3* nearest);            // 0x80050900
float fn_80050A1C(const Vector3& point, const ColliSegment& segment, Vector3* nearest);    // 0x80050A1C
float fn_80050C38(const ColliRay& a, const ColliRay& b, ColliSegment* nearest);            // 0x80050C38
// The last pointer gets the nearest points of the two endless lines.
float fn_80050E18(const ColliSegment& a, const ColliSegment& b, ColliSegment* nearest, ColliSegment* lineNearest);  // 0x80050E18

// Do the two shapes touch.
bool fn_80051A88(const Sphere& a, const Sphere& b);                // 0x80051A88
bool fn_80051B14(const Sphere& sphere, const ColliCapsuleShape& capsule);  // 0x80051B14
bool fn_80051B70(const ColliSegment& segment, const Sphere& sphere);   // 0x80051B70
bool fn_80051BC4(const ColliSegment& segment, const ColliCapsuleShape& capsule);  // 0x80051BC4
bool fn_80051C10(const ColliCapsuleShape& capsule, const Sphere& sphere);  // 0x80051C10
bool fn_80051C78(const ColliCapsuleShape& a, const ColliCapsuleShape& b);  // 0x80051C78
bool fn_80051CD8(const Sphere& sphere, const ColliBoxBound& box);          // 0x80051CD8
bool fn_80051E90(const ColliSegment& segment, const ColliBoxBound& box);       // 0x80051E90
bool fn_800520F0(const ColliCapsuleShape& capsule, const ColliBoxBound& box);  // 0x800520F0

// Tests with a result, which may be null. The first shape is the one that moves.
bool fn_800523A0(ColliEntry* entry, const Sphere& sphere, const Sphere& other);             // 0x800523A0
bool fn_8005256C(ColliEntry* entry, const Sphere& sphere, const ColliCapsuleShape& capsule);    // 0x8005256C
bool fn_80053254(ColliEntry* entry, const Sphere& sphere, const ColliTriangle& triangle);       // 0x80053254
bool fn_8005339C(ColliEntry* entry, const Sphere& sphere, const ColliTriangle& triangle, const Matrix3x4& matrix,
                 float scale);  // 0x8005339C
int fn_8005361C(ColliEntry* entry, const ColliSegment& segment, const Sphere& sphere);          // 0x8005361C
int fn_80053BD0(ColliEntry* entry, const ColliSegment& segment, const ColliCapsuleShape& capsule);  // 0x80053BD0
bool fn_80054038(ColliEntry* entry, const ColliSegment& segment, const ColliTriangle& triangle);    // 0x80054038
bool fn_8005454C(ColliEntry* entry, const ColliSegment& segment, const ColliBoxBound& box);         // 0x8005454C
int fn_800551BC(ColliEntry* entry, const ColliCapsuleShape& capsule, const Sphere& sphere);     // 0x800551BC
bool fn_80055810(ColliEntry* entry, const ColliCapsuleShape& a, const ColliCapsuleShape& b);        // 0x80055810
bool fn_8005691C(ColliEntry* entry, const ColliCapsuleShape& capsule, const ColliTriangle& triangle);  // 0x8005691C
bool fn_80056AE8(ColliEntry* entry, const ColliCapsuleShape& capsule, const ColliTriangle& triangle,
                 const Matrix3x4& matrix, float scale);  // 0x80056AE8

}  // namespace atn

#endif  // ATN_COLLIUTIL_H
