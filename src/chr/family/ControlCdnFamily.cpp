#include "chr/family/ControlCdnFamily.h"

struct CdnOwnerView {
    unsigned char pad000[0x560];
    int mField560;  // +0x560
    unsigned char pad564[0x58C - 0x564];
    int mField58C;  // +0x58C
    unsigned char pad590[0x7D4 - 0x590];
    int mField7D4;  // +0x7D4
};

struct CdnGlobal048;

extern "C" CdnGlobal048* lbl_8087F048;
extern "C" void fn_8013322C(int* field, int value);
extern "C" void fn_80107798(CdnGlobal048* global, chr::CondState* cond, int value);
extern "C" void fn_80108080(CdnGlobal048* global, chr::CondState* cond);
extern "C" void fn_80107A68(CdnGlobal048* global, chr::CondState* cond);

namespace chr {

class PmfObject {
public:
    virtual void Call(int value);
};

class PmfObjectNoArg {
public:
    virtual void Call();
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

extern "C" void fn_8018FD70(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

extern "C" void fn_801905AC(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

extern "C" void fn_801906F8(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

extern "C" void fn_80190D34(PmfHolder* holder) {
    PmfDesc* desc = holder->mDesc;
    (desc->mObject->*desc->mFunc)(desc->mArg);
}

extern "C" void fn_80191960(PmfDescNoArg* desc) {
    (desc->mObject->*desc->mFunc)();
}

class ControlCdnPiyo : public ControlBase {
public:
    ~ControlCdnPiyo();
};

ControlCdnPiyo::~ControlCdnPiyo() {
    fn_8013322C(&((CdnOwnerView*)mOwner)->mField7D4, 0x4000);
    if (lbl_8087F048 != 0) {
        fn_80107A68(lbl_8087F048, &((CharaTaskView*)mOwner)->mCond);
    }
}

class ControlCdnStone : public ControlBase {
public:
    ~ControlCdnStone();
};

class ControlCdnParalyzed : public ControlBase {
public:
    ~ControlCdnParalyzed();
    int OnUpdate();
    void VFunc05();
};

class ControlCdnSleep : public ControlBase {
public:
    ~ControlCdnSleep();
    int OnUpdate();
};

class ControlCdnRestoreSleep : public ControlBase {
public:
    int OnUpdate();
};

class ControlCdnRestorePiyo : public ControlBase {
public:
    int OnUpdate();
};

class ControlCdnRestorePsycho : public ControlBase {
public:
    ControlCdnRestorePsycho(CharaTask* owner);
    int OnUpdate();
};

class ControlCdnPsycho : public ControlBase {
public:
    ~ControlCdnPsycho();
};

ControlCdnStone::~ControlCdnStone() {}

ControlCdnParalyzed::~ControlCdnParalyzed() {}

int ControlCdnParalyzed::OnUpdate() {
    return 0;
}

void ControlCdnParalyzed::VFunc05() {
    if (mOwner != 0 && lbl_8087F048 != 0) {
        CdnOwnerView* view = (CdnOwnerView*)mOwner;
        fn_8013322C(&view->mField7D4, 0x80);
        fn_80107798(lbl_8087F048, &((CharaTaskView*)mOwner)->mCond, 1);
    }
}

ControlCdnSleep::~ControlCdnSleep() {
    fn_8013322C(&((CdnOwnerView*)mOwner)->mField7D4, 0x10);
    if (lbl_8087F048 != 0) {
        fn_80108080(lbl_8087F048, &((CharaTaskView*)mOwner)->mCond);
    }
}

int ControlCdnSleep::OnUpdate() {
    return 0;
}

int ControlCdnRestoreSleep::OnUpdate() {
    CondState* cond = &((CharaTaskView*)mOwner)->mCond;
    float value = cond->mEntry0.mValue;
    return value >= fn_80097D7C(cond, 0);
}

int ControlCdnRestorePiyo::OnUpdate() {
    int result = 0;
    CondState* cond = &((CharaTaskView*)mOwner)->mCond;
    float value = cond->mEntry0.mValue;
    if (value >= fn_80097D7C(cond, 0)) {
        result = 1;
    }
    return result;
}

ControlCdnRestorePsycho::ControlCdnRestorePsycho(CharaTask* owner) {
    mOwner = owner;
    ((CdnOwnerView*)owner)->mField58C = 0;
    ((CdnOwnerView*)mOwner)->mField560 = 0x39;
    fn_8013322C(&((CdnOwnerView*)mOwner)->mField7D4, 0x20000);
}

int ControlCdnRestorePsycho::OnUpdate() {
    return 1;
}

ControlCdnPsycho::~ControlCdnPsycho() {
    fn_8013322C(&((CdnOwnerView*)mOwner)->mField7D4, 0x20000);
}

ControlCdnRestoreStone::~ControlCdnRestoreStone() {}

int ControlCdnRestoreStone::OnUpdate() {
    return 1;
}

ControlCdnRestoreParalyzed::~ControlCdnRestoreParalyzed() {}

int ControlCdnRestoreParalyzed::OnUpdate() {
    return 1;
}

}  // namespace chr
