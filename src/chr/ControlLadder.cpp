#include "chr/ControlLadder.h"

#include "chr/ControlExtern.h"

namespace chr {

int ControlClimbDeck::VFunc01() {
    mUnk08++;
    float frame = mOwner->mModel.GetMotionFrame(0);
    int result = 0;
    if (frame >= mOwner->mModel.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlLadder::~ControlLadder() {}

ControlAlleyWay::~ControlAlleyWay() {}

ControlCrawling::~ControlCrawling() {}

}  // namespace chr
