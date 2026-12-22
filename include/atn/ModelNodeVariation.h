#pragma once
#ifndef ATN_MODELNODEVARIATION_H
#define ATN_MODELNODEVARIATION_H

#include "atn/Vector3.h"

namespace atn {

// Per-node override, sizeof 0x2C (element stride in ModelBase). RSO: Set(const char*, const Vector3&,
// const Vector3&, const Vector3&, unsigned int); which vector is which is not established.
class ModelNodeVariation {
public:
    ModelNodeVariation();

    unsigned int mNameCrc;  // +0x00
    unsigned int mUnk04;    // +0x04
    Vector3 mUnk08;         // +0x08
    Vector3 mUnk14;         // +0x14
    Vector3 mUnk20;         // +0x20
};

}  // namespace atn

#endif  // ATN_MODELNODEVARIATION_H
