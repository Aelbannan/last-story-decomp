#include "atn/D2A_Task.h"

extern "C" {
extern atn::D2A_TaskGlobal* lbl_8087F138;
extern atn::D2A_DrawContext* lbl_8087EEB0;
extern float lbl_80882C80;

int fn_801F362C(int* field);
int fn_801EFB00(atn::D2A_Data* data);
int fn_801EF9B4(atn::D2A_Data* data);
int IsLoading__Q23atn10LoadHandleCFv(atn::LoadHandle* handle);
atn::LoadHandle* GetBuffer__Q23atn9LH_BinaryFv(atn::LoadHandle* handle);
atn::LoadHandle* GetSize__Q23atn9LH_BinaryCFv(atn::LoadHandle* handle);
void fn_801FFA04(atn::LoadHandle* handle, atn::LoadHandle* other, atn::D2A_Data* data, int* field, int flag);
void fn_801FEF40(atn::d2a::VarManager* vars, int value);
}

namespace atn {

D2A_Task::~D2A_Task() {
}

bool D2A_Task::Query() {
    switch (mState) {
    case 0:
        mState = 1;
        break;
    case 1:
        if (IsLoading__Q23atn10LoadHandleCFv(&mHandle) != 0) {
            break;
        }
        if (fn_801F362C(&lbl_8087F138->mField168) != 0) {
            break;
        }
        if (GetBuffer__Q23atn9LH_BinaryFv(&mHandle) != 0) {
            mFieldFC.mRaw |= 0x08000000;
            {
                atn::LoadHandle* other = GetSize__Q23atn9LH_BinaryCFv(&mHandle);
                atn::LoadHandle* handle = GetBuffer__Q23atn9LH_BinaryFv(&mHandle);
                fn_801FFA04(handle, other, &mData, &lbl_8087F138->mField168, 1);
            }
            fn_801EFB00(&mData);
            mHandle.Release();
            if (mFieldFC.mBits.mFlag31 != 0) {
                mState = 3;
            } else {
                mState = 2;
            }
        } else {
            mState = 4;
            return true;
        }
        break;
    case 2:
        if (fn_801EF9B4(&mData) != 0) {
            break;
        }
        mState = 3;
        return true;
    case 3:
        return true;
    default:
        break;
    }
    return false;
}

void D2A_Task::LoopExecute() {
    if (mFieldFC.mBits.mFlag30 == 0) {
        return;
    }
    if (mFieldFC.mBits.mFlag27 == 0) {
        return;
    }
    if (mFieldFC.mBits.mFlag29 == 0) {
        return;
    }
    float maxValue = mData.mField58;
    mTimer = mTimer + mTimerStep;
    if (mTimer >= maxValue) {
        if (mFieldFC.mBits.mFlag28 != 0) {
            mTimer = mTimer - maxValue;
        } else {
            mTimer = maxValue;
        }
    }
    if (mTimer < lbl_80882C80) {
        if (mFieldFC.mBits.mFlag28 != 0) {
            mTimer = mTimer + mData.mField58;
        } else {
            mTimer = lbl_80882C80;
        }
    }
}

void D2A_Task::AdvanceTimer() {
    if (mFieldFC.mBits.mFlag27 == 0) {
        return;
    }
    if (mFieldFC.mBits.mFlag29 == 0) {
        return;
    }
    float maxValue = mData.mField58;
    mTimer = mTimer + mTimerStep;
    if (mTimer >= maxValue) {
        if (mFieldFC.mBits.mFlag28 != 0) {
            mTimer = mTimer - maxValue;
        } else {
            mTimer = maxValue;
        }
    }
    if (mTimer < lbl_80882C80) {
        if (mFieldFC.mBits.mFlag28 != 0) {
            mTimer = mTimer + mData.mField58;
        } else {
            mTimer = lbl_80882C80;
        }
    }
}

void D2A_Task::Draw() {
    if (mFieldFC.mBits.mFlag30 == 0) {
        return;
    }
    int saved = lbl_8087EEB0->mFieldA0;
    lbl_8087EEB0->mFieldA0 = mField108;
    if (mFieldFC.mBits.mFlag27 != 0) {
        if (lbl_8087F138 != 0) {
            lbl_8087F138->mTask1A8 = this;
        }
        if (mFieldFC.mBits.mFlag27 != 0) {
            mData.mField5C = mTimer;
            fn_801FEF40(&mData.mVars, (int)mTimer);
            mData.Slot1();
        }
        mData.Slot2();
        if (lbl_8087F138 != 0) {
            lbl_8087F138->mTask1A8 = 0;
        }
    }
    lbl_8087EEB0->mFieldA0 = saved;
}

}  // namespace atn
