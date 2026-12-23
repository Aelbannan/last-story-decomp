#include "atn/LoadMotionCommandData.h"

namespace atn {

LoadMotionCommandData::~LoadMotionCommandData() {}

void LoadMotionCommandData::VFunc01() {
    if (mState == 2) {
        if (mCount != 0) {
            if (mCallback != 0) {
                mCallback(&mSub, mBuffer, mBufferSize);
            }
            if (mField64 == 0) {
                Clear();
            }
            mCount = 0;
        } else if (mSub.fn_800A091C() == 0) {
            SetState(3);
        }
    }
}

} // namespace atn
