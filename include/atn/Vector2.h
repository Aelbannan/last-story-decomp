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

    float x;  // +0x00
    float y;  // +0x04
};

}  // namespace atn

#endif  // ATN_VECTOR2_H
