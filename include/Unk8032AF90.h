#pragma once
#ifndef UNK8032AF90_H
#define UNK8032AF90_H

#include "atn/Vector3.h"
#include "std/vector.h"

// Curve through a list of points, sizeof 0x50. The real class is unknown and the name is the address of the function
// that builds it. Used by gmk::CharaPathMove, gmk::WindyItem, 0x8032A9F4, 0x80468B68 and 0x80489D08.
class Unk8032AF90 {
public:
    // Inlined by the classes that own one.
    Unk8032AF90() : mUnk00(0), mUnk04(0.0f) {}

    void fn_8032AF90(const std::vector<atn::Vector3>& points);  // builds the curve

    int mUnk00;                        // +0x00, number of points
    float mUnk04;                      // +0x04, length
    atn::Vector3 mUnk08;               // +0x08
    atn::Vector3 mUnk14;               // +0x14
    std::vector<atn::Vector3> mUnk20;  // +0x20, three coefficients for every piece of the curve
    std::vector<atn::Vector3> mUnk2C;  // +0x2C
    std::vector<atn::Vector3> mUnk38;  // +0x38
    std::vector<float> mUnk44;         // +0x44
};

#endif  // UNK8032AF90_H
