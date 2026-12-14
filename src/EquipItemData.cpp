#include "EquipItemData.h"

extern "C" void fn_8008CD60(EquipPart*);

void EquipItemData::applyMatrix() {}

void EquipItemData::refresh() {
    if (mIndex >= 0) {
        fn_8008CD60(&mPart);
    }
}
