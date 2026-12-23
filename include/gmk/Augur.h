#pragma once
#ifndef GMK_AUGUR_H
#define GMK_AUGUR_H

#include "GimmickCommon.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace gmk {

// sizeof 0x150 (allocation in 0x8041EB80). Vtable 0x8078DFB0.
class Augur : public GimmickCommon {
public:
    Augur(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8041EBF4
    virtual ~Augur();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();

    static Augur* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8041EB80

private:
    const gs::GimmickPoint* mPoint;  // +0xF4
    int mUnkF8;                      // +0xF8
    int mUnkFC;                      // +0xFC
    int mUnk100;                     // +0x100
    atn::Vector3 mUnk104;            // +0x104
    atn::Vector3 mUnk110;            // +0x110
    CharaTask* mUnk11C;              // +0x11C
    CharaTask* mUnk120;              // +0x120
    int mUnk124;                     // +0x124
    int mUnk128;                     // +0x128
    atn::Vector3 mUnk12C;            // +0x12C
    atn::Vector3 mUnk138;            // +0x138
    unsigned char mUnk144[4];        // +0x144, unknown
    int mUnk148;                     // +0x148
    unsigned char mUnk14C[4];        // +0x14C, unknown
};

}  // namespace gmk

#endif  // GMK_AUGUR_H
