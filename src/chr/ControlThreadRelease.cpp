#include "chr/ControlBase.h"

namespace chr {

class ControlThreadRelease : public ControlBase {
public:
    ~ControlThreadRelease();
    int OnUpdate();
};

ControlThreadRelease::~ControlThreadRelease() {}

int ControlThreadRelease::OnUpdate() {
    if (mCounter != 0) {
        return 1;
    }
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

}  // namespace chr
