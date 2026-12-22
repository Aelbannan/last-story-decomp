#pragma once
#ifndef MAPPARTBASE_H
#define MAPPARTBASE_H

#include "MapPartsCommon.h"
#include "atn/Task.h"

// Pair of vectors that Slot7 returns by value; the base version returns the empty box
// (+1e16, -1e16).
struct MapPartsBounds;

class MapPartsBase : public atn::Task {
public:
    MapPartsBase(atn::Task* parent, int field48);
    virtual ~MapPartsBase() {}

    virtual void Slot5();   // 0x8049641C
    virtual bool Slot6();   // 0x8049639C
    virtual MapPartsBounds Slot7();  // 0x8042488C
    virtual void Slot8();   // 0x80496398
    virtual void Slot9();   // 0x80496394
    virtual int Slot10();   // 0x8049638C

    void LinkTail(MapPartsBase* tail);
    void SetField4C(MapPartsBase* value);

protected:
    int mField48;           // +0x48
    MapPartsBase* mField4C; // +0x4C
};

#endif  // MAPPARTBASE_H
