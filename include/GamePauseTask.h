#pragma once
#ifndef GAMEPAUSETASK_H
#define GAMEPAUSETASK_H

#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"

class GameCamera;
class GameTask;

// sizeof 0x78. Constructor 0x803658B8, destructor 0x80376A0C, vtable 0x8078A394.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GamePauseTask : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk5C;

    GamePauseTask(GameTask* parent, GameCamera* camera);  // inlined at 0x80365E54
    virtual ~GamePauseTask();    // slot 0, 0x80376A0C
    virtual void LoopExecute();  // slot 2, 0x80376804

    GameTask* mUnk48;             // +0x48, 0x80365E68
    GameCamera* mUnk4C;           // +0x4C, 0x80365E6C
    int mUnk50;                   // +0x50, 0x80365E70
    int mUnk54;                   // +0x54, 0x80365E74
    int mUnk58;                   // +0x58, 0x80365E78
    Unk5C* mUnk5C;                // +0x5C, 0x80365E7C
    unsigned char mUnk60[0x10];   // +0x60, unknown; +0x60: address passed to virt at 0x803769C4
    atn::MindowsScopePtr mUnk70;  // +0x70, destroyed at 0x80376A54
    unsigned char mUnk74[0x4];    // +0x74, unknown
};

#endif  // GAMEPAUSETASK_H
