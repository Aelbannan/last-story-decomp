#pragma once
#ifndef MAPPARTSEFP_H
#define MAPPARTSEFP_H

#include "MapPartsBase.h"
#include "atn/Csv.h"

struct MapPartsEfpResource;
struct MapPartsEfpPart;
extern "C" void __dt__Q23atn10LoadHandleFv(MapPartsEfpResource* resource, int flag);
extern "C" void fn_8023781C(MapPartsEfpPart* part);
extern "C" void fn_802377B8(MapPartsEfpPart* part);
extern "C" void fn_8023780C(MapPartsEfpPart* part, const char* name);
extern "C" int IsActiveB__Q23gmk15PlayEffectPartBFv(MapPartsEfpPart* part);

struct MapPartsEfpResource {
    unsigned char mPad[8];

    ~MapPartsEfpResource() {
        __dt__Q23atn10LoadHandleFv(this, 0);
    }
};

struct MapPartsEfpPart {
    int mField00;                 // +0x00
    MapPartsEfpResource mResource; // +0x04

    ~MapPartsEfpPart() {
        fn_8023781C(this);
    }
};

class MapPartsEfp : public MapPartsBase {
public:
    MapPartsEfp(atn::Task* parent, int field48, atn::CsvTab* csv);
    static MapPartsEfp* Create(atn::Task* parent, int field48, atn::CsvTab* csv);
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

private:
    MapPartsEfpPart mField50; // +0x50
    atn::Task* mField5C;      // +0x5C
    int mField60;             // +0x60
    int mField64;             // +0x64
    int mField68;             // +0x68
};

#endif  // MAPPARTSEFP_H
