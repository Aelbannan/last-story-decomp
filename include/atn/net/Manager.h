#pragma once
#ifndef ATN_NET_MANAGER_H
#define ATN_NET_MANAGER_H

#include <revolution/os/OSThread.h>

#include "std/basic_string.h"

namespace atn {
namespace net {

// Owner of the network session and of its thread; MP::ManagerMP derives from it. sizeof 0xC21C (the offset
// of the second base of MP::ManagerMP), constructor 0x80508B78, primary vtable 0x807930F0.
class Manager {
public:
    // One console of the session, sizeof 0x34. The names of the nested types are descriptive.
    struct Player {
        unsigned char mId;  // +0x00: 0xFF if there is none
        int mUnk04;         // +0x04: 0
        int mUnk08;         // +0x08: 0
        int mUnk0C;         // +0x0C: 0
        wchar_t mName[16];  // +0x10: the constructor copies the string 0x80791B0C
        int mUnk30;         // +0x30: 0
    };

    // sizeof 0x24, constructor 0x80508CC8, destructor 0x804DBC84.
    struct UnkD8 {
        std::basic_string<char> mUnk00;  // +0x00
        int mUnk0C;                      // +0x0C: 0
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

        unsigned char mUnk00[0x18];                      // +0x00
        MessageSlot mMessages[PAGE_COUNT * PAGE_SIZE];   // +0x18: four pages of ten messages (0x804C9828)
        signed char mUnkB8[5];                           // +0xB8: reset together with them
        unsigned char mUnkBD[0x123];                     // +0xBD
    };

    // Saved data of the player, sizeof 0xA08, constructor 0x8050E8CC. The first 0x9F0 bytes are written to the file.
    struct UserData {
        int fn_8050EAEC();  // 0x8050EAEC: sets mUnk1E0 and the checksum, returns 1

        unsigned char mUnk000[0x1E0];  // +0x000
        int mUnk1E0;                   // +0x1E0: 1
        unsigned char mUnk1E4[0x60C];  // +0x1E4
        UserSetting mSetting;          // +0x7F0
        unsigned int mCheckSum;        // +0x9D0: of everything before it
        unsigned char mUnk9D4[0x34];   // +0x9D4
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
    unsigned char mUnk000C[0x8C];           // +0x000C
    int mUnk0098[10];                       // +0x0098: 0
    unsigned char mUnk00C0[8];              // +0x00C0
    int mUnk00C8;                           // +0x00C8: 0
    int mUnk00CC;                           // +0x00CC
    int mUnk00D0;                           // +0x00D0
    int mUnk00D4;                           // +0x00D4
    UnkD8 mUnk00D8[8];                      // +0x00D8
    unsigned int mUnk01F8_0 : 12;           // +0x01F8: flags
    unsigned int mOffline : 1;              // all numbers of consoles are 0; the name is descriptive
    unsigned int mUnk01F8_13 : 19;
    int mUnk01FC;                           // +0x01FC
    unsigned char mUnk0200[0x50];           // +0x0200: object with the constructor 0x8050E680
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
    unsigned char mUnkBEC4[0xC];            // +0xBEC4
    unsigned char* mBuffer;                 // +0xBED0: owned, freed with MemoryManager::Free
    int mUnkBED4;                           // +0xBED4
    OSThread mThread;                       // +0xBED8
    int mUnkC1F0;                           // +0xC1F0: 0 when VFunc01 wakes the thread
    int mUnkC1F4;                           // +0xC1F4: 1, 0 after VFunc01
    int mUnkC1F8;                           // +0xC1F8: 7 when VFunc01 wakes the thread
    int mUnkC1FC;                           // +0xC1FC
    int mUnkC200;                           // +0xC200: 0
    OSThreadQueue mThreadQueue;             // +0xC204
    unsigned char mUnkC20C[9];              // +0xC20C
    unsigned char mUnkC215;                 // +0xC215: see MP::ManagerMP::GetMyId
    unsigned char mUnkC216[2];              // +0xC216
    int mUnkC218;                           // +0xC218
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_MANAGER_H
