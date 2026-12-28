#include "atn/LH_MotionCommandData.h"

#include "atn/LoadMotionCommandData.h"
#include "atn/Loader.h"

namespace atn {

LoadMotionCommandData::~LoadMotionCommandData() {}

void LoadMotionCommandData::Setup() {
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

void LH_MotionCommandData::LoadRequest(const char* name) {
    LoadMotionCommandData* core;
    Release();
    core = Loader::sInstance->Request<LoadMotionCommandData>(name, 1);
    mCore = core;
    core->mCallback = mLoadParam;
}

MotionCommandData* LH_MotionCommandData::fn_80476CE4() const {
    return mCore != 0 ? &((LoadMotionCommandData*)mCore)->mSub : 0;
}

} // namespace atn
