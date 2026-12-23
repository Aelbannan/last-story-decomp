#include "db/MotionCommandCommon.h"

namespace db {

MotionCommandCommon* MotionCommandCommon::instance_;

MotionCommandCommon::~MotionCommandCommon() {
    instance_ = 0;
}

}  // namespace db
