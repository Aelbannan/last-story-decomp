#include "gmk/Lemon.h"
#include "MemoryTag.h"

namespace gmk {

Lemon* Lemon::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Lemon(parent, id, no);
    }
    return 0;
}

Lemon* Lemon::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Lemon(parent, point);
    }
    return 0;
}

Lemon::~Lemon() {}

bool Lemon::Query() {
    return CheckCommonState() == 0;
}

void Lemon::Slot25(atn::MindowsFolder* folder) {}

bool Lemon::Slot22() {
    return mState == 2;
}

}  // namespace gmk
