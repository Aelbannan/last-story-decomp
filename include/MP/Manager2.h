#pragma once
#ifndef MP_MANAGER2_H
#define MP_MANAGER2_H

#include "MemoryTag.h"
#include "MP/Text.h"
#include "atn/SimpleVector.h"
#include "atn/Task.h"
#include "atn/static_vector.h"

class CharaTask;

namespace MP {

class Manager2;

// One player, sizeof 0xD5C (0x802B592C). Descriptive name, the real one is unknown.
struct PlayerInfo {
    CharaTask* mChara;           // +0x000
    unsigned char mPad004[0xAC];
    int mCharaId;                 // +0x0B0, character number, -1 for none (0x804C1EDC)
    unsigned char mPad0B4[0x18];
    unsigned char mId;            // +0x0CC, number of the console (0x804BC4EC)
    unsigned char mPad0CD[3];
    unsigned int mUnk0D0_80 : 1;  // +0x0D0, the entry is in use; tested before mChara is used (0x802B5840)
    unsigned int mUnk0D0_40 : 1;  // set for the local player (0x804C1CBC)
    unsigned int mUnk0D0_20 : 1;
    unsigned int mReady : 1;      // 0x804BE614, 0x804BD0E8
    unsigned int mUnk0D0_08 : 2;
    unsigned int mTeam : 4;       // 0x804DD9E0
    unsigned int mUnk0D1 : 10;
    unsigned int mUnk0D2 : 2;     // 0x804BCF2C
    unsigned int mMapVote : 4;    // 0x804BED2C, map wanted by the player
    unsigned int mMapNumber : 4;  // 0x804C2610, map chosen by the host
    unsigned int mUnk0D3 : 2;
    unsigned char mPad0D4[0xC88];
};
// Voice message of the online game, sizeof 0x1C (0x804C54FC). The names are descriptive.
struct PlayMessage {
    // Null texts are never returned.
    const wchar_t* GetText() const { return mText != 0 ? mText : lbl_808813D0; }

    unsigned int mSound;         // +0x00, number for atn::SE::Play (0x804CA200)
    unsigned int mGroups : 24;   // +0x04, one bit for each group of the message menu (0x804CCA7C)
    unsigned int mUnk04 : 8;
    unsigned int mSpeaker : 8;   // +0x08, category of the speaker, 19 for all (0x804CC27C)
    unsigned int mUnk08 : 24;
    int mUnk0C;                  // +0x0C
    int mCharaId;                // +0x10, 0 for none (0x804CC244)
    int mUnk14;                  // +0x14
    const wchar_t* mText;        // +0x18
};

// All messages by category, sizeof 0x100, constructed at 0x804D059C. The names are descriptive.
class PlayMessageTable {
public:
    enum {
        CATEGORY_COUNT = 20,
        CATEGORY_ALL = 21  // the index runs through the first 20 categories
    };

    PlayMessage* Get(int category, int index);  // 0x804C54FC
    int GetCount(int category) const {
        if (category < 0 || CATEGORY_ALL < category) {
            return 0;
        }
        if (category < CATEGORY_ALL) {
            return mMessages[category].size();
        }
        int count = 0;
        for (int i = 0; i < CATEGORY_COUNT; i++) {
            count += mMessages[i].size();
        }
        return count;
    }

private:
    atn::SimpleVector<PlayMessage> mMessages[21];  // +0x00
    char* mUnkFC;                                  // +0xFC, freed with delete[] (0x804D23A8)
};

inline PlayMessage* PlayMessageTable::Get(int category, int index) {
    if (category < 0 || CATEGORY_ALL < category) {
        return 0;
    }
    if (category < CATEGORY_ALL) {
        if (index < 0 || (int)mMessages[category].size() <= index) {
            return 0;
        }
        return &mMessages[category][index];
    }
    if (index < 0) {
        return 0;
    }
    int i;
    for (i = 0; i < CATEGORY_COUNT && mMessages[i].size() <= index; i++) {
        index -= mMessages[i].size();
    }
    if (i < CATEGORY_COUNT) {
        return Get(i, index);
    }
    return 0;
}

// Record of the table below, sizeof 0x14. Descriptive name.
struct RankData {
    int mUnk00;                // +0x00
    int mLimit;                // +0x04: the record is for values below it
    unsigned char mUnk08[12];  // +0x08
};

// Table searched by 0x805075C8, sizeof 8. Descriptive name.
struct RankTable {
    int mCount;         // +0x0
    RankData* mRanks;   // +0x4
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
    // Player on a console, 0 if none. Inlined in the menus (0x804BC4BC).
    PlayerInfo* FindPlayer(unsigned char id) {
        for (int i = 0; i < mPlayerNum; i++) {
            PlayerInfo* player = &mPlayers[i];
            if (player->mUnk0D0_80 == 1 && id == player->mId) {
                return player;
            }
        }
        return 0;
    }
    short GetUnk508() const { return mUnk508; }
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
    unsigned char mPad500[0x8];
    short mUnk508;                // +0x508, time until the start, -1 for none (0x804BE40C)
    unsigned char mPad50A[2];
    int mUnk50C;                  // +0x50C, below 5 the battle has not ended (?) (0x8010220C)
    unsigned char mPad510[0x4];
    int mUnk514;                  // +0x514
    unsigned char mPad518[0x24];
    int mUnk53C;                  // +0x53C
    int mMode540;                 // +0x540, 0..2; 2 disables the rule items
    unsigned char mPad544[0x18];
    int mUnk55C;                  // +0x55C
    unsigned char mPad560[0x4];
    int mUnk564;                  // +0x564, time limit in seconds, -1 for none (0x804EA60C)
    unsigned char mPad568[0x3C];
    int mUnk5A4;                  // +0x5A4
    unsigned char mPad5A8[0x8];
    int mUnk5B0;                  // +0x5B0
    unsigned char mUnk5B4;        // +0x5B4, flags (0x804C08DC)
    unsigned char mPad5B5[0x13];
    float mUnk5C8;                // +0x5C8, factor for the correction of a position (0x80145334)
    unsigned char mPad5CC[0x18];
    PlayerInfo* mPlayers;         // +0x5E4
    int mPlayerNum;               // +0x5E8
    unsigned char mPad5EC[0x24];
    RankTable mUnk610;            // +0x610
    unsigned char mPad618[0x2438];
    PlayMessageTable& GetMessages() { return mMessages; }
    PlayMessageTable mMessages;   // +0x2A50
    unsigned char mPad2B50[0x30];
    Unk2B80 mUnk2B80;             // +0x2B80
    unsigned char mPad966C[0x330];
    unsigned char mUnk999C;       // +0x999C, set when the game starts (0x804BF128)
    unsigned char mPad999D[0x1F];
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
