#pragma once
#ifndef ATN_MOTIONBUFFER_H
#define ATN_MOTIONBUFFER_H

#include "atn/Quaternion.h"
#include "atn/Vector3.h"

namespace atn {

// Pose of one node, sizeof 0x2C (element stride in 0x800977F0).
// The default constructor (0x800A08E0) zeroes everything except the last vector, which is set to 1.
class MotionBuffer {
public:
    MotionBuffer();

    unsigned int mUnk00;   // +0x00
    Vector3 mTranslation;  // +0x04
    Quaternion mRotation;  // +0x10
    Vector3 mScale;        // +0x20
};

}  // namespace atn

#endif  // ATN_MOTIONBUFFER_H
