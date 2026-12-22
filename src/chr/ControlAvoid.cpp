#include "chr/ControlBase.h"

extern "C" float lbl_808822EC;  // 0.0f
extern "C" float lbl_80882314;  // -0.01f

namespace chr {

class ControlAvoid : public ControlBase {
public:
    ~ControlAvoid();
    int OnUpdate();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

ControlAvoid::~ControlAvoid() {}

int ControlAvoid::OnUpdate() {
    float value = GetOwner()->mCond.mEntry0.mValue;
    int result = 0;
    if (value >= fn_80097D7C(&GetOwner()->mCond, 0) && GetOwner()->mField578 > lbl_80882314) {
        result = 1;
    }
    fn_8013CB68(mOwner, (atn::Vector3*)&mCounter, lbl_808822EC, 0, GetOwner()->mField568);
    return result;
}

}  // namespace chr
