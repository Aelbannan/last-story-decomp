#include "chr/family/ControlDamageFamily.h"

extern "C" float lbl_808822EC;  // 0.0f
extern "C" float lbl_80882314;  // -0.01f
extern "C" void fn_8015495C(CharaTask* owner, int a, int b, int c, int d);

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
    fn_8013CB68(mOwner, (Vec3*)&mCounter, lbl_808822EC, 0, GetOwner()->mField568);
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
    fn_8013CB68(mOwner, (Vec3*)&mCounter, lbl_808822EC, 0, GetOwner()->mField568);
    return result;
}

ControlAvoid::~ControlAvoid() {}

int ControlAvoid::OnUpdate() {
    float value = GetOwner()->mCond.mEntry0.mValue;
    int result = 0;
    if (value >= fn_80097D7C(&GetOwner()->mCond, 0) && GetOwner()->mField578 > lbl_80882314) {
        result = 1;
    }
    fn_8013CB68(mOwner, (Vec3*)&mCounter, lbl_808822EC, 0, GetOwner()->mField568);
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

}  // namespace chr
