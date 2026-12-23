#pragma once
#ifndef MP_D2AMPMENUFRIENDROOM_H
#define MP_D2AMPMENUFRIENDROOM_H

#include "atn/D2A_Task.h"
#include "atn/TaskGroup.h"
#include "std/vector.h"

namespace MP {

// sizeof 0x110. Creator 0x804B9D44, constructor 0x804B9DAC, destructor 0x804BA088, vtable 0x80790C08.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class D2AMpMenuFriendRoom : public atn::Task {
public:
    explicit D2AMpMenuFriendRoom(atn::Task* parent);
    virtual ~D2AMpMenuFriendRoom();  // slot 0, 0x804BA088
    virtual bool Query();            // slot 1, 0x804BA138
    virtual void LoopExecute();      // slot 2, 0x804BA82C
    virtual void Draw();             // slot 3, 0x804BAFAC
    virtual void Slot5();            // slot 5, 0x804BA824
    virtual void Slot6();            // slot 6, 0x804BA828

    atn::D2A_Task* mUnk48;                          // +0x48, 0x804B9E24
    atn::D2A_Task* mUnk4C;                          // +0x4C, /data/d2anime/online_groupselect_base.d2a
    atn::D2A_Task* mUnk50[10];                      // +0x50, /data/d2anime/online_groupselect_list.d2a
    atn::D2A_Task* mUnk78;                          // +0x78, /data/d2anime/online_info_back.d2a
    atn::D2A_Task* mUnk7C;                          // +0x7C, /data/d2anime/online_info_cancel.d2a
    atn::D2A_Task* mUnk80;                          // +0x80, /data/d2anime/scroll_bar.d2a
    atn::D2A_Task* mUnk84;                          // +0x84, /data/d2anime/online_connect_base.d2a
    int mUnk88;                                     // +0x88, 0x804B9DD0, compared with 8 at 0x804FB4B0
    int mUnk8C;                                     // +0x8C, 0x804B9DEC
    unsigned char mUnk90[0x4];                      // +0x90, unknown
    unsigned int mUnk94;                            // +0x94, 0x804B9DF0, bit flags
    unsigned char mUnk98[0x8];                      // +0x98, unknown
    int mUnkA0;                                     // +0xA0, 0x804B9DF4
    int mUnkA4;                                     // +0xA4, 0x804B9DF8
    int mUnkA8;                                     // +0xA8, 0x804B9DFC
    int mUnkAC;                                     // +0xAC, 0x804B9E00
    unsigned char mUnkB0[0x4];                      // +0xB0, unknown
    int mUnkB4;                                     // +0xB4, 0x804B9E04
    atn::D2A_TaskGroup<atn::D2A_Task*, 16> mUnkB8;  // +0xB8, capacity checked at 0x804B9FAC
    std::vector<int> mUnkFC;                        // +0xFC, destroyed at 0x804BA0FC, 4-byte elements
    int mUnk108;                                    // +0x108, 0x804B9E18
    unsigned char mUnk10C[0x4];                     // +0x10C, unknown
};

}  // namespace MP

#endif  // MP_D2AMPMENUFRIENDROOM_H
