#include "MapPartsBase.h"

MapPartsBase::MapPartsBase(atn::Task* parent, int field48) : atn::Task(parent) {
    mField48 = field48;
    mField4C = 0;
}

void MapPartsBase::Slot5() {}

bool MapPartsBase::Slot6() {
    return false;
}

void MapPartsBase::Slot8() {}

void MapPartsBase::Slot9() {}

int MapPartsBase::Slot10() {
    return 0;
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
