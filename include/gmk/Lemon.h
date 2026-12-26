#pragma once
#ifndef GMK_LEMON_H
#define GMK_LEMON_H

#include "GimmickCommon.h"
#include "atn/ModelInstance.h"
#include "gs/GimmickPoint.h"

namespace atn {
struct ColliEntry;
}  // namespace atn

namespace gmk {

// sizeof 0x1A0 (allocation in 0x8041524C). Vtable 0x8078D9E0.
class Lemon : public GimmickCommon {
public:
    Lemon(atn::Task* parent, int id, int no);  // inlined in SetTask
    virtual ~Lemon();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);

    static Lemon* SetTask(atn::Task* parent, int id, int no);  // 0x8041524C
    static Lemon* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8041537C

    void SetUnk17C(const atn::Vector3& value) { mUnk17C = value; }

private:
    void fn_80415F6C();
    int fn_80416268(atn::ColliEntry* result, const atn::Vector3& start, const atn::Vector3& move, float radius);

    atn::ModelInstance mModel;  // +0xF4
    atn::Vector3 mUnk17C;       // +0x17C, set by gmk::LemonBucket
    float mUnk188;              // +0x188
    float mUnk18C;              // +0x18C
    float mUnk190;              // +0x190
    int mUnk194;                // +0x194
    int mUnk198;                // +0x198, -1
    unsigned char mUnk19C[4];   // +0x19C, unknown
};

}  // namespace gmk

#endif  // GMK_LEMON_H
