#pragma once
#ifndef ATN_LIPSYNCCONTROL_H
#define ATN_LIPSYNCCONTROL_H

#include "atn/SimpleArray.h"

namespace atn {

// Read by LipSyncControl's update (0x8007A7BC): a counted array of 8-byte keys, one per time step.
class LipSyncData {
public:
    struct Param {
        int mUnk00;    // +0x00, index into LipSyncControl::mUnk14; also passed to its callback
        float mUnk04;  // +0x04
    };

    SimpleArray<Param> mParams;  // +0x00
};

// sizeof 0x34, constructor 0x8007A75C. Name from LastWorld_tools.rso (SetData(const LipSyncData*)).
class LipSyncControl {
public:
    LipSyncControl();

    const LipSyncData* mData;    // +0x00
    float mUnk04;                // +0x04, current key position, advanced by mUnk08
    float mUnk08;                // +0x08
    float mUnk0C;                // +0x0C, scales Param::mUnk04
    float mUnk10;                // +0x10, added to mUnk04 when choosing the key
    float mUnk14[6];             // +0x14, indexed by Param::mUnk00
    float mUnk2C;                // +0x2C, largest change per update
    int (*mUnk30)(int index);    // +0x30, turns Param::mUnk00 into a motion id
};

}  // namespace atn

#endif  // ATN_LIPSYNCCONTROL_H
