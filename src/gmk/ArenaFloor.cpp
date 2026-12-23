#include "gmk/ArenaFloor.h"
#include "MemoryTag.h"

namespace gmk {

ArenaFloor* ArenaFloor::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) ArenaFloor(parent, id, no);
    }
    return 0;
}

ArenaFloor::~ArenaFloor() {}

void ArenaFloor::Slot8() {
    ScriptParam param(1);
    if (mUnk58 == 1) {
        param.mState = 4;
    }
    ScriptTrigger(&param);
}

void ArenaFloor::Draw() {}

void ArenaFloor::Slot26(int state) {
    switch (state) {
    case 1:
    case 5:
        state = 1;
        break;
    case 2:
    case 3:
    case 4:
        state = 4;
        break;
    }

    ScriptParam param(state);
    ScriptTrigger(&param);
    if (mStateCommand != 0) {
        mStateCommand->mUnk58 = 1;
    }
}

}  // namespace gmk
