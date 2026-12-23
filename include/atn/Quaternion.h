#pragma once
#ifndef ATN_QUATERNION_H
#define ATN_QUATERNION_H

namespace atn {

// sizeof 0x10: MotionBuffer keeps one between two Vector3 (0x800A08E0). The name is from the RSO.
class Quaternion {
public:
    Quaternion() {}
    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    Quaternion(const Quaternion& other) { *this = other; }

    // Inline asm, like the copy of Vector4: the same fixed registers at 0x803217BC.
    Quaternion& operator=(const Quaternion& other) {
        register const Quaternion* src = &other;
        register Quaternion* dst = this;
        asm {
            psq_l f1, 0(src), 0, 0
            psq_l f2, 8(src), 0, 0
            psq_st f1, 0(dst), 0, 0
            psq_st f2, 8(dst), 0, 0
        }
        return *this;
    }

    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
    float w;  // +0x0C
};

}  // namespace atn

#endif  // ATN_QUATERNION_H
