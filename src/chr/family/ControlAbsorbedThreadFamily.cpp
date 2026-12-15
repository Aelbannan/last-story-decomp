#include "chr/family/ControlAbsorbedThreadFamily.h"

extern "C" float lbl_80881FBC;  // 1.0f
extern "C" float lbl_80881FCC;  // 0.0f

namespace chr {

class ControlStickByQuark : public ControlBase {
public:
    ~ControlStickByQuark();
};

class ControlThrust : public ControlBase {
public:
    ~ControlThrust();
};

class ControlThrustForCrab : public ControlBase {
public:
    ~ControlThrustForCrab();
};

class ControlThrustForKraken : public ControlBase {
public:
    ~ControlThrustForKraken();
};

class ControlThrustForQuarkStand : public ControlBase {
public:
    ~ControlThrustForQuarkStand();
    int VFunc19();
};

class ControlThrustForGhoul : public ControlBase {
public:
    ~ControlThrustForGhoul();
    int VFunc19();
};

class ControlThrustForCocoon : public ControlBase {
public:
    ~ControlThrustForCocoon();
};

class ControlStickSwordSp : public ControlBase {
public:
    ~ControlStickSwordSp();
};

class ControlMatHoldGuard : public ControlBase {
public:
    ~ControlMatHoldGuard();
    void VFunc05();
};

class ControlMatHoldPre : public ControlBase {
public:
    ~ControlMatHoldPre();
};

class ControlMatHold : public ControlBase {
public:
    ~ControlMatHold();
};

class ControlMatHoldRelease : public ControlBase {
public:
    ~ControlMatHoldRelease();
};

class ControlMatHoldDamage : public ControlBase {
public:
    ~ControlMatHoldDamage();
};

class ControlThrown : public ControlBase {
public:
    ~ControlThrown();
};

class ControlThrownAvoid : public ControlBase {
public:
    ~ControlThrownAvoid();
};

class ControlCaughtSkelton : public ControlBase {
public:
    ~ControlCaughtSkelton();
};

class ControlThrownSkelton : public ControlBase {
public:
    ~ControlThrownSkelton();
};

class ControlThrownBreakSkelton : public ControlBase {
public:
    ~ControlThrownBreakSkelton();
    int OnUpdate();
};

class ControlBoundShade : public ControlBase {
public:
    ~ControlBoundShade();
};

class ControlThrownSimple : public ControlBase {
public:
    ~ControlThrownSimple();
};

class ControlAbsorbedHP : public ControlBase {
public:
    ~ControlAbsorbedHP();
};

class ControlThreadCatch : public ControlBase {
public:
    void VFunc05();
};

class ControlCliffhangZanGurg : public ControlBase {
public:
    int VFunc10();
};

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

ControlStickByQuark::~ControlStickByQuark() {}

ControlThrust::~ControlThrust() {}

ControlThrustForCrab::~ControlThrustForCrab() {}

ControlThrustForKraken::~ControlThrustForKraken() {}

ControlThrustForQuarkStand::~ControlThrustForQuarkStand() {}

int ControlThrustForQuarkStand::VFunc19() {
    return mInt28;
}

ControlThrustForGhoul::~ControlThrustForGhoul() {}

int ControlThrustForGhoul::VFunc19() {
    return mField38;
}

ControlThrustForCocoon::~ControlThrustForCocoon() {}

ControlStickSwordSp::~ControlStickSwordSp() {}

ControlMatHoldGuard::~ControlMatHoldGuard() {}

void ControlMatHoldGuard::VFunc05() {
    lbl_8087EFA8->mDeltaTime = lbl_80881FBC;
}

ControlMatHoldPre::~ControlMatHoldPre() {}

ControlMatHold::~ControlMatHold() {}

ControlMatHoldRelease::~ControlMatHoldRelease() {}

ControlMatHoldDamage::~ControlMatHoldDamage() {}

ControlThrown::~ControlThrown() {}

ControlThrownAvoid::~ControlThrownAvoid() {}

ControlCaughtSkelton::~ControlCaughtSkelton() {}

ControlThrownSkelton::~ControlThrownSkelton() {}

ControlThrownBreakSkelton::~ControlThrownBreakSkelton() {}

int ControlThrownBreakSkelton::OnUpdate() {
    float value = ((CharaTaskView*)mOwner)->mCond.mEntry0.mValue;
    CondState* cond = &((CharaTaskView*)mOwner)->mCond;
    if (value >= fn_80097D7C(cond, 0)) {
        return 1;
    }
    ((CharaTaskView*)mOwner)->Slot13(lbl_80881FCC, lbl_80881FBC, &((CharaTaskView*)mOwner)->mVec534, 0);
    return 0;
}

ControlBoundShade::~ControlBoundShade() {}

ControlThrownSimple::~ControlThrownSimple() {}

ControlAbsorbedHP::~ControlAbsorbedHP() {}

void ControlThreadCatch::VFunc05() {
    ((CharaTaskView*)mOwner)->mFlags5C0 |= 1;
}

int ControlCliffhangZanGurg::VFunc10() {
    return mInt0C;
}

}  // namespace chr
