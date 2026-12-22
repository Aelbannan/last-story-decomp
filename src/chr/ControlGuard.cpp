#include "chr/ControlBase.h"

extern "C" float lbl_808822EC;  // 0.0f
extern "C" float lbl_80882314;  // -0.01f

namespace chr {

class ControlGuard : public ControlBase {
public:
    ~ControlGuard();
    int OnUpdate();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

ControlGuard::~ControlGuard() {}

int ControlGuard::OnUpdate() {
    float delta = lbl_8087EFA8->mDeltaTime;
    mField18 = mField18 - delta;
    CondState* cond = &GetOwner()->mCond;
    float value = cond->mEntry0.mValue;
    int result = 0;
    if ((value >= fn_80097D7C(cond, 0) && GetOwner()->mField578 > lbl_80882314) || mField18 <= lbl_808822EC) {
        result = 1;
    }
    fn_8013CB68(mOwner, (atn::Vector3*)&mCounter, lbl_808822EC, 0, GetOwner()->mField568);
    return result;
}

}  // namespace chr
