#pragma once
#ifndef ATN_CYLINDER_H
#define ATN_CYLINDER_H

#include "atn/Sphere.h"
#include "atn/Vector3.h"

namespace atn {

// Upright cylinder of a map area, sizeof 0x14 (0x80494354). The name of the class is descriptive, from the word
// AREA_CYLINDER of the map file.
class Cylinder {
public:
    Cylinder() {}  // 0x8049506C

    bool fn_80070D04(const Sphere& sphere) const;  // 0x80070D04: whether the sphere touches the cylinder

    Vector3 mPosition;  // +0x00: center of the bottom
    float mRadius;      // +0x0C
    float mHeight;      // +0x10
};

}  // namespace atn

#endif  // ATN_CYLINDER_H
