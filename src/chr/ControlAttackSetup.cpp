#include "chr/ControlBase.h"

extern "C" float lbl_80881ED4;  // 0.0f
extern "C" float lbl_80881F10;  // 0.1f

namespace chr {

class ControlAttackSetup : public ControlBase {
public:
    ~ControlAttackSetup();
    int OnUpdate();
};

ControlAttackSetup::~ControlAttackSetup() {}

int ControlAttackSetup::OnUpdate() {
    float delta = lbl_8087EFA8->mDeltaTime;
    mTimer = mTimer - delta;
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = owner->mCond.mEntry0.mValue;
    if (value > fn_80097D7C(cond, 0)) {
        fn_80097C08(cond, lbl_80881ED4, lbl_80881F10, 0, 0x174, 1, 0, 1);
    }
    return 0;
}

}  // namespace chr
