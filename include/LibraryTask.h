#pragma once
#ifndef LIBRARYTASK_H
#define LIBRARYTASK_H

#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"
#include "std/vector.h"

namespace atn {
class D2A_Task;
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn

// sizeof 0xB0. Creator 0x80468F54, constructor 0x80468FBC, destructor 0x80469144, vtable 0x8078FAF0.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class LibraryTask : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk9C;

    explicit LibraryTask(atn::Task* parent);
    virtual ~LibraryTask();      // slot 0, 0x80469144
    virtual bool Query();        // slot 1, 0x80469230
    virtual void LoopExecute();  // slot 2, 0x80469494
    virtual void Draw();         // slot 3, 0x80469650

    atn::LH_Binary mUnk48;                         // +0x48, constructed at 0x80468FF4
    atn::D2A_Task* mUnk50;                         // +0x50, /data/d2anime/library_logo.d2a
    atn::D2A_Task* mUnk54;                         // +0x54, /data/d2anime/library_list_base.d2a
    atn::D2A_TaskInstanceBase<32, 8>* mUnk58[10];  // +0x58, loop to 10 at 0x80469090
    atn::D2A_TaskInstanceBase<32, 8>* mUnk80;      // +0x80, scroll_bar.d2a
    atn::D2A_Task* mUnk84;                         // +0x84, /data/d2anime/library_arrow_l.d2a
    atn::D2A_Task* mUnk88;                         // +0x88, /data/d2anime/library_arrow_r.d2a
    int mUnk8C;                                    // +0x8C, 0x80469020
    int mUnk90;                                    // +0x90, 0x80469024
    atn::Task* mUnk94;                             // +0x94, 0x80469028
    int mUnk98;                                    // +0x98, 0x8046902C
    std::vector<Unk9C> mUnk9C;                     // +0x9C, destroyed at 0x804691E4, element type unknown (stride 0x98)
    atn::Task* mUnkA8;                             // +0xA8, 0x8046903C
    atn::MindowsScopePtr mUnkAC;                   // +0xAC, destroyed at 0x804691B8
};

#endif  // LIBRARYTASK_H
