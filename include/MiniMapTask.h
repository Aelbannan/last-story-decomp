#pragma once
#ifndef MINIMAPTASK_H
#define MINIMAPTASK_H

#include "atn/PostFxChild.h"
#include "atn/Task.h"

struct MiniMapTaskField50 {
    char mPad[8];
};

struct MiniMapTaskEffect208 {
    char mPad[0x30];
};

struct MiniMapTaskField640 {
    char mPad[0x30];
};

struct MiniMapTaskTarget {
    char mPad00[0x38];
    unsigned int mFlags38;
    char mPad3C[0xC0];
    unsigned int mFieldFC;
};

struct MiniMapTaskFlags {
    char mPad00[4];
    unsigned int mFlags04;
};

class MiniMapTask : public atn::Task {
public:
    virtual MiniMapTask* Destroy(int flag);
    virtual void Render();
    virtual void Draw();
    virtual bool Query();

private:
    char mPad48[0x8];
    MiniMapTaskField50 mField50;
    atn::PostFxChild mChild58[9];
    MiniMapTaskEffect208 mField208;
    char mPad238[0x3A0];
    MiniMapTaskTarget* mTask5D8;
    char mPad5DC[0x64];
    MiniMapTaskField640 mField640;
    char mPad670[0xF4C];
    int mField15BC;
    char mPad15C0[0x4];
    atn::PostFxChild mChild15C4;
};

#endif  // MINIMAPTASK_H
