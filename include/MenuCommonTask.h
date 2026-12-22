#pragma once
#ifndef MENUCOMMONTASK_H
#define MENUCOMMONTASK_H

#include "atn/Task.h"

// Partial layout, sizeof 0x200 (0x804A29C4).
class MenuCommonTask : public atn::Task {
public:
    virtual ~MenuCommonTask();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    unsigned char mPad48[0x1B8];
};

extern MenuCommonTask* lbl_8087F580;

#endif  // MENUCOMMONTASK_H
