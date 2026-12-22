#include "gmk/RainDrops.h"
#include "atn/Csv.h"

#include <string.h>

extern "C" const float lbl_80886728;
extern "C" const float lbl_8088672C;
extern "C" char lbl_80753810[];
extern "C" char lbl_8087D710;

extern "C" unsigned int fn_8047059C(Event::PoseObj*);
extern "C" const char* fn_80470580(Event::PoseObj*);
extern "C" void fn_8005BCE8(atn::CsvTab*, const char*);
extern "C" char* fn_8005B9CC(atn::CsvTab*);
extern "C" int fn_8005BBF8(atn::CsvTab*);
extern "C" void LoadRequest__Q23atn7EfpFileFPCc(gmk::RainDropsElem*, const char*);
extern "C" gmk::RainDropsTask* fn_8049CDBC(gmk::RainDrops*, int, atn::CsvTab*);
extern "C" void fn_800B2180(unsigned char*);

namespace gmk {

RainDrops::~RainDrops() {
}

bool RainDrops::Query() {
    int i;

    if (CheckCommonState() == 0 && CheckCommonTask()) {
        for (i = 0; i < 9; i++) {
            if (mPtrArray[i] != 0) {
                mPtrArray[i]->SetTaskPause(0);
                mPtrArray[i]->mFlags |= 4;
            }
        }
        return true;
    }
    return false;
}

void RainDrops::Slot8() {
    GimmickParam16 param;

    if (mField58 > 0) {
        param.mField00 = mField58;
        param.mField04 = 0;
        param.mField08 = 0;
        param.mField0C = 0;
        param.mField10 = 0;
        param.mFloat14 = lbl_80886728;
        param.mFloat18 = lbl_80886728;
        param.mFloat1C = lbl_80886728;
        Slot14(&param.mField00);
    }
}

void RainDrops::LoopExecute() {
    if (mState == mPrevState) {
        return;
    }

    BeginPlayEffect(gPlayEffectGlobal, this, mPrevState, 1);
    if (mItems[mState].mField00 != 0) {
        gPlayEffectGlobal->mFieldB8 = 1;
        fn_80232B7C(this, mState);
        RainDropsElem* elem = &mItems[mState];
        float* vecA = &mPoseObj.mVec0C.xy.x;
        float* vecB = &mPoseObj.mFloats18[0];
        float pitch = mPoseObj.mVec30[0];
        float color[4];
        color[0] = lbl_8088672C;
        color[1] = lbl_8088672C;
        color[2] = lbl_8088672C;
        color[3] = lbl_8088672C;
        PlayEfp__Q23atn13EffectManagerFRCQ23atn7EfpFilePCQ23atn9ModelBasePCQ23atn13ModelInstanceRCQ23atn7Vector3RCQ23atn7Vector3fRCQ23atn5Coloriii(gPlayEffectGlobal, elem, 0, 0, vecA, vecB, color, -1, -1, 1, pitch);
        gPlayEffectGlobal->mFieldB8 = 0;
    }

    if (mPtrArray[mState] != 0) {
        mPtrArray[mState]->mFlags &= ~4;
    }
    if (mPtrArray[mPrevState] != 0) {
        mPtrArray[mPrevState]->mFlags |= 4;
    }
    mPrevState = mState;
}

void RainDrops::Draw() {
}

bool RainDrops::Slot5() {
    int i;

    for (i = 0; i < 9; i++) {
        if (mItems[i].IsLoading()) {
            return true;
        }
    }
    return false;
}

void RainDrops::Slot6() {
    atn::CsvTab csv(fn_80470580(&mPoseObj), fn_8047059C(&mPoseObj));
    fn_8005BCE8(&csv, &lbl_8087D710);
    int index = 0;
    char* token;

    do {
        token = fn_8005B9CC(&csv);
        if (token[0] != ';') {
        if (strcmp(token, lbl_80753810 + 1) == 0) {
            index++;
            if (index >= 9) {
                index = 8;
            }
            LoadRequest__Q23atn7EfpFileFPCc(&mItems[index], fn_8005B9CC(&csv));
        } else if (strcmp(token, lbl_80753810 + 5) == 0) {
            mPtrArray[index] = fn_8049CDBC(this, 8, &csv);
            mPtrArray[index]->SetTaskPause(1);
            if (mPtrArray[index]->mField50 != 0) {
                fn_800B2180(mPtrArray[index]->mField54);
            }
        }
        }
    } while (fn_8005BBF8(&csv));
}

int RainDrops::Slot14(int* arg) {
    int value;

    if (arg == 0) {
        return 0;
    }
    value = *arg;
    mState = value;
    return value;
}

} // namespace gmk
