#pragma once
#ifndef ATN_MATHUTIL_H
#define ATN_MATHUTIL_H

namespace atn {

// Limits a value to a range. Inlined in 0x8049DEE4 and 0x8049CDBC; the name is descriptive. The parameters are
// references: the game keeps the literals 0 and 0x1000 of a call as objects in .sdata (0x8087E0D8 and 0x8087E0D0).
template <typename T>
inline T Clamp(const T& value, const T& min, const T& max) {
    return value < min ? min : value > max ? max : value;
}

}  // namespace atn

#endif  // ATN_MATHUTIL_H
