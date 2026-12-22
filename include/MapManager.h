#pragma once
#ifndef MAPMANAGER_H
#define MAPMANAGER_H

#include "atn/Task.h"
#include "atn/static_vector.h"
#include "std/vector.h"

class MapPartsArea;
class MapTask;

namespace atn {
class Sphere;
}

// sizeof 0x160 (allocation in 0x80490EB8). Primary vtable 0x807901E8, instance pointer 0x8087F558.
class MapManager : public atn::Task {
public:
    explicit MapManager(atn::Task* parent);
    virtual ~MapManager();       // 0x80491324
    virtual bool Query();        // 0x80491414
    virtual void LoopExecute();  // 0x8004312C, shared empty function
    virtual void Draw();         // 0x80043128, shared empty function

    static MapManager* SetTask(atn::Task* parent);  // 0x80490EB8, creates and returns instance_
    MapPartsArea* FindArea(atn::Sphere sphere);  // 0x804918A4

    static MapManager* instance_;  // 0x8087F558

private:
    atn::static_vector<MapTask*, 64> mMapTasks;  // +0x048
    int mUnk14C;                                 // +0x14C, map id that restricts the area search
    std::vector<MapPartsArea*> mAreas;           // +0x150
    int mUnk15C;                                 // +0x15C, unknown: not initialised
};

#endif  // MAPMANAGER_H
