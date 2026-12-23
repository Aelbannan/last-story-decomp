#pragma once
#ifndef MP_D2AMPMENUCOCKPIT_H
#define MP_D2AMPMENUCOCKPIT_H

#include "atn/D2A_Task.h"
#include "atn/TaskGroup.h"

namespace MP {

// sizeof 0x110. Creator 0x804B4C50, constructor 0x804B4CB8, destructor 0x804B4F70, vtable 0x80790B78.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class D2AMpMenuCockpit : public atn::Task {
public:
    explicit D2AMpMenuCockpit(atn::Task* parent);
    virtual ~D2AMpMenuCockpit();  // slot 0, 0x804B4F70
    virtual bool Query();         // slot 1, 0x804B4FE0
    virtual void LoopExecute();   // slot 2, 0x804B5320
    virtual void Draw();          // slot 3, 0x804B5494
    virtual void Slot5();         // slot 5, 0x804B6984
    virtual void Slot6();         // slot 6, 0x804B531C

    atn::D2A_Task* mUnk48;                          // +0x48, /data/d2anime/arena_ready_go_xx.d2a
    atn::D2A_Task* mUnk4C;                          // +0x4C, /data/d2anime/online_point.d2a
    atn::D2A_Task* mUnk50[8];                       // +0x50, /data/d2anime/icon_crown.d2a
    atn::D2A_Task* mUnk70[8];                       // +0x70, /data/d2anime/ui_player_name.d2a
    atn::D2A_Task* mUnk90;                          // +0x90, /data/d2anime/ui_healer_att.d2a
    atn::D2A_Task* mUnk94;                          // +0x94, /data/d2anime/ui_magician_att.d2a
    atn::D2A_Task* mUnk98;                          // +0x98, /data/d2anime/ui_mp_info_popup.d2a
    int mUnk9C;                                     // +0x9C, 0x804B4CDC
    int mUnkA0;                                     // +0xA0, 0x804B4CF8
    int mUnkA4;                                     // +0xA4, 0x804B4CFC
    atn::D2A_TaskGroup<atn::D2A_Task*, 24> mUnkA8;  // +0xA8, capacity checked at 0x804B4DB4
    int mUnk10C;                                    // +0x10C, 0x804B4D04
};

}  // namespace MP

#endif  // MP_D2AMPMENUCOCKPIT_H
