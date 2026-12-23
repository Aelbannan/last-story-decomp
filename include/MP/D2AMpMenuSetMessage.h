#pragma once
#ifndef MP_D2AMPMENUSETMESSAGE_H
#define MP_D2AMPMENUSETMESSAGE_H

#include "atn/D2A_Task.h"
#include "atn/SoundHandle.h"
#include "atn/TaskGroup.h"

namespace MP {

// sizeof 0x218. Creator 0x804C8778, constructor 0x804C87E0, destructor 0x804C8C30, vtable 0x80790EF0.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class D2AMpMenuSetMessage : public atn::Task {
public:
    explicit D2AMpMenuSetMessage(atn::Task* parent);
    virtual ~D2AMpMenuSetMessage();  // slot 0, 0x804C8C30
    virtual bool Query();            // slot 1, 0x804C8CF4
    virtual void LoopExecute();      // slot 2, 0x804C972C
    virtual void Draw();             // slot 3, 0x804CAF88
    virtual void Slot5();            // slot 5, 0x804C9358
    virtual void Slot6();            // slot 6, 0x804C935C

    atn::D2A_Task* mUnk48;                           // +0x48, /data/d2anime/online_message_logo.d2a
    atn::D2A_Task* mUnk4C;                           // +0x4C, /data/d2anime/online_message_base.d2a
    atn::D2A_Task* mUnk50;                           // +0x50, /data/d2anime/online_message_select_base.d2a
    atn::D2A_Task* mUnk54;                           // +0x54, /data/d2anime/online_message_select3.d2a
    atn::D2A_Task* mUnk58[3];                        // +0x58, /data/d2anime/online_message_select1.d2a
    atn::D2A_Task* mUnk64[2];                        // +0x64, /data/d2anime/online_message_select2.d2a
    atn::D2A_Task* mUnk6C[2];                        // +0x6C, /data/d2anime/online_message_list.d2a
    atn::D2A_Task* mUnk74[24];                       // +0x74, /data/d2anime/online_message_list.d2a
    atn::D2A_Task* mUnkD4;                           // +0xD4, /data/d2anime/scroll_bar.d2a
    int mUnkD8;                                      // +0xD8, 0x804C8808
    int mUnkDC;                                      // +0xDC, 0x804C8818
    int mUnkE0;                                      // +0xE0, 0x804C881C
    int mUnkE4;                                      // +0xE4, 0x804C8820
    atn::D2A_Task* mUnkE8;                           // +0xE8, 0x804C8824
    int mUnkEC;                                      // +0xEC, 0x804C8828
    int mUnkF0[8];                                   // +0xF0, loop to 8 at 0x804CBE0C
    int mUnk110[24];                                 // +0x110, loop to 24 at 0x804CCAA8
    float mUnk170;                                   // +0x170, 0x804C883C
    atn::SoundHandle mUnk174;                        // +0x174, constructed at 0x804C8840
    atn::D2A_TaskGroup<atn::D2A_Task*, 37> mUnk178;  // +0x178, capacity checked at 0x804C8958
    int mUnk210;                                     // +0x210, 0x804C8854
    unsigned char mUnk214[0x4];                      // +0x214, unknown
};

}  // namespace MP

#endif  // MP_D2AMPMENUSETMESSAGE_H
