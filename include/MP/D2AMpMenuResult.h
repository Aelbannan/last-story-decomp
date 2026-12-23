#pragma once
#ifndef MP_D2AMPMENURESULT_H
#define MP_D2AMPMENURESULT_H

#include "atn/D2A_Task.h"
#include "atn/TaskGroup.h"

namespace MP {

// sizeof 0x1A8. Creator 0x804C566C, constructor 0x804C56D4, destructor 0x804C5CE8, vtable 0x80790EB0.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class D2AMpMenuResult : public atn::Task {
public:
    explicit D2AMpMenuResult(atn::Task* parent);
    virtual ~D2AMpMenuResult();  // slot 0, 0x804C5CE8
    virtual bool Query();        // slot 1, 0x804C5D74
    virtual void LoopExecute();  // slot 2, 0x804C68E0
    virtual void Draw();         // slot 3, 0x804C6E20
    virtual void Slot5();        // slot 5, 0x804C66C8
    virtual void Slot6();        // slot 6, 0x804C66CC

    void SetUnk104(bool a) { mUnk104 = a; }              // 0x804D65A8
    int GetUnkE4() const { return mUnkE4; }              // 0x804D65C4
    bool fn_804D65CC() const { return mUnk1A4 < 0; }     // 0x804D65CC

    atn::D2A_Task* mUnk48;                           // +0x48, /data/d2anime/online_raid_result_base.d2a
    atn::D2A_Task* mUnk4C;                           // +0x4C, /data/d2anime/online_friend_result_base.d2a
    atn::D2A_Task* mUnk50;                           // +0x50, /data/d2anime/online_battlerank_base.d2a
    atn::D2A_Task* mUnk54;                           // +0x54, /data/d2anime/online_battlerank2_base.d2a
    atn::D2A_Task* mUnk58;                           // +0x58, /data/d2anime/online_connect_base.d2a
    atn::D2A_Task* mUnk5C[3];                        // +0x5C, /data/d2anime/online_result.d2a
    atn::D2A_Task* mUnk68;                           // +0x68, /data/d2anime/arena_timeup_xx.d2a
    atn::D2A_Task* mUnk6C[5];                        // +0x6C, /data/d2anime/arena_win_xx.d2a
    atn::D2A_Task* mUnk80[8];                        // +0x80, /data/d2anime/online_battlerank_list.d2a
    atn::D2A_Task* mUnkA0[8];                        // +0xA0, /data/d2anime/online_battlerank2_list.d2a
    atn::D2A_Task* mUnkC0;                           // +0xC0, /data/d2anime/online_info_check.d2a
    atn::D2A_Task* mUnkC4;                           // +0xC4, /data/d2anime/online_item_mark.d2a
    atn::D2A_Task* mUnkC8;                           // +0xC8, /data/d2anime/online_rankup_info.d2a
    int mUnkCC[3];                                   // +0xCC, loop to 3 at 0x804C5BBC
    float mUnkD8[3];                                 // +0xD8, loop to 3 at 0x804C5BC8
    int mUnkE4;                                      // +0xE4, 0x804C5704
    int mUnkE8;                                      // +0xE8, 0x804C5720
    int mUnkEC;                                      // +0xEC, 0x804C5724
    int mUnkF0;                                      // +0xF0, 0x804C5728
    int mUnkF4;                                      // +0xF4, 0x804C572C
    int mUnkF8[3];                                   // +0xF8, loop to 3 at 0x804C6168
    bool mUnk104;                                    // +0x104, 0x804C5730
    atn::D2A_TaskGroup<atn::D2A_Task*, 36> mUnk108;  // +0x108, capacity checked at 0x804C5B84
    int mUnk19C;                                     // +0x19C, 0x804C5738
    int mUnk1A0;                                     // +0x1A0, 0x804C573C
    int mUnk1A4;                                     // +0x1A4, 0x804C6D98
};

}  // namespace MP

#endif  // MP_D2AMPMENURESULT_H
