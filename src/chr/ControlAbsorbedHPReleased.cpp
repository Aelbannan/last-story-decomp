#include "chr/ControlBase.h"

namespace chr {

class ControlAbsorbedHPReleased : public ControlBase {
public:
    ~ControlAbsorbedHPReleased();
    int OnUpdate();
};

ControlAbsorbedHPReleased::~ControlAbsorbedHPReleased() {}

int ControlAbsorbedHPReleased::OnUpdate() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

}  // namespace chr
