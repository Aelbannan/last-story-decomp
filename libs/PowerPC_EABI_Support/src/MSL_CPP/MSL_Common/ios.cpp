#include <stdlib.h>

#include "std/ios.h"

namespace std {

// Descriptive name.
void ios_base::fn_8068B39C(const char* message) {
    throw failure(message);
}

ios_base::failure::~failure() {}

ios_base::~ios_base() {
    int i = mCallbackCount;
    while (i != 0) {
        Callback& callback = mCallbacks[--i];
        callback.function(erase_event, *this, callback.index);
    }
    delete mLocale;
    free(mPwords);
    free(mIwords);
    free(mCallbacks);
}

void ios_base::init(void* sb) {
    mRdbuf = sb;
    mExceptions = goodbit;
    mState = sb == 0 ? badbit : goodbit;
    mFlags = skipws | dec;
    mWidth = 0;
    mPrecision = 6;
    mCallbacks = 0;
    mCallbackCount = 0;
    mCallbackCapacity = 0;
    mIwords = 0;
    mIwordCount = 0;
    mPwords = 0;
    mPwordCount = 0;
    mLocale = 0;
    try {
        mLocale = new locale;
    } catch (...) {
        mState = badbit;
        throw;
    }
}

const char* ios_base::failure::what() const {
    return mMessage.c_str();
}

}  // namespace std
