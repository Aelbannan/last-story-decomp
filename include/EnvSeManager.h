// Auto-generated scaffold for EnvSeManager
// primary vtable: 0x80789CC0  (5 virtuals)
// base:    atn::Task
#pragma once
#ifndef SCAFFOLD_ENVSEMANAGER
#define SCAFFOLD_ENVSEMANAGER

#include "atn/Task.h"

class EnvSeManager : public atn::Task {
public:
    // candidate method names: IsLoading, LoadRequest, SetTask, Start
    virtual ~EnvSeManager();  // slot 0 0x8035E314
    virtual bool Query();  // slot 1 0x8035E524
    virtual void LoopExecute();  // slot 2 0x8035E550
    virtual void Draw();  // slot 3 0x8035E5B8
};

#endif  // SCAFFOLD_ENVSEMANAGER
