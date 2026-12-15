#include "chr/family/ControlGmkFamily.h"

extern "C" float lbl_808824A4;  // 0.0f
extern "C" float lbl_808824AC;  // 1.1920928955078125e-07f (FLT_EPSILON)
extern "C" float lbl_808824B8;  // 18.0f
extern "C" float lbl_808824BC;  // 20.0f
extern "C" void fn_8054770C(CharaTask* a, CharaTask* b);

namespace chr {

struct PmfParam {
    unsigned char pad000[0xC];
    int mField0C;
    unsigned char mField10;
};

class PmfObject {
public:
    virtual void Call(PmfParam* param, int arg, unsigned char flag);
};

struct PmfDesc {
    void (PmfObject::*mFunc)(PmfParam*, int, unsigned char);
    PmfObject* mObject;
    PmfParam mParam;
};

struct PmfHolder {
    PmfDesc* mDesc;
};

extern "C" void fn_801B4BC8(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(&desc->mParam, desc->mParam.mField0C, desc->mParam.mField10);
}

class ControlGmkCoffinOpening : public ControlBase {
public:
    ~ControlGmkCoffinOpening();
};

class ControlGmkCoffinGetUp : public ControlBase {
public:
    ~ControlGmkCoffinGetUp();
};

class ControlGmkTrapBat : public ControlBase {
public:
    ~ControlGmkTrapBat();
    int OnUpdate();
};

ControlGmkCoffinOpen::~ControlGmkCoffinOpen() {}

int ControlGmkCoffinOpen::OnUpdate() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

ControlGmkBreakArmor::~ControlGmkBreakArmor() {}

int ControlGmkBreakArmor::OnUpdate() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = owner->mCond.mEntry0.mValue;
    if (value >= fn_80097D7C(cond, 0)) {
        return 1;
    }
    float diff = __fabs(cond->mEntry0.mValue - lbl_808824B8);
    if (diff < lbl_808824AC) {
        if (mPtr0C != 0) {
            fn_8054770C(mPtr0C, mTarget);
        }
    } else {
        float diff2 = __fabs(cond->mEntry0.mValue - lbl_808824BC);
        if (diff2 < lbl_808824AC) {
            CharaTaskView* target = (CharaTaskView*)mTarget;
            if (target != 0) {
                target->Slot28(1);
            }
        }
    }
    return 0;
}

ControlGmkCoffinOpening::~ControlGmkCoffinOpening() {}

ControlGmkCoffinGetUp::~ControlGmkCoffinGetUp() {}

ControlGmkTrapBat::~ControlGmkTrapBat() {}

int ControlGmkTrapBat::OnUpdate() {
    float limit = lbl_808824A4;
    ((CharaTaskView*)mOwner)->mField948 -= mTimer;
    if (((CharaTaskView*)mOwner)->mField7D8 <= limit) {
        ((CharaTaskView*)mOwner)->Slot17();
        return 1;
    }
    return 0;
}

}  // namespace chr
