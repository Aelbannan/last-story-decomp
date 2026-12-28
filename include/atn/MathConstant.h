#pragma once
#ifndef ATN_MATHCONSTANT_H
#define ATN_MATHCONSTANT_H

#include "atn/Matrix3x4.h"
#include "atn/Quaternion.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"

// Constants of the mathematics (src/atn/MathConstant.cpp). The original name of a constant is known only for
// VEC3_ZERO__Q23atn8constant (LastWorld_tools.rso).
extern const atn::Vector2 VEC2_ZERO;        // (0, 0)
extern const atn::Vector4 VEC4_ZERO;        // (0, 0, 0, 0)
extern const atn::Quaternion QUAT_IDENTITY;  // no rotation
extern const atn::Matrix3x4 MTX34_IDENTITY;  // identity

namespace atn {
namespace constant {

extern const Vector3 VEC3_ZERO;  // 0x807C7030, (0, 0, 0)

}  // namespace constant
}  // namespace atn

#endif  // ATN_MATHCONSTANT_H
