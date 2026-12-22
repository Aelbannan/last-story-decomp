#pragma once
#ifndef ATN_MOTION_H
#define ATN_MOTION_H

#include "atn/LH_Motion.h"

namespace atn {

class MotionChunk;

// One loaded motion of a Model, sizeof 0xC (element stride in 0x80096E94, constructor 0x800A03A0).
class Motion {
public:
    Motion();

    LH_Motion mHandle;    // +0x00
    MotionChunk* mChunk;  // +0x08: null until the file is loaded (0x80097D40)
};

}  // namespace atn

#endif  // ATN_MOTION_H
