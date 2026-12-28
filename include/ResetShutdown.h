#pragma once
#ifndef RESETSHUTDOWN_H
#define RESETSHUTDOWN_H

namespace atn {
class FadeColor;
}

// Restarts the game, returns to the Wii Menu or turns the console off, sizeof 0x30 (0x80570C54). The class name is in the
// boost::bind type at 0x807561F4 (0x8047A4C8 binds 0x80570CFC to the instance), the names of the methods are
// descriptive.
class ResetShutdown {
public:
    static void CreateInstance();  // 0x80570C54, name descriptive: creates instance_, sets the callbacks of the reset and the power button
    ResetShutdown();            // inlined in 0x80570C54
    void Update();              // 0x80570CFC, name descriptive: once per frame and while the game waits
    // The three ask for one of the ends; with an argument it comes at once, without the fade.
    void RequestRestart(int isImmediate);  // 0x805714E0, name descriptive: OSRestart
    void RequestReturnToMenu(int isImmediate);  // 0x80571560, name descriptive: OSReturnToMenu
    void RequestReturnToDataManager(int isImmediate);  // 0x805715C8, name descriptive: OSReturnToDataManager
    // The same for OSShutdownSystem, inlined in 0x80570BD4 and 0x80570CFC. The name is descriptive.
    void RequestShutdown();

    static ResetShutdown* instance_;  // 0x8087F9A0

    int mUnk00;               // +0x00, 1: OSRestart
    int mUnk04;               // +0x04, 1: OSShutdownSystem (0x80570BD4)
    int mUnk08;               // +0x08, argument of the three functions
    int mUnk0C;               // +0x0C, 1: OSReturnToMenu
    int mUnk10;               // +0x10, 1: OSReturnToDataManager
    int mUnk14;               // +0x14, 1: the home button menu fades out (HBMStartBlackOut) and is still needed for the end
    atn::FadeColor* mUnk18;   // +0x18, fade before the end
    int mUnk1C;               // +0x1C, frames without input
    int mUnk20;               // +0x20, 1: end without a fade
    int mUnk24;               // +0x24, 1 while the save file is written; the two buttons have to wait
    int mUnk28;               // +0x28, 1: the reset button was pressed during that time
    int mUnk2C;               // +0x2C, 1: the same for the power button

private:
    // Inlined, the names are descriptive.
    void StopGame();   // no error messages, no sequence and no home button menu any more
    void StartFade();  // or the end at once if there can be no fade
};

#endif  // RESETSHUTDOWN_H
