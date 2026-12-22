#include "chr/family/ControlDamageFamily.h"

extern "C" float lbl_808822EC;  // 0.0f
extern "C" float lbl_80882314;  // -0.01f
extern "C" void fn_8015495C(CharaTask* owner, int a, int b, int c, int d);
extern "C" void fn_80176DFC(CharaTask* owner, int a, int b, int c);

namespace chr {

struct RevivalEntry {
    unsigned char pad000[4];
    float mField04;  // +0x04
    float mField08;  // +0x08
    float mField0C;  // +0x0C
    unsigned char pad010[0x2C - 0x10];
};

struct RevivalOwnerView {
    unsigned char pad000[0x2D0];
    RevivalEntry* mEntries;  // +0x2D0
    unsigned char pad2D4[0x524 - 0x2D4];
    int mIndex;              // +0x524
};

class ControlRevival : public ControlBase {
public:
    int OnUpdate();
    void VFunc05();
    void VFunc14();
};

class ControlRevivalSkelton : public ControlBase {
public:
    void VFunc05();
};

struct DamageOwnerView {
    unsigned char pad000[0x38];
    unsigned int mFlags38;  // +0x38
    unsigned char pad03C[0x55C - 0x3C];
    int mField55C;          // +0x55C
    int mField560;          // +0x560
    unsigned char pad564[0x5C0 - 0x564];
    unsigned int mFlags5C0; // +0x5C0
    unsigned char pad5C4[0x7E0 - 0x5C4];
    unsigned int mField7E0; // +0x7E0
};

extern "C" int fn_801AE41C(ControlBase* control) {
    if (control->mInt14 > 0x5A) {
        return 1;
    }
    CharaTaskView* owner = (CharaTaskView*)control->mOwner;
    CondState* cond = &owner->mCond;
    switch (control->mInt18) {
    case 0: {
        float value = cond->mEntry0.mValue;
        int result = 0;
        if (value >= fn_80097D7C(cond, 0) &&
            ((CharaTaskView*)control->mOwner)->mField578 > lbl_80882314) {
            result = 1;
        }
        return result;
    }
    case 3:
        return control->mInt14 > 0xF;
    default:
        return 0;
    }
}

extern "C" void fn_801AE6D4(ControlBase* control) {
    DamageOwnerView* owner = (DamageOwnerView*)control->mOwner;
    unsigned int flags = owner->mFlags38;
    int a = 0;
    if ((flags & 4) != 4) {
        if ((flags & 1) != 1) {
            a = 1;
        }
    }
    int b = 0;
    if (a != 0) {
        if ((owner->mField7E0 & 0x20) != 0x20) {
            b = 1;
        }
    }
    int c = 0;
    if (b != 0) {
        if (!(owner->mField55C == 6 && owner->mField560 == 0x1C)) {
            c = 1;
        }
    }
    if (c != 0) {
        owner->mFlags5C0 |= 1;
    }
    fn_80176DFC(control->mOwner, 0, 0, 0);
}

extern "C" int fn_801B0260(ControlBase* control) {
    CharaTaskView* owner = (CharaTaskView*)control->mOwner;
    CondState* cond = &owner->mCond;
    if (control->mInt20 == 0xA || control->mInt20 == 0xC) {
        int result = 0;
        if (cond->mEntry0.mId == 0x30) {
            float value = cond->mEntry0.mValue;
            if (value >= fn_80097D7C(cond, 0)) {
                result = 1;
            }
        }
        return result;
    }
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

extern "C" int fn_801AF81C(ControlBase* control) {
    int field = control->mCounter;
    CharaTaskView* owner = (CharaTaskView*)control->mOwner;
    CondState* cond = &owner->mCond;
    int result = 0;
    if (field == 2) {
        float value = cond->mEntry0.mValue;
        if (value >= fn_80097D7C(cond, 0)) {
            result = 1;
        }
    }
    return result;
}

struct ErasedData {
    unsigned char mBytes[0x10];
};

struct ErasedOps;

typedef int (*ErasedOpFn)(ErasedData* src, ErasedData* dst, int op);

struct ErasedOps {
    ErasedOpFn mOp;
};

struct Erased16 {
    ErasedOps* mOps;
    ErasedData mData;
    ~Erased16() {
        if (mOps != 0) {
            if (mOps->mOp != 0) {
                mOps->mOp(&mData, &mData, 1);
            }
            mOps = 0;
        }
    }
};

struct DamageHolder {
    unsigned char pad000[0x24];
    Erased16 mErased;
};

extern "C" void __dl__FPv(ControlBase* ptr);

extern "C" ControlBase* fn_801B04F8(ControlBase* obj, int flags) {
    if (obj != 0) {
        Erased16* item = &((DamageHolder*)obj)->mErased;
        if (item != 0) {
            item->~Erased16();
        }
        if (flags > 0) {
            __dl__FPv(obj);
        }
    }
    return obj;
}

extern "C" int fn_801AF020(ControlBase* control) {
    CharaTaskView* owner = (CharaTaskView*)control->mOwner;
    int result = 0;
    if (owner->mCond.mEntry0.mValue <= lbl_808822EC) {
        owner->mFlags5C0 |= 1;
        fn_8015495C(control->mOwner, 0, 1, 1, 1);
        result = 1;
    }
    return result;
}

ControlDamage::~ControlDamage() {}

int ControlDamage::OnUpdate() {
    float delta = lbl_8087EFA8->mDeltaTime;
    mField14 = mField14 - delta;
    CondState* cond = &GetOwner()->mCond;
    float value = cond->mEntry0.mValue;
    int result = 0;
    if ((value >= fn_80097D7C(cond, 0) && GetOwner()->mField578 > lbl_80882314) || mField14 <= lbl_808822EC) {
        result = 1;
    }
    fn_8013CB68(mOwner, (atn::Vector3*)&mCounter, lbl_808822EC, 0, GetOwner()->mField568);
    return result;
}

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

int ControlRevival::OnUpdate() {
    int result = 0;
    if (--mCounter < 0) {
        CharaTaskView* owner = (CharaTaskView*)mOwner;
        owner->mFlags5C0 |= 1;
        fn_8015495C(mOwner, 0, 1, 1, 1);
        result = 1;
    }
    return result;
}

void ControlRevival::VFunc05() {
    ((CharaTaskView*)mOwner)->mFlags5C0 |= 1;
}

void ControlRevival::VFunc14() {
    RevivalOwnerView* view = (RevivalOwnerView*)mOwner;
    RevivalEntry* entry = &view->mEntries[view->mIndex];
    float zero = lbl_808822EC;
    entry->mField04 = zero;
    entry->mField08 = zero;
    entry->mField0C = zero;
}

void ControlRevivalSkelton::VFunc05() {
    ((CharaTaskView*)mOwner)->mFlags5C0 |= 1;
}


extern "C" char lbl_8077FE20[];
struct DamageCtorSelf {
    char* mVtable;     // +0x00
    CharaTask* mOwner; // +0x04
    int mField08;      // +0x08
};
struct DamageCtorOwner {
    unsigned char pad000[0x2E8];
    float mField2E8;   // +0x2E8
    unsigned char pad2EC[0x560 - 0x2EC];
    int mField560;     // +0x560
};
extern "C" DamageCtorSelf* fn_801AE978(DamageCtorSelf* obj, CharaTask* owner, int value) {
    obj->mOwner = owner;
    obj->mVtable = lbl_8077FE20;
    float zero = lbl_808822EC;
    obj->mField08 = value;
    ((DamageCtorOwner*)owner)->mField560 = 0x1C;
    ((DamageCtorOwner*)obj->mOwner)->mField2E8 = zero;
    return obj;
}

}  // namespace chr
