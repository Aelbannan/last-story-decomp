#include "MapPartsBase.h"

int MapPartsBase::Slot10() {
    return 0;
}

void MapPartsBase::SetVisibleByName(unsigned int nameCrc, int visible) {}

void MapPartsBase::ParseOption(atn::CsvTab& csv) {}

bool MapPartsBase::IsHideBirdView(const atn::Vector3& pos) {
    return false;
}

MapPartsBase::MapPartsBase(atn::Task* parent, int field48) : atn::Task(parent) {
    mField48 = field48;
    mField4C = 0;
}

void MapPartsBase::LinkTail(MapPartsBase* tail) {
    MapPartsBase* node = this;
    while (node->mField4C != 0) {
        node = node->mField4C;
    }
    node->mField4C = tail;
}

void MapPartsBase::SetField4C(MapPartsBase* value) {
    mField4C = value;
}

void MapPartsBase::SetMindows(atn::MindowsFolder* folder) {}
