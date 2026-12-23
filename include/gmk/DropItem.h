#pragma once
#ifndef GMK_DROPITEM_H
#define GMK_DROPITEM_H

#include "GimmickCommon.h"

namespace gmk {

// Item lying on the ground. sizeof 0x2A8 (allocation in 0x804093B4). Vtable 0x8078D460, constructor 0x80409438.
// Only the members that gmk::Item uses are listed.
class DropItem : public GimmickCommon {
public:
    virtual ~DropItem();                          // 0x8040B4B8
    virtual bool Query();                         // 0x804095F0
    virtual void LoopExecute();                   // 0x804096D4
    virtual void Draw();                          // 0x8040A32C
    virtual bool Slot5();                         // 0x8040A994
    virtual void Slot6();                         // 0x8040AA10
    virtual int ScriptTrigger(ScriptParam* param);  // 0x8040AB64
    virtual bool Slot22();                        // 0x803FB788
    virtual void Slot24(int arg0, int arg1);      // 0x8040B1F8, stores arg0 at +0x154
    virtual void Slot25(atn::MindowsFolder* folder);  // 0x8040B4B4

    unsigned char mUnkF4[0x8C];    // +0xF4
    int mUnk180;                   // +0x180
    unsigned char mUnk184[0xC];    // +0x184
    int mUnk190;                   // +0x190
    int mUnk194;                   // +0x194, set by gmk::Item::Slot17
    int mUnk198;                   // +0x198
    unsigned char mUnk19C[0x100];  // +0x19C
    unsigned char mUnk29C;         // +0x29C, player that has it, 0xFF for none (0x804EF0F4)
    int mUnk2A0;                   // +0x2A0, number of the message that waits for its answer (0x804EB938)
    unsigned char mUnk2A4[0x4];    // +0x2A4
};

}  // namespace gmk

extern "C" gmk::DropItem* fn_804093B4(atn::Task* parent, int id, int no);  // gmk::DropItem::SetTask

#endif  // GMK_DROPITEM_H
