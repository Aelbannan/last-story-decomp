#ifndef MARKETTASK_H
#define MARKETTASK_H

#include "atn/Task.h"
#include "atn/Task.h"
#include "gmk/PlayEffectPart.h"

struct MarketEntry {
    unsigned char mPad00[4];
    int mField04;
    unsigned char mPad08[8];
};

class MarketTask : public atn::Task {
public:
    virtual ~MarketTask();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

private:
    int mField48;              // +0x48
    int mField4C;              // +0x4C
    float mField50;            // +0x50
    int mField54;              // +0x54
    unsigned int mCount58;     // +0x58
    MarketEntry mEntries[30];  // +0x5C
    gmk::PlayEffectSub mSub;   // +0x23C
    atn::Task* mScriptObject244; // +0x244
};

#endif  // MARKETTASK_H
