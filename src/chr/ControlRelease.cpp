#include "chr/ControlBase.h"

extern "C" float lbl_80882174;  // -0.01f
extern "C" float lbl_8088216C;  // 0.0f
extern "C" float lbl_80882170;  // 0.1f
extern "C" float lbl_80882168;  // 1.0f

namespace chr {

class ControlCaught : public ControlBase {
public:
    ~ControlCaught();
};

class ControlRelease : public ControlBase {
public:
    ~ControlRelease();
    int OnUpdate();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

int ControlRelease::OnUpdate() {
    CondState* cond = &GetOwner()->mCond;
    int result = 0;
    if (mCounter != 0) {
        if (cond->mEntry0.mId == 0x2E && GetOwner()->mField578 > lbl_80882174) {
            fn_80097C08(cond, lbl_8088216C, lbl_80882170, 0, 0x31, 1, 0, 1);
            result = 1;
        }
    } else if (cond->mEntry0.mId == 0x68) {
        if (GetOwner()->mField578 > lbl_80882174) {
            fn_80097C08(cond, lbl_8088216C, lbl_80882170, 0, 0x69, 0, 0, 1);
        }
    } else {
        float value = cond->mEntry0.mValue;
        if (value >= fn_80097D7C(cond, 0)) {
            result = 1;
        }
    }
    fn_8013CB68(mOwner, &GetOwner()->mVec534, lbl_8088216C, 0, lbl_80882168);
    return result;
}

ControlCaught::~ControlCaught() {}

ControlRelease::~ControlRelease() {}

}  // namespace chr
