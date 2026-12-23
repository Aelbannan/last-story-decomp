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

    unsigned char mUnk48[0x20];   // +0x48
    int mUnk68;                   // +0x68, 0 once the dialog is answered with yes (0x8051F7D4)
    unsigned char mUnk6C[0x194];  // +0x6C
};

extern MenuCommonTask* lbl_8087F580;

#endif  // MENUCOMMONTASK_H
