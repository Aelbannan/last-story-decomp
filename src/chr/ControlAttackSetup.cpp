#include "chr/ControlBase.h"

struct AttackSetupGlobal {
    unsigned char pad000[0xE0];
    float mFieldE0;  // +0xE0
};

extern "C" float lbl_80881EC4;  // 0.0f
extern "C" float lbl_80881ED4;  // 0.0f
extern "C" float lbl_80881F10;  // 0.1f
extern "C" AttackSetupGlobal* lbl_8087F448;
extern "C" void fn_8037D49C(AttackSetupGlobal* global, int arg, float value);

namespace chr {

class ControlSwapAttack : public ControlBase {
public:
    void VFunc05();
};

class ControlMultiAttack : public ControlBase {
public:
    void VFunc05();
};

class ControlGuardCounter : public ControlBase {
public:
    void VFunc05();
};

class ControlAttackLastOne : public ControlBase {
public:
    void VFunc05();
};

class ControlAttack : public ControlBase {
public:
    ~ControlAttack();
};

class ControlAttackNext : public ControlBase {
public:
    ~ControlAttackNext();
};

class AttackSetupEntry {
public:
    virtual void First();
    virtual void Second(int a, int b);
};

struct AttackSetupListView {
    unsigned char pad000[0x1C];
    unsigned int mCount;             // +0x1C
    AttackSetupEntry* mItems[1];     // +0x20 (inline array)
};

extern "C" void fn_8018DA70(AttackSetupListView* list) {
    for (unsigned int i = 0; i < list->mCount; ++i) {
        list->mItems[i]->Second(1, 0);
    }
}

class ControlAttackSetup : public ControlBase {
public:
    ~ControlAttackSetup();
    int OnUpdate();
};

ControlAttackSetup::~ControlAttackSetup() {}

int ControlAttackSetup::OnUpdate() {
    float delta = lbl_8087EFA8->mDeltaTime;
    mTimer = mTimer - delta;
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = owner->mCond.mEntry0.mValue;
    if (value > fn_80097D7C(cond, 0)) {
        fn_80097C08(cond, lbl_80881ED4, lbl_80881F10, 0, 0x174, 1, 0, 1);
    }
    return 0;
}

void ControlSwapAttack::VFunc05() {}

void ControlMultiAttack::VFunc05() {
    lbl_8087EFA8->mDeltaTime = lbl_80881EC4;
}

void ControlGuardCounter::VFunc05() {
    lbl_8087EFA8->mDeltaTime = lbl_80881EC4;
}

void ControlAttackLastOne::VFunc05() {
    lbl_8087EFA8->mDeltaTime = lbl_80881EC4;
    if (!mUnk24) {
        return;
    }
    if (mUnk25) {
        return;
    }
    if (lbl_8087F448 != 0) {
        fn_8037D49C(lbl_8087F448, 0x1e, lbl_8087F448->mFieldE0);
    }
}

ControlAttack::~ControlAttack() {}

ControlAttackNext::~ControlAttackNext() {}

}  // namespace chr
