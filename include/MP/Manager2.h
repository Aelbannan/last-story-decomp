#pragma once
#ifndef MP_MANAGER2_H
#define MP_MANAGER2_H

#include "MemoryTag.h"
#include "atn/Task.h"
#include "atn/static_vector.h"

class CharaTask;

namespace MP {

class Manager2;

// One player, sizeof 0xD5C (0x802B592C). Descriptive name, the real one is unknown.
struct PlayerInfo {
    CharaTask* mChara;           // +0x000
    unsigned char mPad004[0xCC];
    unsigned int mUnk0D0_80 : 1;  // +0x0D0, tested before mChara is used (0x802B5840)
    unsigned int mUnk0D0_7F : 31;
    unsigned char mPad0D4[0xC88];
};
struct ListEntry;   // descriptive name, the real one is unknown; sizeof 0xB4

}  // namespace MP

extern "C" {
int fn_804EB1B0(MP::Manager2* manager);
MP::PlayerInfo* fn_804EB874(MP::Manager2* manager);
MP::PlayerInfo* fn_804EB7C8(MP::Manager2* manager, const CharaTask* chara);  // player of a character, 0 if none
MP::ListEntry* fn_804EB818(MP::Manager2* manager, const CharaTask* chara);   // entry of the second list, 0 if none
unsigned int fn_804D9C18(MP::Manager2* manager, MP::PlayerInfo* player, int);
void fn_804D8250(MP::Manager2* manager, MP::PlayerInfo* player, int);
void fn_804EA60C(MP::Manager2* manager, int seconds, int send);
int fn_804FB624(MP::Manager2* manager, int mode);
}

namespace MP {

// Vtable 0x807916E8, constructor 0x804D0328, sizeof 0x9A88 (0x80572EDC).
// Partial layout: only the fields read by other files are declared.
class Manager2 : public atn::Task {
public:
    static Manager2* Instance();  // 0x800F7F90, weak function in the game
    static Manager2* SetTask(atn::Task* parent);  // 0x80572EDC, inline (it is among the weak functions there)

    // The type name is unknown.
    struct Unk2B80 {
        unsigned char mUnk00[8];                 // +0x00, unknown
        atn::static_vector<PlayerInfo, 8> mUnk08;  // +0x08
    };

    explicit Manager2(atn::Task* parent);
    virtual ~Manager2();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    // Inlined in the menus; the names are descriptive. 0x804EB874 finds the local player.
    unsigned int CheckLocalPlayer(int arg) { return fn_804D9C18(this, fn_804EB874(this), arg); }
    void SendLocalPlayer(int arg) { fn_804D8250(this, fn_804EB874(this), arg); }
    // Inlined in 0x80149A30, name unknown.
    bool IsUnkA() const { return mUnk4FC == 30 && mUnk50C < 5; }
    // Inlined in 0x802B55B0.
    PlayerInfo* GetPlayer(int index) {
        if (index >= 0 && index < mPlayerNum) {
            return &mPlayers[index];
        }
        return 0;
    }
    void SetUnk5A4(int value) {
        mUnk5A4 = value;
        if (value > 6) {
            mUnk5A4 = 6;
        }
    }

    // Weak function in the game, emitted in GameTask.cpp.
    Unk2B80& fn_8037308C() { return mUnk2B80; }  // 0x8037308C

    // Inlined in 0x801004FC. Descriptive name.
    bool IsUnkMode() const { return mMode540 == 0 || mMode540 == 1; }

    unsigned char mPad48[0x4B4];
    int mUnk4FC;                  // +0x4FC, 0x801004FC compares it with 0x1E
    unsigned char mPad500[0xC];
    int mUnk50C;                  // +0x50C, below 5 the battle has not ended (?) (0x8010220C)
    unsigned char mPad510[0x30];
    int mMode540;                 // +0x540, 0..2; 2 disables the rule items
    unsigned char mPad544[0x20];
    int mUnk564;                  // +0x564, time limit in seconds, -1 for none (0x804EA60C)
    unsigned char mPad568[0x3C];
    int mUnk5A4;                  // +0x5A4
    unsigned char mPad5A8[0x8];
    int mUnk5B0;                  // +0x5B0
    unsigned char mPad5B4[0x14];
    float mUnk5C8;                // +0x5C8, factor for the correction of a position (0x80145334)
    unsigned char mPad5CC[0x18];
    PlayerInfo* mPlayers;         // +0x5E4
    int mPlayerNum;               // +0x5E8
    unsigned char mPad5EC[0x2594];
    Unk2B80 mUnk2B80;             // +0x2B80
    unsigned char mPad966C[0x350];
    unsigned char mUnk99BC;       // +0x99BC, set during BattleTask::fn_800FDE60 for lost HP (0x8012E540)
    unsigned char mPad99BD[0xCB];
};

}  // namespace MP

extern MP::Manager2* lbl_8087F610;

inline MP::Manager2* MP::Manager2::Instance() { return lbl_8087F610; }

inline MP::Manager2* MP::Manager2::SetTask(atn::Task* parent) {
    if (lbl_8087F610 == 0) {
        lbl_8087F610 = new (MEMORY_TAG_1, "", "", 0) Manager2(parent);
    }
    return lbl_8087F610;
}

#endif  // MP_MANAGER2_H
