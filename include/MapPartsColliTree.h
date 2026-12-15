#pragma once
#ifndef MAPPARTSCOLLITREE_H
#define MAPPARTSCOLLITREE_H

#include "MapPartsBase.h"
#include "atn/Csv.h"

struct MapPartsColliResource {
    unsigned char mPad00[8];
};

struct MapPartsColliTreeSub;
extern "C" void fn_80056E40(MapPartsColliTreeSub* tree, int flag);
extern "C" void fn_80473E8C(MapPartsColliResource* resource, int flag);
extern "C" void fn_80058A1C(MapPartsColliTreeSub* tree);
extern "C" void fn_80058B78(MapPartsColliTreeSub* tree, const char* name);
extern "C" int fn_80058BBC(MapPartsColliTreeSub* tree);
extern "C" const char* fn_8005B9CC(atn::CsvTab* csv);

struct MapPartsColliTreeSub {
    unsigned char mPad00[8];
    unsigned int mFlags08;           // +0x08
    unsigned char mPad0C[0x30];
    MapPartsColliResource mResource; // +0x3C
    unsigned int mFlags44;           // +0x44
    unsigned char mPad48[0x30];

    ~MapPartsColliTreeSub() {
        if (&mResource != 0) {
            fn_80473E8C(&mResource, 0);
        }
        fn_80056E40(this, 0);
    }
};

class MapPartsColliTree : public MapPartsBase {
public:
    MapPartsColliTree(atn::Task* parent, int field48) : MapPartsBase(parent, field48) {}
    static MapPartsColliTree* Create(atn::Task* parent, int field48, atn::CsvTab* csv);
    virtual bool Query();
    virtual int Slot10();

private:
    MapPartsColliTreeSub mTree; // +0x50
};

#endif  // MAPPARTSCOLLITREE_H
