#include "chr/ControlBase.h"

namespace chr {

class PmfObject {
public:
    virtual void Call(int value);
};

struct PmfDesc {
    void (PmfObject::*mFunc)(int);
    PmfObject* mObject;
    int mArg;
};

struct PmfHolder {
    PmfDesc* mDesc;
};

extern "C" void fn_801C774C(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

class ControlRideBeast : public ControlBase {
public:
    void VFunc05();
};

class ControlRide : public ControlBase {
public:
    ~ControlRide();
    int OnUpdate();
    void VFunc05();
};

ControlRide::~ControlRide() {}

int ControlRide::OnUpdate() {
    CharaTaskView* target;
    int flag = 0;
    switch (mInt0C) {
    case 0:
        mInt0C = 1;
        break;
    case 2:
        flag = 1;
        break;
    }
    target = (CharaTaskView*)mTarget;
    if (target != 0 && target->mLink48 == 0 && target->mFieldD18 == 0) {
        fn_8017AC3C(mOwner, 0);
        ((CharaTaskView*)mOwner)->mFieldF1C = 0;
        return 1;
    }
    return flag;
}

void ControlRideBeast::VFunc05() {
    fn_8017AC3C(mOwner, 0);
    ((CharaTaskView*)mOwner)->mFieldF1C = 0;
}

void ControlRide::VFunc05() {
    fn_8017AC3C(mOwner, 0);
    ((CharaTaskView*)mOwner)->mFieldF1C = 0;
}

}  // namespace chr
