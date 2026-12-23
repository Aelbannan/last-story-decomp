#pragma once
#ifndef CHARAMOTIONCOMMAND_H
#define CHARAMOTIONCOMMAND_H

#include "atn/LH_MotionCommandData.h"

class CharaTask;

// sizeof 0x34, constructor 0x80120F5C, destructor 0x80121048, LoadRequest 0x801210B4.
class CharaMotionCommand {
public:
    CharaMotionCommand();
    ~CharaMotionCommand();

    void LoadRequest(const char* name);  // 0x801210B4
    int IsLoading();                     // 0x801210C4
    void fn_80121114(CharaTask* owner);  // 0x80121114, stores mUnk00
    void fn_80121E14(int a);             // 0x80121E14

    CharaTask* mUnk00;                  // +0x00
    int mUnk04;                         // +0x04, never written by the constructor
    int mUnk08;                         // +0x08, never written by the constructor
    int mUnk0C;                         // +0x0C
    unsigned char mUnk10;               // +0x10, initially 1
    unsigned char mUnk11;               // +0x11, initially 1
    unsigned char mUnk12;               // +0x12, initially 1
    atn::LH_MotionCommandData mUnk14;   // +0x14
    int mUnk20;                         // +0x20
    int mUnk24;                         // +0x24
    unsigned int mUnk28;                // +0x28, 4-byte effect handle (constructor 0x800CB360, destructor 0x800CB3A0)
    int mUnk2C;                         // +0x2C
    int mUnk30;                         // +0x30
};

#endif  // CHARAMOTIONCOMMAND_H
