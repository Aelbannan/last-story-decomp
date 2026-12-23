#pragma once
#ifndef MP_D2AMPMENURANKMARK_H
#define MP_D2AMPMENURANKMARK_H

#include "atn/LH_Binary.h"
#include "atn/SimpleArray.h"
#include "atn/Task.h"

namespace atn {
class D2A_Task;
}  // namespace atn

namespace MP {

// sizeof 0xC8. Constructor 0x804AE888, destructor 0x804B4304, vtable 0x80790A78.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class D2AMpMenuRankMark : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct UnkB0;

    // sizeof 0xC.
    struct Unk50 {
        unsigned int mUnk00;  // +0x00, 0x804B4510, bit flags
        unsigned int mUnk04;  // +0x04, 0x804B4538, bit flags
        unsigned int mUnk08;  // +0x08, 0x804B4564, bit flags
    };

    explicit D2AMpMenuRankMark(atn::Task* parent);
    virtual ~D2AMpMenuRankMark();  // slot 0, 0x804B4304
    virtual bool Query();          // slot 1, 0x804B43A8

    atn::LH_Binary mUnk48;           // +0x48, constructed at 0x804AF020
    Unk50 mUnk50[8];                 // +0x50, elements of 0xC bytes
    atn::SimpleArray<UnkB0> mUnkB0;  // +0xB0, freed at 0x804B4344
    atn::D2A_Task* mUnkB8[3];        // +0xB8, /data/d2anime/online_rank_mark.d2a
    unsigned char mUnkC4[0x4];       // +0xC4, unknown
};

}  // namespace MP

#endif  // MP_D2AMPMENURANKMARK_H
