#pragma once
#ifndef CAMPSAVELOAD_H
#define CAMPSAVELOAD_H

#include "atn/Texture.h"
#include "atn/LH_Binary.h"
#include "atn/SimpleArray.h"
#include "std/basic_string.h"

class TutorialPopup;

namespace atn {
class D2A_Task;
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn

// sizeof 0x4D0. Constructor 0x80117B54, destructor 0x80117EF4, vtable 0x8077A030.
// Base of MenuSaveTask and MenuLoadTask.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class CampSaveLoad : public atn::Task {
public:
    // sizeof 0x08. The name is from LastWorld_tools.rso; that it is this type is an inference.
    struct ArrowAnime {
        atn::D2A_Task* mUnk00;  // +0x00, save_arrow_l.d2a and save_arrow_r.d2a
        int mUnk04;             // +0x04, cleared by the constructor
    };

    // sizeof 0x18, destructor 0x80117E88. The name is from LastWorld_tools.rso (inferred).
    struct StoryLog {
        unsigned char mUnk00[0xC];  // +0x00, unknown
        std::basic_string<char> mUnk0C;         // +0x0C
    };

    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk4C;
    struct Unk50;
    struct Unk4AC;

    explicit CampSaveLoad(atn::Task* parent);
    virtual ~CampSaveLoad();        // slot 0, 0x80117EF4
    virtual bool Query();           // slot 1, 0x80117FE4
    virtual void LoopExecute();     // slot 2, 0x801185E0
    virtual void Draw();            // slot 3, 0x801189B4
    virtual void VFunc05(int arg);  // slot 5, 0x801191A0
    virtual void VFunc06();         // slot 6, 0x801191A4

    int mUnk48;                                   // +0x48, 0x80118064
    Unk4C* mUnk4C;                                // +0x4C, 0x80117B98
    Unk50* mUnk50;                                // +0x50, 0x80117BA4
    int mUnk54;                                   // +0x54, 0x80117BA8
    atn::D2A_Task* mUnk58;                        // +0x58, /data/d2anime/ui_event_icon_new_map_loop.d2a
    atn::D2A_Task* mUnk5C;                        // +0x5C, /data/d2anime/save_info_bar.d2a
    atn::D2A_Task* mUnk60;                        // +0x60, /data/d2anime/camp_info.d2a
    atn::D2A_Task* mUnk64;                        // +0x64, /data/d2anime/camp_info2.d2a
    atn::D2A_Task* mUnk68;                        // +0x68, /data/d2anime/camp_info5.d2a
    atn::D2A_Task* mUnk6C;                        // +0x6C, /data/d2anime/camp_cursor.d2a
    atn::D2A_Task* mUnk70;                        // +0x70, 0x80118244
    atn::D2A_Task* mUnk74[8];                     // +0x74, loop to 9 at 0x80119650
    atn::D2A_Task* mUnk94[8];                     // +0x94, /data/d2anime/save_select_icon.d2a
    atn::D2A_Task* mUnkB4[8];                     // +0xB4, /data/d2anime/save_select_nodata.d2a
    int mUnkD4[8];                                // +0xD4, loop to 8 at 0x80117DC4
    atn::D2A_TaskInstanceBase<32, 8>* mUnkF4[8];  // +0xF4, loop to 8 at 0x80117DB4
    atn::D2A_Task* mUnk114;                       // +0x114, /data/d2anime/save_select_icon2.d2a
    ArrowAnime mUnk118[2];                        // +0x118, elements of 0x8 bytes
    int mUnk128;                                  // +0x128, 0x80117BAC
    int mUnk12C;                                  // +0x12C, 0x80117C38
    int mUnk130;                                  // +0x130, 0x80117C34
    int mUnk134;                                  // +0x134, 0x80117C3C
    int mUnk138;                                  // +0x138, 0x80117BB0
    int mUnk13C;                                  // +0x13C, 0x80117BB4
    int mUnk140;                                  // +0x140, 0x8011904C
    int mUnk144;                                  // +0x144, 0x80119054
    int mUnk148;                                  // +0x148, 0x80117BB8
    int mUnk14C;                                  // +0x14C, 0x80119140
    int mUnk150;                                  // +0x150, 0x80117BBC
    int mUnk154;                                  // +0x154, 0x80117BC0
    int mUnk158;                                  // +0x158, 0x80117BC4
    int mUnk15C;                                  // +0x15C, 0x80117BC8
    int mUnk160;                                  // +0x160, 0x80117BCC
    int mUnk164;                                  // +0x164, 0x80117BD0
    int mUnk168;                                  // +0x168, 0x80117BD4
    int mUnk16C;                                  // +0x16C, 0x80117BD8
    int mUnk170;                                  // +0x170, 0x80117BDC
    int mUnk174;                                  // +0x174, 0x80117BE0
    TutorialPopup* mUnk178;                       // +0x178, 0x80117C70
    atn::Texture mUnk17C[17];           // +0x17C, array built at 0x80117BE4, 0x30-byte elements
    Unk4AC* mUnk4AC;                              // +0x4AC, counted reference to /preload/saveload.pk (0x80117C30, released by 0x80470528)
    int mUnk4B0;                                  // +0x4B0, 0x80117BF4
    int mUnk4B4;                                  // +0x4B4, 0x80117BF8
    atn::LH_Binary mUnk4B8;                       // +0x4B8, constructed at 0x80117BFC
    atn::SimpleArray<StoryLog> mUnk4C0;           // +0x4C0, destroyed at 0x80117F3C; the element name is from LastWorld_tools.rso (inferred)
    float mUnk4C8;                                // +0x4C8, 0x80117E18
    unsigned char mUnk4CC[0x4];                   // +0x4CC, unknown
};

#endif  // CAMPSAVELOAD_H
