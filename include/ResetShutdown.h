#pragma once
#ifndef RESETSHUTDOWN_H
#define RESETSHUTDOWN_H

namespace atn {
class FadeColor;
}

// Restarts the game, returns to the Wii Menu or turns the console off, sizeof 0x30 (0x80570C54). The class name is in the
// boost::bind type at 0x807561F4 (0x8047A4C8 binds 0x80570CFC to the instance), the names of the methods are unknown.
class ResetShutdown {
public:
    static void fn_80570C54();  // 0x80570C54: creates instance_, sets the callbacks of the reset and the power button
    void fn_80570CFC();         // 0x80570CFC: once per frame and while the game waits
    // The three ask for one of the ends; the argument is kept in mUnk08.
    void fn_805714E0(int arg0);  // 0x805714E0: OSRestart
    void fn_80571560(int arg0);  // 0x80571560: OSReturnToMenu
    void fn_805715C8(int arg0);  // 0x805715C8: OSReturnToDataManager

    static ResetShutdown* instance_;  // 0x8087F9A0

    int mUnk00;               // +0x00, 1: OSRestart
    int mUnk04;               // +0x04, 1: OSShutdownSystem (0x80570BD4)
    int mUnk08;               // +0x08, argument of the three functions
    int mUnk0C;               // +0x0C, 1: OSReturnToMenu
    int mUnk10;               // +0x10, 1: OSReturnToDataManager
    int mUnk14;               // +0x14
    atn::FadeColor* mUnk18;   // +0x18
    int mUnk1C;               // +0x1C
    int mUnk20;               // +0x20
    int mUnk24;               // +0x24, 1 while the save file is written; the two buttons have to wait
    int mUnk28;               // +0x28, 1: the reset button was pressed during that time
    int mUnk2C;               // +0x2C, 1: the same for the power button
};

#endif  // RESETSHUTDOWN_H
