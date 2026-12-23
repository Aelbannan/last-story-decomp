#include "gmk/PigeonManager.h"
#include "MemoryTag.h"

namespace gmk {

PigeonManager* PigeonManager::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) PigeonManager(parent, point);
    }
    return 0;
}

PigeonManager::~PigeonManager() {
    mUnk634.Stop(0, 0);
}

}  // namespace gmk
