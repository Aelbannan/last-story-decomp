#pragma once
#ifndef ATN_AABB_H
#define ATN_AABB_H

#include "atn/Sphere.h"
#include "atn/Vector3.h"

namespace atn {

// sizeof 0x18 (AABBTree node 0x80045D7C, union 0x80070C98, volume 0x8006FDD8).
class AABB {
public:
    AABB() {}

    bool fn_800709F4(const Sphere& sphere) const;  // 0x800709F4: whether the sphere touches the box
    AABB fn_80070C98(const AABB& box) const;       // 0x80070C98: box around both

    Vector3 mMin;  // +0x00
    Vector3 mMax;  // +0x0C
};

}  // namespace atn

#endif  // ATN_AABB_H
