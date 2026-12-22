#pragma once
#ifndef GAMEUI_H
#define GAMEUI_H

#include "atn/Task.h"

// Battle screen task. Primary vtable 0x8078C58C (5 slots). Sizeof 0x28B0 (0x803CE910).
// Only the members used so far are listed.
class GameUI : public atn::Task {
public:
    virtual ~GameUI();           // slot 0 0x803CF79C
    virtual bool Query();        // slot 1 0x803CF8F0
    virtual void LoopExecute();  // slot 2 0x803CF938
    virtual void Draw();         // slot 3 0x803CFC74

    static GameUI* instance_;  // 0x8087F490

    unsigned char mUnk48[0x6E0];  // +0x048
    int mUnk728;                  // +0x728, set each frame while a gmk::Trap holds the player
    unsigned char mUnk72C[0xC];   // +0x72C
    int mUnk738;                  // +0x738, set each frame by chr::ControlBreakOpen
    unsigned char mUnk73C[0x1F04];  // +0x73C
    int mUnk2640;                 // +0x2640, if set, event texts also go to 0x803E3BE8
    unsigned char mUnk2644[0x26C];  // +0x2644
};

#endif  // GAMEUI_H
