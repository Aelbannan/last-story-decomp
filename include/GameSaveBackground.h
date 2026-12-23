#pragma once
#ifndef GAMESAVEBACKGROUND_H
#define GAMESAVEBACKGROUND_H

#include "GameSaveLoadBackgroundCommon.h"

// sizeof 0x1A0. Constructor 0x803B8C6C, destructor 0x803B8FE8, vtable 0x8078B5A8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GameSaveWriteBuffer;

// First 0x20 bytes of the save file. Constructor 0x803CE3B8, filled by 0x803CE408, checked by 0x803CE44C.
struct GameSaveFileInfo {
    GameSaveFileInfo();

    int mUnk00;                 // +0x00, GameTask +0x10D0, valid from 0 to 999999
    int mUnk04;                 // +0x04, valid from 0 to 999
    short mUnk08;               // +0x08, Config +0x113C, valid from 0 to 16
    unsigned short mUnk0A;      // +0x0A, bit 0 is set with Config +0x1140
    unsigned char mUnk0C[0x14]; // +0x0C, cleared by the constructor
};

class GameSaveBackground : public GameSaveLoadBackgroundCommon {
public:
    explicit GameSaveBackground(atn::Task* parent);  // inlined in the creator
    virtual ~GameSaveBackground();  // slot 0, 0x803B8FE8
    virtual bool Query();           // slot 1, 0x803B8D10
    virtual void LoopExecute();     // slot 2, 0x803B8D3C

    // Both names are from LastWorld_tools.rso, matched by their parameters.
    void Start(const GameSaveWriteBuffer& buffer, int slot, int);                         // 0x803B8E60
    void Start(const char* name, const signed char* buffer, unsigned int size, int offset, int);  // 0x803B8F50

    unsigned char* mUnk158;       // +0x158, transfer buffer, +0x180 at 0x803B8DDC
    int mUnk15C;                  // +0x15C, 0x803B8CD8
    bool mUnk160;                 // +0x160, 0x803B8CDC
    unsigned char mUnk161[0x1F];  // +0x161, unknown
    GameSaveFileInfo mUnk180;     // +0x180, written to the start of the save file (0x803B8E04)
};

#endif  // GAMESAVEBACKGROUND_H
