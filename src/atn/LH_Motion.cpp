#include "atn/LH_Motion.h"

#include "atn/LoadMotion.h"
#include "atn/Loader.h"

namespace atn {

struct MotionParseFnHolder {
    void (*mFn)(unsigned int* obj, unsigned int* arg, int flag); // +0x00
};

struct MotionParseSub {
    MotionParseFnHolder* mPtr; // +0x00
    unsigned int mTail;        // +0x04
    unsigned int mPad08[5];    // +0x08

    ~MotionParseSub() {
        MotionParseSub* self = this;
        if (self->mPtr != 0) {
            if (self->mPtr->mFn != 0) {
                self->mPtr->mFn(&self->mTail, &self->mTail, 1);
            }
            self->mPtr = 0;
        }
    }
};

struct MotionParseResult {
    unsigned int mPad00;    // +0x00
    MotionParseSub mSub;    // +0x04
};

} // namespace atn

extern "C" void fn_804714A4(atn::MotionParseResult* result);
extern "C" void fn_804714B0(atn::MotionParseResult* result, char* buffer, unsigned int size, atn::MotionParseFnHolder** out, int flag);

namespace atn {

LoadMotion::~LoadMotion() {}

void LoadMotion::VFunc01() {
    if (mState == 2) {
        SetState(3);
        {
            MotionParseResult result;
            fn_804714A4(&result);
            result.mSub.mPtr = 0;
            fn_804714B0(&result, mBuffer, mBufferSize, &result.mSub.mPtr, 0);
        }
    }
}

void LH_Motion::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadMotion>(name, 1);
}

} // namespace atn
