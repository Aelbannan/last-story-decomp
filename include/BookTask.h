#pragma once
#ifndef BOOKTASK_H
#define BOOKTASK_H

#include "atn/LH_Binary.h"
#include "atn/Task.h"
#include "std/basic_string.h"

namespace atn {
class D2A_Task;
}  // namespace atn

// sizeof 0xA0. Creator 0x804699A4, constructor 0x8046A370, destructor 0x8046A5A8, vtable 0x8078FAB0.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class BookTask : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk9C;

    BookTask(atn::Task* parent, int arg1, int arg2);
    virtual ~BookTask();         // slot 0, 0x8046A5A8
    virtual bool Query();        // slot 1, 0x8046A690
    virtual void LoopExecute();  // slot 2, 0x8046A8A4
    virtual void Draw();         // slot 3, 0x8046A90C

    atn::LH_Binary mUnk48;           // +0x48, constructed at 0x8046A3A8
    atn::D2A_Task* mUnk50;           // +0x50, 0x8046A40C
    atn::D2A_Task* mUnk54[3];        // +0x54, loop to 3 at 0x8046A43C
    atn::D2A_Task* mUnk60[3];        // +0x60, loop to 3 at 0x8046A458
    int mUnk6C;                      // +0x6C, 0x8046A3CC
    int mUnk70;                      // +0x70, 0x8046A3D8
    int mUnk74;                      // +0x74, 0x8046A3DC
    float mUnk78;                    // +0x78, 0x8046A3E0
    float mUnk7C;                    // +0x7C, 0x8046A3E4
    int mUnk80;                      // +0x80, 0x8046A3E8
    int mUnk84;                      // +0x84, 0x8046A3EC
    std::basic_string<char> mUnk88;  // +0x88, destroyed at 0x8046A644
    int mUnk94;                      // +0x94, 0x8046A3FC
    int mUnk98;                      // +0x98, 0x8046A400
    Unk9C* mUnk9C;                   // +0x9C, 0x8046A404
};

#endif  // BOOKTASK_H
