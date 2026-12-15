#include "gmk/CharaObj.h"
#include "gmk/PlayEffect.h"

namespace gmk {

CharaObj::~CharaObj() {
}

void CharaObj::Draw() {
    if (mPoseObj.mField3C != 0) {
        if (gPlayEffectDrawGlobal->mField74 != 0) {
            DrawPlayEffect(this, gPlayEffectDrawGlobal);
        }
    }
}

bool CharaObj::Slot5() {
    return false;
}

int CharaObj::Slot14(int* arg) {
    if (arg == 0) {
        return 0;
    }
    mState = *arg;
    if ((unsigned int)mState > 1) {
        mState = 0;
    }
    return mState;
}

bool CharaObj::Slot22() {
    return mState == 1;
}

} // namespace gmk
