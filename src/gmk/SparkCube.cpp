#include "gmk/SparkCube.h"

namespace gmk {

int SparkCube::Slot21() {
    return mState == 1;
}

bool SparkCube::Slot22() {
    return mState != 3;
}

} // namespace gmk
