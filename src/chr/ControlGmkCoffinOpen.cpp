#include "chr/ControlBase.h"

namespace chr {

class ControlGmkCoffinOpen : public ControlBase {
public:
    ~ControlGmkCoffinOpen();
    int OnUpdate();
};

ControlGmkCoffinOpen::~ControlGmkCoffinOpen() {}

int ControlGmkCoffinOpen::OnUpdate() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

}  // namespace chr
