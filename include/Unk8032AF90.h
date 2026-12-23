#pragma once
#ifndef UNK8032AF90_H
#define UNK8032AF90_H

#include "atn/Vector3.h"
#include "std/vector.h"

extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)

// Curve through a list of points, sizeof 0x50. The real class is unknown and the name is the address of the function
// that builds it. Used by gmk::CharaPathMove, gmk::WindyItem, Event::Actor, 0x8032A9F4, 0x80468B68 and 0x80489D08.
class Unk8032AF90 {
public:
    // Cubic polynomial of one coordinate between two points, sizeof 0x10 (0x8032B314).
    struct Section {
        float mUnk00;  // +0x00
        float mUnk04;  // +0x04
        float mUnk08;  // +0x08
        float mUnk0C;  // +0x0C
    };

    // Inlined by the classes that own one.
    Unk8032AF90() : mUnk00(0), mUnk04(0.0f) {}

    void fn_8032AF90(const std::vector<atn::Vector3>& points);  // builds the curve

    atn::Vector3 GetPoint(int section, float rate) const {
        if (section < 0) {
            return mUnk08;
        }
        if (section >= mUnk00 - 1) {
            return mUnk14;
        }
        if (mUnk00 < 2) {
            return lbl_807C7030;
        }
        const Section& a = mUnk20[section];
        const Section& b = mUnk2C[section];
        const Section& c = mUnk38[section];
        atn::Vector3 result;
        result.x = ((a.mUnk0C * rate + a.mUnk08) * rate + a.mUnk04) * rate + a.mUnk00;
        result.y = ((b.mUnk0C * rate + b.mUnk08) * rate + b.mUnk04) * rate + b.mUnk00;
        result.z = ((c.mUnk0C * rate + c.mUnk08) * rate + c.mUnk04) * rate + c.mUnk00;
        return result;
    }

    // Point at a part of the length, 0 to 1. Both are inlined in 0x80552030; the names are descriptive.
    atn::Vector3 GetPosition(float rate) const {
        if (rate <= 0.0f) {
            return mUnk08;
        }
        if (rate >= 1.0f) {
            return mUnk14;
        }
        float distance = mUnk04 * rate;
        for (int i = 0; i < mUnk00 - 1; i++) {
            if (distance <= mUnk44[i]) {
                return GetPoint(i, 0.0f == distance ? 0.0f : distance / mUnk44[i]);
            }
            distance -= mUnk44[i];
        }
        return mUnk08;
    }

    int mUnk00;                        // +0x00, number of points
    float mUnk04;                      // +0x04, length
    atn::Vector3 mUnk08;               // +0x08, first point
    atn::Vector3 mUnk14;               // +0x14, last point
    std::vector<Section> mUnk20;       // +0x20, x of every section
    std::vector<Section> mUnk2C;       // +0x2C, y
    std::vector<Section> mUnk38;       // +0x38, z
    std::vector<float> mUnk44;         // +0x44, length of every section
};

#endif  // UNK8032AF90_H
