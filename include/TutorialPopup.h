#pragma once
#ifndef TUTORIALPOPUP_H
#define TUTORIALPOPUP_H

#include "atn/LH_Binary.h"
#include "atn/Task.h"
#include "boost/array.h"

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0xB8. Creator 0x805BC6CC, constructor 0x805BC740, destructor 0x805BD450, vtable 0x80797974.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class TutorialPopup : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk50;

    // sizeof 0x10.
    struct PageInfo {
        int mUnk00;             // +0x00, 0x805BC7DC
        atn::D2A_Task* mUnk04;  // +0x04, 0x805BD204
        float mUnk08;           // +0x08, 0x805BD250
        int mUnk0C;             // +0x0C, 0x805BD260
    };

    TutorialPopup(atn::Task* parent, int id, int arg2);
    virtual ~TutorialPopup();    // slot 0, 0x805BD450
    virtual bool Query();        // slot 1, 0x805BC9F4
    virtual void LoopExecute();  // slot 2, 0x805BCD00

    int mUnk48;                        // +0x48, 0x805BC768
    atn::D2A_Task* mUnk4C;             // +0x4C, 0x805BC784
    Unk50* mUnk50;                     // +0x50, 0x805BC790
    float mUnk54;                      // +0x54, 0x805BC794
    int mUnk58;                        // +0x58, 0x805BC798
    atn::LH_Binary mUnk5C;             // +0x5C, constructed at 0x805BC79C
    int mUnk64;                        // +0x64, 0x805BC7BC
    boost::array<PageInfo, 4> mUnk68;  // +0x68, elements of 0x10 bytes
    int mUnkA8;                        // +0xA8, 0x805BC800
    float mUnkAC;                      // +0xAC, 0x805BC7F8
    atn::D2A_Task* mUnkB0;             // +0xB0, tips_shd.d2a
    unsigned char mUnkB4[0x4];         // +0xB4, unknown
};

#endif  // TUTORIALPOPUP_H
