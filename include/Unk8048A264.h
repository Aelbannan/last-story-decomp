#pragma once
#ifndef UNK8048A264_H
#define UNK8048A264_H

#include "atn/Vector3.h"
#include "std/vector.h"

extern "C" {
extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)
// std::vector::resize, which std/vector.h does not have yet.
void fn_8048A584(std::vector<atn::Vector3>* vector, unsigned int size);
void fn_8032BE88(std::vector<float>* vector, unsigned int size);
}

// Curve through points: cubic Bezier segments that share their end points, so 3 * n + 1 points. Named after the
// constructor (0x8048A264); all functions are weak. sizeof 0x20. The method names are descriptive.
class Unk8048A264 {
public:
    Unk8048A264() { Clear(); }

    int GetCount() const { return mPoints.size(); }  // 0x8048A3A0
    atn::Vector3 GetPoint(int index) const {         // 0x8048A350
        if (index >= 0 && index < (int)mPoints.size()) {
            return mPoints[index];
        }
        return lbl_807C7030;
    }

    void Clear() {  // 0x8048A290
        mPoints.clear();
        mLength = 0.0f;
        mLengths.clear();
        mSegmentCount = 0;
    }

    void SetPoints(const std::vector<atn::Vector3>& points) {  // 0x8048A3A8
        SetPoints(&points[0], points.size());
    }
    void SetPoints(const atn::Vector3* points, int count) {
        Clear();
        fn_8048A584(&mPoints, count);
        for (int i = 0; i < count; i++) {
            mPoints[i] = points[i];
        }
        if (IsValid()) {
            mLength = 0.0f;
            mSegmentCount = (mPoints.size() - 1) / 3;
            fn_8032BE88(&mLengths, mSegmentCount);
            for (int i = 0; i < mSegmentCount; i++) {
                mLengths[i] = GetSegmentLength(i);
                mLength += mLengths[i];
            }
        }
    }

    bool IsValid() const {
        int count = mPoints.size();
        if (count < 4) {
            return false;
        }
        return (count - 1) % 3 == 0;
    }

    // Point of a segment, rate 0 to 1.
    atn::Vector3 GetSegmentPoint(int segment, float rate) const {
        float rest = 1.0f - rate;
        int index = segment * 3;
        atn::Vector3 point;
        point = mPoints[index] * rest * rest * rest + mPoints[index + 1] * 3.0f * rate * rest * rest +
               mPoints[index + 2] * 3.0f * rate * rate * rest + mPoints[index + 3] * rate * rate * rate;
        return point;
    }

    float GetSegmentLength(int segment) const {  // 0x8048A968
        float length = 0.0f;
        atn::Vector3 last;
        atn::Vector3 point;
        last = GetSegmentPoint(segment, 0.0f);
        for (int i = 0; i < 64; i++) {
            float rate = (i + 1) * (1.0f / 64.0f);
            point = GetSegmentPoint(segment, rate);
            length += (point - last).fn_8000D3A4();
            last = point;
        }
        return length;
    }

    // Point of the whole curve, rate 0 to 1. Inlined in 0x8048B720.
    atn::Vector3 GetPointAt(float rate) const {
        if (rate <= 0.0f) {
            return mPoints[0];
        }
        if (rate >= 1.0f) {
            return mPoints[mPoints.size() - 1];
        }
        float length = mLength * rate;
        for (int i = 0; i < mSegmentCount; i++) {
            if (length <= mLengths[i]) {
                return GetSegmentPoint(i, length == 0.0f ? 0.0f : length / mLengths[i]);
            }
            length -= mLengths[i];
        }
        return lbl_807C7030;
    }

private:
    std::vector<atn::Vector3> mPoints;  // +0x00
    float mLength;                      // +0x0C: of all segments
    std::vector<float> mLengths;        // +0x10: of each segment
    int mSegmentCount;                  // +0x1C
};

#endif  // UNK8048A264_H
