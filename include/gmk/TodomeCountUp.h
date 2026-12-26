#pragma once
#ifndef GMK_TODOMECOUNTUP_H
#define GMK_TODOMECOUNTUP_H

#include "GimmickCommon.h"
#include "atn/static_vector.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace gmk {

// sizeof 0x2118 (allocation in 0x8042F0B4). Vtable 0x8078EB70.
class TodomeCountUp : public GimmickCommon {
public:
    struct SeName {
        char mName[64];
    };

    TodomeCountUp(atn::Task* parent, const gs::GimmickPoint* point);
    virtual ~TodomeCountUp();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot7();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);

    static TodomeCountUp* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8042F0B4

protected:
    const gs::GimmickPoint* mPoint;           // +0xF4
    CharaTask* mUnkF8;                        // +0xF8
    int mUnkFC;                               // +0xFC
    int mUnk100;                              // +0x100
    int mUnk104;                              // +0x104
    atn::LH_Binary mUnk108;                   // +0x108
    atn::static_vector<SeName, 128> mUnk110;  // +0x110
    int mUnk2114;                             // +0x2114
};

} // namespace gmk

#endif // GMK_TODOMECOUNTUP_H
