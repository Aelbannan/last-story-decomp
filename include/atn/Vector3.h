#pragma once
#ifndef ATN_VECTOR3_H
#define ATN_VECTOR3_H

struct Vec;

extern "C" void PSVECNormalize(const Vec* src, Vec* dst);
extern "C" float PSVECSquareMag(const Vec* v);

namespace atn {

class Matrix3x4;

// sizeof 0x0C, 4-byte aligned (0x2C-byte node pose holds one at +0x04 and +0x20).
class Vector3 {
public:
    Vector3() {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vector3(const Vector3& other) { *this = other; }

    // Inline asm: copies in the game use these fixed registers whatever code surrounds them.
    Vector3& operator=(const Vector3& other) {
        register const Vector3* src = &other;
        register Vector3* dst = this;
        asm {
            psq_l f1, 0(src), 0, 0
            lfs f2, 8(src)
            psq_st f1, 0(dst), 0, 0
            stfs f2, 8(dst)
        }
        return *this;
    }

    void Set(float x_, float y_, float z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    Vector3& operator+=(const Vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    Vector3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    Vector3& operator-=(const Vector3& other) {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    Vector3 operator+(const Vector3& other) const { return Vector3(x + other.x, y + other.y, z + other.z); }
    Vector3 operator-(const Vector3& other) const { return Vector3(x - other.x, y - other.y, z - other.z); }
    Vector3 operator-() const { return Vector3(-x, -y, -z); }  // 0x8013C3B4 where it is not inlined
    Vector3 operator*(float scale) const { return Vector3(x * scale, y * scale, z * scale); }
    Vector3 operator/(float divisor) const {
        float scale = 1.0f / divisor;
        return Vector3(x * scale, y * scale, z * scale);
    }

    Vector3 GetNormalize() const {
        Vector3 result(*this);
        PSVECNormalize((const Vec*)&result, (Vec*)&result);
        return result;
    }

    float GetSquareLength() const { return PSVECSquareMag((const Vec*)this); }

    // Weak functions in the game: small functions inline them, large ones call them. The names are unknown.
    // The bodies are in atn/MatrixUtil.h.
    float fn_8000D3A4() const;                      // 0x8000D3A4: length
    void fn_800F7FF0();                             // 0x800F7FF0: normalizes in place
    float fn_801C3910() const;                      // 0x801C3910: length without y
    float fn_801A03E8(const Vector3& other) const;  // 0x801A03E8: dot product

    void fn_80011410(const Matrix3x4& matrix);  // 0x80011410: transforms in place as a point (PSMTXMultVec)

    float x;  // +0x00
    float y;  // +0x04
    float z;  // +0x08
};

}  // namespace atn

#endif  // ATN_VECTOR3_H
