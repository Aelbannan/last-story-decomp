#ifndef MARKETTASK_H
#define MARKETTASK_H

#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"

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
    atn::SoundHandle mSound;     // +0x23C
    int mSoundTimer;             // +0x240, frames left before the sound is stopped
    atn::MindowsScopePtr mFolder;  // +0x244
};

#endif  // MARKETTASK_H
