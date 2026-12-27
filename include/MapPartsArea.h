#pragma once
#ifndef MAPPARTSAREA_H
#define MAPPARTSAREA_H

#include "MapPartsBase.h"
#include "atn/Color.h"
#include "atn/Csv.h"
#include "atn/Cylinder.h"
#include "atn/LH_Binary.h"
#include "atn/Scene.h"
#include "std/basic_string.h"
#include "std/vector.h"

class AreaEffConfig;
class MapPartsRain;
struct MapArea;

// Scene areas of a map (part type 6). sizeof 0x70 (allocation in 0x80491F94), primary vtable 0x80790218.
class MapPartsArea : public MapPartsBase {
public:
    // Colour of a model of the map, sizeof 0x14.
    struct ModelColor {
        ModelColor() {}  // 0x80495414
        // The vector copies the elements with the constructor (0x80495418), so the assignment is not a trivial one.
        ModelColor& operator=(const ModelColor& other) {
            mNameCrc = other.mNameCrc;
            mColor = other.mColor;
            return *this;
        }

        unsigned int mNameCrc;  // +0x00: crc32 of the file name
        atn::Color mColor;      // +0x04
    };

    // Allocate and construct the part; return 0 without a parent.
    static MapPartsArea* SetTask(atn::Task* parent, int type, atn::CsvTab& csv);  // 0x80491EA0
    static MapPartsArea* SetTask(atn::Task* parent, int type, const char* name);  // 0x80491F94

    MapPartsArea(atn::Task* parent, int type, const char* name);  // inlined in both

    virtual ~MapPartsArea();                         // slot 0, 0x804920D8
    virtual bool Query();                            // slot 1, 0x804923B4
    virtual void LoopExecute();                      // slot 2, 0x80495EA8
    virtual void Draw();                             // slot 3, 0x80495F78
    virtual void Slot5(atn::MindowsFolder* folder);  // slot 5, 0x80495788
    virtual atn::AABB Slot7(atn::AABBTree* tree);    // slot 7, 0x804961B4

    // Reads the setting of a scene in the current cell and those that follow. Named in LastWorld_tools.rso.
    void ParseScene(atn::Scene* scene, atn::CsvTab& csv);  // 0x8049248C
    void fn_80494354();                                    // 0x80494354: reads mFile

    // First area that touches the sphere, or 0.
    MapArea* fn_804962B0(const atn::Sphere& sphere);  // 0x804962B0

    atn::LH_Binary mFile;       // +0x50
    const std::vector<MapArea*>& GetAreas() const { return mAreas; }  // inlined in 0x805B739C, name descriptive
    std::vector<MapArea*> mAreas;  // +0x58
    int mUnk64;                 // +0x64: set once mFile is read
    unsigned int mNameCrc;      // +0x68: crc32 of the file name
};

// One area, sizeof 0x314 (0x80494354); freed by the destructor of MapPartsArea.
struct MapArea {
    MapArea() {}  // 0x80494964

    int mUnk00;                     // +0x000: not set here
    char mName[0x20];               // +0x004
    unsigned int mNameCrc;          // +0x024: crc32 of mName
    std::vector<atn::AABB> mBoxes;  // +0x028: words AREA and AREA_BOX
    std::vector<atn::Cylinder> mCylinders;  // +0x034: word AREA_CYLINDER
    std::vector<std::string> mNames;  // +0x040: names of the parts that use mScene
    atn::Scene mScene;              // +0x04C
    AreaEffConfig* mEffConfig;      // +0x300
    MapPartsRain* mRain;            // +0x304
    std::vector<MapPartsArea::ModelColor> mModelColors;  // +0x308
};

#endif  // MAPPARTSAREA_H
