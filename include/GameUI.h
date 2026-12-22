#pragma once
#ifndef GAMEUI_H
#define GAMEUI_H

#include "atn/Task.h"

// Battle screen task. Primary vtable 0x8078C58C (5 slots). Only the member used so far is listed.
class GameUI : public atn::Task {
public:
    virtual ~GameUI();           // slot 0 0x803CF79C
    virtual bool Query();        // slot 1 0x803CF8F0
    virtual void LoopExecute();  // slot 2 0x803CF938
    virtual void Draw();         // slot 3 0x803CFC74

    unsigned char mUnk48[0x6E0];  // +0x048
    int mUnk728;                  // +0x728, set each frame while a gmk::Trap holds the player
};

extern "C" GameUI* lbl_8087F490;  // GameUI::instance_ in the RSO

#endif  // GAMEUI_H
