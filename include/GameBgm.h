// Auto-generated scaffold for GameBgm
// primary vtable: 0x8078A4F8  (5 virtuals)
// base:    atn::TaskBase
#pragma once
#ifndef SCAFFOLD_GAMEBGM
#define SCAFFOLD_GAMEBGM

#include "atn/Bgm.h"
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

    static GameBgm* instance_;  // 0x8087F448

private:
    int mField48;
    GameBgmMember mMembers[2];

public:
    int GetNumber() const { return mUnk84 != 0 ? mUnkC4 : mUnk8C; }

    atn::Bgm* mUnk74[2];            // +0x74
    unsigned char mUnk7C[8];        // +0x7C
    int mUnk84;                     // +0x84
    int mUnk88;                     // +0x88
    int mUnk8C;                     // +0x8C
    unsigned char mUnk90[0x34];     // +0x90
    int mUnkC4;                     // +0xC4
    unsigned char mUnkC8[0x18];     // +0xC8
    float mUnkE0;                   // +0xE0, last volume given to 0x8037D49C
    int mUnkE4;                     // +0xE4
};

#endif  // SCAFFOLD_GAMEBGM
