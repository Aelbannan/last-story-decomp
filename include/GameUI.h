#pragma once
#ifndef GAMEUI_H
#define GAMEUI_H

#include "atn/Task.h"

class GameMessageWindow;
class GameTextMessageWindow;

// Battle screen task. Primary vtable 0x8078C58C (5 slots). Sizeof 0x28B0 (0x803CE910).
// Only the members used so far are listed.
class GameUI : public atn::Task {
public:
    virtual ~GameUI();           // slot 0 0x803CF79C
    virtual bool Query();        // slot 1 0x803CF8F0
    virtual void LoopExecute();  // slot 2 0x803CF938
    virtual void Draw();         // slot 3 0x803CFC74

    // Button help of an action, sizeof 0x1C. Built and copied at 0x802ADCDC.
    struct Unk764 {
        // Inlined at 0x8045EE20 and 0x802C5FD0.
        Unk764() : mUnk00(-1), mUnk04(-1), mUnk08(-1), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0) {}
        Unk764(int a, int b) : mUnk08(-1), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0) {
            mUnk00 = a;
            mUnk04 = b;
        }

        int mUnk00;  // +0x00
        int mUnk04;  // +0x04
        int mUnk08;  // +0x08
        int mUnk0C;  // +0x0C
        int mUnk10;  // +0x10
        int mUnk14;  // +0x14
        int mUnk18;  // +0x18
    };

    void fn_803E6BB4(CharaTask* chara);  // 0x803E6BB4, stores the target of the player
    static GameUI* instance_;  // 0x8087F490

    unsigned char mUnk48[0x6E0];  // +0x048
    int mUnk728;                  // +0x728, set each frame while a gmk::Trap holds the player
    unsigned char mUnk72C[0xC];   // +0x72C
    int mUnk738;                  // +0x738, set each frame by chr::ControlBreakOpen
    unsigned char mUnk73C[0x28];  // +0x73C
    Unk764 mUnk764;               // +0x764
    unsigned char mUnk780[0x4B8];  // +0x780
    int mUnkC38;                  // +0xC38, cleared before the marks of the event scripts are added (0x80398F98)
    unsigned char mUnkC3C[0x19FC];  // +0xC3C
    int mUnk2638;                 // +0x2638 (0x803A7D94)
    GameMessageWindow* mUnk263C;  // +0x263C, messages and answers of the event scripts
    GameTextMessageWindow* mUnk2640;  // +0x2640, texts of the event scripts; if set, event texts also go to 0x803E3BE8
    unsigned char mUnk2644[0x26C];  // +0x2644
};

#endif  // GAMEUI_H
