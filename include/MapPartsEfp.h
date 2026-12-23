#pragma once
#ifndef MAPPARTSEFP_H
#define MAPPARTSEFP_H

#include "MapPartsBase.h"
#include "atn/Csv.h"
#include "atn/EfpFile.h"

namespace atn {
class ModelBase;
}

class MapPartsEfp : public MapPartsBase {
public:
    static MapPartsEfp* SetTask(atn::Task* parent, int field48, atn::CsvTab& csv);

    MapPartsEfp(atn::Task* parent, int field48, atn::CsvTab& csv);
    virtual ~MapPartsEfp();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

private:
    atn::EfpFile mEfp;             // +0x50
    const atn::ModelBase* mModel;  // +0x5C, passed on as the ModelBase argument of PlayEfp
    int mPlayMode;                 // +0x60 (0: ONCE, 1: RANDOM, 2: LOOP)
    int mRandomRange;              // +0x64
    int mPlayed;                   // +0x68
    int mUnk6C;                    // +0x6C (never accessed here; sizeof(MapPartsEfp) == 0x70)
};

#endif  // MAPPARTSEFP_H
