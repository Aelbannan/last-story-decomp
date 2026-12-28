// The name of the original file is not known.
#include "atn/MotionSetRefHolder.h"

#include "atn/ErrorMessage.h"
#include "atn/Loader.h"
#include "atn/PackFile.h"

#include <stdio.h>

namespace atn {

void MotionSetRefHolder::Load(const char* name, int inPlace, int temporary, int wait) {
    Release();
    mPtr = Loader::sInstance->fn_8046F460(name);
    if (mPtr == 0 && temporary != 0) {
        char headerName[0x100];
        sprintf(headerName, "%sh", name);
        mPtr = Loader::sInstance->LoadPreloadPack(name, headerName, wait);
    }
    if (mPtr != 0) {
        mPtr->fn_804701F8();
        mPtr->mUnk70 = inPlace;
        mPtr->mUnk74 = temporary;
    } else {
        ErrorMessage::instance_->AddLoadError(name);
    }
}

void MotionSetRefHolder::fn_8047043C(const char* name, int inPlace, int temporary) {
    Release();
    mPtr = Loader::sInstance->fn_8046F460(name);
    if (mPtr == 0 && temporary != 0) {
        char headerName[0x100];
        sprintf(headerName, "%sh", name);
        mPtr = Loader::sInstance->LoadPreloadPack(name, headerName, 1);
    }
    if (mPtr != 0) {
        mPtr->fn_80470198();
        mPtr->mUnk70 = inPlace;
        mPtr->mUnk74 = temporary;
    } else {
        ErrorMessage::instance_->AddLoadError(name);
    }
}

void MotionSetRefHolder::Release() {
    if (mPtr != 0) {
        mPtr->mRefCount--;
    }
    mPtr = 0;
}

int MotionSetRefHolder::fn_8047054C() {
    return mPtr != 0 ? mPtr->fn_80470264() : 0;
}

}  // namespace atn
