#pragma once
#ifndef MP_D2AMPMENUFRIEND_H
#define MP_D2AMPMENUFRIEND_H

#include "atn/D2A_Task.h"
#include "atn/TaskGroup.h"
#include "std/vector.h"

namespace MP {

// sizeof 0x3B8. Creator 0x804B6988, constructor 0x804B69F0, destructor 0x804B6D4C, vtable 0x80790BC8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class D2AMpMenuFriend : public atn::Task {
public:
    explicit D2AMpMenuFriend(atn::Task* parent);
    virtual ~D2AMpMenuFriend();  // slot 0, 0x804B6D4C
    virtual bool Query();        // slot 1, 0x804B6DFC
    virtual void LoopExecute();  // slot 2, 0x804B7920
    virtual void Draw();         // slot 3, 0x804B8A80
    virtual void Slot5();        // slot 5, 0x804B76EC
    virtual void Slot6();        // slot 6, 0x804B76F0

    wchar_t mUnk48[256];                             // +0x48, text, 0x804B8354; length up to the next known member
    bool mUnk248;                                    // +0x248, 0x804B6A30
    atn::D2A_Task* mUnk24C;                          // +0x24C, 0x804B6A78
    atn::D2A_Task* mUnk250;                          // +0x250, /data/d2anime/online_friendlist_base.d2a
    atn::D2A_Task* mUnk254;                          // +0x254, /data/d2anime/online_friendlist_list.d2a
    atn::D2A_Task* mUnk258[10];                      // +0x258, /data/d2anime/online_friendlist_list.d2a
    atn::D2A_Task* mUnk280;                          // +0x280, /data/d2anime/online_friendlist_input_base.d2a
    atn::D2A_Task* mUnk284;                          // +0x284, /data/d2anime/online_friendlist_input2.d2a
    atn::D2A_Task* mUnk288[12];                      // +0x288, /data/d2anime/online_friendlist_input1.d2a
    atn::D2A_Task* mUnk2B8;                          // +0x2B8, /data/d2anime/scroll_bar.d2a
    int mUnk2BC;                                     // +0x2BC, 0x804B6A34
    int mUnk2C0;                                     // +0x2C0, 0x804B6A38
    unsigned char mUnk2C4[0x4];                      // +0x2C4, unknown
    unsigned int mUnk2C8;                            // +0x2C8, 0x804B6A3C, bit flags
    int mUnk2CC[2];                                  // +0x2CC, loop to 2 at 0x804B8998
    int mUnk2D4;                                     // +0x2D4, 0x804B6A40
    int mUnk2D8;                                     // +0x2D8, 0x804B6A44
    int mUnk2DC;                                     // +0x2DC, 0x804B6A48
    int mUnk2E0;                                     // +0x2E0, 0x804B6A4C
    int mUnk2E4;                                     // +0x2E4, 0x804B7558
    int mUnk2E8[12];                                 // +0x2E8, loop to 12 at 0x804B6CA0
    int mUnk318;                                     // +0x318, 0x804B6A50
    int mUnk31C;                                     // +0x31C, 0x804B6A54
    int mUnk320;                                     // +0x320, 0x804B76B4
    atn::D2A_TaskGroup<atn::D2A_Task*, 32> mUnk324;  // +0x324, capacity checked at 0x804B6B68
    std::vector<int> mUnk3A8;                        // +0x3A8, destroyed at 0x804B6DC0, 4-byte elements
    unsigned char mUnk3B4[0x4];                      // +0x3B4, unknown
};

}  // namespace MP

#endif  // MP_D2AMPMENUFRIEND_H
