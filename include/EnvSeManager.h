#pragma once
#ifndef ENVSEMANAGER_H
#define ENVSEMANAGER_H

#include "atn/Task.h"

// Environment sounds, sizeof 0x1B0. Primary vtable 0x80789CC0. No member is known yet.
class EnvSeManager : public atn::Task {
public:
    virtual ~EnvSeManager();     // slot 0 0x8035E314
    virtual bool Query();        // slot 1 0x8035E524
    virtual void LoopExecute();  // slot 2 0x8035E550
    virtual void Draw();         // slot 3 0x8035E5B8

    static EnvSeManager* instance_;  // 0x8087F418
};

#endif  // ENVSEMANAGER_H
