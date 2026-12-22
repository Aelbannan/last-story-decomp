#pragma once
#ifndef ATN_QUATERNION_H
#define ATN_QUATERNION_H

namespace atn {

// sizeof 0x10: MotionBuffer keeps one between two Vector3 (0x800A08E0). The name is from the RSO.
class Quaternion {
public:
    Quaternion() {}
    Quaternion(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}

    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
    float w;  // +0x0C
};

}  // namespace atn

#endif  // ATN_QUATERNION_H
