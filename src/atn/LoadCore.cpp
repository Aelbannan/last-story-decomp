#include "atn/LoadCore.h"

struct StringSink {
    unsigned char mPad00[4];
};

struct LoaderState {
    unsigned char mPad00[0x3EDC];
    int mField3EDC; // +0x3EDC
};

extern "C" unsigned int strlen(const char* str);
extern "C" char* memcpy(char* dst, const char* src, unsigned int size);
extern "C" unsigned int fn_800DC6B4(const char* str);
extern "C" void fn_800698DC(StringSink* sink, const char* name);
extern "C" void fn_8046DD20(LoaderState* loader, char* buffer);

extern "C" LoaderState* lbl_8087F518;
extern "C" StringSink* lbl_8087EEB8;

namespace atn {

LoadCore::LoadCore(const char* name) {
    mFlag05 = 0;
    mState = 1;
    if (name != mName) {
        unsigned int len = strlen(name);
        len++;
        memcpy(mName, name, len);
    }
    mRefCount = 1;
    mBufferSize = 0;
    mBuffer = 0;
    mFlag58 = 0;
    mNameCrc = fn_800DC6B4(mName);
}

LoadCore::~LoadCore() {
    if (mBuffer != 0) {
        if (mFlag58 == 0) {
            fn_8046DD20(lbl_8087F518, mBuffer);
        }
    }
    mBuffer = 0;
    mBufferSize = 0;
}

void LoadCore::AddRef() {
    mRefCount++;
}

void LoadCore::Release() {
    mRefCount--;
    if (mRefCount == 0) {
        lbl_8087F518->mField3EDC = 1;
    }
}

void LoadCore::SetState(int state) {
    mState = state;
    if (mState == 4) {
        if (lbl_8087EEB8 != 0) {
            fn_800698DC(lbl_8087EEB8, mName);
        }
    }
}

void LoadCore::Clear() {
    if (mBuffer != 0) {
        if (mFlag58 == 0) {
            fn_8046DD20(lbl_8087F518, mBuffer);
        }
    }
    mBuffer = 0;
    mBufferSize = 0;
}

void LoadCore::VFunc01() {
    if (mState == 2) {
        SetState(3);
    }
}

} // namespace atn
