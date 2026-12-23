#pragma once
#ifndef GMK_OPENBOARD_H
#define GMK_OPENBOARD_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/EfpFile.h"

namespace gmk {

// sizeof 0x580 (allocation in 0x8042B56C). Vtable 0x8078E770.
class OpenBoard : public GimmickCommon {
public:
    OpenBoard(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no),
          mModel(8, 0x20),
          mUnk558(50.0f),
          mUnk55C(0.0f),
          mUnk560(0.0f),
          mUnk564(1.0f),
          mUnk568(0),
          mUnk56C(0.0f),
          mUnk570(0.0f),
          mUnk574(0.0f),
          mUnk57C(0.0f) {
        mState = 0;
    }
    virtual ~OpenBoard();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static OpenBoard* SetTask(atn::Task* parent, int id, int no);  // 0x8042B56C

private:
    atn::Model mModel;        // +0xF4
    atn::ColliObject mColli;  // +0x4C4
    atn::EfpFile mUnk54C;     // +0x54C
    float mUnk558;            // +0x558
    float mUnk55C;            // +0x55C
    float mUnk560;            // +0x560
    float mUnk564;            // +0x564
    unsigned char mUnk568;    // +0x568
    float mUnk56C;            // +0x56C
    float mUnk570;            // +0x570
    float mUnk574;            // +0x574
    float mUnk578;            // +0x578
    float mUnk57C;            // +0x57C
};

}  // namespace gmk

#endif  // GMK_OPENBOARD_H
