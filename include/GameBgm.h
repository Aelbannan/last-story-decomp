#pragma once
#ifndef GAMEBGM_H
#define GAMEBGM_H

#include "atn/Bgm.h"
#include "atn/Task.h"

struct GameBgmSub {
    unsigned char mData[0xC];
};

struct GameBgmMember {
    unsigned char mPad0[8];
    GameBgmSub mSub;
};

// Plays the background music, sizeof 0xE8. Creator 0x8037C8C4, constructor 0x8037C934, vtable 0x8078A4F0.
class GameBgm : public atn::Task {
public:
    // One piece of music, sizeof 0x1C. The name is from LastWorld_tools.rso; that it is this type is an inference.
    struct BgmData {
        int mNumber;                 // +0x00, first argument of ChangeBgm
        int mUnk04;                  // +0x04, database record of the music (0x8037D5D0)
        float mUnk08;                // +0x08
        unsigned char mUnk0C[0x10];  // +0x0C, cleared by the constructor
    };

    explicit GameBgm(atn::Task* parent);
    virtual ~GameBgm();
    virtual bool Query();
    virtual void LoopExecute();

    int GetNumber() const { return mUnk84 != 0 ? mData[2].mNumber : mData[0].mNumber; }

    static GameBgm* instance_;  // 0x8087F448

private:
    int mField48;               // +0x48
    GameBgmMember mMembers[2];  // +0x4C, the two players; really atn::Bgm, constructed by 0x8004AD9C

public:
    atn::Bgm* mUnk74[2];  // +0x74, the players in +0x4C, swapped when the music changes (0x8037CC08)
    int mUnk7C;           // +0x7C, starts as 1
    int mUnk80;           // +0x80
    int mUnk84;           // +0x84, set while the music in mData[2] waits (0x8037D620)
    int mUnk88;           // +0x88
    BgmData mData[3];     // +0x8C
    float mUnkE0;         // +0xE0, last volume given to 0x8037D49C
    int mUnkE4;           // +0xE4
};

#endif  // GAMEBGM_H
