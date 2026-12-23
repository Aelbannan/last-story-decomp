#pragma once
#ifndef GAMESAVEBACKGROUND_H
#define GAMESAVEBACKGROUND_H

#include "GameSaveLoadBackgroundCommon.h"

struct GameSaveWriteBuffer;

// sizeof 0x1A0. Constructor 0x803B8C6C, destructor 0x803B8FE8, vtable 0x8078B5A8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.

// First 0x20 bytes of the save file. Constructor 0x803CE3B8, filled by 0x803CE408, checked by 0x803CE44C.
struct GameSaveFileInfo {
    GameSaveFileInfo();
    void fn_803CE408();  // copies the values of GameTask and Config
    void fn_803CE448();  // empty
    int fn_803CE44C();   // 1 if a value is not valid

    int mUnk00;                 // +0x00, GameTask +0x10D0, valid from 0 to 999999
    int mUnk04;                 // +0x04, valid from 0 to 999
    short mUnk08;               // +0x08, Config +0x113C, valid from 0 to 16
    unsigned short mUnk0A;      // +0x0A, bit 0 is set with Config +0x1140
    unsigned char mUnk0C[0x14]; // +0x0C, cleared by the constructor
};

class GameSaveBackground : public GameSaveLoadBackgroundCommon {
public:
    explicit GameSaveBackground(atn::Task* parent)
        : GameSaveLoadBackgroundCommon(parent), mBuffer(0), mSlot(-1), mWriteInfo(false) {
        mUnk148 = true;
    }
    virtual ~GameSaveBackground();  // slot 0, 0x803B8FE8
    virtual bool Query();           // slot 1, 0x803B8D10
    virtual void LoopExecute();     // slot 2, 0x803B8D3C

    static GameSaveBackground* SetTask(atn::Task* parent);  // 0x803B8C6C

    // Both names are from LastWorld_tools.rso, matched by their parameters.
    void Start(const GameSaveWriteBuffer& buffer, int slot, int a);                         // 0x803B8E60
    void Start(const char* name, const signed char* buffer, unsigned int size, int offset, int a);  // 0x803B8F50

    void SetWriteInfo(bool write) { mWriteInfo = write; }  // inlined in 0x80502460, the name is descriptive

private:
    const signed char* mBuffer;   // +0x158, data to write
    int mSlot;                    // +0x15C, slot that is written, -1 for none
    bool mWriteInfo;              // +0x160, the file information follows after the slot
    unsigned char mUnk161[0x1F];  // +0x161, unknown
    GameSaveFileInfo mInfo;       // +0x180, start of the save file, 32 byte aligned
};

#endif  // GAMESAVEBACKGROUND_H
