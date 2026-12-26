#pragma once
#ifndef MAPPARTBASE_H
#define MAPPARTBASE_H

#include "MapPartsCommon.h"
#include "atn/AABB.h"
#include "atn/Task.h"

namespace atn {
class AABBTree;
class CsvTab;
class MindowsFolder;
}  // namespace atn

// Part of a map, created from one line of the map file (0x80496B3C) and owned by MapTask. sizeof 0x50.
class MapPartsBase : public atn::Task {
public:
    MapPartsBase(atn::Task* parent, int field48);
    virtual ~MapPartsBase() {}

    // Adds the entries of the part to the debug menu.
    virtual void Slot5(atn::MindowsFolder* folder);         // 0x8049641C
    // True if the part has to be hidden in the bird view at this height.
    virtual bool Slot6(const atn::Vector3& pos);            // 0x8049639C
    // Bounding box of the part; the base version returns the empty box (1e16, -1e16).
    virtual atn::AABB Slot7(atn::AABBTree* tree) {          // 0x8042488C
        atn::AABB box;
        box.mMin = atn::Vector3(1e16f, 1e16f, 1e16f);
        box.mMax = atn::Vector3(-1e16f, -1e16f, -1e16f);
        return box;
    }
    // Reads the options that follow the file name.
    virtual void Slot8(atn::CsvTab& csv);                   // 0x80496398
    // Shows or hides the part if the crc32 is that of its name or of "<all>".
    virtual void Slot9(unsigned int nameCrc, int visible);  // 0x80496394
    virtual int Slot10();                                   // 0x8049638C

    void LinkTail(MapPartsBase* tail);
    void SetField4C(MapPartsBase* value);

    int GetType() const { return mField48; }           // inlined in MapTask, name descriptive
    MapPartsBase* GetNext() const { return mField4C; }  // inlined in MapTask, name descriptive

protected:
    int mField48;           // +0x48, part type
    MapPartsBase* mField4C; // +0x4C, next part of the map
};

int fn_80496A28(const char* cell);  // 0x80496A28: part type of the first cell of a line, -1 if unknown
MapPartsBase* fn_80496B3C(atn::Task* parent, const char* cell, atn::CsvTab& csv);  // 0x80496B3C: creates the part

#endif  // MAPPARTBASE_H
