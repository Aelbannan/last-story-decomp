#include "atn/LoadCore.h"

#include "atn/Crc.h"
#include "atn/ErrorMessage.h"
#include "atn/Loader.h"

extern "C" unsigned int strlen(const char* str);
extern "C" char* memcpy(char* dst, const char* src, unsigned int size);
extern "C" void fn_800698DC(atn::ErrorMessage* message, const char* name);


namespace atn {

LoadCore::LoadCore(const char* name) : mState(1), mFlag05(0) {
    if (name != mName) {
        unsigned int len = strlen(name);
        len++;
        memcpy(mName, name, len);
    }
    mRefCount = 1;
    mBufferSize = 0;
    mBuffer = 0;
    mFlag58 = 0;
    mNameCrc = atn::crc32(mName);
}

LoadCore::~LoadCore() {
    if (mBuffer != 0) {
        if (mFlag58 == 0) {
            atn::Loader::sInstance->FreeFile(mBuffer);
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
        atn::Loader::sInstance->mUnk3EDC = 1;
    }
}

void LoadCore::SetState(int state) {
    mState = state;
    if (mState == 4) {
        if (atn::ErrorMessage::instance_ != 0) {
            fn_800698DC(atn::ErrorMessage::instance_, mName);
        }
    }
}

void LoadCore::Clear() {
    if (mBuffer != 0) {
        if (mFlag58 == 0) {
            atn::Loader::sInstance->FreeFile(mBuffer);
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
