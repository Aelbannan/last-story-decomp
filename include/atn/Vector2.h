#pragma once
#ifndef ATN_VECTOR2_H
#define ATN_VECTOR2_H

namespace atn {

// sizeof 0x08.
class Vector2 {
public:
    Vector2() {}
    Vector2(float x_, float y_) : x(x_), y(y_) {}

    Vector2(const Vector2& other) { *this = other; }

    // Inline asm: copies in the game use these fixed registers whatever code surrounds them.
    Vector2& operator=(const Vector2& other) {
        register const Vector2* src = &other;
        register Vector2* dst = this;
        asm {
            psq_l f1, 0(src), 0, 0
            psq_st f1, 0(dst), 0, 0
        }
        return *this;
    }

    void Set(float x_, float y_) {
        x = x_;
        y = y_;
    }

    Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
    Vector2 operator-(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
    Vector2 operator*(float scale) const { return Vector2(x * scale, y * scale); }

    float x;  // +0x00
    float y;  // +0x04
};

// Inlined in 0x804A0F80, like the one of Vector3 in atn/MatrixUtil.h.
inline Vector2 Lerp(const Vector2& a, const Vector2& b, float rate) {
    return (b - a) * rate + a;
}

}  // namespace atn

#endif  // ATN_VECTOR2_H
