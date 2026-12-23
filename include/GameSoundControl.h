#pragma once
#ifndef GAMESOUNDCONTROL_H
#define GAMESOUNDCONTROL_H

#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"

// sizeof 0x88. Creator 0x803CD9A8 with the constructor inlined in it, destructor 0x803CDA5C, vtable 0x8078BDD0.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GameSoundControl : public atn::Task {
public:
    explicit GameSoundControl(atn::Task* parent);
    virtual ~GameSoundControl();  // slot 0, 0x803CDA5C
    virtual void LoopExecute();   // slot 2, 0x803CDCA0

    // 0x803CD9A8. Named like the creators in LastWorld_tools.rso.
    static GameSoundControl* SetTask(atn::Task* parent);

    atn::MindowsScopePtr mUnk48;  // +0x48, destroyed at 0x803CDAA8
    int mUnk4C;                   // +0x4C, 0x803CDA20
    int mUnk50;                   // +0x50, 0x803CDA24
    int mUnk54;                   // +0x54, 0x803CDA28
    int mUnk58;                   // +0x58, 0x803CDA2C
    float mUnk5C;                 // +0x5C, 0x803CDA30
    int mUnk60;                   // +0x60, 0x803CDA34
    int mUnk64;                   // +0x64, 0x803CDA38
    unsigned char mUnk68[0x20];   // +0x68, unknown
};

#endif  // GAMESOUNDCONTROL_H
