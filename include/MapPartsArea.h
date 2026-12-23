#pragma once
#ifndef MAPPARTSAREA_H
#define MAPPARTSAREA_H

#include "MapPartsBase.h"
#include "atn/Color.h"
#include "atn/LH_Binary.h"
#include "atn/Scene.h"
#include "std/basic_string.h"
#include "std/vector.h"

class MapPartsRain;

// Scene areas of a map (part type 6). sizeof 0x70 (allocation in 0x80491F94), primary vtable 0x80790218.
class MapPartsArea : public MapPartsBase {
public:
    // Named values of an area. The name of the class is not known.
    class Unk300 {
    public:
        // Values of the entry with the number type; a name selects one of several.
        const atn::Color* fn_80043014(int type, const char* name) const;  // 0x80043014
    };

    // Colour of a model of the map, sizeof 0x14.
    struct ModelColor {
        unsigned int mNameCrc;  // +0x00: crc32 of the file name
        atn::Color mColor;      // +0x04
    };

    // One area, sizeof 0x314; freed by the destructor of MapPartsArea. Only the members used so far are listed.
    struct Area {
        unsigned char mUnk00[4];        // +0x000
        char mName[0x20];               // +0x004, length inferred from the next member
        int mUnk24;                     // +0x024: identifies the area (0x804827D8)
        std::vector<atn::AABB> mBoxes;  // +0x028
        unsigned char mUnk34[0x0C];     // +0x034
        std::vector<std::string> mNames;  // +0x040: names of the parts that use mScene
        atn::Scene mScene;              // +0x04C
        Unk300* mUnk300;                // +0x300
        MapPartsRain* mRain;            // +0x304
        std::vector<ModelColor> mModelColors;  // +0x308
    };

    // Allocates and constructs the part; returns 0 without a parent.
    // First area that touches the sphere, or 0.
    Area* fn_804962B0(const atn::Sphere& sphere);  // 0x804962B0

    static MapPartsArea* SetTask(atn::Task* parent, int type, const char* name);  // 0x80491F94

    virtual ~MapPartsArea();                         // slot 0, 0x804920D8
    virtual bool Query();                            // slot 1, 0x804923B4
    virtual void LoopExecute();                      // slot 2, 0x80495EA8
    virtual void Draw();                             // slot 3, 0x80495F78
    virtual void Slot5(atn::MindowsFolder* folder);  // slot 5, 0x80495788
    virtual atn::AABB Slot7(atn::AABBTree* tree);    // slot 7, 0x804961B4

    atn::LH_Binary mFile;       // +0x50
    std::vector<Area*> mAreas;  // +0x58
    int mUnk64;                 // +0x64: 0
    unsigned int mNameCrc;      // +0x68: crc32 of the file name
};

#endif  // MAPPARTSAREA_H
