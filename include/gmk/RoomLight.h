#pragma once
#ifndef GMK_ROOMLIGHT_H
#define GMK_ROOMLIGHT_H

#include "GimmickCommon.h"
#include "Unk800C16C0.h"
#include "atn/Vector2.h"

namespace gmk {

// sizeof 0x160 (allocation in 0x8041FF08). Vtable 0x8078E048.
class RoomLight : public GimmickCommon {
public:
    RoomLight(atn::Task* parent, int id, int no);  // inlined in SetTask
    virtual ~RoomLight();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot25(atn::MindowsFolder* folder);

    static RoomLight* SetTask(atn::Task* parent, int id, int no);  // 0x8041FF08

private:
    float mUnkF4;           // +0xF4
    int mUnkF8;             // +0xF8
    Unk800C16C0 mLight;     // +0xFC
    int mUnk14C;            // +0x14C, -1
    atn::Vector2 mMaxSize;  // +0x150, debug label "MaxSize"
    atn::Vector2 mUnk158;   // +0x158
};

}  // namespace gmk

#endif  // GMK_ROOMLIGHT_H
