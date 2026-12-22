#include "chr/ControlChase.h"

#include <boost/bind.hpp>

#include "MemoryTag.h"
#include "chr/ControlExtern.h"

namespace chr {

boost::function<void()> ControlChaseHeld::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner, new (MEMORY_TAG_0, "", "", 0) ControlChaseRelease(mOwner));
}

ControlChaseRelease::ControlChaseRelease(CharaTask* owner) : ControlBase(owner) {
    mOwner->mUnk560 = 0x66;
    mOwner->mUnkF1C = 0;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x86, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

boost::function<void()> ControlChaseCatch::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlChaseHold(mOwner, mUnk08));
}

ControlChaseHold::ControlChaseHold(CharaTask* owner, CharaTask* a) : ControlBase(owner), mUnk08(a) {
    mOwner->mUnk560 = 0x69;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x88, 0.0f, 1, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

boost::function<void()> ControlChaseHold::VFunc02() const {
    return boost::bind(&CharaTask::SetProgramControl, mOwner,
                       new (MEMORY_TAG_0, "", "", 0) ControlChaseReleased(mOwner, mUnk08));
}

ControlChaseReleased::ControlChaseReleased(CharaTask* owner, CharaTask* a) : ControlBase(owner), mUnk08(a) {
    mOwner->mUnk560 = 0x69;
    atn::Model& model = mOwner->mModel;
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotion(0, 0x89, 0.0f, 0, 0, 0.1f, 1);
    model.SetMotionSpeed(0, 1.0f);
}

int ControlChaseReleased::VFunc01() {
    int result = 0;
    atn::Model& model = mOwner->mModel;
    if (model.GetMotionFrame(0) >= model.GetMotionEndFrame(0)) {
        result = 1;
    }
    return result;
}

boost::function<void()> ControlChaseReleased::VFunc02() const {
    mOwner->mUnk560 = 0;
    return ControlBase::VFunc02();
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlChaseCaught::~ControlChaseCaught() {}

ControlChaseHeld::~ControlChaseHeld() {}

ControlChaseRelease::~ControlChaseRelease() {}

ControlChaseCatch::~ControlChaseCatch() {}

ControlChaseHold::~ControlChaseHold() {}

ControlChaseAssist::~ControlChaseAssist() {}

ControlChaseFollow::~ControlChaseFollow() {}

}  // namespace chr
