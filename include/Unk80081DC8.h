#pragma once
#ifndef UNK80081DC8_H
#define UNK80081DC8_H

#include "atn/Matrix3x4.h"
#include "atn/Quaternion.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"

// Constants of the mathematics (src/unk/unk_80081DC8.cpp). The original name is known only for
// VEC3_ZERO__Q23atn8constant (LastWorld_tools.rso).
extern const atn::Vector2 lbl_807C7028;     // (0, 0)
extern const atn::Vector4 lbl_807C7040;     // (0, 0, 0, 0)
extern const atn::Quaternion lbl_807C7050;  // no rotation
extern const atn::Matrix3x4 lbl_807C7060;   // identity

namespace atn {
namespace constant {

extern const Vector3 VEC3_ZERO;  // 0x807C7030, (0, 0, 0)

}  // namespace constant
}  // namespace atn

#endif  // UNK80081DC8_H
