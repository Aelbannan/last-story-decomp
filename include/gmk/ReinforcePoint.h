#pragma once
#ifndef GMK_REINFORCEPOINT_H
#define GMK_REINFORCEPOINT_H

#include "GimmickCommon.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace gmk {

// sizeof 0x110 (allocation in 0x803F9420). Vtable 0x8078CDF8.
class ReinforcePoint : public GimmickCommon {
public:
    ReinforcePoint(atn::Task* parent, const gs::GimmickPoint* point)
        : GimmickCommon(parent, point->mGimmickId, point->mNo),
          mPoint(point),
          mUnkF8(0),
          mUnkFC(0),
          mUnk100(0),
          mUnk104(0),
          mUnk108(0),
          mUnk10C(0) {
        mState = 0;
        mLoadState = 1;
    }
    virtual ~ReinforcePoint();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual int Slot23(int kind);

    static ReinforcePoint* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x803F9420

private:
    const gs::GimmickPoint* mPoint;  // +0xF4
    CharaTask* mUnkF8;               // +0xF8
    int mUnkFC;                      // +0xFC
    unsigned int mUnk100;            // +0x100
    int mUnk104;                     // +0x104
    int mUnk108;                     // +0x108
    int mUnk10C;                     // +0x10C
};

}  // namespace gmk

#endif  // GMK_REINFORCEPOINT_H
