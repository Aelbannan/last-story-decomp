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

    static MenuCommonTask* GetInstance();  // the instance is loaded before the arguments of a call (0x8051B774)

    // Is one of its windows open. Inlined in 0x8052BD00; the name is descriptive.
    bool IsOpen() const { return mUnk4C != 0 || mUnk54 != 0 || mUnk64 != 0; }

    unsigned char mUnk48[0x4];    // +0x48
    int mUnk4C;                   // +0x4C
    unsigned char mUnk50[0x4];    // +0x50
    int mUnk54;                   // +0x54
    unsigned char mUnk58[0xC];    // +0x58
    int mUnk64;                   // +0x64
    int mUnk68;                   // +0x68, 0 once the dialog is answered with yes (0x8051F7D4)
    unsigned char mUnk6C[0x194];  // +0x6C
};

extern MenuCommonTask* lbl_8087F580;

inline MenuCommonTask* MenuCommonTask::GetInstance() {
    return lbl_8087F580;
}

#endif  // MENUCOMMONTASK_H
