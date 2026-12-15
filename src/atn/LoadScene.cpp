#include "atn/LoadScene.h"

namespace atn {

struct SceneParseFnHolder {
    void (*mFn)(unsigned int* obj, unsigned int* arg, int flag); // +0x00
};

struct SceneParseSub {
    SceneParseFnHolder* mPtr; // +0x00
    unsigned int mTail;       // +0x04
    unsigned int mPad08[5];   // +0x08

    ~SceneParseSub() {
        SceneParseSub* self = this;
        if (self->mPtr != 0) {
            if (self->mPtr->mFn != 0) {
                self->mPtr->mFn(&self->mTail, &self->mTail, 1);
            }
            self->mPtr = 0;
        }
    }
};

struct SceneParseResult {
    unsigned int mPad00;   // +0x00
    SceneParseSub mSub;    // +0x04
};

} // namespace atn

extern "C" void fn_80473104(atn::LoadCore* core, int state);
extern "C" void fn_804714A4(atn::SceneParseResult* result);
extern "C" void fn_804714B0(atn::SceneParseResult* result, char* buffer, unsigned int size, atn::SceneParseFnHolder** out, int flag);
extern "C" void fn_804778DC(atn::LoadScene* scene, char* buffer);

namespace atn {

LoadScene::~LoadScene() {}

void LoadScene::VFunc01() {
    if (mState == 2) {
        fn_80473104(this, 3);
        {
            SceneParseResult result;
            fn_804714A4(&result);
            result.mSub.mPtr = 0;
            fn_804714B0(&result, mBuffer, mBufferSize, &result.mSub.mPtr, 0);
        }
        fn_804778DC(this, mBuffer + 0x10);
    }
}

} // namespace atn
