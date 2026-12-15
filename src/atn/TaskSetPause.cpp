#include "atn/Task.h"

namespace atn {

void Task::SetTaskPause(int pause) {
    if (pause != 0) {
        mFlags |= 1;
    } else {
        mFlags &= ~1u;
    }
}

}  // namespace atn
