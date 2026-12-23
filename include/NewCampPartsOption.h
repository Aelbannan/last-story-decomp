#pragma once
#ifndef NEWCAMPPARTSOPTION_H
#define NEWCAMPPARTSOPTION_H

#include "NewCampPartsBase.h"
#include "atn/LH_Binary.h"
#include "atn/static_vector.h"

namespace atn {
class D2A_Task;
class D3Anime;
}  // namespace atn

// sizeof 0x14C0. Creator 0x80521E20, constructor 0x80521E84, destructor 0x805227D0, vtable 0x80793610.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class NewCampPartsOption : public NewCampPartsBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct UnkE0;

    // sizeof 0xC, constructor 0x80526660, destructor 0x805226A8.
    struct UnkF0 {
        struct Unk8;
        atn::D3Anime* mUnk00;  // +0x00, 0x80522058
        int mUnk04;            // +0x04, 0x80522068
        Unk8* mUnk08;          // +0x08, 0x805220A4
    };

    // sizeof 0x110, constructor 0x80522714, destructor 0x80522768.
    struct Unk190 {
        char mUnk00[16];        // +0x00, text, the constructor clears the first character (0x80522744)
        wchar_t mUnk10[4][32];  // +0x10, four texts, constructed at 0x8052274C
    };

    explicit NewCampPartsOption(NewCampTask* parent);
    virtual ~NewCampPartsOption();                     // slot 0, 0x805227D0
    virtual void LoopExecute();                        // slot 2, 0x805231F4
    virtual void Draw();                               // slot 3, 0x805233FC
    virtual void VFunc05(MapTask* map);                // slot 5, 0x80522880
    virtual void VFunc06();                            // slot 6, 0x80524824
    virtual void VFunc07();                            // slot 7, 0x80524D54
    virtual void VFunc08();                            // slot 8, 0x80524DA0
    virtual void VFunc09();                            // slot 9, 0x80524E84
    virtual void VFunc10();                            // slot 10, 0x80524E5C
    virtual void VFunc13(int pause);                   // slot 13, 0x80524C00
    virtual void VFunc14(atn::MindowsFolder* folder);  // slot 14, 0x80526138
    virtual void VFunc16();                            // slot 16, 0x8052624C
    virtual int VFunc17();                             // slot 17, 0x80522878

    float mUnkD4;                            // +0xD4, 0x80521EC8
    int mUnkD8;                              // +0xD8, 0x80521ED4
    int mUnkDC;                              // +0xDC, 0x80521ED8
    UnkE0* mUnkE0;                           // +0xE0, 0x80521EDC
    int mUnkE4;                              // +0xE4, 0x805257D8
    int mUnkE8;                              // +0xE8, 0x80521EE0
    unsigned char mUnkEC[0x4];               // +0xEC, unknown
    UnkF0 mUnkF0[6];                         // +0xF0, elements of 0xC bytes
    atn::D3Anime* mUnk138;                   // +0x138, /data/d2anime/option_controller_cursor.d2a
    atn::D3Anime* mUnk13C[2];                // +0x13C, /data/d2anime/option_controller0.d2a
    atn::D3Anime* mUnk144[2];                // +0x144, /data/d2anime/option_controller0_dive.d2a
    float mUnk14C[2];                        // +0x14C, loop to 2 at 0x80523C04
    int mUnk154;                             // +0x154, 0x80522674
    int mUnk158;                             // +0x158, 0x8052267C
    int mUnk15C;                             // +0x15C, 0x80522688
    float mUnk160;                           // +0x160, 0x80522680
    float mUnk164;                           // +0x164, 0x8052268C
    float mUnk168;                           // +0x168, 0x80522684
    float mUnk16C;                           // +0x16C, 0x80522690
    int mUnk170;                             // +0x170, 0x8052259C
    atn::D2A_Task* mUnk174;                  // +0x174, /data/d2anime/brightness_base.d2a
    atn::D2A_Task* mUnk178;                  // +0x178, /data/d2anime/brightness_bar.d2a
    atn::D2A_Task* mUnk17C;                  // +0x17C, /data/d2anime/status_select.d2a
    float mUnk180;                           // +0x180, 0x80521EF0
    atn::LH_Binary mUnk184;                  // +0x184, constructed at 0x80521EF8
    atn::static_vector<Unk190, 18> mUnk18C;  // +0x18C, count and elements of 0x110 bytes
    atn::Vector3 mMoveOffset;                // +0x14B0, debug label "MoveOffset"
    unsigned char mUnk14BC[0x4];             // +0x14BC, unknown
};

#endif  // NEWCAMPPARTSOPTION_H
