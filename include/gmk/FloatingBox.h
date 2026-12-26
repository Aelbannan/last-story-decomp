#pragma once
#ifndef GMK_FLOATINGBOX_H
#define GMK_FLOATINGBOX_H

#include "GimmickCommon.h"
#include "atn/ColliBox.h"
#include "atn/static_vector.h"

class PlayerTask;

namespace gmk {

// sizeof 0x880 (allocation in 0x8042C21C). Vtable 0x8078E808.
class FloatingBox : public GimmickCommon {
public:
    FloatingBox(atn::Task* parent, int id, int no);  // inlined in SetTask
    virtual ~FloatingBox();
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

    static FloatingBox* SetTask(atn::Task* parent, int id, int no);  // 0x8042C21C

private:
    atn::Model mModel;                         // +0xF4
    atn::ColliBox mColli;                      // +0x4C4
    atn::Vector3 mUnk83C;                      // +0x83C
    float mUnk848;                             // +0x848
    float mUnk84C;                             // +0x84C
    float mUnk850;                             // +0x850
    atn::static_vector<PlayerTask*, 8> mUnk854; // +0x854
    float mUnk878;                             // +0x878
    unsigned char mUnk87C[4];                  // +0x87C, unknown
};

}  // namespace gmk

#endif  // GMK_FLOATINGBOX_H
