#include "chr/ControlBase.h"

namespace chr {

class ControlChaseReleased : public ControlBase {
public:
    ~ControlChaseReleased();
    int OnUpdate();
    void VFunc02(ControlBase* other);
};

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
