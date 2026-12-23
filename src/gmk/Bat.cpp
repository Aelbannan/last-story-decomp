#include "gmk/Bat.h"
#include "Config.h"
#include "MemoryTag.h"

namespace gmk {

Bat* Bat::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Bat(parent, point);
    }
    return 0;
}

Bat::~Bat() {}

void Bat::Draw() {
    for (int i = 0; i < mUnkF4; i++) {
        Unit& unit = mUnits[i];
        if (unit.mUnk0C != 4 && Config::instance_->mUnk018 != 0) {
            fn_803ED774(&unit.mModel);
        }
    }
}

}  // namespace gmk
