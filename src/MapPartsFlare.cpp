#include "MapPartsFlare.h"
#include "MemoryTag.h"

MapPartsFlare* MapPartsFlare::SetTask(atn::Task* parent, int type, atn::CsvTab& csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsFlare(parent, type, csv);
    }
    return 0;
}

MapPartsFlare::~MapPartsFlare() {
    delete mFlare;
}

bool MapPartsFlare::Query() {
    if (mFlare->CheckChildren() != 0) {
        return false;
    }
    return IsChildTaskAllQueried();
}

void MapPartsFlare::LoopExecute() {
    mFlare->DebugDraw();
}

void MapPartsFlare::Draw() {}
