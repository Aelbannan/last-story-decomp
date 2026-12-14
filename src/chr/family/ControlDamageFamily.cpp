#include "chr/family/ControlDamageFamily.h"

extern "C" float lbl_808822EC;  // 0.0f
extern "C" float lbl_80882314;  // -0.01f

namespace chr {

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

}  // namespace chr
