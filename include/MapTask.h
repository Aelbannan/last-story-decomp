// Auto-generated scaffold for MapTask
// primary vtable: 0x80790748  (5 virtuals)
// base:    atn::Task
#pragma once
#ifndef SCAFFOLD_MAPTASK
#define SCAFFOLD_MAPTASK

#include "atn/Task.h"

class MapTask : public atn::Task {
public:
    // candidate method names: CreateParts, GetMapGimmickLocatorSetList, GetMapId, GetMapNameFromId, GetMapSubId, GetMapType, SetTask
    virtual ~MapTask();          // slot 0 0x8049DDD8
    virtual bool Query();        // slot 1 0x8049DEE4
    virtual void LoopExecute();  // slot 2 0x8049EBAC
    virtual void Draw();         // slot 3 0x8049ED6C

    // Names from LastWorld_tools.rso, inlined.
    int GetMapType() const { return mMapType; }
    int GetMapId() const { return mMapId; }
    int GetMapSubId() const { return mMapSubId; }

private:
    int mMapType;   // +0x48, see MapIdTable::mMapType
    int mMapId;     // +0x4C
    int mMapSubId;  // +0x50
    // More members follow.
};

#endif  // SCAFFOLD_MAPTASK
