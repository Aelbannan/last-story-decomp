#pragma once
#ifndef ATN_NATURALCUBICCURVE_H
#define ATN_NATURALCUBICCURVE_H

#include "atn/Vector3.h"
#include "std/vector.h"
#include "atn/MathConstant.h"

namespace atn {

// Cubic polynomial of one coordinate for one piece of the curve, sizeof 0x10 (0x804640E4). The name is in
// LastWorld_tools.rso, which has a vector of them (std::vector<atn::Cubic>); those of the members are descriptive.
struct Cubic {
    Cubic() {}  // 0x8032B314 copies one that has no value

    // Inlined in 0x8032B7F0; the name is descriptive.
    void Set(float a, float b, float c, float d) {
        mUnk00 = a;
        mUnk04 = b;
        mUnk08 = c;
        mUnk0C = d;
    }
    float Calc(float t) const { return ((mUnk0C * t + mUnk08) * t + mUnk04) * t + mUnk00; }

    float mUnk00;  // +0x00
    float mUnk04;  // +0x04
    float mUnk08;  // +0x08
    float mUnk0C;  // +0x0C
};

// Natural cubic spline through a list of points, sizeof 0x50. The name is in LastWorld_tools.rso; it is this class by
// its contents: 0x8032B7F0 makes such a spline, and it holds the only vectors of atn::Cubic. Used by
// gmk::CharaPathMove, gmk::WindyItem, Event::Actor, 0x8032A9F4, 0x80468B68 and 0x80489D08.
class NaturalCubicCurve {
public:
    // Inlined by the classes that own one.
    NaturalCubicCurve() : mUnk00(0), mUnk04(0.0f) {}

    // Inlined in 0x80322C68; the name is descriptive.
    void Clear() {
        mUnk00 = 0;
        mUnk04 = 0.0f;
        mUnk08 = constant::VEC3_ZERO;
        mUnk14 = constant::VEC3_ZERO;
        mUnk20.clear();
        mUnk2C.clear();
        mUnk38.clear();
        mUnk44.clear();
    }

    // Builds the curve. Inlined twice in 0x80552464.
    void fn_8032AF90(const std::vector<Vector3>& points) { fn_8032AF90(points.size(), &points[0]); }
    void fn_8032AF90(int count, const Vector3* point) {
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
    // Fills the polynomials of one coordinate: natural cubic spline through the values.
    void fn_8032B7F0(const float* values, Cubic* polynomials) {
        std::vector<float> gamma(mUnk00);
        std::vector<float> delta(mUnk00);
        std::vector<float> slope(mUnk00);
        gamma[0] = 0.5f;
        for (int i = 1; i < mUnk00 - 1; i++) {
            gamma[i] = 1.0f / (4.0f - gamma[i - 1]);
        }
        gamma[mUnk00 - 1] = 1.0f / (2.0f - gamma[mUnk00 - 2]);
        delta[0] = 3.0f * (values[1] - values[0]) * gamma[0];
        for (int i = 1; i < mUnk00 - 1; i++) {
            delta[i] = (3.0f * (values[i + 1] - values[i - 1]) - delta[i - 1]) * gamma[i];
        }
        delta[mUnk00 - 1] = (3.0f * (values[mUnk00 - 1] - values[mUnk00 - 2]) - delta[mUnk00 - 2]) * gamma[mUnk00 - 1];
        slope[mUnk00 - 1] = delta[mUnk00 - 1];
        for (int i = mUnk00 - 2; i >= 0; i--) {
            slope[i] = delta[i] - gamma[i] * slope[i + 1];
        }
        for (int i = 0; i < mUnk00 - 1; i++) {
            polynomials[i].Set(values[i], slope[i], 3.0f * (values[i + 1] - values[i]) - 2.0f * slope[i] - slope[i + 1],
                               2.0f * (values[i] - values[i + 1]) + slope[i] + slope[i + 1]);
        }
    }
    // Length of a piece, measured in 64 steps.
    float fn_8032C1EC(int index) const {
        float length = 0.0f;
        Vector3 previous;
        previous.x = mUnk20[index].Calc(0.0f);
        previous.y = mUnk2C[index].Calc(0.0f);
        previous.z = mUnk38[index].Calc(0.0f);
        for (int i = 0; i < 64; i++) {
            float t = (i + 1) / 64.0f;
            Vector3 position;
            position.x = mUnk20[index].Calc(t);
            position.y = mUnk2C[index].Calc(t);
            position.z = mUnk38[index].Calc(t);
            length += (position - previous).fn_8000D3A4();
            previous = position;
        }
        return length;
    }

    // The next two are inlined at 0x80463FD4 and in three more functions; the names are descriptive.
    // Point of one piece, t from 0 to 1.
    Vector3 GetPiecePosition(int index, float t) const {
        if (index < 0) {
            return mUnk08;
        }
        if (index >= mUnk00 - 1) {
            return mUnk14;
        }
        if (mUnk00 < 2) {
            return constant::VEC3_ZERO;
        }
        Vector3 result;
        result.x = mUnk20[index].Calc(t);
        result.y = mUnk2C[index].Calc(t);
        result.z = mUnk38[index].Calc(t);
        return result;
    }
    // Point at a part of the length, from 0 to 1.
    Vector3 GetPosition(float rate) const {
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

    int mUnk00;                 // +0x00, number of points
    float mUnk04;               // +0x04, length
    Vector3 mUnk08;             // +0x08, first point
    Vector3 mUnk14;             // +0x14, last point
    std::vector<Cubic> mUnk20;  // +0x20, x of every piece of the curve
    std::vector<Cubic> mUnk2C;  // +0x2C, y
    std::vector<Cubic> mUnk38;  // +0x38, z
    std::vector<float> mUnk44;  // +0x44, length of every piece
};

}  // namespace atn

#endif  // ATN_NATURALCUBICCURVE_H
