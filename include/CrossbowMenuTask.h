#pragma once
#ifndef CROSSBOWMENUTASK_H
#define CROSSBOWMENUTASK_H

#include "atn/Color.h"
#include "atn/Task.h"
#include "atn/static_vector.h"

namespace atn {
class D2A_Task;
}  // namespace atn

namespace db {
struct Item;
}  // namespace db

// sizeof 0x168. Creator 0x801E9398 with the constructor inlined in it, destructor 0x801E9464, vtable 0x8078298C.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class CrossbowMenuTask : public atn::Task {
public:
    // sizeof 0x14, icon index and color returned by fn_801EA11C. The name is descriptive.
    struct ArrowIcon {
        int mIndex;         // +0x00
        atn::Color mColor;  // +0x04
    };

    explicit CrossbowMenuTask(atn::Task* parent);
    virtual ~CrossbowMenuTask();  // slot 0, 0x801E9464
    virtual bool Query();         // slot 1, 0x801E94D4
    virtual void LoopExecute();   // slot 2, 0x801E97E8
    virtual void Draw();          // slot 3, 0x801E996C

    // 0x801E9398. Named like the creators in LastWorld_tools.rso.
    static CrossbowMenuTask* SetTask(atn::Task* parent);

    void fn_801E9544();                           // 0x801E9544: rebuilds mItemIds
    void fn_801E97DC();                           // 0x801E97DC: resets selection to 0
    void fn_801E9B84(int index, int slot);        // 0x801E9B84: updates one arrow slot in the layout
    void fn_801E9EA4();                           // 0x801E9EA4: restarts open animation and marks dirty
    void MoveSelection(int step, int animate);    // 0x801E9ECC, name descriptive: selects another entry
    int fn_801EA01C() const;                      // 0x801EA01C: id of the selected skill
    void fn_801EA0B4();                           // 0x801EA0B4: consumes one of the selected arrow
    ArrowIcon fn_801EA11C(const db::Item* item);  // 0x801EA11C: icon index and color for an arrow item

    atn::D2A_Task* mUnk48;       // +0x48, /data/d2anime/ui_bowgun_select.d2a
    atn::static_vector<int, 64> mItemIds;  // +0x4C, one per entry, 0: none (0x801EA0B4)
    int mUnk150;                 // +0x150, index of the selected entry (0x801EA0B4)
    int mUnk154;                 // +0x154, 0x801E9420
    int mUnk158;                 // +0x158, 0x801E9424
    int mUnk15C;                 // +0x15C, 0x801E9428
    int mUnk160;                 // +0x160, 0x801E942C
    unsigned char mUnk164[0x4];  // +0x164, unknown
};

extern CrossbowMenuTask* lbl_8087F120;  // set by SetTask, cleared by the destructor

#endif  // CROSSBOWMENUTASK_H
