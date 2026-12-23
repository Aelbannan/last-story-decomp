#include "atn/LoadMotionCommandData.h"

extern "C" int fn_800A091C(atn::MotionCommandSub* sub);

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
        } else if (fn_800A091C(&mSub) == 0) {
            SetState(3);
        }
    }
}

} // namespace atn
