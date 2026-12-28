#pragma once
#ifndef GMK_VISIBILITY_H
#define GMK_VISIBILITY_H

#include "atn/ColliBase.h"
#include "atn/MatrixUtil.h"

#include <float.h>

namespace gmk {

// Is there nothing between a point and a sphere. Inlined in RandomItem and WindyItem, the name is descriptive. Not part of
// atn/ColliUtil.h: the local ColliSegment changes the order of the weak functions of BattleTask, which includes that.
inline bool IsVisible(const atn::Vector3& start, const atn::Vector3& end, float radius) {
    atn::ColliSegment line;
    line.mStart = start;
    line.mEnd = end;
    float length = line.mEnd.GetDistance(line.mStart);
    if (!(atn::Abs(length) < FLT_EPSILON)) {
        line.mEnd -= line.mStart;
        line.mEnd.Normalize();
        line.mEnd *= length - radius;
        line.mEnd += line.mStart;
    }
    return lbl_8087EE98->FindSegmentHitPosition(0, line.mStart, line.mEnd, 0x80000010, 0, 0) == 0;
}

}  // namespace gmk

#endif  // GMK_VISIBILITY_H
