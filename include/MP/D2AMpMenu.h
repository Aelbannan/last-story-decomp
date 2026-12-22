#pragma once
#ifndef MP_D2AMPMENU_H
#define MP_D2AMPMENU_H

#include "atn/Task.h"

namespace MP {

// Partial layout, sizeof 0x29B0 (0x804AE820).
class D2AMpMenu : public atn::Task {
public:
    virtual ~D2AMpMenu();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot5();
    virtual void Slot6();

    unsigned char mPad48[0x7C];
    int mUnkC4;                  // +0xC4
};

}  // namespace MP

extern MP::D2AMpMenu* lbl_8087F59C;

#endif  // MP_D2AMPMENU_H
