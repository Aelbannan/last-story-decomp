#include "chr/ControlBase.h"

extern "C" float lbl_80882848;  // 1.0f
extern "C" float lbl_8088284C;  // 0.1f
extern "C" float lbl_80882850;  // 0.0f
extern "C" float lbl_80882858;  // 50.0f
extern "C" float lbl_8088285C;  // 34.0f
extern "C" float lbl_80882870;  // 60.0f

namespace chr {

class ControlShoot : public ControlBase {
public:
    ~ControlShoot();
    int OnUpdate();
};

int ControlShoot::OnUpdate() {
    CondState* cond = &((CharaTaskView*)mOwner)->mCond;
    if ((unsigned)(cond->mEntry0.mId - 381) <= 1) {
        ((CharaTaskView*)mOwner)->Slot13(lbl_80882850, lbl_80882848, &((CharaTaskView*)mOwner)->mVec534, 0);
    }
    float value = cond->mEntry0.mValue;
    int flag = value >= fn_80097D7C(cond, 0);
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    if (owner->mField50 == 0xAAE76 && ((owner->mFlags12A4 >> 6) & 1)) {
        flag = cond->mEntry0.mValue >= lbl_80882870;
    }
    if (flag) {
        fn_80097C08(cond, lbl_80882850, lbl_8088284C, 0, mInt24, 0, 0, 1);
        owner = (CharaTaskView*)mOwner;
        if ((owner->mFlags12A4 >> 6) & 1) {
            switch (owner->mField50) {
            case 0xAAE76:
                cond->mEntry0.mValue = lbl_80882858;
                cond->mEntry0.mField0C = lbl_80882850;
                break;
            case 0xAAE77:
                cond->mEntry0.mValue = lbl_8088285C;
                cond->mEntry0.mField0C = lbl_80882850;
                break;
            }
        }
        return 1;
    }
    return 0;
}

ControlShoot::~ControlShoot() {}

}  // namespace chr
