#pragma once
#ifndef GMK_TREASUREBOX_H
#define GMK_TREASUREBOX_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/EfpFile.h"
#include "gmk/ItemSlot.h"

namespace db {
struct TreasureTable;
}  // namespace db

namespace gmk {

// sizeof 0x658 (allocation in 0x8040DC30). Vtable 0x8078D598.
// Names of members and nested types: a word of the csv file or of the debug menu is real, every other one is descriptive.
// The same is true for the functions, apart from those that the RSO names.
class TreasureBox : public GimmickCommon {
public:
    TreasureBox(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no), mModel(8, 0x20), mTreasure(0), mItemIndex(-1), mUseSlot(1) {
        mState = 0;
        mItemSlot.Create(this);
    }
    virtual ~TreasureBox();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool IsLoadingResource();
    virtual void ParseFile();
    virtual void Start();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual int GetInfo(int kind);
    virtual void Slot24(int arg0, int arg1);
    virtual void SetGimmickState(int state);

    static TreasureBox* SetTask(atn::Task* parent, int id, int no);  // 0x8040DC30

private:
    atn::Model mModel;                   // +0xF4
    atn::ColliObject mColli;             // +0x4C4
    atn::EfpFile mEfp;                   // +0x54C
    const db::TreasureTable* mTreasure;  // +0x558, returned by 0x8021ECD0
    int mItemIndex;                      // +0x55C
    ItemSlot mItemSlot;                  // +0x560
    int mUseSlot;                        // +0x654
};

}  // namespace gmk

#endif  // GMK_TREASUREBOX_H
