#include "EnvSeManager.h"

bool EnvSeManager::Query() {
    int ready = IsChildTaskAllQueried();
    return ready != 0;
}
