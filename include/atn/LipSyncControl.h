#pragma once
#ifndef ATN_LIPSYNCCONTROL_H
#define ATN_LIPSYNCCONTROL_H

#include "atn/SimpleArray.h"

namespace atn {

class ModelBase;

// Read by LipSyncControl's update (0x8007A7BC): a counted array of 8-byte keys, one per time step. sizeof 0x0C.
class LipSyncData {
public:
    struct Param {
        Param() : mUnk00(5), mUnk04(0.0f) {}  // 0x8007A748

        int mUnk00;    // +0x00, index into LipSyncControl::mUnk14; also passed to its callback
        float mUnk04;  // +0x04
    };

    LipSyncData() : mUnk08(30) {}  // inlined in 0x803E8698

    // 0x8007A530: reads the table. Name from LastWorld_tools.rso.
    void Analyze(const char* data, unsigned int size);

    SimpleArray<Param> mParams;  // +0x00
    int mUnk08;                  // +0x08, first number of the table, 30 at first
};

// sizeof 0x34, constructor 0x8007A75C. Name from LastWorld_tools.rso (SetData(const LipSyncData*)).
class LipSyncControl {
public:
    LipSyncControl();
    void fn_8007A7BC(ModelBase* model);  // 0x8007A7BC: moves the key position on and sets the motions

    // Inlined in 0x803E8A50.
    void SetData(const LipSyncData* data) {
        mData = data;
        mUnk04 = 0.0f;
    }
    // Inlined in 0x803E8698, the name is descriptive.
    const LipSyncData* GetData() const { return mData; }
    // Inlined in 0x803E8A50, the name is descriptive.
    bool IsEnd() const { return mData != 0 ? mUnk04 >= mData->mParams.size() : true; }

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
