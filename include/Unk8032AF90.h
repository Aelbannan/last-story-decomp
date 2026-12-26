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
    // Cubic polynomial of one coordinate for one piece of the curve, sizeof 0x10 (0x804640E4). The names are descriptive.
    struct Polynomial {
        Polynomial() {}  // 0x8032B314 copies one that has no value

        float Calc(float t) const { return ((mUnk0C * t + mUnk08) * t + mUnk04) * t + mUnk00; }

        float mUnk00;  // +0x00
        float mUnk04;  // +0x04
        float mUnk08;  // +0x08
        float mUnk0C;  // +0x0C
    };

    // Inlined by the classes that own one.
    Unk8032AF90() : mUnk00(0), mUnk04(0.0f) {}

    // Inlined in 0x80322C68; the name is descriptive.
    void Clear() {
        mUnk00 = 0;
        mUnk04 = 0.0f;
        mUnk08 = lbl_807C7030;
        mUnk14 = lbl_807C7030;
        mUnk20.clear();
        mUnk2C.clear();
        mUnk38.clear();
        mUnk44.clear();
    }

    // Builds the curve. Inlined twice in 0x80552464.
    void fn_8032AF90(const std::vector<atn::Vector3>& points) { fn_8032AF90(points.size(), &points[0]); }
    void fn_8032AF90(int count, const atn::Vector3* point) {
        mUnk00 = count;
        mUnk20.resize(count - 1);
        mUnk2C.resize(count - 1);
        mUnk38.resize(count - 1);
        std::vector<float> x(count);
        std::vector<float> y(count);
        std::vector<float> z(count);
        for (int i = 0; i < count; i++) {
            x[i] = point[i].x;
            y[i] = point[i].y;
            z[i] = point[i].z;
        }
        fn_8032B7F0(&x[0], &mUnk20[0]);
        fn_8032B7F0(&y[0], &mUnk2C[0]);
        fn_8032B7F0(&z[0], &mUnk38[0]);
        mUnk08 = point[0];
        mUnk14 = point[count - 1];
        mUnk04 = 0.0f;
        mUnk44.resize(count - 1);
        for (int i = 0; i < count - 1; i++) {
            mUnk44[i] = fn_8032C1EC(i);
            mUnk04 += mUnk44[i];
        }
    }
    // Fills the polynomials of one coordinate.
    void fn_8032B7F0(const float* values, Polynomial* polynomials) const;
    float fn_8032C1EC(int index) const;  // length of a piece, measured in 64 steps

    // The next two are inlined at 0x80463FD4 and in three more functions; the names are descriptive.
    // Point of one piece, t from 0 to 1.
    atn::Vector3 GetPiecePosition(int index, float t) const {
        if (index < 0) {
            return mUnk08;
        }
        if (index >= mUnk00 - 1) {
            return mUnk14;
        }
        if (mUnk00 < 2) {
            return lbl_807C7030;
        }
        atn::Vector3 result;
        result.x = mUnk20[index].Calc(t);
        result.y = mUnk2C[index].Calc(t);
        result.z = mUnk38[index].Calc(t);
        return result;
    }
    // Point at a part of the length, from 0 to 1.
    atn::Vector3 GetPosition(float rate) const {
        if (rate <= 0.0f) {
            return mUnk08;
        }
        if (rate >= 1.0f) {
            return mUnk14;
        }
        float length = mUnk04 * rate;
        for (int i = 0; i < mUnk00 - 1; i++) {
            if (length <= mUnk44[i]) {
                return GetPiecePosition(i, 0.0f == length ? 0.0f : length / mUnk44[i]);
            }
            length -= mUnk44[i];
        }
        return mUnk08;
    }

    int mUnk00;                        // +0x00, number of points
    float mUnk04;                      // +0x04, length
    atn::Vector3 mUnk08;               // +0x08, first point
    atn::Vector3 mUnk14;               // +0x14, last point
    std::vector<Polynomial> mUnk20;    // +0x20, x of every piece of the curve
    std::vector<Polynomial> mUnk2C;    // +0x2C, y
    std::vector<Polynomial> mUnk38;    // +0x38, z
    std::vector<float> mUnk44;         // +0x44, length of every piece
};

#endif  // UNK8032AF90_H
