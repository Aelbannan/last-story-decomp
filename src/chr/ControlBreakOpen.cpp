#include "chr/ControlBase.h"

extern "C" atn::Vector3 lbl_807C7030;
extern "C" float lbl_80881E54;  // 0.0f
extern "C" float lbl_80881E58;  // 0.1f
extern "C" int fn_801231D0(int* field, int arg);

struct BreakOpenGlobal490 {
    unsigned char pad000[0x738];
    int mField738;  // +0x738
};

struct BreakOpenGlobal0A8 {
    unsigned char pad000[0x48C];
    int mField48C;  // +0x48C
};

extern "C" BreakOpenGlobal490* lbl_8087F490;
extern "C" BreakOpenGlobal0A8* lbl_8087F0A8;

namespace chr {

class ControlBreakOpen : public ControlBase {
public:
    ~ControlBreakOpen();
    int OnUpdate();
    void VFunc05();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
    void CallAction(ControlActionParam* param) {
        ((CharaTaskView*)mPtr0C)->Slot14(param);
    }
};

int ControlBreakOpen::OnUpdate() {
    CharaTaskView* owner = GetOwner();
    CondState* cond = &owner->mCond;
    switch (mCounter) {
    case 0: {
        float value = cond->mEntry0.mValue;
        if (value >= fn_80097D7C(cond, 0)) {
            fn_80097C08(cond, lbl_80881E54, lbl_80881E58, 0, 0x238, 1, 0, 1);
            ControlActionParam param;
            param.mField04 = 0;
            param.mField08 = 0;
            param.mField0C = 0;
            param.mField10 = 0;
            param.mField14 = lbl_80881E54;
            param.mField18 = lbl_80881E54;
            param.mField1C = lbl_80881E54;
            param.mId = 2;
            CallAction(&param);
            mCounter = 1;
        }
        break;
    }
    case 1:
        lbl_8087F490->mField738 = 1;
        if (fn_801231D0(&lbl_8087F0A8->mField48C, 0) != 0) {
            mInt10--;
            if (mInt10 <= 0) {
                fn_80097C08(cond, lbl_80881E54, lbl_80881E58, 0, 0x239, 0, 0, 1);
                ControlActionParam param;
                param.mField04 = 0;
                param.mField08 = 0;
                param.mField0C = 0;
                param.mField10 = 0;
                param.mField14 = lbl_80881E54;
                param.mField18 = lbl_80881E54;
                param.mField1C = lbl_80881E54;
                param.mId = 3;
                CallAction(&param);
                mCounter = 2;
            }
        }
        break;
    case 2: {
        float value = cond->mEntry0.mValue;
        if (value >= fn_80097D7C(cond, 0)) {
            return 1;
        }
        break;
    }
    }
    return 0;
}

void ControlBreakOpen::VFunc05() {
    if (mCounter < 2) {
        ControlActionParam param;
        param.mField04 = 0;
        param.mField08 = 0;
        param.mField0C = 0;
        param.mField10 = 0;
        param.mField14 = lbl_80881E54;
        param.mField18 = lbl_80881E54;
        param.mField1C = lbl_80881E54;
        param.mId = 1;
        CallAction(&param);
    }
}

ControlBreakOpen::~ControlBreakOpen() {}

bool ControlBase::VFunc15() { return false; }

bool ControlBase::VFunc16() { return false; }

atn::Vector3 ControlBase::VFunc17() { return lbl_807C7030; }

void ControlBase::VFunc21() {}

}  // namespace chr
