#include "chr/ControlBase.h"

extern "C" float lbl_808823B4;  // 0.0f
extern "C" float lbl_808823CC;  // -1.0f

struct WarpGlobal10D8 {
    unsigned char pad000[0x10D8];
    int mField10D8;  // +0x10D8
};
struct WarpGlobal048;

extern "C" WarpGlobal10D8* lbl_8087F430;
extern "C" WarpGlobal048* lbl_8087F048;
extern "C" int fn_80179D44(CharaTask* owner, WarpGlobal10D8* global);
extern "C" int fn_803C1560(int arg0, chr::Vec3* vec, float arg2, int arg3, int arg4, int arg5, int arg6);
extern "C" void fn_801065E4(WarpGlobal048* arg, CharaTask* owner);

namespace chr {

struct WarpVecView {
    unsigned char pad000[8];
    Vec3 mVec08;  // +0x08
    Vec3 mVec14;  // +0x14
};

class ControlWarp : public ControlBase {
public:
    ~ControlWarp();
    int OnUpdate();
    void VFunc05();
    CharaTaskView* GetOwner() { return (CharaTaskView*)mOwner; }
};

int ControlWarp::OnUpdate() {
    CondState* cond = &GetOwner()->mCond;
    int result = 0;
    switch (mInt20) {
    case 0: {
        float value = cond->mEntry0.mValue;
        if (value >= fn_80097D7C(cond, 0)) {
            cond->mEntry0.mValue = lbl_808823B4;
            mInt20 = 1;
            CharaTaskView* owner = GetOwner();
            float z = ((WarpVecView*)this)->mVec08.z;
            *(__vec2x32float__*)&owner->mPos528 = *(__vec2x32float__*)&((WarpVecView*)this)->mVec08;
            owner->mPos528.z = z;
            owner = GetOwner();
            z = ((WarpVecView*)this)->mVec14.z;
            *(__vec2x32float__*)&owner->mVec534 = *(__vec2x32float__*)&((WarpVecView*)this)->mVec14;
            owner->mVec534.z = z;
        }
        break;
    }
    case 1: {
        float value = cond->mEntry0.mValue;
        if (value >= fn_80097D7C(cond, 0)) {
            CharaTaskView* owner = GetOwner();
            if (owner->mField564 == 2) {
                int saved = lbl_8087F430->mField10D8;
                int r = fn_80179D44(mOwner, lbl_8087F430);
                int res = fn_803C1560(saved, &owner->mPos528, lbl_808823CC, r, owner->mFieldD0C, owner->mFieldD04, 1);
                GetOwner()->mFieldC64 = res;
            }
            if (lbl_8087F048 != 0) {
                fn_801065E4(lbl_8087F048, mOwner);
            }
            result = 1;
        }
        break;
    }
    }
    return result;
}

void ControlWarp::VFunc05() {
    if (lbl_8087F048 != 0) {
        fn_801065E4(lbl_8087F048, mOwner);
    }
}

ControlWarp::~ControlWarp() {}

}  // namespace chr
