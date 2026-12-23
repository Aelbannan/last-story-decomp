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

    // 0xAARRGGBB, each component rounded and clamped. Inlined in 0x80184188 and 0x80185B2C; the names are descriptive.
    unsigned int ToArgb() const {
        unsigned int red = ToByte(r);
        unsigned int green = ToByte(g);
        unsigned int blue = ToByte(b);
        unsigned int alpha = ToByte(a);
        return (blue | green << 8) | (alpha << 24 | red << 16);
    }

    static unsigned int ToByte(float value) {
        return value >= 1.0f ? 255 : value <= 0.0f ? 0 : (unsigned int)(value * 255.0f + 0.5f);
    }

    float r;  // +0x00
    float g;  // +0x04
    float b;  // +0x08
    float a;  // +0x0C
};

}  // namespace atn

#endif  // ATN_COLOR_H
