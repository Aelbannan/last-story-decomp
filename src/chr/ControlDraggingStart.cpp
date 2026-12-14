#include "chr/ControlBase.h"

namespace chr {

class ControlDraggingStart : public ControlBase {
public:
    ~ControlDraggingStart();
    int OnUpdate();
};

ControlDraggingStart::~ControlDraggingStart() {}

int ControlDraggingStart::OnUpdate() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

}  // namespace chr
