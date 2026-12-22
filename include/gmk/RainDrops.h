#ifndef GMK_RAINDROPS_H
#define GMK_RAINDROPS_H

#include "GimmickCommon.h"
#include "atn/EfpFile.h"

#include <string.h>

namespace gmk {

class RainDropsTask : public atn::Task {
public:
    unsigned char mPad48[8];   // +0x48
    int mField50;              // +0x50
    unsigned char mField54[0x30]; // +0x54
};

// sizeof 0x188.
class RainDrops : public GimmickCommon {
public:
    RainDrops(atn::Task* parent, int id, int no) : GimmickCommon(parent, id, no), mPrevState(0) {
        mState = 0;
        memset(mTasks, 0, sizeof(mTasks));
    }
    virtual ~RainDrops();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);

    static RainDrops* SetTask(atn::Task* parent, int id, int no);

private:
    int mPrevState;              // +0xF4
    atn::EfpFile mEfps[9];       // +0xF8
    RainDropsTask* mTasks[9];    // +0x164
};

} // namespace gmk

#endif // GMK_RAINDROPS_H
