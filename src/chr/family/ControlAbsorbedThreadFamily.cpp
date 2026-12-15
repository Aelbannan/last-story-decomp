#include "chr/family/ControlAbsorbedThreadFamily.h"

extern "C" float lbl_80881FBC;  // 1.0f
extern "C" float lbl_80881FCC;  // 0.0f
extern "C" float lbl_80881FF4;  // hit offset

extern "C" void fn_8019D42C();
extern "C" void fn_8019D634();

namespace chr {

class PmfObject {
public:
    virtual void Call(int value);
};

class PmfObjectNoArg {
public:
    virtual void Call();
};

class PmfObjectFour {
public:
    virtual void Call(int a, int b, int c, int d);
};

struct PmfDesc {
    void (PmfObject::*mFunc)(int);
    PmfObject* mObject;
    int mArg;
};

struct PmfHolder {
    PmfDesc* mDesc;
};

struct PmfDescNoArg {
    void (PmfObjectNoArg::*mFunc)();
    PmfObjectNoArg* mObject;
};

struct PmfDescFour {
    void (PmfObjectFour::*mFunc)(int, int, int, int);
    PmfObjectFour* mObject;
    int mArg0;
    int mArg1;
    int mArg2;
    int mArg3;
};

struct PmfHolderFour {
    PmfDescFour* mDesc;
};

struct TaskSub5B8 {
    unsigned char pad000[1];
};

struct CharaTaskSubView {
    unsigned char pad000[0x5B8];
    TaskSub5B8 mSub;
};

struct CallbackPair {
    void (*mFunc0)();
    void (*mFunc4)();
};

extern "C" void fn_8019A2A8(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

extern "C" void fn_8019AE9C(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

extern "C" void fn_8019BBFC(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

extern "C" void fn_8019E358(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

extern "C" void fn_8019F79C(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

extern "C" void fn_8019D81C(PmfHolderFour* holder) {
    PmfDescFour* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg0, desc->mArg1, desc->mArg2, desc->mArg3);
}

extern "C" TaskSub5B8* fn_80198C00(CharaTaskSubView* task) {
    return &task->mSub;
}


struct PairErased;
extern "C" __attribute__((never_inline)) void fn_8019D410(CallbackPair* pair, PairErased* src, unsigned char* flag) {
    pair->mFunc4 = fn_8019D42C;
    pair->mFunc0 = fn_8019D634;
}

struct ErasedData {
    unsigned char mBytes[0x10];
};

struct ErasedOps;

typedef int (*ErasedOpFn)(ErasedData* src, ErasedData* dst, int op);

struct ErasedOps {
    ErasedOpFn mOp;  // +0x00
};

struct Erased16 {
    ErasedOps* mOps;  // +0x00
    ErasedData mData; // +0x04
};

struct PairErased {
    Erased16 mFirst;   // +0x00
    Erased16 mSecond;  // +0x14
};

extern "C" PairErased* fn_8019C8A8(PairErased* out, Erased16* first, Erased16* second) {
    out->mFirst.mOps = 0;
    if (first->mOps != 0) {
        out->mFirst.mOps = first->mOps;
        first->mOps->mOp(&first->mData, &out->mFirst.mData, 0);
    }
    out->mSecond.mOps = 0;
    if (second->mOps != 0) {
        out->mSecond.mOps = second->mOps;
        second->mOps->mOp(&second->mData, &out->mSecond.mData, 0);
    }
    return out;
}

static inline void CloneErased(Erased16* dst, Erased16* src) {
    dst->mOps = 0;
    if (src->mOps != 0) {
        dst->mOps = src->mOps;
        src->mOps->mOp(&src->mData, &dst->mData, 0);
    }
}

static inline void DestroyErased(Erased16* item) {
    if (item != 0 && item->mOps != 0) {
        if (item->mOps->mOp != 0) {
            item->mOps->mOp(&item->mData, &item->mData, 1);
        }
        item->mOps = 0;
    }
}

static inline void ClonePair(PairErased* dst, PairErased* src) {
    CloneErased(&dst->mFirst, &src->mFirst);
    CloneErased(&dst->mSecond, &src->mSecond);
}

static inline void DestroyPair(PairErased* pair) {
    DestroyErased(&pair->mSecond);
    DestroyErased(&pair->mFirst);
}

extern "C" __attribute__((never_inline)) void fn_8019D2E0(CallbackPair* out, PairErased* src);

extern "C" __attribute__((never_inline)) CallbackPair* fn_8019D1A8(CallbackPair* out, PairErased* src) {
    out->mFunc0 = 0;
    out->mFunc4 = 0;
    PairErased tmp;
    ClonePair(&tmp, src);
    fn_8019D2E0(out, &tmp);
    DestroyPair(&tmp);
    return out;
}

extern "C" __attribute__((never_inline)) void fn_8019D2E0(CallbackPair* out, PairErased* src) {
    unsigned char flag;
    PairErased tmp;
    ClonePair(&tmp, src);
    flag = 0;
    fn_8019D410(out, &tmp, &flag);
    DestroyPair(&tmp);
}

struct PsvGlobal;
struct PsvNode;
struct PsvOwner {
    unsigned char pad000[0x14AC];
    PsvNode* mNode;  // +0x14AC
};
struct PsvFlagView {
    unsigned char pad000[8];
    unsigned int mFlags;  // +0x08
};
struct Vec3OffsetSource {
    unsigned char pad000[8];
    Vec3 mVec08;  // +0x08
};
struct PsvPointerView {
    unsigned char pad000[0xC];
    PsvNode* mNode;  // +0x0C
};
struct Vec3Pair {
    __vec2x32float__ mPair;  // +0x00
    float mZ;                // +0x08
};
struct Vec3PairSource {
    unsigned char pad000[8];
    Vec3Pair mVec;  // +0x08
};
struct Vec3PairTaskView {
    unsigned char pad000[0x6B8];
    Vec3Pair mVec;  // +0x6B8
};
struct Vec3PairAtZero {
    Vec3Pair mVec;  // +0x00
};

extern "C" PsvGlobal* lbl_8087F408;
extern "C" float PSVECDotProduct(const Vec3* a, const Vec3* b);

extern "C" void fn_80198514(Vec3PairTaskView* view, Vec3PairAtZero* vec) {
    view->mVec = vec->mVec;
}

extern "C" void fn_80199334(Vec3PairAtZero* dst, Vec3PairSource* src) {
    dst->mVec = src->mVec;
}

extern "C" Vec3 fn_80199760(ControlBase* control) {
    CharaTaskView* owner = (CharaTaskView*)control->mOwner;
    Vec3 pos;
    float z = owner->mPos528.z;
    *(__vec2x32float__*)&pos = *(__vec2x32float__*)&owner->mPos528;
    pos.z = z;
    pos.y -= lbl_80881FF4;
    return pos;
}

extern "C" void fn_8019DA3C(Vec3PairAtZero* dst, Vec3PairSource* src) {
    dst->mVec = src->mVec;
}

extern "C" PsvGlobal* fn_801A03E0() {
    return lbl_8087F408;
}

extern "C" float fn_801A03E8(const Vec3* a, const Vec3* b) {
    return PSVECDotProduct(a, b);
}

extern "C" PsvNode* fn_801A03EC(PsvOwner* owner) {
    return owner->mNode;
}

extern "C" int fn_801A03F4(PsvFlagView* view) {
    return (view->mFlags >> 1) & 1;
}

extern "C" PsvNode* fn_801A0400(PsvPointerView* view) {
    return view->mNode;
}

extern "C" CharaTask* fn_801A0408(CharaTaskView* view) {
    return view->mLink48;
}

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

extern "C" char lbl_8077E580[];
extern "C" char lbl_8077DE00[];
struct GmkPlayEffectGlobal;
struct GmkPlayEffectSub;
extern "C" GmkPlayEffectGlobal* gPlayEffectGlobal__3gmk;
extern "C" void BeginPlayEffect__3gmkFPQ23gmk16PlayEffectGlobalP13GimmickCommonii(
    GmkPlayEffectGlobal* global, ControlBase* target, int a, int b);
extern "C" void __dl__FPv(ControlBase* ptr);

struct VtableObject {
    char* mVtable;  // +0x00
};

struct AbsorbedOwnerView {
    unsigned char pad000[0xF1C];
    int mFieldF1C;  // +0xF1C
};

extern "C" ControlBase* fn_801993EC(ControlBase* obj, int flags) {
    if (obj != 0) {
        CharaTask* owner = obj->mOwner;
        ((VtableObject*)obj)->mVtable = lbl_8077E580;
        if (owner != 0) {
            ((AbsorbedOwnerView*)owner)->mFieldF1C = 0;
        }
        if (flags > 0) {
            __dl__FPv(obj);
        }
    }
    return obj;
}

extern "C" ControlBase* fn_8019FE4C(ControlBase* obj, int flags) {
    if (obj != 0) {
        ((VtableObject*)obj)->mVtable = lbl_8077DE00;
        GmkPlayEffectGlobal* global = gPlayEffectGlobal__3gmk;
        if (global != 0) {
            BeginPlayEffect__3gmkFPQ23gmk16PlayEffectGlobalP13GimmickCommonii(global, obj, -2, 0);
        }
        if (flags > 0) {
            __dl__FPv(obj);
        }
    }
    return obj;
}


extern "C" char lbl_8077E328[];
extern "C" void Reset__Q23gmk13PlayEffectSubFii(unsigned char* sub, int a, int b);
extern "C" void DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(unsigned char* sub, int a);

struct GmkPlayEffectHost {
    unsigned char pad000[0x20];
    unsigned char mSub[0x20];
};

extern "C" ControlBase* fn_8019B630(ControlBase* obj, int flags) {
    if (obj != 0) {
        ((VtableObject*)obj)->mVtable = lbl_8077E328;
        GmkPlayEffectHost* host = (GmkPlayEffectHost*)obj;
        Reset__Q23gmk13PlayEffectSubFii(host->mSub, 3, 0);
        DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(host->mSub, -1);
        if (flags > 0) {
            __dl__FPv(obj);
        }
    }
    return obj;
}

}  // namespace chr
