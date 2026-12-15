#ifndef BOOTTASK_H
#define BOOTTASK_H

#include "atn/Task.h"

class BootTask : public atn::Task {
public:
    virtual ~BootTask();
    virtual bool Query();
    virtual void LoopExecute();

private:
    unsigned int mState;  // +0x48
};

#endif  // BOOTTASK_H
