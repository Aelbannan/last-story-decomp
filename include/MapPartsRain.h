#pragma once
#ifndef MAPPARTSRAIN_H
#define MAPPARTSRAIN_H

#include "MapPartsBase.h"
#include "atn/Csv.h"
#include "atn/Rain.h"

// Rain of a map area; also created by gmk::RainDrops. sizeof 0xB8 (allocation in 0x8049CDBC),
// primary vtable 0x807906E8. atn/Rain.h ends at +0x48 so far, but its constructor writes up to +0x5F
// (0x800B1BA0), so sizeof(MapPartsRain) is too small until that header is completed.
class MapPartsRain : public MapPartsBase {
public:
    static MapPartsRain* SetTask(atn::Task* parent, int type, atn::CsvTab& csv);  // 0x8049CDBC

    MapPartsRain(atn::Task* parent, int type, atn::CsvTab& csv);  // 0x8049CE40
    virtual ~MapPartsRain();                                      // slot 0, 0x8049D1BC
    virtual bool Query();                                         // slot 1, 0x8049D22C
    virtual void LoopExecute();                                   // slot 2, 0x8049D234
    virtual void Draw();                                          // slot 3, 0x8049D24C
    virtual void Slot5(atn::MindowsFolder* folder);               // slot 5, 0x8049D1B4

    // Mixes two rains into this one; name descriptive.
    void Blend(const MapPartsRain* from, const MapPartsRain* to);  // 0x8049D1A4

private:
    int mEnabled;     // +0x50
    atn::Rain mRain;  // +0x54
};

#endif  // MAPPARTSRAIN_H
