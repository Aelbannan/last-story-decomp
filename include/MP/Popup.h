#pragma once
#ifndef MP_POPUP_H
#define MP_POPUP_H

#include "atn/D2A_Task.h"
#include "atn/TaskGroup.h"

namespace gmk {
class DropItem;
}

namespace MP {
class Popup;
}

extern MP::Popup* lbl_8087F840;

namespace MP {

// sizeof 0x90. Creator 0x805012C8 with the constructor inlined in it, destructor 0x80501434, vtable 0x80792A70.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class Popup : public atn::Task {
public:
    static Popup* GetInstance() { return lbl_8087F840; }  // 0x804D640C, weak
    // sizeof 0xC.
    struct Unk5C {
        Unk5C() : mUnk00(0), mUnk04(1e16f), mUnk08(0.0f) {}

        gmk::DropItem* mUnk00;  // +0x00, 0x80501370
        float mUnk04;           // +0x04, 0x8050134C
        float mUnk08;           // +0x08, 0x80501350
    };

    explicit Popup(atn::Task* parent);
    virtual ~Popup();            // slot 0, 0x80501434
    virtual bool Query();        // slot 1, 0x80501494
    virtual void LoopExecute();  // slot 2, 0x8050158C

    // 0x805012C8. Named like the creators in LastWorld_tools.rso.
    static Popup* SetTask(atn::Task* parent);

    atn::D2A_TaskGroup<atn::D2A_Task*, 4> mUnk48;  // +0x48, capacity checked at 0x8050139C
    Unk5C mUnk5C[4];                               // +0x5C, elements of 0xC bytes
    unsigned char mUnk8C[0x4];                     // +0x8C, unknown
};

}  // namespace MP

#endif  // MP_POPUP_H
