#pragma once
#ifndef TOWNTASK_H
#define TOWNTASK_H

#include "atn/Task.h"

class MiniMapTask;

// Primary vtable 0x807978D0, instance pointer 0x8087FA20 (set by the constructor 0x805B6C60,
// cleared by the destructor). Only the members that are used so far are listed.
class TownTask : public atn::Task {
public:
    virtual ~TownTask();         // 0x805B6EB0
    virtual bool Query();        // 0x805B7220
    virtual void LoopExecute();  // 0x805B739C
    virtual void Draw();         // 0x805B7B24

    unsigned char mUnk48[0x210];  // +0x48, unknown
    MiniMapTask* mMiniMap;        // +0x258, created by 0x804A7EA4
};

extern TownTask* lbl_8087FA20;  // the original name is unknown

#endif  // TOWNTASK_H
