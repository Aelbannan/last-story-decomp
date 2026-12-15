// Auto-generated scaffold for GameBgm
// primary vtable: 0x8078A4F8  (5 virtuals)
// base:    atn::TaskBase
#pragma once
#ifndef SCAFFOLD_GAMEBGM
#define SCAFFOLD_GAMEBGM

#include "atn/Task.h"

struct GameBgmSub {
    unsigned char mData[0xC];
};

struct GameBgmMember {
    unsigned char mPad0[8];
    GameBgmSub mSub;
};

class GameBgm : public atn::Task {
public:
    virtual ~GameBgm();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void DeleteCallBack(atn::Task* task);

private:
    int mField48;
    GameBgmMember mMembers[2];
};

#endif  // SCAFFOLD_GAMEBGM
