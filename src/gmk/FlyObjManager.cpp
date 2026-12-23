#include "gmk/FlyObjManager.h"
#include "MemoryTag.h"

namespace gmk {

FlyObjManager* FlyObjManager::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) FlyObjManager(parent, point);
    }
    return 0;
}

FlyObjManager::~FlyObjManager() {}

}  // namespace gmk
