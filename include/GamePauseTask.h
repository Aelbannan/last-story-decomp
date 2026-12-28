#pragma once
#ifndef GAMEPAUSETASK_H
#define GAMEPAUSETASK_H

#include "MemoryTag.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"
#include "boost/function.h"

class GameCamera;
class GameTask;
class PlayerTask;

// sizeof 0x78. Constructor 0x803658B8, destructor 0x80376A0C, vtable 0x8078A394.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GamePauseTask : public atn::Task {
public:
    // Both are inlined at 0x80365E54.
    GamePauseTask(atn::Task* parent, GameTask* game, GameCamera& camera)
        : atn::Task(parent), mUnk48(game), mUnk4C(&camera), mUnk50(0), mUnk54(0), mUnk58(0) {}
    static GamePauseTask* SetTask(atn::Task* parent, GameTask* game, GameCamera& camera) {
        if (parent != 0) {
            return new (MEMORY_TAG_1, "", "", 0) GamePauseTask(parent, game, camera);
        }
        return 0;
    }
    // The destructor (slot 0, 0x80376A0C) is not declared; the game emits it behind the last function of GameTask.cpp.
    virtual void LoopExecute();  // slot 2, 0x80376804

    GameTask* mUnk48;             // +0x48, 0x80365E68
    GameCamera* mUnk4C;           // +0x4C, 0x80365E6C
    PlayerTask* mUnk50;                   // +0x50, 0x80365E70
    int mUnk54;                   // +0x54, 0x80365E74
    int mUnk58;                   // +0x58, 0x80365E78
    boost::function<void(int)> mUnk5C;  // +0x5C, called with mUnk54 (0x803769C4)
    atn::MindowsScopePtr mUnk70;  // +0x70, destroyed at 0x80376A54
    unsigned char mUnk74[0x4];    // +0x74, unknown
};

#endif  // GAMEPAUSETASK_H
