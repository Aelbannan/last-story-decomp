#include "atn/LH_Texture.h"

#include "atn/LoadTexture.h"
#include "atn/Loader.h"

namespace atn {

struct TextureParseFnHolder {
    void (*mFn)(unsigned int* obj, unsigned int* arg, int flag); // +0x00
};

struct TextureParseSub {
    TextureParseFnHolder* mPtr; // +0x00
    unsigned int mTail;         // +0x04
    unsigned int mPad08[5];     // +0x08

    ~TextureParseSub() {
        TextureParseSub* self = this;
        if (self->mPtr != 0) {
            if (self->mPtr->mFn != 0) {
                self->mPtr->mFn(&self->mTail, &self->mTail, 1);
            }
            self->mPtr = 0;
        }
    }
};

struct TextureParseResult {
    unsigned int mPad00;   // +0x00
    TextureParseSub mSub;  // +0x04
};

} // namespace atn

extern "C" void fn_804714A4(atn::TextureParseResult* result);
extern "C" void fn_804714B0(atn::TextureParseResult* result, char* buffer, unsigned int size, atn::TextureParseFnHolder** out, int flag);

namespace atn {

LoadTexture::~LoadTexture() {}

void LoadTexture::VFunc01() {
    if (mState == 2) {
        SetState(3);
        {
            TextureParseResult result;
            fn_804714A4(&result);
            result.mSub.mPtr = 0;
            fn_804714B0(&result, mBuffer, mBufferSize, &result.mSub.mPtr, 0);
        }
        DCFlushRange(mBuffer, mBufferSize);
    }
}

void LH_Texture::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadTexture>(name, 1);
}

} // namespace atn
