#pragma once
#ifndef MP_D2AMPMENULOBBY_H
#define MP_D2AMPMENULOBBY_H

#include "atn/D2A_Task.h"
#include "atn/TaskGroup.h"
#include "std/vector.h"

namespace atn {
class FadeColor;
}  // namespace atn

namespace MP {

// sizeof 0xF98. Creator 0x804BBBA0, constructor 0x804BBC28, destructor 0x804BC390, vtable 0x80790CCC.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class D2AMpMenuLobby : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct UnkF84;

    // sizeof 0x22C, constructor 0x804BC30C, destructor 0x804BC330.
    struct Unk80 {
        atn::D2A_Task* mUnk00;  // +0x00, 0x804BC00C
        atn::D2A_Task* mUnk04;  // +0x04, 0x804BC054
        atn::D2A_Task* mUnk08;  // +0x08, 0x804BC09C
        atn::D2A_Task* mUnk0C;  // +0x0C, 0x804BC0E4
        atn::D2A_Task* mUnk10;  // +0x10, 0x804BC12C
        atn::D2A_Task* mUnk14;  // +0x14, 0x804BC174
        int mUnk18;             // +0x18, 0x804BD5E4
        int mUnk1C;             // +0x1C, 0x804C19F8
        int mUnk20;             // +0x20, 0x804BFE20
        int mUnk24;             // +0x24, 0x804BFE2C
        int mUnk28;             // +0x28, 0x804BDC30
        wchar_t mUnk2C[256];    // +0x2C, text, the constructor clears the first character
    };

    D2AMpMenuLobby(atn::Task* parent, int arg1, int arg2);
    virtual ~D2AMpMenuLobby();   // slot 0, 0x804BC390
    virtual bool Query();        // slot 1, 0x804BC458
    virtual void LoopExecute();  // slot 2, 0x804BDD68
    virtual void Draw();         // slot 3, 0x804C06C8
    virtual void Slot5();        // slot 5, 0x804BD9B0
    virtual void Slot6();        // slot 6, 0x804BD9B4

    unsigned char mUnk48[0x4];                       // +0x48, unknown
    atn::D2A_Task* mUnk4C;                           // +0x4C, 0x804BBD0C
    atn::D2A_Task* mUnk50;                           // +0x50, /data/d2anime/online_raid_time.d2a
    atn::D2A_Task* mUnk54;                           // +0x54, /data/d2anime/online_raid_logo.d2a
    atn::D2A_Task* mUnk58;                           // +0x58, /data/d2anime/online_versus_logo.d2a
    atn::D2A_Task* mUnk5C;                           // +0x5C, /data/d2anime/online_face_select.d2a
    unsigned char mUnk60[0x4];                       // +0x60, unknown
    atn::D2A_Task* mUnk64;                           // +0x64, /data/d2anime/online_info_start.d2a
    atn::D2A_Task* mUnk68;                           // +0x68, /data/d2anime/online_connect_base.d2a
    atn::D2A_Task* mUnk6C;                           // +0x6C, /data/d2anime/online_map_logo.d2a
    atn::D2A_Task* mUnk70;                           // +0x70, /data/d2anime/online_map_base.d2a
    atn::D2A_Task* mUnk74;                           // +0x74, /data/d2anime/online_map_list9_base.d2a
    atn::D2A_Task* mUnk78;                           // +0x78, /data/d2anime/online_map_list5_base.d2a
    atn::FadeColor* mUnk7C;                          // +0x7C, 0x804BC2E4
    Unk80 mUnk80[6];                                 // +0x80, elements of 0x22C bytes
    int mUnkD88;                                     // +0xD88, 0x804BBC90
    int mUnkD8C;                                     // +0xD8C, 0x804BBCA0
    int mUnkD90;                                     // +0xD90, 0x804BBCA4
    unsigned char mUnkD94[0x4];                      // +0xD94, unknown
    int mUnkD98;                                     // +0xD98, 0x804BBCA8
    int mUnkD9C;                                     // +0xD9C, 0x804BBCAC
    int mUnkDA0;                                     // +0xDA0, 0x804BBCB0
    int mUnkDA4;                                     // +0xDA4, 0x804BBCB4
    int mUnkDA8;                                     // +0xDA8, 0x804BBCB8
    int mUnkDAC;                                     // +0xDAC, 0x804BBCBC
    int mUnkDB0;                                     // +0xDB0, 0x804BBCC0
    unsigned int mUnkDB4;                            // +0xDB4, 0x804BBCC4, bit flags
    int mUnkDB8;                                     // +0xDB8, 0x804BD1DC
    int mUnkDBC[4];                                  // +0xDBC, loop to 4 at 0x804BF9F4
    int mUnkDCC;                                     // +0xDCC, 0x804BBCC8
    unsigned int mUnkDD0;                            // +0xDD0, 0x804BBCCC, bit flags
    int mUnkDD4[16];                                 // +0xDD4, loop to 16 at 0x804C1518
    int mUnkE14[16];                                 // +0xE14, loop to 16 at 0x804C1584
    int mUnkE54;                                     // +0xE54, 0x804C25D0
    int mUnkE58;                                     // +0xE58, 0x804BBCD0
    unsigned int mUnkE5C;                            // +0xE5C, 0x804BBCD4, bit flags
    int mUnkE60;                                     // +0xE60, 0x804BBCD8
    int mUnkE64;                                     // +0xE64, 0x804BBCDC
    int mUnkE68;                                     // +0xE68, 0x804BBCE0
    int mUnkE6C;                                     // +0xE6C, 0x804BC278
    int mUnkE70;                                     // +0xE70, 0x804BC27C
    int mUnkE74;                                     // +0xE74, 0x804BBD00
    int mUnkE78;                                     // +0xE78, 0x804BBCE4
    int mUnkE7C;                                     // +0xE7C, 0x804BBCE8
    atn::D2A_TaskGroup<atn::D2A_Task*, 64> mUnkE80;  // +0xE80, capacity checked at 0x804BC010
    std::vector<UnkF84> mUnkF84;                     // +0xF84, destroyed at 0x804BC404, element type unknown
    int mUnkF90;                                     // +0xF90, 0x804BBCFC
    unsigned char mUnkF94[0x4];                      // +0xF94, unknown
};

}  // namespace MP

#endif  // MP_D2AMPMENULOBBY_H
