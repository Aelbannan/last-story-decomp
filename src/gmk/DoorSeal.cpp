#include "gmk/DoorSeal.h"

namespace gmk {

extern "C" const float lbl_80886658;

extern "C" void fn_803EDB18(GimmickCommon*, DoorSealModel*);
extern "C" int CheckEffectActive__3gmkFPQ23atn4Task(DoorSealModel*);
extern "C" int IsLoading__Q23atn11ColliObjectFv(DoorSealColli*);
extern "C" int IsLoading__Q23atn7EfpFileFv(DoorSealPartB*);
extern "C" void fn_803ED774(GimmickCommon*, int);

struct DoorSealDrawGlobal {
    unsigned char mPad00[0x18];
    int mField18;
};

extern "C" DoorSealDrawGlobal* gPlayEffectDrawGlobal__3gmk;

bool DoorSeal::Query() {
    if (CheckCommonState() == 0) {
        mState = 1;
        mFieldF4.mField04 &= ~0x100;
        mFieldF4.mField04 &= ~0x8;
        mFieldF4.mField04 |= 0x100000;
        mField4C4.mField04 &= ~0x100;
        mField4C4.mField04 &= ~0x8;
        mField4C4.mField04 |= 0x100000;
        fn_803EDB18(this, &mFieldF4);
        fn_803EDB18(this, &mField4C4);
        return true;
    }
    return false;
}

int DoorSeal::Slot12() {
    if (mState == 1) {
        return (int)&mFieldF4;
    }
    return (int)&mField4C4;
}

void DoorSeal::Draw() {
    if (gPlayEffectDrawGlobal__3gmk->mField18 != 0) {
        if (Slot12() != 0) {
            fn_803ED774(this, Slot12());
        }
    }
}

bool DoorSeal::Slot5() {
    if (CheckEffectActive__3gmkFPQ23atn4Task(&mFieldF4) == 0) {
        if (CheckEffectActive__3gmkFPQ23atn4Task(&mField4C4) == 0) {
            if (IsLoading__Q23atn11ColliObjectFv(&mSub894) == 0) {
                return IsLoading__Q23atn7EfpFileFv(&mPartB91C) != 0;
            }
            return true;
        }
    }
    return true;
}

void DoorSeal::Slot26(int arg) {
    GimmickParam16 param;

    if ((unsigned int)(arg - 2) <= 2) {
        arg = 4;
    } else if (arg == 1 || arg == 5) {
        arg = 1;
    }
    param.mField00 = arg;
    param.mField04 = 0;
    param.mField08 = 0;
    param.mField0C = 0;
    param.mField10 = 0;
    param.mFloat14 = lbl_80886658;
    param.mFloat18 = lbl_80886658;
    param.mFloat1C = lbl_80886658;
    Slot14(&param.mField00);
    if (mFieldE4 != 0) {
        mFieldE4[22] = 1;
    }
}

} // namespace gmk
