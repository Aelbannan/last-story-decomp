#include "chr/family/ControlDragFamily.h"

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

extern "C" void fn_801B2CC8(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

class ControlDraggedStart : public ControlBase {
public:
    ~ControlDraggedStart();
    int OnUpdate();
};

ControlDraggedStart::~ControlDraggedStart() {}

int ControlDraggedStart::OnUpdate() {
    CondState* cond = &((CharaTaskView*)mOwner)->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

ControlDraggingStart::~ControlDraggingStart() {}

int ControlDraggingStart::OnUpdate() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

ControlDragged::~ControlDragged() {}

int ControlDragged::OnUpdate() {
    return 0;
}

}  // namespace chr
