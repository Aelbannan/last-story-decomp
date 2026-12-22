#include "EquipItemData.h"

extern "C" void DrawRegister__Q23atn9ModelBaseFv(EquipPart*);

void EquipItemData::applyMatrix() {}

void EquipItemData::refresh() {
    if (mIndex >= 0) {
        DrawRegister__Q23atn9ModelBaseFv(&mPart);
    }
}
