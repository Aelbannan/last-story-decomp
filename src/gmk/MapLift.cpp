#include "gmk/MapLift.h"

extern "C" int fn_800A0448(gmk::MapLiftElem*);
extern "C" void fn_8042AE60(gmk::MapLift*, int);

namespace gmk {

void MapLift::Draw() {
}

bool MapLift::Slot5() {
    int i;

    for (i = 0; i < 7; i++) {
        if (fn_800A0448(&mElems104[i]) != 0) {
            return true;
        }
    }
    return false;
}

int MapLift::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if ((unsigned int)mState > 12) {
        mState = 0;
    }
    fn_8042AE60(this, mState);
    return mState;
}

} // namespace gmk
