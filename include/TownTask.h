#pragma once
#ifndef TOWNTASK_H
#define TOWNTASK_H

#include "MapTask.h"

class MiniMapTask;

// Map of type 1. sizeof 0x268 (allocation in 0x8049D704), primary vtable 0x807978D0. The constructor calls that of
// MapTask; it sets instance_ and the destructor clears it. Only the members that are used so far are listed.
class TownTask : public MapTask {
public:
    TownTask(atn::Task* parent, int type, int id, int subId);  // 0x805B6C60
    virtual ~TownTask();                                       // 0x805B6EB0
    virtual bool Query();                                      // 0x805B7220
    virtual void LoopExecute();                                // 0x805B739C
    virtual void Draw();                                       // 0x805B7B24

    static TownTask* GetInstance() { return instance_; }  // 0x803830A0

    atn::Vector3 fn_805B81F4(int x, int y) const;  // 0x805B81F4: position of a cell of the grid at +0x134
    void fn_805B8114(const atn::Vector3& position, int* x, int* y);  // 0x805B8114: cell of the map at a position

    static TownTask* instance_;  // 0x8087FA20, name from LastWorld_tools.rso

    unsigned char mUnk11C[0x0C];  // +0x11C, unknown
    int mUnk128;                  // +0x128, set by the constructor of GameScene
    unsigned char mUnk12C[0x12C]; // +0x12C, unknown
    MiniMapTask* mMiniMap;        // +0x258, created by 0x804A7EA4
    unsigned char mUnk25C[0x0C];  // +0x25C, unknown
};

#endif  // TOWNTASK_H
