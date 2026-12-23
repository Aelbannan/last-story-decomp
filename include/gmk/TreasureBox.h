#pragma once
#ifndef GMK_TREASUREBOX_H
#define GMK_TREASUREBOX_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/EfpFile.h"
#include "gmk/Unk8044D710.h"

namespace db {
struct TreasureBoxParam;
}  // namespace db

namespace gmk {

// sizeof 0x658 (allocation in 0x8040DC30). Vtable 0x8078D598.
class TreasureBox : public GimmickCommon {
public:
    TreasureBox(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no), mModel(8, 0x20), mParam(0), mUnk55C(-1), mUnk654(1) {
        mState = 0;
        mUnk560.fn_8044D9BC(this);
    }
    virtual ~TreasureBox();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual int Slot23(int arg);
    virtual void Slot24(int arg0, int arg1);
    virtual void Slot26(int state);

    static TreasureBox* SetTask(atn::Task* parent, int id, int no);  // 0x8040DC30

private:
    atn::Model mModel;                   // +0xF4
    atn::ColliObject mColli;             // +0x4C4
    atn::EfpFile mUnk54C;                // +0x54C
    const db::TreasureBoxParam* mParam;  // +0x558, returned by 0x8021ECD0
    int mUnk55C;                         // +0x55C
    Unk8044D710 mUnk560;                 // +0x560
    int mUnk654;                         // +0x654
};

}  // namespace gmk

#endif  // GMK_TREASUREBOX_H
