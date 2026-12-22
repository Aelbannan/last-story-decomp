#pragma once
#ifndef ATN_D2ARECT_H
#define ATN_D2ARECT_H

namespace atn {

// Placement of a layout part: every user clears all five floats before filling it (0x801F4E8C).
struct D2ARect {
    D2ARect() : mField00(0.0f), mField04(0.0f), mField08(0.0f), mField0C(0.0f), mField10(0.0f) {}

    float mField00; // +0x00
    float mField04; // +0x04
    float mField08; // +0x08
    float mField0C; // +0x0C
    float mField10; // +0x10
};

} // namespace atn

#endif // ATN_D2ARECT_H
