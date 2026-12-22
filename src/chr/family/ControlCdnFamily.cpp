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

struct FileObject {
    unsigned char mBytes[0x40];
};
struct CloneData;
struct TypeInfoData;

extern "C" CloneData* fn_800844D8(int size);
extern "C" void fprintf(FileObject* file, const char* format, ...);
extern "C" void abort();
extern "C" int strcmp(const char* a, const char* b);
extern "C" void __dl__FPv(CloneData* ptr);

struct FileHandleStub {
    unsigned char pad000[0xA0];
    FileObject mFile;
};

struct TypeInfoData {
    char* mName;
    unsigned int mPad;
};

struct CloneData {
    unsigned int mFirst[2];
    unsigned int mSecond;
    unsigned int mThird;
    unsigned int mFourth;
};

struct WordSlot {
    union {
        CloneData* mClone;
        TypeInfoData* mType;
        WordSlot* mSlot;
    };
};

extern "C" FileHandleStub __files;
extern "C" TypeInfoData lbl_8077D698;
extern "C" TypeInfoData lbl_8077D678;
extern "C" char lbl_8077DC2C[];

extern "C" void fn_8018FDA0(WordSlot* srcPtr, WordSlot* dstPtr, int mode) {
    if (mode == 3) {
        dstPtr->mType = &lbl_8077D698;
        return;
    }
    if (mode == 0) {
        CloneData* src = srcPtr->mClone, *dst = fn_800844D8(0x14);
        if (dst == 0) {
            fprintf(&__files.mFile, lbl_8077DC2C);
            abort();
        }
        if (dst != 0) {
            *dst = *src;
        }
        dstPtr->mClone = dst;
        return;
    }
    if (mode == 1) {
        __dl__FPv(dstPtr->mClone);
        dstPtr->mClone = 0;
        return;
    }
    TypeInfoData* info = dstPtr->mType;
    int equal = strcmp(info->mName, lbl_8077D698.mName) == 0;
    if (equal) {
        dstPtr->mSlot = srcPtr->mSlot;
    } else {
        dstPtr->mSlot = 0;
    }
}

struct Info16 {
    unsigned int mFirst[2];
    unsigned int mSecond;
    unsigned int mThird;
};

extern "C" void fn_8019198C(Info16* src, Info16* dst, int mode) {
    if (mode == 3) {
        *(TypeInfoData**)dst = &lbl_8077D678;
        return;
    }
    if (mode == 0) {
        if (dst == 0) {
            return;
        }
        *dst = *src;
        return;
    }
    if (mode == 1) {
        return;
    }
    TypeInfoData* info = *(TypeInfoData**)dst;
    int equal = strcmp(info->mName, lbl_8077D678.mName) == 0;
    if (equal) {
        *(Info16**)dst = src;
    } else {
        *(Info16**)dst = 0;
    }
}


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
    CdnGlobal048* global = lbl_8087F048;
    CondState* cond = &((CharaTaskView*)mOwner)->mCond;
    if (global != 0) {
        fn_80107A68(global, cond);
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


extern "C" char lbl_8077D9F8[];
extern "C" char lbl_807396D8[];
extern "C" float lbl_80881F7C;
struct PlayEffectSubStub {
    unsigned char mBytes[0x10];
};
struct VtableObject {
    char* mVtable;  // +0x00
};
struct CdnCtorOwnerView {
    unsigned char pad000[0xB0];
    chr::CondState mCond;          // +0xB0
    atn::Vector3 mPos528;             // +0x528
    unsigned char pad534[0x560 - 0x534];
    int mField560;                 // +0x560
    unsigned char pad564[0x58C - 0x564];
    int mField58C;                 // +0x58C
    unsigned char pad590[0x7D4 - 0x590];
    int mField7D4;                 // +0x7D4
};
extern "C" void fn_800C344C(PlayEffectSubStub* out, const char* name, atn::Vector3* pos, int a, int b, float c);
extern "C" void DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(PlayEffectSubStub* sub, int a);

extern "C" ControlBase* fn_8018FEBC(ControlBase* obj, CharaTask* owner) {
    obj->mOwner = owner;
    ((VtableObject*)obj)->mVtable = lbl_8077D9F8;
    ((CdnCtorOwnerView*)owner)->mField58C = 0;
    ((CdnCtorOwnerView*)obj->mOwner)->mField560 = 0x33;
    fn_8013322C(&((CdnCtorOwnerView*)obj->mOwner)->mField7D4, 0x80);
    fn_80107798(lbl_8087F048, &((CharaTaskView*)obj->mOwner)->mCond, 1);
    PlayEffectSubStub sub;
    fn_800C344C(
        &sub,
        lbl_807396D8 + 0xE,
        &((CharaTaskView*)obj->mOwner)->mPos528,
        0,
        -1,
        lbl_80881F7C);
    DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(&sub, -1);
    return obj;
}

}  // namespace chr
