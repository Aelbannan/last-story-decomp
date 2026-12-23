#pragma once
#ifndef MP_MANAGER2_H
#define MP_MANAGER2_H

#include <string.h>
#include <types.h>
#include <wchar.h>

#include "CostumeEditParam.h"
#include "Inventory.h"
#include "MP/SaveLoad.h"
#include "MP/Text.h"
#include "MemoryTag.h"
#include "atn/Camera.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/net/Manager.h"
#include "atn/static_string.h"
#include "atn/static_vector.h"
#include "db/CharaParam.h"
#include "std/list.h"
#include "std/vector.h"

class CharaTask;
class GameTask;
class PlayerTask;

namespace atn {
class FadeColor;
class MindowsListener;
}  // namespace atn

class GimmickCommon;

namespace gmk {
struct ScriptParam;
}

extern "C" int fn_8050CDAC();

namespace MP {

class Manager2;

// The names of all structures, members and inline methods in this file are descriptive; the real ones are unknown.
// Only MP::Manager2 itself is in the RTTI (0x80791710). Functions without a proven name keep their address.

enum GameMode {
    GAME_MODE_PLAYER = 0,  // everyone alone
    GAME_MODE_TEAM = 1,
    GAME_MODE_RAID = 2     // together against enemies
};

enum {
    PLAYER_MAX = 8,
    PLAYER_ID_NONE = 0xFF,
    TEAM_NONE = 3,         // result of 0x804EAFFC without a player
    PENDING_MAX = 32
};

// Values of StateMachine::mState. The labels are in the string pool of the file (0x804FAF4C).
enum State {
    STATE_INIT = 0,        // the names of the debug text are INIT, INIT3 = 3, WAIT_INIT = 5, OFFLINE = 7, REGISTER = 8,
                           // WAIT_REG = 9, MENU, WAIT_JOIN, LOBBY, LOAD = 18, WAIT_LOAD, WAIT_SYNC = 26, PLAY = 30,
                           // PLAY_END, FINISH = 33 and RANK_... = 38 to 42 (0x804F8468)
    STATE_MENU = 10,
    STATE_LOBBY = 12,
    STATE_PLAY = 30,
    STATE_ERROR = 43
};

// Message that was sent and waits for its answer, sizeof 0x18.
struct PendingMessage {
    enum { WAIT = 0, ANSWERED = 1, FAILED = -1, UNKNOWN = -2 };

    PendingMessage() : mState(WAIT) {}

    int mUsed;               // +0x00
    int mState;              // +0x04
    int mTime;               // +0x08, frames that are left
    int mUnk0C[2];           // +0x0C
    unsigned char mPlayer;   // +0x14
    unsigned char mSequence; // +0x15
};

// Rules of a match, sizeof 0x5C.
struct MatchRule {
    MatchRule()
        : mStage(10), mUnk560(0), mUnk564(300), mScoreLimit(50), mRandom(0), mUnk59C(-1), mUnk5A0(6), mUnk5A8(0),
          mUnk5AC(0), mUnk5B0(1), mUnk5B4(0) {
        memset(mUnk56C, 0, sizeof(mUnk56C));
        memset(mUnk58C, 0, sizeof(mUnk58C));
        mUnk5A4 = 0;
    }

    // The numbers in the names are the offsets in Manager2.
    int mStage;             // +0x00
    int mUnk560;            // +0x04
    int mUnk564;            // +0x08, "Time limit" in seconds, -1 for none
    int mScoreLimit;        // +0x0C, "Score limit"
    int mUnk56C[8];         // +0x10
    int mUnk58C[3];         // +0x30
    int mRandom;            // +0x3C
    int mUnk59C;            // +0x40
    int mUnk5A0;            // +0x44
    int mUnk5A4;            // +0x48
    int mUnk5A8;            // +0x4C
    int mUnk5AC;            // +0x50
    int mUnk5B0;            // +0x54
    unsigned char mUnk5B4;  // +0x58, flags (0x804C08DC)
};

struct ProfileData;
struct GameServer;

// Functions that the network thread calls, sizeof 0x28; passed to 0x8050CF20. The name is descriptive.
struct NetCallbacks {
    NetCallbacks()
        : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0), mUnk1C(0), mUnk20(0), mUnk24(0) {
    }

    typedef int (*ReceiveFunc)(unsigned int id, const unsigned char* data, unsigned int size);
    typedef void (*Func)();
    typedef int (*SaveFunc)(atn::net::Manager::UserData* list, int size);
    typedef int (*StateFunc)();
    typedef int (*ProfileFunc)(ProfileData* data, int write);
    typedef int (*ServerFunc)(const GameServer* server);
    typedef int (*AcceptFunc)(const unsigned char* data);

    int mUnk00;   // +0x00, without the service for the friends
    int mUnk04;   // +0x04
    ReceiveFunc mUnk08;  // +0x08, 0x804EE044
    ProfileFunc mUnk0C;  // +0x0C, 0x804ED76C
    ServerFunc mUnk10;  // +0x10, 0x804EDB10
    AcceptFunc mUnk14;  // +0x14, 0x804EDCD0
    SaveFunc mUnk18;   // +0x18, 0x804F7ECC
    SaveFunc mUnk1C;   // +0x1C, 0x804F7EF4
    StateFunc mUnk20;  // +0x20, 0x804F7F1C
    StateFunc mUnk24;  // +0x24, 0x804F7F38
};

// Scores of all players, sizeof 0x754. Constructor 0x8050B9A8. The name is descriptive.
class Ranking {
public:
    Ranking() : mUnk00(0), mUnk734(0) {
        mUnk04 = -1;
        mUnk08 = -1;
        mUnk0C = -1;
        mUnk10 = -1;
    }

    struct Entry {
        // The better one comes first, inlined in std::sort (0x804F62DC).
        bool operator<(const Entry& other) const {
            if (mScore != other.mScore) {
                return mScore > other.mScore;
            }
            if (mUnk10 != other.mUnk10) {
                return mUnk10 < other.mUnk10;
            }
            if (mUnk04 != other.mUnk04) {
                return mUnk04 < other.mUnk04;
            }
            if (mUnk18 != other.mUnk18) {
                return mUnk18 < other.mUnk18;
            }
            return this < &other;
        }

        unsigned int mPlace;  // +0x00
        int mUnk04;           // +0x04
        int mScore;           // +0x08
        int mUnk0C;           // +0x0C
        unsigned int mUnk10;  // +0x10
        int mUnk14;           // +0x14
        unsigned int mUnk18;  // +0x18
    };

    int GetUnk00() const { return mUnk00; }  // 0x804D5FA4
    void SetUnk00(int state) {               // 0x804D65E0
        if (state == 2) {
            fn_8050CDAC();
        }
        if (state == 2 && mUnk738[6] != -1) {
            (&mUnk04)[mUnk738[6]] = -1;
        }
        mUnk00 = state;
    }

    int mUnk00;                              // +0x000
    int mUnk04;                              // +0x004
    int mUnk08;                              // +0x008
    int mUnk0C;                              // +0x00C
    int mUnk10;                              // +0x010
    atn::static_vector<Entry, 65> mEntries;  // +0x014
    int mUnk734;                             // +0x734
    int mUnk738[7];                          // +0x738
};

// sizeof 0x10
struct StateMachine {
    StateMachine() : mState(0), mPrevState(0) {}

    void fn_804FB224(int state);
    // Assignment and conversion like a number; 0x804D16A0 and 0x804D5F08.
    StateMachine& operator=(int state) {
        fn_804FB224(state);
        return *this;
    }
    operator int() const { return mState; }
    int GetState() const { return mState; }  // 0x804D5FAC

    int mState;      // +0x00
    int mPrevState;  // +0x04
    int mUnk08;      // +0x08
    short mUnk0C;    // +0x0C, time until the start in the lobby, -1 for none (0x804BE40C)
    short mUnk0E;    // +0x0E
};

// The part of Equip that is sent with the message 0x1009, sizeof 0x4C.
struct EquipBase {
    EquipBase() : mNumber(-1), mUnk04_8000(0), mOptions(-1) {}

    int mNumber;                      // +0x00, EquipParam::mNumber, or -1
    unsigned short mUnk04_8000 : 1;   // +0x04, has it colours
    unsigned short mUnk04_4000 : 1;
    unsigned short mUnk04_3FC0 : 8;
    unsigned short mUnk04_003F : 6;
    unsigned int mOptions;            // +0x08, for CostumeEditParam::mOptions (0x80564FA8)
    Inventory::UnkD380 mUnk0C;        // +0x0C
};

// One piece of the equipment of a character, sizeof 0x314.
struct Equip : EquipBase {
    CostumeEditParam mParam;  // +0x04C, colours
};

// Status of a player that is sent to the others, sizeof 0x7C.
struct PlayerStatus {
    PlayerStatus() { memset(this, 0, sizeof(*this)); }

    int mUnk00;       // +0x00
    int mUnk04;       // +0x04
    float mUnk08;     // +0x08
    float mUnk0C;     // +0x0C
    float mUnk10;     // +0x10
    float mUnk14;     // +0x14
    float mUnk18;     // +0x18
    float mUnk1C;     // +0x1C
    int mUnk20;       // +0x20
    int mUnk24[16];   // +0x24
    int mUnk64[6];    // +0x64
};

// sizeof 0x1C
struct PlayerSetting {
    int mChara;     // +0x00, number of the character
    int mUnk04[2];  // +0x04
    int mUnk0C;     // +0x0C
    int mUnk10[2];  // +0x10
    int mUnk18;     // +0x18
};

// A number that only changes during a match.
struct PlayerScore {
    void fn_8050128C(int value);
    void Add(int value) {
        int score = mScore + value;
        fn_8050128C(score > 0 ? score : 0);
    }

    int GetScore() const { return mScore; }  // 0x804D65A0

    int mScore;  // +0x00
};

// The flags of a player as they are sent.
union PlayerFlags {
    unsigned int mValue;
    struct {
        unsigned int mValid : 1;
        unsigned int mUnk0D0_40000000 : 1;
        unsigned int mUnk0D0_20000000 : 1;
        unsigned int mReady : 1;
        unsigned int mLoaded : 1;
        unsigned int mPlayEnd : 1;
        unsigned int mTeam : 4;
        unsigned int mUnk0D0_003FC000 : 8;
        unsigned int mUnk0D0_00002000 : 1;
        unsigned int mUnk0D0_00001000 : 1;
        unsigned int mUnk0D0_00000C00 : 2;
        unsigned int mMapVote : 4;    // map wanted by the player (0x804BED2C)
        unsigned int mMapNumber : 4;  // map chosen by the host (0x804C2610)
        unsigned int mUnk0D0_00000002 : 1;
        unsigned int mUnk0D0_00000001 : 1;
    };
};

// What PlayerInfo and ListEntry have in common (0x805011D0 takes both).
struct CharaSlot {
    CharaSlot() : mChara(0) {}

    CharaTask* mChara;     // +0x00
    CharaIdTable mUnk004;  // +0x04
    PlayerStatus mStatus;  // +0x34
};

// One player, sizeof 0xD5C (0x802B592C), constructor 0x804D16FC, destructor 0x804D1FDC.
struct PlayerInfo : CharaSlot {
    PlayerInfo() {
        for (int i = 0; i < 4; i++) {
            mWeapon[i] = -1;
        }
        fn_804D1F70();
    }
    ~PlayerInfo() {}  // 0x804D1FDC

    // 0x804D1F70
    void fn_804D1F70() {
        mId = PLAYER_ID_NONE;
        mScore.fn_8050128C(0);
        mFlags = 0;
        mSetting.mChara = 0;
        mUnkD48 = 0;
        mUnkD50 = -1;
        mUnkD4C = 0;
        mUnkD53 = 0;
        mUnkD54 = -1;
        mUnkD58 = 0;
        mPrevChara = 0;
        mPrevFlags = 0;
    }

    unsigned char GetNextSequence() { return mSequence++; }  // 0x804D64B8

    PlayerSetting mSetting;       // +0x0B0
    unsigned char mId;            // +0x0CC, console in the low half, number of a computer player in the high half
    union {
        unsigned int mFlags;      // +0x0D0
        struct {
            unsigned int mValid : 1;
            unsigned int mUnk0D0_40000000 : 1;
            unsigned int mUnk0D0_20000000 : 1;
            unsigned int mReady : 1;
            unsigned int mLoaded : 1;
            unsigned int mPlayEnd : 1;
            unsigned int mTeam : 4;
            unsigned int mUnk0D0_003FC000 : 8;
            unsigned int mUnk0D0_00002000 : 1;
            unsigned int mUnk0D0_00001000 : 1;
            unsigned int mUnk0D0_00000C00 : 2;
            unsigned int mMapVote : 4;    // map wanted by the player (0x804BED2C)
            unsigned int mMapNumber : 4;  // map chosen by the host (0x804C2610)
            unsigned int mUnk0D0_00000002 : 1;
            unsigned int mUnk0D0_00000001 : 1;
        };
    };
    union {
        unsigned int mPrevFlags;  // +0x0D4
        struct {
            unsigned int mUnk0D4_FC000000 : 6;
            unsigned int mPrevTeam : 4;
            unsigned int mUnk0D4_003FFFFF : 22;
        };
    };
    int mPrevChara;               // +0x0D8
    PlayerScore mScore;           // +0x0DC
    int mUnkE0;                   // +0x0E0
    int mUnkE4;                   // +0x0E4
    Equip mEquip0;                // +0x0E8, the slots 0 to 3; no array, their constructors are inlined in 0x804D16FC
    Equip mEquip1;                // +0x3FC
    Equip mEquip2;                // +0x710
    Equip mEquip3;                // +0xA24
    int mWeapon[4];               // +0xD38
    int mUnkD48;                  // +0xD48
    int mUnkD4C;                  // +0xD4C
    short mUnkD50;                // +0xD50
    unsigned char mSequence;      // +0xD52
    unsigned char mUnkD53;        // +0xD53
    int mUnkD54;                  // +0xD54
    int mUnkD58;                  // +0xD58, sort key
};

// How a character is named in a message: nobody, a player by its id or an entry of the list by its index.
struct TargetId {
    enum { NONE = 1, PLAYER = 2, ENTRY = 3 };

    unsigned char mType;  // +0x00
    unsigned char mId;    // +0x01
};

// Enemy or gimmick character that all consoles know by its index, sizeof 0xB4.
struct ListEntry : CharaSlot {
    unsigned int mValid : 1;      // +0xB0
    unsigned int mUnkB0_7FFFFFFF : 31;
};

// sizeof 0x8C, at +0x610
struct LevelTable {
    LevelTable() { memset(this, 0, sizeof(*this)); }

    // Record of the table, sizeof 0x14.
    struct Level {
        int mUnk00;  // +0x00, number for MP::Text (0x804FA890)
        int mLimit;  // +0x04: the record is for values below it (0x805075C8)
        int mUnk08;  // +0x08
        int mUnk0C;  // +0x0C
        int mUnk10;  // +0x10
    };

    atn::SimpleArray<Level> mLevels;  // +0x00
    int mUnk08[33];                // +0x08
};

// sizeof 0x104
struct ItemTableEntry {
    ItemTableEntry() { memset(this, 0, sizeof(*this)); }

    int mUnk00;        // +0x00
    int mIds[32];      // +0x04
    int mWeights[32];  // +0x84
};

// Contents of item_table.csv, sizeof 0x2084
struct ItemTable {
    ItemTable() : mCount(0) {}

    int mCount;                    // +0x0000
    ItemTableEntry mEntries[32];   // +0x0004
};

// sizeof 0x44
struct WaveTableEntry {
    WaveTableEntry() : mUnk00(0) {}

    int mUnk00;      // +0x00
    int mUnk04[16];  // +0x04
};

// Contents of wave_table.csv, sizeof 0x198
struct WaveTable {
    WaveTableEntry mEntries[6];
};

// Voice message of the online game, sizeof 0x1C (0x804C54FC). The names are descriptive.
struct PlayMessage {
    ~PlayMessage() {}  // the original has the destructor (0x804D1414 calls it for every element)

    // Null texts are never returned.
    const wchar_t* GetText() const { return mText != 0 ? mText : lbl_808813D0; }

    unsigned int mSound;         // +0x00, number for atn::SE::Play (0x804CA200)
    unsigned int mGroups : 24;   // +0x04, one bit for each group of the message menu (0x804CCA7C)
    unsigned int mUnk04 : 8;
    unsigned int mSpeaker : 8;   // +0x08, category of the speaker, 19 for all (0x804CC27C)
    unsigned int mUnk08 : 24;
    short mTime;                 // +0x0C, how long it is shown (0x804F50E0)
    short mUnk0E;                // +0x0E
    int mCharaId;                // +0x10, 0 for none (0x804CC244)
    int mUnk14;                  // +0x14
    const wchar_t* mText;        // +0x18
};

// All messages by category, sizeof 0x100, constructed at 0x804D059C. The names are descriptive.
class PlayMessageTable {
public:
    PlayMessageTable() : mText(0) {}
    ~PlayMessageTable() {
        delete[] mText;
        mText = 0;
    }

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
    wchar_t* mText;                                // +0xFC, freed with delete[] (0x804D23A8)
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

// Result of a match, sizeof 0x6B34. The numbers in the names from +0x6AF0 on are the offsets in Manager2.
struct MatchResult {
    void Clear() {
        mUnk00 = 0;
        mUnk04 = 5;
        mPlayers.clear();
        mRank = -1;
        mUnk9670 = -1;
        mUnk9674 = 0;
        mUnk9678 = 0;
        mUnk967C = 0;
        mUnk9680 = 0;
        mUnk9684 = 0;
        mUnk9688 = 0;
        mUnk968C = 0;
        mUnk9690 = 0;
        memset(mUnk9694, -1, sizeof(mUnk9694));
    }

    int mUnk00;                                           // +0x0000
    int mUnk04;                                           // +0x0004
    atn::static_vector<PlayerInfo, PLAYER_MAX> mPlayers;  // +0x0008
    int mRank;                                            // +0x6AEC
    int mUnk9670;                                         // +0x6AF0
    int mUnk9674;                                         // +0x6AF4
    int mUnk9678;                                         // +0x6AF8
    int mUnk967C;                                         // +0x6AFC
    int mUnk9680;                                         // +0x6B00
    const LevelTable::Level* mUnk9684;                    // +0x6B04
    int mUnk9688;                                         // +0x6B08
    int mUnk968C;                                         // +0x6B0C
    int mUnk9690;                                         // +0x6B10
    int mUnk9694[8];                                      // +0x6B14
};

// Vtable 0x807916E8, constructor 0x804D0328, sizeof 0x9A88 (0x80572EDC).
class Manager2 : public atn::Task {
public:
    static Manager2* Instance();  // 0x800F7F90, weak function in the game
    static Manager2* SetTask(atn::Task* parent);  // 0x80572EDC, inline (it is among the weak functions there)

    explicit Manager2(atn::Task* parent);
    static void fn_804EB938(int type, GimmickCommon* gimmick, gmk::ScriptParam* param);  // EventHookList::Func
    static void fn_804F60D8(atn::MindowsListener* listener, int** value);
    static void fn_804F60DC(atn::MindowsListener* listener, int** value);
    static void fn_804F60E0(atn::MindowsListener* listener, int** value);

    virtual ~Manager2();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    void fn_804D8250(PlayerInfo* player, int type);
    void fn_804D8614();
    void fn_804D87B4();
    void fn_804D8914();
    void fn_804D90E4();
    void fn_804D97F4();
    void fn_804D9970();
    int fn_804D9BF8(int a, int b, int c);
    unsigned int fn_804D9C18(PlayerInfo* player, int);
    bool fn_804DA2D4(int a);
    void fn_804DA350();
    void fn_804DA39C();
    void fn_804DA3F8();
    void fn_804DA490(int no);  // plays a track of the music
    void fn_804DA4A4(int a);
    void fn_804DB1C8(CharaTask* chara, int score);
    void fn_804DA694();
    int fn_804DB478();
    int fn_804DB3B8();
    int fn_804DB40C();
    PlayerInfo* fn_804DD15C(unsigned int id);
    int fn_804DBD0C(int a);
    int fn_804DBE28(char* text, char** fields);
    int fn_804DBECC(int no, char* text, char** fields, int* state);
    int fn_804DC118(int no);
    int fn_804DC35C();
    int fn_804DC378(int status);
    int fn_804DC454(int status);
    bool fn_804DC688();
    int fn_804DC7C4(int no);
    int fn_804DC810(int no);
    void fn_804DC85C();
    int fn_804DCA50();
    void fn_804DCA58();
    int fn_804DD1AC(int id);
    int fn_804DD284(int mode);
    void fn_804DD298(int, int* chara);
    void fn_804DD340(int, int* chara);
    CharaTask* fn_804DD3F4();
    int fn_804DD578(int id, int healer);
    int fn_804DD9D0(PlayerInfo* player, int team);
    void fn_804DDA08();
    void fn_804DDD54();
    int fn_804DDE38(int mode);
    int fn_804DE000();
    int fn_804DE2FC(int type);
    int fn_804DE564(int* num, unsigned char* found);
    void fn_804E9364();
    void fn_804E9C68();
    int fn_804DE888();
    void fn_804DF120(bool a);
    void fn_804DF314();
    int fn_804DF408();
    void fn_804DF4BC();
    void fn_804E4490();
    void fn_804E49A8();
    int fn_804E4A24();
    int fn_804E4A64(const PlayerInfo* player);
    int fn_804E4B48(const PlayerInfo* player);  // place of a player in the result
    int fn_804E4C38();
    int fn_804E4C60();  // team that has won, 3 if none
    int fn_804E4D74(const PlayerInfo* player);
    int fn_804E4DD8(int, bool a);
    void fn_804E4E78();
    void fn_804E4EB4();
    void fn_804E5BC8();
    void fn_804E651C();
    void fn_804E67A0();
    void fn_804E6DD4();
    void fn_804E762C();
    void fn_804E7AC4();
    int fn_804E82C8(int no);
    int fn_804E8A84(int no);
    int fn_804E8BF8(const CharaTask* attacker, const CharaTask* target);
    int fn_804F50E0(PlayerInfo* player, unsigned short chara, unsigned short no);
    int fn_804EA524();
    void fn_804EA538(int stage, int send);
    int fn_804EA5E0(int mode);
    void fn_804EA60C(int seconds, int send);
    void fn_804EA6B4(signed char a, int send);
    void fn_804EA760(int score, int send);
    void fn_804EA814(int a, int send);
    void fn_804EA8BC(int pause);
    int fn_804EAA54();
    void fn_804EAA60(int value);
    void fn_804EAA6C(int num);
    template <typename Points>
    int fn_804FC7E4(Points& points, int team);
    void fn_804EAA88(CharaTask* chara, int fixed, int random);  // puts a character on a start position
    TargetId fn_804EAEE4(const CharaTask* chara);
    int fn_804EAFD4();
    int fn_804EB014(const CharaTask* chara);
    int fn_804EB1B0();
    int fn_804EB270(int* num);
    int fn_804EB2DC();
    int fn_804EB3D0(int index);
    int fn_804EB404(const CharaTask* chara);
    int fn_804EB484(const PlayerInfo* player);
    int fn_804EB4B0(const PlayerInfo* player);
    int fn_804EB5DC();
    Equip* fn_804EB654(const CharaTask* chara, int slot);
    int fn_804EB754(const CharaTask* chara, int slot);
    PlayerInfo* fn_804EB7C8(const CharaTask* chara);  // player of a character, 0 if none
    ListEntry* fn_804EB818(const CharaTask* chara);   // entry of the second list, 0 if none
    PlayerInfo* fn_804EB874();                        // player of this console
    void fn_804F5A98();
    const wchar_t* fn_804FA7CC(int mode, int no);
    const wchar_t* fn_804FA890(int exp);
    const wchar_t* fn_804FA8EC(int exp);
    void fn_804FA94C(int chara, bool now);
    void fn_804FAA80(bool now, PlayerInfo* player);
    bool fn_804FAB44(int team, PlayerInfo* player, int* sequence, bool now);
    void fn_804FAD4C(int message);
    const wchar_t* fn_804FAF4C(int* code, int type);
    void fn_804F8468();
    void fn_804FB678();
    bool fn_804FB96C(PlayerTask* player);
    int fn_804FC014();
    void fn_804FC0D8(int a);
    void fn_804FB474(int message, int nextState);
    void fn_804FB534();
    void fn_804FB554();
    int fn_804FB624(int mode);
    void fn_804FB66C();

    // Inlined in 0x80149A30, name unknown.
    bool IsUnkA() const { return mState.mState == STATE_PLAY && mUnk50C < 5; }
    // Inlined in 0x801004FC. Descriptive name.
    bool IsUnkMode() const { return mMode540 == GAME_MODE_PLAYER || mMode540 == GAME_MODE_TEAM; }
    PlayMessageTable& GetMessages() { return mMessages; }
    // Player on a console, 0 if none. Inlined in the menus (0x804BC4BC).
    PlayerInfo* FindPlayer(unsigned char id) {
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            PlayerInfo* player = &mPlayers[i];
            if (player->mValid == 1 && id == player->mId) {
                return player;
            }
        }
        return 0;
    }
    short GetUnk508() const { return mState.mUnk0C; }

    // Inlined in the menus.
    unsigned int CheckLocalPlayer(int arg) { return fn_804D9C18(fn_804EB874(), arg); }
    void SendLocalPlayer(int arg) { fn_804D8250(fn_804EB874(), arg); }

    unsigned char GetUnk5A8() const { return mRule.mUnk5A8; }
    int GetUnk50C() const { return mUnk50C; }              // 0x803D6E1C
    void SetUnk50C(int value) { mUnk50C = value; }         // 0x804D6010
    void fn_804D5F6C() { mUnk99B8--; }                     // 0x804D5F6C
    void SetUnk99B8(int time) { mUnk99B8 = time; }         // 0x804D6388
    bool IsUnk99B8Over() const { return mUnk99B8 <= 0; }   // 0x804D6394
    void SetUnk99BC(unsigned char a) { mUnk99BC = a; }     // 0x804D6040
    void fn_804D605C() { mUnk99A4.clear(); }               // 0x804D605C
    void SetUnk5B0(int a) { mRule.mUnk5B0 = a; }           // 0x804D620C
    int GetMode() const { return mMode540; }               // 0x804D63D4
    bool fn_804D6650() const { return mUnk99EC > 0; }      // 0x804D6650
    int fn_804D6424() const {                              // 0x804D6424
        switch (GetUnk5A8()) {
        case 1:
            return 5;
        case 2:
            return 4;
        case 3:
            return 3;
        case 4:
            return 2;
        case 5:
            return 1;
        }
        return 5;
    }
    bool IsLastMinute() { return fn_804DB40C() >= 0 && fn_804DB40C() < 60; }

    // Team of the own player and of the others, 3 for none.
    unsigned int GetMyTeam() {
        PlayerInfo* player = fn_804EB874();
        return player != 0 ? player->mTeam : 3;
    }
    unsigned int GetOtherTeam() {
        if (mMode540 != GAME_MODE_TEAM) {
            return GetMyTeam();
        }
        PlayerInfo* own = fn_804EB874();
        if (own != 0) {
            for (int i = 0; i < (int)mPlayers.size(); i++) {
                PlayerInfo* player = &mPlayers[i];
                if (player->mValid == 1 && player->mChara != 0 && player->mTeam != own->mTeam) {
                    return player->mTeam;
                }
            }
        }
        return 3;
    }
    int GetTeamNum(unsigned int team) {
        int num = 0;
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            PlayerInfo* player = &mPlayers[i];
            if (player->mValid && player->mChara != 0 && player->mTeam == team) {
                num++;
            }
        }
        return num;
    }
    int GetTeamScore(unsigned int team) const {
        int scores[3];
        memset(scores, 0, sizeof(scores));
        for (unsigned int i = 0; i < mResult.mPlayers.size(); i++) {
            const PlayerInfo& player = mResult.mPlayers[i];
            scores[player.mTeam] += player.mScore.mScore;
        }
        return scores[team];
    }

    int GetRespawnTime() const {
        if (mMode540 == GAME_MODE_RAID) {
            return mRespawnTime;
        }
        return mRespawnTime / 3;
    }

    // 0x804D5F10, inlined in 0x802B55B0.
    PlayerInfo* GetPlayer(int index) {
        if (index >= 0 && index < (int)mPlayers.size()) {
            return &mPlayers[index];
        }
        return 0;
    }
    int GetPlayerNum() { return mPlayers.size(); }  // 0x804D5F3C
    void SetState(int state) { mState.fn_804FB224(state); }  // 0x804D6030
    void SetUnk5A4(int value) {
        mRule.mUnk5A4 = value;
        if (value > 6) {
            mRule.mUnk5A4 = 6;
        }
    }

    // Inlined in 0x804CF640, the opposite of 0x804EAEE4.
    CharaTask* GetTarget(const TargetId& target) {
        switch (target.mType) {
        case TargetId::NONE:
            return 0;
        case TargetId::PLAYER:
            for (int i = 0; i < (int)mPlayers.size(); i++) {
                if (mPlayers[i].mValid == 1 && mPlayers[i].mId == target.mId) {
                    return mPlayers[i].mChara;
                }
            }
            return 0;
        case TargetId::ENTRY:
            if (mEntries.size() > target.mId) {
                return mEntries[target.mId].mChara;
            }
            return 0;
        }
        return 0;
    }

    // Index of a character in mEntries, -1 if it is not there.
    int GetEntryIndex(const CharaTask* chara) {
        for (int i = 0; i < (int)mEntries.size(); i++) {
            if (mEntries[i].mChara == chara) {
                return i;
            }
        }
        return -1;
    }

    void SetSyncFlag(unsigned char id, int flag) { mSyncFlags[id] = flag; }
    void SetUnk9A34(unsigned char id, int flag) { mUnk9A34[id] = flag; }
    int fn_804EE034() const;            // state, 0x804EE034
    void fn_804EE03C(short frames);
    PlayerInfo* FindComputerPlayer(unsigned char id) {
        if ((id & 0xF0) != 0) {
            for (unsigned int i = 0; i < mPlayers.size(); i++) {
                PlayerInfo* player = &mPlayers[i];
                if (id == player->mId) {
                    return player;
                }
            }
        }
        return 0;
    }
    // Is a player in another team than the own one.
    bool IsEnemy(const PlayerInfo* player) {
        bool enemy = false;
        if (mMode540 != GAME_MODE_RAID) {
            enemy = fn_804EB874() != 0 && player != 0 && fn_804EB874()->mTeam != player->mTeam;
        }
        return enemy;
    }
    // Number of characters in the team of a character.
    int GetTeamNum(const CharaTask* chara) {
        if (mMode540 == GAME_MODE_PLAYER) {
            return 1;
        }
        PlayerInfo* player = fn_804EB7C8(chara);
        if (player == 0) {
            return 0;
        }
        return GetTeamNum(player->mTeam);
    }
    // How many more the team of the target has.
    int GetTeamDifference(const CharaTask* attacker, const CharaTask* target) {
        return GetTeamNum(target) - GetTeamNum(attacker) > 0 ? GetTeamNum(target) - GetTeamNum(attacker) : 0;
    }
    void SetLobbySequence(int id, int sequence) { mLobbySequences[id] = sequence; }
    const char* GetModeText();
    bool CheckFriendKey(int no);
    // Messages that wait for their answer.
    int fn_804F5A9C(unsigned char player, int time, unsigned char sequence);  // adds one, 0 if there is no place
    int* fn_804F5B0C(unsigned char sequence);                                 // data that came with the answer
    int fn_804F5CA0(unsigned char sequence);                                  // releases one
    int fn_804F5E3C(unsigned char sequence);                                  // PendingMessage::mState
    void fn_804F5FD0();                                                       // counts the time down
    PendingMessage* FindPending(unsigned char sequence) {
        for (int i = 0; i < PENDING_MAX; i++) {
            if (mPending[i].mUsed != 0 && mPending[i].mSequence == sequence) {
                return &mPending[i];
            }
        }
        return 0;
    }
    PendingMessage* FindFreePending() {
        for (int i = 0; i < PENDING_MAX; i++) {
            if (mPending[i].mUsed == 0) {
                return &mPending[i];
            }
        }
        return 0;
    }

    void ClearResult() { mResult.Clear(); }
    MatchResult* GetResult() { return &mResult; }  // 0x8037308C

    PendingMessage mPending[PENDING_MAX];                       // +0x0048
    int mUnk348;                                                // +0x0348
    int mUnk34C;                                                // +0x034C
    int mUnk350;                                                // +0x0350
    atn::static_vector<atn::net::Manager::Player, PLAYER_MAX> mUnk354;  // +0x0354
    int mUnk4F8;                                                // +0x04F8
    StateMachine mState;                                        // +0x04FC
    int mUnk50C;                                                // +0x050C
    atn::MindowsScopePtr mMindows;                              // +0x0510, "Multiplayer"
    SaveLoad* mSaveLoad;                                        // +0x0514
    int mGameInfo;                                              // +0x0518, "Game info"
    int mDebugInfo;                                             // +0x051C, "Debug info"
    int mClientsInfo;                                           // +0x0520, "Clients info"
    int mPlayersInfo;                                           // +0x0524, "Players info"
    int mControlInfo;                                           // +0x0528, "Control info"
    int mPropagateSetting;                                      // +0x052C, "Propagate Setting"
    int mUnk530;                                                // +0x0530
    int mUnk534;                                                // +0x0534
    int mUnk538;                                                // +0x0538
    int mUnk53C;                                                // +0x053C
    int mMode540;                                               // +0x0540, GameMode
    int mUnk544;                                                // +0x0544
    int mUnk548;                                                // +0x0548
    int mMatchGroup;                                            // +0x054C, "MatchGroup"
    int mUnk550;                                                // +0x0550
    int mUnk554;                                                // +0x0554
    int mUnk558;                                                // +0x0558
    MatchRule mRule;                                            // +0x055C
    s64 mStartTime;                                             // +0x05B8, OSGetTime at the start of the match
    int mUnk5C0;                                                // +0x05C0
    int mRespawnTime;                                           // +0x05C4, "Respawn time"
    float mCharaSpeedInterpK;                                   // +0x05C8, "CharaSpeedInterpK"
    int mFrame;                                                 // +0x05CC
    int mLobbyUpdateTimer;                                      // +0x05D0, "Lobby update timer"
    int mVisualUpdateTimer;                                     // +0x05D4, "Visual update timer"
    int mStatusUpdateTimer;                                     // +0x05D8, "Status update timer"
    int mSyncUpdateTimer;                                       // +0x05DC, "Sync update timer"
    GameTask* mGameTask;                                        // +0x05E0
    std::vector<PlayerInfo> mPlayers;                           // +0x05E4
    std::vector<ListEntry> mEntries;                            // +0x05F0
    PlayerInfo* mUnk5FC;                                        // +0x05FC
    int mUnk600;                                                // +0x0600
    int mUnk604;                                                // +0x0604
    int mUnk608;                                                // +0x0608
    int mUnk60C;                                                // +0x060C
    LevelTable mLevelTable;                                     // +0x0610
    ItemTable mItemTable;                                       // +0x069C
    WaveTable mWaveTables[2];                                   // +0x2720
    PlayMessageTable mMessages;                                 // +0x2A50
    atn::LH_Binary mUnk2B50;                                    // +0x2B50
    atn::LH_Binary mUnk2B58;                                    // +0x2B58
    atn::LH_Binary mUnk2B60;                                    // +0x2B60
    atn::LH_Binary mUnk2B68;                                    // +0x2B68
    atn::SoundHandle mUnk2B70;                                  // +0x2B70
    atn::SoundHandle mUnk2B74;                                  // +0x2B74
    atn::SoundHandle mUnk2B78;                                  // +0x2B78
    atn::FadeColor* mFadeColor;                                 // +0x2B7C
    MatchResult mResult;                                        // +0x2B80
    atn::EfpFile mUnk96B4;                                      // +0x96B4
    atn::EffFile mUnk96C0;                                      // +0x96C0
    int mUnk96CC[8];                                            // +0x96CC
    int mUnk96EC[8];                                            // +0x96EC
    int mUnk970C[8];                                            // +0x970C
    int mUnk972C[8];                                            // +0x972C
    int mUnk974C;                                               // +0x974C
    int mUnk9750;                                               // +0x9750
    int mErrorMessage;                                          // +0x9754, number for MP::Text, -1 for none
    int mErrorNextState;                                        // +0x9758
    int mUnk975C;                                               // +0x975C
    int mUnk9760;                                               // +0x9760
    int mUnk9764;                                               // +0x9764
    int mUnk9768;                                               // +0x9768
    int mUnk976C;                                               // +0x976C
    atn::Task* mUnk9770;                                               // +0x9770
    atn::Camera mCamera;                                        // +0x9774
    atn::EfpFile mUnk9968;                                      // +0x9968
    atn::Task* mUnk9974;                                               // +0x9974
    unsigned char mUnk9978[2];                                  // +0x9978
    unsigned char mHostId;                                      // +0x997A
    int mUnk997C;                                               // +0x997C
    int mUnk9980;                                               // +0x9980
    unsigned char mSlotIds[8];                                  // +0x9984, like PlayerInfo::mId
    unsigned char mSlotCharas[8];                                // +0x998C
    unsigned char mSlotTeams[8];                                // +0x9994
    unsigned char mUnk999C;                                     // +0x999C
    unsigned char mUnk999D;                                     // +0x999D
    int mUnk99A0;                                               // +0x99A0, countdown
    std::list<int> mUnk99A4;                                    // +0x99A4
    unsigned char mUnk99B0;                                     // +0x99B0, an answer was sent
    unsigned char mUnk99B1;                                     // +0x99B1, to this player
    int mUnk99B4;                                               // +0x99B4
    int mUnk99B8;                                               // +0x99B8, frames until the host counts as lost
    unsigned char mUnk99BC;                                     // +0x99BC
    NetCallbacks mCallbacks;                                    // +0x99C0
    unsigned char mUnk99E8;                                     // +0x99E8
    int mUnk99EC;                                               // +0x99EC
    unsigned char mUnk99F0;                                     // +0x99F0
    unsigned char mUnk99F1;                                     // +0x99F1
    unsigned char mUnk99F2;                                     // +0x99F2
    unsigned char mUnk99F3;                                     // +0x99F3
    int mLoadSequences[8];                                      // +0x99F4, by id: number of the message, -2 or -3 when done
    int mSyncFlags[8];                                          // +0x9A14, by id
    int mUnk9A34[8];                                            // +0x9A34
    int mLobbySequences[8];                                     // +0x9A54, like mLoadSequences
    unsigned char mUnk9A74[3];                                  // +0x9A74, steps before the match that are done
    unsigned char mUnk9A77;                                     // +0x9A77
    s64 mUnk9A78;                                               // +0x9A78, OSGetTime when the message 0x1046 was sent
    unsigned char mUnk9A80;                                     // +0x9A80, number of that message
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
