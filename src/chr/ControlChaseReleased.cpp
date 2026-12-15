#include "chr/ControlBase.h"

namespace chr {

class ControlChaseFollow : public ControlBase {
public:
    bool VFunc13();
};

class ControlChaseCaught : public ControlBase {
public:
    ~ControlChaseCaught();
};

class ControlChaseHeld : public ControlBase {
public:
    ~ControlChaseHeld();
};

class ControlChaseRelease : public ControlBase {
public:
    ~ControlChaseRelease();
};

class ControlChaseCatch : public ControlBase {
public:
    ~ControlChaseCatch();
};

class ControlChaseHold : public ControlBase {
public:
    ~ControlChaseHold();
};

class ControlChaseReleased : public ControlBase {
public:
    ~ControlChaseReleased();
    int OnUpdate();
    void VFunc02(ControlBase* other);
};

bool ControlChaseFollow::VFunc13() { return true; }

ControlChaseCaught::~ControlChaseCaught() {}

ControlChaseHeld::~ControlChaseHeld() {}

ControlChaseRelease::~ControlChaseRelease() {}

ControlChaseCatch::~ControlChaseCatch() {}

ControlChaseHold::~ControlChaseHold() {}

ControlChaseReleased::~ControlChaseReleased() {}

int ControlChaseReleased::OnUpdate() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    int result = 0;
    if (value >= fn_80097D7C(cond, 0)) {
        result = 1;
    }
    return result;
}

void ControlChaseReleased::VFunc02(ControlBase* other) {
    ((CharaTaskView*)other->mOwner)->mField560 = 0;
    ControlBase::VFunc02(other);
}

}  // namespace chr
