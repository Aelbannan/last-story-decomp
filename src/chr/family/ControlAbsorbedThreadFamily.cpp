#include "chr/family/ControlAbsorbedThreadFamily.h"

namespace chr {

ControlAbsorbed::~ControlAbsorbed() {}

int ControlAbsorbed::OnUpdate() {
    return 0;
}

ControlStickSword::~ControlStickSword() {}

int ControlStickSword::OnUpdate() {
    CharaTaskView* target = (CharaTaskView*)mTarget;
    float value = target->mCond.mEntry0.mValue;
    if (value >= fn_80097D7C(&target->mCond, 0)) {
        ((CharaTaskView*)mTarget)->Slot17();
        return 1;
    }
    return 0;
}

ControlThreadDead::~ControlThreadDead() {}

int ControlThreadDead::OnUpdate() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    float value = owner->mCond.mEntry0.mValue;
    if (value >= fn_80097D7C(&owner->mCond, 0)) {
        ((CharaTaskView*)mOwner)->mFlags5C0 |= 1;
        return 1;
    }
    return 0;
}

void ControlThreadDead::VFunc05() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    owner->mFlags5C0 |= 1;
}

ControlThreadRelease::~ControlThreadRelease() {}

int ControlThreadRelease::OnUpdate() {
    if (mCounter != 0) {
        return 1;
    }
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

ControlAbsorbedHPReleased::~ControlAbsorbedHPReleased() {}

int ControlAbsorbedHPReleased::OnUpdate() {
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

}  // namespace chr
