#pragma once
#ifndef NEWSTAFFROLL_H
#define NEWSTAFFROLL_H

#include "atn/Texture.h"
#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SimpleArray.h"

namespace atn {
class FadeColor;
}  // namespace atn

// sizeof 0xB0. Creator 0x8048FE88, constructor 0x80531090, destructor 0x8053121C, vtable 0x80793888.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class NewStaffRoll : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk6C;

    // Inlined at 0x8048FE88; the name is descriptive.
    static NewStaffRoll* SetTask(atn::Task* parent) {
        return new (MEMORY_TAG_1, "", "", 0) NewStaffRoll(parent);
    }

    explicit NewStaffRoll(atn::Task* parent);
    virtual ~NewStaffRoll();     // slot 0, 0x8053121C
    virtual bool Query();        // slot 1, 0x8053133C
    virtual void LoopExecute();  // slot 2, 0x80531820
    virtual void Draw();         // slot 3, 0x805319C8

    float mUnk48;                    // +0x48, 0x805310CC
    float mSpeed;                    // +0x4C, debug label "Speed"
    float mUnk50;                    // +0x50, 0x805310D4
    float mUnk54;                    // +0x54, 0x805310D8
    float mUnk58;                    // +0x58, 0x805310DC
    float mUnk5C;                    // +0x5C, 0x805310E0
    float mUnk60;                    // +0x60, 0x805310E4
    atn::LH_Binary mUnk64;           // +0x64, constructed at 0x805310E8
    atn::SimpleArray<Unk6C> mUnk6C;  // +0x6C, freed at 0x805312D0, elements destroyed by 0x805311DC
    int mDrawOff;                    // +0x74, debug label "DrawOff"
    atn::MindowsScopePtr mUnk78;     // +0x78, destroyed at 0x805312C4
    atn::Texture mUnk7C;   // +0x7C, constructed at 0x80531110
    atn::FadeColor* mUnkAC;          // +0xAC, 0x80531114
};

#endif  // NEWSTAFFROLL_H
