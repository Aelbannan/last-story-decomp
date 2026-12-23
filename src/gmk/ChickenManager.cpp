#include "gmk/ChickenManager.h"
#include "MemoryTag.h"

namespace gmk {

ChickenManager* ChickenManager::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) ChickenManager(parent, point);
    }
    return 0;
}

ChickenManager::~ChickenManager() {}

}  // namespace gmk
