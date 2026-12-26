#include "MapPartsRain.h"
#include "MemoryTag.h"

MapPartsRain* MapPartsRain::SetTask(atn::Task* parent, int type, atn::CsvTab& csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsRain(parent, type, csv);
    }
    return 0;
}

void MapPartsRain::Blend(const MapPartsRain* from, const MapPartsRain* to, float rate) {
    mRain.fn_800B28F8(&from->mRain, &to->mRain, rate);
}

void MapPartsRain::Slot5(atn::MindowsFolder* folder) {
    mRain.fn_800B23C8(folder);
}

MapPartsRain::~MapPartsRain() {}

bool MapPartsRain::Query() {
    return true;
}

void MapPartsRain::LoopExecute() {
    if (mEnabled != 0) {
        mRain.fn_800B2D2C();
    }
}

void MapPartsRain::Draw() {
    if (mEnabled != 0) {
        mRain.DebugDraw();
    }
}
