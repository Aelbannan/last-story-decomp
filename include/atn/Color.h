#pragma once
#ifndef ATN_COLOR_H
#define ATN_COLOR_H

namespace atn {

// sizeof 0x10. Copied as four single floats (0x80482E28), unlike Vector4.
class Color {
public:
    Color() {}
    Color(float r_, float g_, float b_, float a_) : r(r_), g(g_), b(b_), a(a_) {}

    Color& operator=(const Color& other) {
        r = other.r;
        g = other.g;
        b = other.b;
        a = other.a;
        return *this;
    }

    float r;  // +0x00
    float g;  // +0x04
    float b;  // +0x08
    float a;  // +0x0C
};

}  // namespace atn

#endif  // ATN_COLOR_H
