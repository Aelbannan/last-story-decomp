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

    unsigned char mPad48[0x74];
    // Written as one group; the first number is 1 or 2, the third the argument (0x804D60F0 and 0x804D2578).
    void fn_804D60F0(int a) {
        mUnk299C = 1;
        mUnk29A4 = a;
        mUnk29A0 = 0;
        mUnk29A8 = 0;
    }
    void SetUnk299C2(int a) {
        mUnk299C = 2;
        mUnk29A4 = a;
        mUnk29A0 = 0;
        mUnk29A8 = 0;
    }
    int GetUnkBC() const { return mUnkBC; }             // 0x804D6148
    bool IsUnkBC14() const { return mUnkBC == 0x14; }   // 0x804D6150
    int GetUnkC8() const { return mUnkC8; }             // 0x804D6648
    void SetUnkE8(int a) { mUnkE8 = a; }                // 0x804D65D8
    void fn_804D6018() { mUnkD8 = 1; }                  // 0x804D6018

    int mUnkBC;                  // +0xBC, screen
    int mUnkC0;                  // +0xC0
    int mUnkC4;                  // +0xC4
    int mUnkC8;                  // +0xC8
    unsigned char mPadCC[0xC];   // +0xCC
    int mUnkD8;                  // +0xD8
    unsigned char mPadDC[0xC];   // +0xDC
    int mUnkE8;                  // +0xE8
    unsigned char mPadEC[0x28B0];  // +0xEC
    int mUnk299C;                // +0x299C
    int mUnk29A0;                // +0x29A0
    int mUnk29A4;                // +0x29A4
    int mUnk29A8;                // +0x29A8
    unsigned char mPad29AC[4];   // +0x29AC
};

}  // namespace MP

extern MP::D2AMpMenu* lbl_8087F59C;

#endif  // MP_D2AMPMENU_H
