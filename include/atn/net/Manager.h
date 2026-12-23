#pragma once
#ifndef ATN_NET_MANAGER_H
#define ATN_NET_MANAGER_H

#include <revolution/os/OSThread.h>
#include <wchar.h>

#include "std/basic_string.h"

namespace atn {
namespace net {

// Owner of the network session and of its thread; MP::ManagerMP derives from it. sizeof 0xC21C (the offset
// of the second base of MP::ManagerMP), constructor 0x80508B78, primary vtable 0x807930F0.
class Manager {
public:
    // One console of the session, sizeof 0x34. The names of the nested types are descriptive.
    struct Player {
        Player() : mId(0xFF), mUnk04(0), mUnk08(0), mUnk0C(0), mUnk30(0) { wcscpy(mName, L"<none>"); }  // 0x804D0428

        unsigned char mId;  // +0x00: 0xFF if there is none
        int mUnk04;         // +0x04: 0
        int mUnk08;         // +0x08: 0
        int mUnk0C;         // +0x0C: 0
        wchar_t mName[16];  // +0x10: the constructor copies the string 0x80791B0C
        int mUnk30;         // +0x30: 0
    };


    // sizeof 0x24, constructor 0x80508CC8, destructor 0x804DBC84.
    struct UnkD8 {
        UnkD8() : mUnk0C(0), mUnk20(0) {}
        UnkD8(const char* name, int value, int a)  // inlined in 0x804DB478
            : mUnk00(name), mUnk0C(2), mUnk1C(value), mUnk20(a) {}

        std::basic_string<char> mUnk00;  // +0x00
        int mUnk0C;                      // +0x0C: 0, 2 for a number
        std::basic_string<char> mUnk10;  // +0x10
        int mUnk1C;                      // +0x1C
        int mUnk20;                      // +0x20: 0
    };

    // Message of a button page: category and number in MP::PlayMessageTable, -1 for none.
    struct MessageSlot {
        short mCategory;  // +0x00
        short mIndex;     // +0x02
    };

    // Block that the constructor of UserData clears, sizeof 0x1E0.
    struct UserSetting {
        enum {
            PAGE_COUNT = 4,
            PAGE_SIZE = 10
        };

        // The messages of a new player: two pages of the last category (0x804C97F0).
        void ResetMessages() {
            int firstPage[PAGE_SIZE] = {0, 14, 15, 12, 17, 24, 29, 27, 16, 23};
            for (int i = 0; i < PAGE_SIZE; i++) {
                mMessages[i].mCategory = 20;
                mMessages[i].mIndex = firstPage[i];
            }
            int secondPage[PAGE_SIZE] = {24, 25, 26, 27, 28, 30, 41, 42, 16, 23};
            for (int i = 0; i < PAGE_SIZE; i++) {
                mMessages[PAGE_SIZE + i].mCategory = 20;
                mMessages[PAGE_SIZE + i].mIndex = secondPage[i];
            }
            for (int i = PAGE_SIZE * 2; i < PAGE_COUNT * PAGE_SIZE; i++) {
                mMessages[i].mCategory = -1;
                mMessages[i].mIndex = 0;
            }
            mUnkB8[0] = 0;
            mUnkB8[2] = 1;
            mUnkB8[1] = 2;
            mUnkB8[3] = 8;
            mUnkB8[4] = 9;
        }

        int mUnk00[2];                                   // +0x00
        int mExp;                                        // +0x08
        unsigned int mHelpFlags;                         // +0x0C, which explanations the player has seen (0x804E55B8)
        int mUnk10[2];                                   // +0x10
        MessageSlot mMessages[PAGE_COUNT * PAGE_SIZE];   // +0x18: four pages of ten messages (0x804C9828)
        signed char mUnkB8[5];                           // +0xB8: reset together with them
        unsigned char mUnkBD[0x123];                     // +0xBD
    };

    // Own user data and friends of the matchmaking service, sizeof 0xA08, constructor 0x8050E8CC. The first 0x9F0
    // bytes are written to the file. The names are descriptive.
    struct UserData {
        struct Entry {
            int mUnk00[3];
        };
        struct Key {
            u64 mKey;
            int mUnk08[2];
        };
        UserData();
        int fn_8050EAEC();  // 0x8050EAEC: sets mUnk1E0 and the checksum, returns 1

        UserData* fn_804D6024() { return this; }          // 0x804D6024
        UserSetting* GetSetting() { return &mSetting; }   // 0x804D604C
        void SetExp(int exp) { mExp = exp; }              // 0x804D6054
        const wchar_t* GetName() const { return mName; }  // 0x804D60E8

        int mUserData[16];             // +0x000
        Entry mFriends[32];            // +0x040
        wchar_t mName[16];             // +0x1C0
        int mUnk1E0;                   // +0x1E0: 1
        int mUnk1E4;                   // +0x1E4
        int mUnk1E8;                   // +0x1E8
        int mUnk1EC;                   // +0x1EC
        wchar_t mFriendNames[32][16];  // +0x1F0
        Key mKeys[32];                 // +0x5F0
        UserSetting mSetting;          // +0x7F0
        unsigned int mCheckSum;        // +0x9D0, of the 0x9D0 bytes before (0x8050EAEC)
        int mUnk9D4[8];                // +0x9D4
        u64 mKey;                      // +0x9F8, the own friend key
        int mExp;                      // +0xA00
        int mUnkA04;                   // +0xA04
    };

    // Counts the bytes of the network, sizeof 0x50, constructor 0x8050E680. The debug text of 0x804F8468 calls it
    // "Profiler"; the names are descriptive.
    struct Profiler {
        int mUnk00[5];   // +0x00
        int mUpMax;      // +0x14, text "up=%.2f Kb/s (max=%.2f), down=%.2f Kb/s (max=%.2f)"
        int mUp;         // +0x18
        int mUnk1C[6];   // +0x1C
        int mDownMax;    // +0x34
        int mDown;       // +0x38
        int mUnk3C[5];   // +0x3C
    };

    // Thread of the network, sizeof 0x340. The functions 0x8050CDD4, 0x8050CEA0, 0x8050CF18, 0x8050CF20 and 0x8050CF94
    // work on it. The name is descriptive.
    struct NetThread {
        int GetUnk324() const { return mUnk324; }  // 0x804D24AC
        int GetUnk328() const { return mUnk328; }  // 0x804D621C

        unsigned char* mBuffer;      // +0x000: owned, freed with MemoryManager::Free
        int mUnk004;                 // +0x004
        OSThread mThread;            // +0x008
        int mUnk320;                 // +0x320: 0 when VFunc01 wakes the thread
        int mUnk324;                 // +0x324: 1, 0 after VFunc01
        int mUnk328;                 // +0x328: 7 when VFunc01 wakes the thread
        int mUnk32C;                 // +0x32C
        int mUnk330;                 // +0x330: 0
        OSThreadQueue mThreadQueue;  // +0x334
    };

    Manager();
    virtual ~Manager();     // slot 0, 0x80508CF0
    virtual int VFunc01();  // slot 1, 0x80508F0C: starts the thread again, returns 1

    // Two slots with the same code, 0 if the index is too large. The names are descriptive.
    virtual Player* GetPlayer(unsigned int index) {  // slot 2, 0x8050D3C8
        if (index >= mPlayerNum) {
            return 0;
        }
        return &mPlayers[index];
    }
    virtual const Player* GetPlayer(unsigned int index) const {  // slot 3, 0x804C134C
        if (index >= mPlayerNum) {
            return 0;
        }
        return &mPlayers[index];
    }

    const Player* GetMember(unsigned char id) const { return GetPlayer(id); }  // name descriptive
    UserData* GetUserData() { return &mUserData; }  // name descriptive

protected:
    int mUnk0004;                           // +0x0004: 0
    int mUnk0008;                           // +0x0008: 0
    int mUnk000C;                           // +0x000C
    unsigned char mUnk0010[0x80];           // +0x0010
    bool mUnk0090;                          // +0x0090
    unsigned char mUnk0091[7];              // +0x0091
    int mUnk0098[10];                       // +0x0098: 0
    unsigned char mUnk00C0[8];              // +0x00C0
    int mUnk00C8;                           // +0x00C8: 0
    int mUnk00CC;                           // +0x00CC
    int mUnk00D0;                           // +0x00D0
    int mUnk00D4;                           // +0x00D4
    UnkD8 mUnk00D8[8];                      // +0x00D8
    unsigned int mUnk01F8_0 : 6;            // +0x01F8: flags
    unsigned int mUnk01F8_6 : 1;
    unsigned int mUnk01F8_7 : 1;
    unsigned int mUnk01F8_8 : 4;
    unsigned int mOffline : 1;              // all numbers of consoles are 0; the name is descriptive
    unsigned int mUnk01F8_13 : 1;           // Manager2::Draw writes "DEBUG CONNECTION" if it is set
    unsigned int mUnk01F8_14 : 18;
    int mUnk01FC;                           // +0x01FC
    Profiler mProfiler;                     // +0x0200
    int mUnk0250[8];                        // +0x0250
    unsigned int mPlayerNum;                // +0x0270: 0
    Player mPlayers[8];                     // +0x0274
    unsigned char mUnk0414[0x1C];           // +0x0414
    UserData mUserData;                     // +0x0430
    int mUnk0E38;                           // +0x0E38: -1
    unsigned char mUnk0E3C[0xB044];         // +0x0E3C
    int mUnkBE80;                           // +0xBE80: 0
    int mUnkBE84;                           // +0xBE84: 0
    int mUnkBE88;                           // +0xBE88
    int mUnkBE8C[7][2];                     // +0xBE8C: only the first word of each pair is set to 0
    int mUnkBEC4;                           // +0xBEC4
    int mUnkBEC8;                           // +0xBEC8
    int mUnkBECC;                           // +0xBECC
    NetThread mNetThread;                   // +0xBED0
    unsigned char mUnkC210[5];              // +0xC210
    unsigned char mUnkC215;                 // +0xC215: see MP::ManagerMP::GetMyId
    unsigned char mUnkC216[2];              // +0xC216
    int mUnkC218;                           // +0xC218
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_MANAGER_H
