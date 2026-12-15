#include "chr/family/ControlGmkFamily.h"

extern "C" float lbl_80882480;
extern "C" float lbl_80882484;
extern "C" float lbl_80882488;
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

struct GmkOwnerView {
    unsigned char pad000[0x3FC];
    int mField3FC;  // +0x3FC
    unsigned char pad400[0x160];
    int mField560;  // +0x560
    unsigned char pad564[0x28];
    int mField58C;  // +0x58C
};

struct VtableObject {
    char* mVtable;  // +0x00
};

extern "C" char lbl_807809A0[];

struct GmkCtorSelf {
    char* mVtable;    // +0x00
    CharaTask* mOwner; // +0x04
    float mField08;   // +0x08
};

extern "C" ControlBase* fn_801B46E8(ControlBase* obj, CharaTask* owner, float value) {
    GmkCtorSelf* self = (GmkCtorSelf*)obj;
    self->mField08 = value;
    self->mOwner = owner;
    self->mVtable = lbl_807809A0;
    ((GmkOwnerView*)owner)->mField58C = 0;
    ((GmkOwnerView*)self->mOwner)->mField560 = 0x5E;
    GmkOwnerView* ownerView = (GmkOwnerView*)self->mOwner;
    ownerView->mField3FC = 1;
    CharaTaskView* ownerTask = (CharaTaskView*)ownerView;
    CondState* cond = &ownerTask->mCond;
    cond->mEntry0.mField20 = lbl_80882484;
    fn_80097C08(cond, lbl_80882480, lbl_80882488, 0, 0x236, 1, 0, 1);
    cond->mEntry0.mField0C = lbl_80882484;
    return obj;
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
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    float limit = lbl_808824A4;
    owner->mField948 = owner->mField948 - mTimer;
    if (owner->mField7D8 <= limit) {
        owner->Slot17();
        return 1;
    }
    return 0;
}

}  // namespace chr
