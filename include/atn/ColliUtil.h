#pragma once
#ifndef ATN_COLLIUTIL_H
#define ATN_COLLIUTIL_H

#include "atn/ColliBase.h"
#include "atn/ColliBox.h"

namespace atn {

// Squared distances. The nearest points are stored if the pointer is not null.
float GetSquareDistance(const Vector3& point, const ColliRay& ray, Vector3* nearest);      // 0x80050900, name descriptive
float GetSquareDistance(const Vector3& point, const ColliSegment& segment, Vector3* nearest);  // 0x80050A1C, name descriptive
float GetSquareDistance(const ColliRay& a, const ColliRay& b, ColliSegment* nearest);      // 0x80050C38, name descriptive
// The last pointer gets the nearest points of the two endless lines.
float GetSquareDistance(const ColliSegment& a, const ColliSegment& b, ColliSegment* nearest, ColliSegment* lineNearest);  // 0x80050E18, name descriptive

// Do the two shapes touch.
bool IsOverlap(const Sphere& a, const Sphere& b);  // 0x80051A88, name descriptive
bool IsOverlap(const Sphere& sphere, const ColliCapsuleShape& capsule);  // 0x80051B14, name descriptive
bool IsOverlap(const ColliSegment& segment, const Sphere& sphere);  // 0x80051B70, name descriptive
bool IsOverlap(const ColliSegment& segment, const ColliCapsuleShape& capsule);  // 0x80051BC4, name descriptive
bool IsOverlap(const ColliCapsuleShape& capsule, const Sphere& sphere);    // 0x80051C10, name descriptive
bool IsOverlap(const ColliCapsuleShape& a, const ColliCapsuleShape& b);    // 0x80051C78, name descriptive
bool IsOverlap(const Sphere& sphere, const ColliBoxBound& box);            // 0x80051CD8, name descriptive
bool IsOverlap(const ColliSegment& segment, const ColliBoxBound& box);         // 0x80051E90, name descriptive
bool IsOverlap(const ColliCapsuleShape& capsule, const ColliBoxBound& box);    // 0x800520F0, name descriptive

// Tests with a result, which may be null. The first shape is the one that moves.
bool HitSphereSphere(ColliEntry* entry, const Sphere& sphere, const Sphere& other);  // 0x800523A0, name descriptive
bool HitSphereCapsule(ColliEntry* entry, const Sphere& sphere, const ColliCapsuleShape& capsule);  // 0x8005256C, name descriptive
bool HitSphereTriangle(ColliEntry* entry, const Sphere& sphere, const ColliTriangle& triangle);  // 0x80053254, name descriptive
bool HitSphereTriangle(ColliEntry* entry, const Sphere& sphere, const ColliTriangle& triangle, const Matrix3x4& matrix,
                       float scale);  // 0x8005339C, name descriptive
int HitSegmentSphere(ColliEntry* entry, const ColliSegment& segment, const Sphere& sphere);  // 0x8005361C, name descriptive
int HitSegmentCapsule(ColliEntry* entry, const ColliSegment& segment, const ColliCapsuleShape& capsule);  // 0x80053BD0, name descriptive
bool HitSegmentTriangle(ColliEntry* entry, const ColliSegment& segment, const ColliTriangle& triangle);  // 0x80054038, name descriptive
bool HitSegmentBox(ColliEntry* entry, const ColliSegment& segment, const ColliBoxBound& box);       // 0x8005454C, name descriptive
int HitCapsuleSphere(ColliEntry* entry, const ColliCapsuleShape& capsule, const Sphere& sphere);  // 0x800551BC, name descriptive
bool HitCapsuleCapsule(ColliEntry* entry, const ColliCapsuleShape& a, const ColliCapsuleShape& b);  // 0x80055810, name descriptive
bool HitCapsuleTriangle(ColliEntry* entry, const ColliCapsuleShape& capsule, const ColliTriangle& triangle);  // 0x8005691C, name descriptive
bool HitCapsuleTriangle(ColliEntry* entry, const ColliCapsuleShape& capsule, const ColliTriangle& triangle,
                        const Matrix3x4& matrix, float scale);  // 0x80056AE8, name descriptive

}  // namespace atn

#endif  // ATN_COLLIUTIL_H
