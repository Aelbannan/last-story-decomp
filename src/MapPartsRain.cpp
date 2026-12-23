#include "MapPartsRain.h"
#include "MemoryTag.h"

extern "C" {
void fn_800B23C8(atn::Rain* rain, atn::MindowsFolder* folder);
void fn_800B28F8(atn::Rain* rain, const atn::Rain* from, const atn::Rain* to, float rate);
void fn_800B2D2C(atn::Rain* rain);
}

MapPartsRain* MapPartsRain::SetTask(atn::Task* parent, int type, atn::CsvTab& csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsRain(parent, type, csv);
    }
    return 0;
}

void MapPartsRain::Blend(const MapPartsRain* from, const MapPartsRain* to, float rate) {
    fn_800B28F8(&mRain, &from->mRain, &to->mRain, rate);
}

void MapPartsRain::Slot5(atn::MindowsFolder* folder) {
    fn_800B23C8(&mRain, folder);
}

MapPartsRain::~MapPartsRain() {}

bool MapPartsRain::Query() {
    return true;
}

void MapPartsRain::LoopExecute() {
    if (mEnabled != 0) {
        fn_800B2D2C(&mRain);
    }
}

void MapPartsRain::Draw() {
    if (mEnabled != 0) {
        mRain.DebugDraw();
    }
}
