#include "chr/ControlBase.h"

extern "C" float lbl_808822EC;  // 0.0f

namespace chr {

class ControlGetUp : public ControlBase {
public:
    ~ControlGetUp();
    int OnUpdate();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

ControlGetUp::~ControlGetUp() {}

int ControlGetUp::OnUpdate() {
    float value = GetOwner()->mCond.mEntry0.mValue;
    int result = 0;
    if (value >= fn_80097D7C(&GetOwner()->mCond, 0)) {
        result = 1;
        if (GetOwner()->mLink48 == 0 && lbl_8087F610 != 0 && lbl_8087F610->mMode540 != 2) {
            fn_804DA694(lbl_8087F610);
        }
    }
    fn_8013CB68(mOwner, &GetOwner()->mVec534, lbl_808822EC, 0, GetOwner()->mField568);
    return result;
}

}  // namespace chr
