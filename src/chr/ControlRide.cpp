#include "chr/ControlRide.h"

#include "chr/ControlExtern.h"

namespace chr {

int ControlRide::VFunc01() {
    int result = 0;
    switch (mUnk0C) {
    case 0:
        mUnk0C = 1;
        break;
    case 2:
        result = 1;
        break;
    }
    if (mUnk08 != 0 && mUnk08->mType == 0 && mUnk08->mAIData.mUnkC0 == 0) {
        mOwner->fn_8017AC3C(0);
        mOwner->mUnkF1C = 0;
        return 1;
    }
    return result;
}

void ControlRide::VFunc05() {
    mOwner->fn_8017AC3C(0);
    mOwner->mUnkF1C = 0;
}

void ControlRideBeast::VFunc05() {
    mOwner->fn_8017AC3C(0);
    mOwner->mUnkF1C = 0;
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlRideBeast::~ControlRideBeast() {}

}  // namespace chr
