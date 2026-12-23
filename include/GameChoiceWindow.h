#pragma once
#ifndef GAMECHOICEWINDOW_H
#define GAMECHOICEWINDOW_H

#include "atn/Task.h"

namespace atn {
class D2A_TaskInstanceBase_32__8_;
}  // namespace atn

// sizeof 0x88. Constructor 0x803B434C, destructor 0x803B443C, vtable 0x8078B4D0.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GameChoiceWindow : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk60;

    explicit GameChoiceWindow(atn::Task* parent);
    virtual ~GameChoiceWindow();  // slot 0, 0x803B443C
    virtual bool Query();         // slot 1, 0x803B4494
    virtual void LoopExecute();   // slot 2, 0x803B4564

    int mUnk48;                                // +0x48, 0x803B4378
    atn::D2A_TaskInstanceBase_32__8_* mUnk4C;  // +0x4C, /data/d2anime/ui_select_4.d2a
    atn::D2A_TaskInstanceBase_32__8_* mUnk50;  // +0x50, /data/d2anime/ui_select_4_l.d2a
    atn::D2A_TaskInstanceBase_32__8_* mUnk54;  // +0x54, /data/d2anime/ui_select_4_r.d2a
    atn::D2A_TaskInstanceBase_32__8_* mUnk58;  // +0x58, /data/d2anime/ui_select_4_u.d2a
    atn::D2A_TaskInstanceBase_32__8_* mUnk5C;  // +0x5C, /data/d2anime/ui_select_4_d.d2a
    Unk60* mUnk60;                             // +0x60, 0x803B4418
    int mUnk64;                                // +0x64, 0x803B47E8
    int mUnk68;                                // +0x68, 0x803B4828
    int mUnk6C;                                // +0x6C, 0x803B4868
    int mUnk70;                                // +0x70, 0x803B48A8
    int mUnk74;                                // +0x74, 0x803B4390
    int mUnk78;                                // +0x78, 0x803B4394
    int mUnk7C;                                // +0x7C, 0x803B4398
    int mUnk80;                                // +0x80, 0x803B439C
    int mUnk84;                                // +0x84, 0x803B4684
};

#endif  // GAMECHOICEWINDOW_H
