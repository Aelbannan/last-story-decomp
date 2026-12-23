#pragma once
#ifndef MAPPARTSAREA_H
#define MAPPARTSAREA_H

#include "MapPartsBase.h"
#include "atn/LH_Binary.h"
#include "std/vector.h"

// Scene areas of a map (part type 6). sizeof 0x70 (allocation in 0x80491F94), primary vtable 0x80790218.
class MapPartsArea : public MapPartsBase {
public:
    // One area, sizeof 0x314; freed by the destructor of MapPartsArea. Only the members read by the
    // functions below and by MapTask are listed.
    class Area;

    // Allocates and constructs the part; returns 0 without a parent.
    static MapPartsArea* SetTask(atn::Task* parent, int type, const char* name);  // 0x80491F94

    virtual ~MapPartsArea();                         // slot 0, 0x804920D8
    virtual bool Query();                            // slot 1, 0x804923B4
    virtual void LoopExecute();                      // slot 2, 0x80495EA8
    virtual void Draw();                             // slot 3, 0x80495F78
    virtual void Slot5(atn::MindowsFolder* folder);  // slot 5, 0x80495788
    virtual atn::AABB Slot7(atn::AABBTree* tree);    // slot 7, 0x804961B4

private:
    atn::LH_Binary mFile;       // +0x50
    std::vector<Area*> mAreas;  // +0x58
    int mUnk64;                 // +0x64: 0
    unsigned int mNameCrc;      // +0x68: crc32 of the file name
};

#endif  // MAPPARTSAREA_H
