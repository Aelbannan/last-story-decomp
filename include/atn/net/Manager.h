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

    Manager();
    virtual ~Manager();     // slot 0, 0x80508CF0
    virtual int VFunc01();  // slot 1, 0x80508F0C: starts the thread again, returns 1

    // Two slots with the same code, 0 if the index is too large. The names are descriptive.
    virtual Player* GetPlayer(unsigned int index) {  // slot 2, 0x8050D3C8
        return index < mPlayerNum ? &mPlayers[index] : 0;
    }
    virtual const Player* GetPlayer(unsigned int index) const {  // slot 3, 0x804C134C
        return index < mPlayerNum ? &mPlayers[index] : 0;
    }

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
    unsigned char mUnk0430[0xA08];          // +0x0430: object with the constructor 0x8050E8CC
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
