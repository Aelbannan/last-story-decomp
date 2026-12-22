#pragma once
#ifndef ATN_MOTIONDBHANDLE_H
#define ATN_MOTIONDBHANDLE_H

namespace atn {

// sizeof 0x10 (element stride in 0x800977F0). The name is from the RSO.
class MotionDBHandle {
public:
    class Unk08;

    MotionDBHandle();   // 0x80097BF4: clears both members
    ~MotionDBHandle();  // 0x800A1060

    unsigned long long mUnk00;  // +0x00
    Unk08* mUnk08;              // +0x08
};

}  // namespace atn

#endif  // ATN_MOTIONDBHANDLE_H
