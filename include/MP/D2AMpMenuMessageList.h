#pragma once
#ifndef MP_D2AMPMENUMESSAGELIST_H
#define MP_D2AMPMENUMESSAGELIST_H

#include "atn/Task.h"

namespace atn {
class D2A_Task;
}  // namespace atn

namespace MP {

// sizeof 0xB8. Creator 0x804C2FF8, constructor 0x804C3060, destructor 0x804C319C, vtable 0x80790DB8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class D2AMpMenuMessageList : public atn::Task {
public:
    explicit D2AMpMenuMessageList(atn::Task* parent);
    virtual ~D2AMpMenuMessageList();  // slot 0, 0x804C319C
    virtual bool Query();             // slot 1, 0x804C3220
    virtual void LoopExecute();       // slot 2, 0x804C3B78
    virtual void Draw();              // slot 3, 0x804C506C
    virtual void Slot5();             // slot 5, 0x804C38B8
    virtual void Slot6();             // slot 6, 0x804C38BC

    bool fn_804D65B0() const { return mUnk94 == 4; }  // 0x804D65B0

    atn::D2A_Task* mUnk48;      // +0x48, /data/d2anime/online_message_base2.d2a
    atn::D2A_Task* mUnk4C;      // +0x4C, /data/d2anime/camp_cursor.d2a
    int mUnk50;                 // +0x50, 0x804C309C
    atn::D2A_Task* mUnk54[16];  // +0x54, /data/d2anime/online_message_base2.d2a, /data/d2anime/camp_cursor.d2a
    int mUnk94;                 // +0x94, 0x804C30A8
    int mUnk98;                 // +0x98, 0x804C30AC
    unsigned char mUnk9C[0x4];  // +0x9C, unknown
    int mUnkA0;                 // +0xA0, 0x804C30B0
    int mUnkA4;                 // +0xA4, 0x804C30B4
    int mUnkA8;                 // +0xA8, 0x804C30B8
    int mUnkAC;                 // +0xAC, 0x804C30BC
    float mUnkB0;               // +0xB0, 0x804C30C0
    unsigned char mUnkB4[0x4];  // +0xB4, unknown
};

}  // namespace MP

extern MP::D2AMpMenuMessageList* lbl_8087F5D4;

#endif  // MP_D2AMPMENUMESSAGELIST_H
