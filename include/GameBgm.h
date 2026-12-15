// Auto-generated scaffold for GameBgm
// primary vtable: 0x8078A4F8  (5 virtuals)
// base:    atn::TaskBase
#pragma once
#ifndef SCAFFOLD_GAMEBGM
#define SCAFFOLD_GAMEBGM

#include "atn/TaskBase.h"

class GameBgm : public atn::TaskBase {
public:
    virtual ~GameBgm();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void DeleteCallBack(atn::Task* task);

private:
    unsigned char mPad18[0x48 - 0x18];
    int mField48;
};

#endif  // SCAFFOLD_GAMEBGM
