// Auto-generated scaffold for EnvSePoint
// primary vtable: 0x80789E18  (7 virtuals)
// base:    atn::Task
#pragma once
#ifndef SCAFFOLD_ENVSEPOINT
#define SCAFFOLD_ENVSEPOINT

#include "atn/Task.h"

class EnvSePoint : public atn::Task {
public:
    virtual ~EnvSePoint();  // slot 0 0x803611E8
    virtual bool Query();  // slot 1 0x803612DC
    virtual void LoopExecute();  // slot 2 0x803612E0
    virtual void Draw();  // slot 3 0x803612F4
    virtual void vfunc5();  // slot 5 0x8036126C
    virtual void vfunc6();  // slot 6 0x8036103C

private:
    unsigned char mUnk48[0x1C];
    int mField64;
};

#endif  // SCAFFOLD_ENVSEPOINT
