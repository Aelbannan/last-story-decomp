#pragma once
#ifndef CROSSBOWMENUTASK_H
#define CROSSBOWMENUTASK_H

#include "atn/Task.h"

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0x168. Creator 0x801E9398 with the constructor inlined in it, destructor 0x801E9464, vtable 0x8078298C.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class CrossbowMenuTask : public atn::Task {
public:
    explicit CrossbowMenuTask(atn::Task* parent);
    virtual ~CrossbowMenuTask();  // slot 0, 0x801E9464
    virtual bool Query();         // slot 1, 0x801E94D4
    virtual void LoopExecute();   // slot 2, 0x801E97E8
    virtual void Draw();          // slot 3, 0x801E996C

    // 0x801E9398. Named like the creators in LastWorld_tools.rso.
    static CrossbowMenuTask* SetTask(atn::Task* parent);

    atn::D2A_Task* mUnk48;       // +0x48, /data/d2anime/ui_bowgun_select.d2a
    int mUnk4C;                  // +0x4C, indexed at 0x801E96E4; length up to the next known member
    int mUnk50;                  // +0x50, indexed at 0x801E95DC; length up to the next known member
    int mUnk54[63];              // +0x54, indexed at 0x801E9830; length up to the next known member
    int mUnk150;                 // +0x150, 0x801E9418
    int mUnk154;                 // +0x154, 0x801E9420
    int mUnk158;                 // +0x158, 0x801E9424
    int mUnk15C;                 // +0x15C, 0x801E9428
    int mUnk160;                 // +0x160, 0x801E942C
    unsigned char mUnk164[0x4];  // +0x164, unknown
};

#endif  // CROSSBOWMENUTASK_H
