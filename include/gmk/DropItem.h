#pragma once
#ifndef GMK_DROPITEM_H
#define GMK_DROPITEM_H

#include "GimmickCommon.h"
#include "atn/Color.h"
#include "atn/EfpFile.h"
#include "gmk/ItemSlotAnime.h"
#include "gmk/ItemSlot.h"

namespace db {
struct Item;
}

namespace gmk {

// Item lying on the ground. sizeof 0x2A8 (allocation in 0x804093B4). Vtable 0x8078D458.
class DropItem : public GimmickCommon {
public:
    DropItem(atn::Task* parent, int id, int no);  // 0x80409438
    virtual bool Query();                         // 0x804095F0
    virtual void LoopExecute();                   // 0x804096D4
    virtual void Draw();                          // 0x8040A32C
    virtual bool Slot5();                         // 0x8040A994
    virtual void Slot6();                         // 0x8040AA10
    virtual int ScriptTrigger(ScriptParam* param);  // 0x8040AB64
    // 0x803FB788, weak: can it be taken
    virtual bool Slot22() { return IsUnkA() && mKindNo >= 0; }
    virtual void Slot24(int arg0, int arg1);      // 0x8040B1F8, sets the treasure table
    virtual void Slot25(atn::MindowsFolder* folder) {}  // 0x8040B4B4

    static DropItem* SetTask(atn::Task* parent, int id, int no);  // 0x804093B4
    static int GetEffectNo(int itemId);  // 0x8040B394, name descriptive: number of the effect for the item

    bool IsUnkA() const { return 3 <= mState && mState <= 5; }  // inlined in 0x803FB788, the name is descriptive

private:
    enum { KIND_MAX = 7 };

    void GiveItem();  // 0x8040B200, name descriptive: gives the item to the player

    atn::EfpFile mUnkF4[KIND_MAX];         // +0xF4, EFP, effects by the kind of the item
    atn::EfpFile mEfpGet;                  // +0x148, EFP_GET
    int mUnk154;                           // +0x154, treasure table that the item is drawn from
    int mUnk158;                           // +0x158, number of the item
    int mUnk15C;                           // +0x15C, how many
    const db::Item* mUnk160;               // +0x160
    float mUnk164;                         // +0x164, alpha of the name, 0 to 1
    int mKindNo;                           // +0x168, index in mUnkF4, -1; the name is descriptive
    atn::Color mColor;                     // +0x16C, of the effects
    int mUnk17C;                           // +0x17C, show the name of the item

public:
    int mUnk180;                   // +0x180, 1: falls to the ground

private:
    atn::Vector3 mUnk184;          // +0x184, from mPosition to the name

public:
    int mUnk190;                   // +0x190, is it a weapon that is used at once, in multiplayer
    int mUnk194;                   // +0x194, set by gmk::Item::Slot17
    int mUnk198;                   // +0x198
    ItemSlot mUnk19C;              // +0x19C

private:
    ItemSlotAnime::List<2> mUnk290;  // +0x290, ui_slot_ok.d2b and ui_slot_ok_rare.d2b

public:
    unsigned char mUnk29C;         // +0x29C, player that has it, 0xFF for none (0x804EF0F4)
    int mUnk2A0;                   // +0x2A0, number of the message that waits for its answer (0x804EB938)
    unsigned char mUnk2A4[0x4];    // +0x2A4
};

}  // namespace gmk

#endif  // GMK_DROPITEM_H
