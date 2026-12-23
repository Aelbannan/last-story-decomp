#pragma once
#ifndef GAMEUI_H
#define GAMEUI_H

#include "atn/D2A_Task.h"
#include "atn/Color.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)

class CharaTask;

class GameMessageWindow;
class GameTextMessageWindow;

class CharaTask;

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
        explicit Unk764(int a)  // inlined in 0x800E4278
            : mUnk00(a), mUnk04(-1), mUnk08(-1), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0) {}

        int mUnk00;  // +0x00
        int mUnk04;  // +0x04
        int mUnk08;  // +0x08
        int mUnk0C;  // +0x0C
        int mUnk10;  // +0x10
        int mUnk14;  // +0x14
        int mUnk18;  // +0x18
    };

    void fn_803E6BB4(CharaTask* chara);  // 0x803E6BB4, stores the target of the player
    // Weak functions in the game, emitted in GameTask.cpp. The names are unknown.
    GameMessageWindow* fn_8036E428() const { return mUnk263C; }      // 0x8036E428
    GameTextMessageWindow* fn_8036EE04() const { return mUnk2640; }  // 0x8036EE04

    static GameUI* GetInstance() { return instance_; }  // 0x80151210, descriptive name

    static GameUI* instance_;  // 0x8087F490

    // Forgets the character if it is shown at +0xD3C. Inlined at 0x805B9DE4, the name is descriptive.
    void RemoveChara(CharaTask* chara) {
        if (mUnkD50 == chara) {
            mUnkD40 = 0;
            mUnkD50 = 0;
            mUnkD44 = lbl_807C7030;
            mUnkD54 = 0;
            mUnkD58 = 0;
            mUnkD5C = 0.0f;
            mUnkD3C = 0;
        }
    }

    unsigned char mUnk48[0x6E0];  // +0x048
    int mUnk728;                  // +0x728, set each frame while a gmk::Trap holds the player
    unsigned char mUnk72C[0xC];   // +0x72C
    int mUnk738;                  // +0x738, set each frame by chr::ControlBreakOpen
    unsigned char mUnk73C[0xC];   // +0x73C
    Unk764 mUnk748;               // +0x748
    Unk764 mUnk764;               // +0x764
    unsigned char mUnk780[0x40];  // +0x780
    Unk764 mUnk7C0;               // +0x7C0 (0x800E4278)
    unsigned char mUnk7DC[0x80];  // +0x7DC
    // +0x85C, characters that can be aimed at (0x8010089C). The capacity is the room up to the next used member.
    atn::static_vector<CharaTask*, 28> mUnk85C;
    unsigned char mUnk8D0[0x238];  // +0x8D0
    atn::D2A_Task* mUnkB08[12];   // +0xB08, layouts of the view of the battlefield (0x803731E8)
    unsigned char mUnkB38[0x100];  // +0xB38
    int mUnkC38;                  // +0xC38, cleared before the marks of the event scripts are added (0x80398F98)
    unsigned char mUnkC3C[0x100];  // +0xC3C
    int mUnkD3C;                  // +0xD3C
    int mUnkD40;                  // +0xD40
    atn::Vector3 mUnkD44;         // +0xD44
    CharaTask* mUnkD50;           // +0xD50, character that is shown here
    int mUnkD54;                  // +0xD54
    int mUnkD58;                  // +0xD58
    float mUnkD5C;                // +0xD5C
    unsigned char mUnkD60[0x2C];  // +0xD60
    int mUnkD8C;                  // +0xD8C, 2 while a battle can be left with a button (0x8036CC90)
    unsigned char mUnkD90[0x18A8];  // +0xD90
    int mUnk2638;                 // +0x2638 (0x803A7D94), tested before 0x803E63D0 (0x8036F9E4)
    GameMessageWindow* mUnk263C;  // +0x263C, 0x8037135C calls its Close
    GameTextMessageWindow* mUnk2640;  // +0x2640, if set, event texts also go to 0x803E3BE8
    unsigned char mUnk2644[0x248];  // +0x2644
    atn::Color mUnk288C;          // +0x288C, color of a selected text (0x804A660C)
    atn::Color mUnk289C;          // +0x289C, the same for the second color of the text
    unsigned char mUnk28AC[0x4];  // +0x28AC
};

#endif  // GAMEUI_H
