#include "chr/ControlBase.h"

extern "C" float lbl_80882420;  // 0.0f
extern "C" float lbl_80882428;  // 1.0f
extern "C" float lbl_80882474;  // 1.6f
extern "C" float lbl_80882478;  // 14.0f
extern "C" void fn_8015495C(CharaTask* owner, int a, int b, int c, int d);

namespace chr {

struct QuadrupedState534 {
    unsigned char pad[0x40];
};

class QuadrupedOwnerView {
public:
    virtual ~QuadrupedOwnerView();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot13(float a, float b, QuadrupedState534* state, int flag, Vec3* pos);

    unsigned char pad004[0x48 - 4];
    int mField48;                    // +0x48
    unsigned char pad04C[0xB0 - 0x4C];
    CondState mCond;                 // +0xB0
    Vec3 mPos528;                    // +0x528
    QuadrupedState534 mState534;     // +0x534
    Vec3 mVec574;                    // +0x574
    unsigned char pad580[0x638 - 0x580];
    int mField638;                   // +0x638
    int mField63C;                   // +0x63C
};

class ControlDropDownQuadruped : public ControlBase {
public:
    ~ControlDropDownQuadruped();
    int OnUpdate();
};

int ControlDropDownQuadruped::OnUpdate() {
    float slotValue = lbl_80882420;
    float second = lbl_80882474;
    QuadrupedOwnerView* owner = (QuadrupedOwnerView*)mOwner;
    CondState* cond = &owner->mCond;
    float value = cond->mEntry0.mValue;
    if (value >= fn_80097D7C(cond, 0)) {
        if ((unsigned)(owner->mField48 - 2) <= 1) {
            int v = owner->mField638;
            owner->mField63C = v;
            owner->mField638 = 0;
            fn_8015495C(mOwner, 0, 1, 1, 1);
        }
        return 1;
    }
    if (value <= lbl_80882478) {
        Vec3 vec;
        *(__vec2x32float__*)&vec = *(__vec2x32float__*)&owner->mVec574;
        vec.x += mField0C;
        vec.y += mField10;
        vec.z = owner->mVec574.z + mField14;
        *(__vec2x32float__*)&owner->mVec574 = *(__vec2x32float__*)&vec;
        owner->mVec574.z = vec.z;
        slotValue = lbl_80882428;
    }
    Vec3 pos;
    *(__vec2x32float__*)&pos = *(__vec2x32float__*)&owner->mPos528;
    pos.z = owner->mPos528.z;
    owner->Slot13(slotValue, second, &owner->mState534, 0, &pos);
    return 0;
}

ControlDropDownQuadruped::~ControlDropDownQuadruped() {}

}  // namespace chr
