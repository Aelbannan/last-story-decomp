#pragma once
#ifndef GMK_LOTTASUMMON_H
#define GMK_LOTTASUMMON_H

#include "GimmickCommon.h"
#include "atn/EfpFile.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace gmk {

// sizeof 0x148 (allocation in 0x8043A770). Vtable 0x8078F008.
class LottaSummon : public GimmickCommon {
public:
    LottaSummon(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no), mPoint(0), mUnk134(0), mUnk138(1), mUnk13C(0), mUnk140(0) {
        mState = 1;
    }
    virtual ~LottaSummon();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static LottaSummon* SetTask(atn::Task* parent, int id, int no);  // 0x8043A770
    static LottaSummon* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8043A850

private:
    atn::EfpFile mEfp[5];            // +0xF4
    const gs::GimmickPoint* mPoint;  // +0x130, only set by the SetTask that takes a point
    CharaTask* mUnk134;              // +0x134
    int mUnk138;                     // +0x138
    int mUnk13C;                     // +0x13C
    int mUnk140;                     // +0x140
    unsigned char mUnk144[4];        // +0x144, unknown
};

}  // namespace gmk

#endif  // GMK_LOTTASUMMON_H
