#include "MapPartsModel.h"
#include "MemoryTag.h"

MapPartsModel* MapPartsModel::SetTask(atn::Task* parent, int type, atn::CsvTab& csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsModel(parent, type, csv);
    }
    return 0;
}

MapPartsModel::MapPartsModel(atn::Task* parent, int type, atn::CsvTab& csv)
    : MapPartsBase(parent, type), mModel(9, 0x20), mHideBirdView(0), mCenterCamera(0), mHasBox(0), mVisible(1) {
    mModel.LoadRequest(csv.GetNextCell(), 0);
    Slot8(csv);
}

MapPartsModel::~MapPartsModel() {}

void MapPartsModel::LoopExecute() {}

bool MapPartsModel::Slot6(const atn::Vector3& pos) {
    return mHideBirdView != 0 && mHideY < 10.0f + pos.y;
}
