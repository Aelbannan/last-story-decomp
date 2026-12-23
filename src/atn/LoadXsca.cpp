#include "atn/LoadXsca.h"

#include "MemoryTag.h"
#include "atn/XSCAObject.h"

namespace atn {

LoadXsca::~LoadXsca() {
    if (mXscaData != 0) {
        delete mXscaData;
    }
}

void LoadXsca::VFunc01() {
    if (mState == 2) {
        mXscaData = new (MEMORY_TAG_6, "", "", 0) XSCAObject(mBuffer);
        SetState(3);
    }
}

} // namespace atn
