#pragma once
#ifndef ATN_WIIPAD_H
#define ATN_WIIPAD_H

#include "atn/Vector2.h"

namespace atn {

// Controller state, sizeof 0x40F8. Only the members used so far are listed.
class WiiPad {
public:
    static WiiPad* GetInstance() { return instance_; }
    Vector2 fn_800DF154(int port) const;  // 0x800DF154, place of the pointer on the screen

    static WiiPad* instance_;  // 0x8087F018

    unsigned char mUnk0000[0x3C18];  // +0x0000: unknown
    unsigned int mHold[4];           // +0x3C18: buttons down, per controller; the member names are descriptive
    unsigned int mTrigger[4];        // +0x3C28: buttons down since this frame
    unsigned int mRelease[4];        // +0x3C38: buttons up since this frame
    unsigned int mRepeat[4];         // +0x3C48
    unsigned char mUnk3C58[0x450];   // +0x3C58: unknown
    int mUnk40A8;                    // +0x40A8: set while the pointer can be used (0x800C6190)
    unsigned char mUnk40AC[0x34];    // +0x40AC: unknown
    int mUnk40E0;                    // +0x40E0: 0 while the home button menu is open
};

}  // namespace atn

#endif  // ATN_WIIPAD_H
