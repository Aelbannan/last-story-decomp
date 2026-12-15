// Auto-generated scaffold for atn::CompositeIntensityTintMulti
// vtable: 0x80779838
#include "atn/CompositeIntensityTintMulti.h"

struct CompositeIntensityVTable;

extern "C" CompositeIntensityVTable lbl_807797E0;

struct CompositeIntensityColor {
    float mField00;
    float mField04;
    float mField08;
    float mField0C;
};

struct CompositeIntensityTintMultiObj {
    CompositeIntensityVTable* mField00;
    int mField04;
    int mField08;
    int mField0C;
    CompositeIntensityColor mColorA;
    CompositeIntensityColor mColorB;
};

struct CompositeIntensityTintMultiSlot {
    float mData[4];
};

struct CompositeIntensityTintMultiSlotList {
    unsigned char mPad00[0x30];
    CompositeIntensityTintMultiSlot mSlots[1];
};

struct CompositeIntensityTintMultiActiveView {
    unsigned char mPad00[0x0C];
    int mField0C;
    unsigned char mPad10[0x4];
    int mField14;
};

extern "C" void fn_800D9378(CompositeIntensityTintMultiObj* obj, int arg1, int arg2, int arg3,
                            const CompositeIntensityColor* colorA,
                            const CompositeIntensityColor* colorB) {
    obj->mField04 = arg1;
    obj->mField00 = &lbl_807797E0;
    obj->mField08 = arg3;
    obj->mField0C = arg2;
    obj->mColorA = *colorA;
    obj->mColorB = *colorB;
}

extern "C" int fn_800D93D4(CompositeIntensityTintMultiActiveView* obj) {
    int result = obj->mField0C != 0 || obj->mField14 != 0;
    obj->mField0C = result;
    return result;
}

extern "C" CompositeIntensityTintMultiSlot* fn_800D9400(CompositeIntensityTintMultiSlotList* obj,
                                                        int index) {
    return &obj->mSlots[index];
}

namespace atn {
// slot 0 0x800D8E84
void CompositeIntensityTintMulti::vfunc0() { /* TODO */ }

// slot 1 0x800D8F5C
void CompositeIntensityTintMulti::vfunc1() { /* TODO */ }

// slot 2 0x800D93D4
void CompositeIntensityTintMulti::vfunc2() { /* TODO */ }

// slot 3 0x800D8FEC
void CompositeIntensityTintMulti::vfunc3() { /* TODO */ }

// slot 4 0x800D9400
void CompositeIntensityTintMulti::vfunc4() { /* TODO */ }

}  // namespace atn
