#pragma once
#ifndef TUTORIALTASK_H
#define TUTORIALTASK_H

#include "atn/LH_Binary.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "boost/array.h"

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0x5C8. Creator 0x805B9F54, constructor 0x805B9FC8, destructor 0x805BD3B0, vtable 0x807979B0.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class TutorialTask : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk50;
    struct Unk5B8;

    // sizeof 0x4C, constructor 0x805BA11C, destructor 0x805B9ECC.
    struct PageInfo {
        struct Unk3C;
        int mUnk00;                 // +0x00, 0x805BB760
        atn::D2A_Task* mUnk04;      // +0x04, 0x805BB778
        unsigned char mUnk08[0x8];  // +0x08, unknown
        int mUnk10;                 // +0x10, 0x805BBEAC
        float mUnk14;               // +0x14, 0x805BB7E0
        atn::Vector3 mUnk18;        // +0x18, 0x805BC2E0
        atn::Vector3 mUnk24;        // +0x24, 0x805BC2EC
        float mUnk30;               // +0x30, 0x805BB858
        int mUnk34;                 // +0x34, 0x805BB7A0
        float mUnk38;               // +0x38, 0x805BB7B0
        Unk3C* mUnk3C;              // +0x3C, 0x805BBC34
        atn::D2A_Task* mUnk40;      // +0x40, 0x805BBCF8
        int mUnk44;                 // +0x44, 0x805BBC44
        int mUnk48;                 // +0x48, 0x805BBC54
    };

    TutorialTask(atn::Task* parent, int id, int arg2);
    virtual ~TutorialTask();     // slot 0, 0x805BD3B0
    virtual bool Query();        // slot 1, 0x805BA16C
    virtual void LoopExecute();  // slot 2, 0x805BAC18
    virtual void Draw();         // slot 3, 0x805BB5A0

    int mUnk48;                         // +0x48, 0x805B9FF8
    atn::D2A_Task* mUnk4C;              // +0x4C, 0x805BA014
    Unk50* mUnk50;                      // +0x50, 0x805BA024
    atn::Vector3 mUnk54;                // +0x54, 0x805BC114
    atn::Vector3 mUnk60;                // +0x60, 0x805BC124
    atn::Vector3 mUnk6C;                // +0x6C, 0x805BC108
    atn::Vector3 mUnk78;                // +0x78, 0x805BC118
    float mUnk84;                       // +0x84, 0x805BA028
    int mUnk88;                         // +0x88, 0x805BA02C
    unsigned char mUnk8C[0x1F4];        // +0x8C, an atn::Camera (0x1F4 bytes, set up like the one of 0x8004B290 at 0x805B9FC8)
    unsigned char mUnk280[0x1F4];       // +0x280, an atn::Camera (0x1F4 bytes, set up like the one of 0x8004B290 at 0x805B9FC8)
    boost::array<PageInfo, 4> mUnk474;  // +0x474, elements of 0x4C bytes
    atn::LH_Binary mUnk5A4;             // +0x5A4, constructed at 0x805BA06C
    int mUnk5AC;                        // +0x5AC, 0x805BA090
    int mUnk5B0;                        // +0x5B0, 0x805BA09C
    int mUnk5B4;                        // +0x5B4, 0x805BA0A0
    Unk5B8* mUnk5B8;                    // +0x5B8, 0x805BA0A4
    int mUnk5BC;                        // +0x5BC, 0x805BA0A8
    int mUnk5C0;                        // +0x5C0, 0x805BA0AC
    unsigned char mUnk5C4[0x4];         // +0x5C4, unknown
};

#endif  // TUTORIALTASK_H
