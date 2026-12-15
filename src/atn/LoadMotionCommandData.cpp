#include "atn/LoadMotionCommandData.h"

extern "C" void fn_80473104(atn::LoadCore* core, int state);
extern "C" void fn_80473130(atn::LoadCore* core);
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
                fn_80473130(this);
            }
            mCount = 0;
        } else if (fn_800A091C(&mSub) == 0) {
            fn_80473104(this, 3);
        }
    }
}

} // namespace atn
