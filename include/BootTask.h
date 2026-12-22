#ifndef BOOTTASK_H
#define BOOTTASK_H

#include "atn/Task.h"

class BootTask : public atn::Task {
public:
    static BootTask* Create(atn::Task* parent);

    explicit BootTask(atn::Task* parent) : atn::Task(parent), mState(0) {}
    virtual ~BootTask() {}
    virtual bool Query();
    virtual void LoopExecute();

private:
    int mState;     // +0x48
    int mUnk4C;     // +0x4C (never accessed here; sizeof(BootTask) == 0x50)
};

#endif  // BOOTTASK_H
