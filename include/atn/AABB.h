#pragma once
#ifndef ATN_AABB_H
#define ATN_AABB_H

#include "atn/Vector3.h"

namespace atn {

// sizeof 0x18 (AABBTree node 0x80045D7C, union 0x80070C98, volume 0x8006FDD8).
class AABB {
public:
    AABB() {}

    Vector3 mMin;  // +0x00
    Vector3 mMax;  // +0x0C
};

}  // namespace atn

#endif  // ATN_AABB_H
