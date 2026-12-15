#include "gmk/PlayEffect.h"
#include "atn/Csv.h"

extern "C" char* memset(char*, int, unsigned int);
extern "C" unsigned int strlen(const char*);
extern "C" int strcmp(const char*, const char*);
extern "C" char* memcpy(char*, const char*, unsigned int);

extern "C" const float lbl_80886010;
extern "C" const float lbl_80886014;
extern "C" char lbl_807523B0[];
extern "C" char lbl_8087D710;

extern "C" unsigned int fn_8047059C(Event::PoseObj*);
extern "C" const char* fn_80470580(Event::PoseObj*);
extern "C" void fn_8005BCE8(atn::CsvTab*, const char*);
extern "C" char* fn_8005B9CC(atn::CsvTab*);
extern "C" int fn_8005BBF8(atn::CsvTab*);
extern "C" atn::Task* fn_80084320(unsigned int, int, const char*, const char*, int);
extern "C" atn::Task* fn_80096E94(atn::Task*, int, int);
extern "C" void fn_8008AD4C(atn::Task*, const char*, int);
extern "C" void fn_803EC7A0(gmk::PlayEffect*, atn::Task*, atn::CsvTab*);
extern "C" void fn_80237654(gmk::PlayEffectPartA*, const char*);
extern "C" void fn_8023780C(gmk::PlayEffectPartB*, const char*);
extern "C" void fn_80232B7C(GimmickCommon*, int);
extern "C" void fn_8023A680(gmk::PlayEffectGlobal*, gmk::PlayEffectElem*, int, int, atn::Task*,
                            float*, float*, int, int, int, int, float);
extern "C" void fn_8023A8B4(gmk::PlayEffectGlobal*, gmk::PlayEffectPartB*, atn::Task*, int,
                            float*, float*, float*, int, int, int, float);
extern "C" void fn_8023A02C(gmk::PlayEffectGlobal*, GimmickCommon*, int, int);
extern "C" void fn_800C344C(gmk::PlayEffectSub*, const char*, float, float*, int, int);
extern "C" void fn_800CB440(gmk::PlayEffectSub*, gmk::PlayEffectSub*);

namespace gmk {

PlayEffect::~PlayEffect() {
    mSub.Reset(0, 0);
    if (mEffect != 0) {
        delete mEffect;
    }
    DestroyPlayEffectSub(&mSub, -1);
    __destroy_arr(&mContainer, &DestroyPlayEffectElem, 0x38, 2);
}

bool PlayEffect::Query() {
    return !CheckCommonState();
}

void PlayEffect::LoopExecute() {
    if (mState == 0) {
        BeginPlayEffect(gPlayEffectGlobal, this, 0, 1);
        mSub.Reset(10, 0);
        mFieldF4 = 0;
        Slot8();
    }

    if (mEffect != 0) {
        UpdateCommonEffect(mEffect, 1);
    }
    switch (mState) {
    case 1:
        if (mFieldF4 != 0) {
            UpdateEffect(1);
        }
        break;
    case 2:
    case 3:
        if (mFieldF4 == 0) {
            UpdateEffect(0);
        }
        break;
    default:
        break;
    }
}

void PlayEffect::Draw() {
    if (gPlayEffectDrawGlobal->mField74 != 0) {
        DrawPlayEffect(this, gPlayEffectDrawGlobal);
    }
}

bool PlayEffect::Slot5() {
    int i;

    for (i = 0; i < 2; i++) {
        if (mContainer.mItems[i].mPartA.IsActiveA() || mContainer.mItems[i].mPartB.IsActiveB()) {
            return true;
        }
    }
    if (mEffect != 0) {
        if (CheckEffectActive(mEffect)) {
            return true;
        }
    }
    return false;
}

void PlayEffect::Slot6() {
    atn::CsvTab csv(fn_80470580(&mPoseObj), fn_8047059C(&mPoseObj));
    fn_8005BCE8(&csv, &lbl_8087D710);
    char* token;
    int i;

    do {
        token = fn_8005B9CC(&csv);
        if (token[0] == ';') {
            break;
        }
        if (strcmp(token, lbl_807523B0 + 1) == 0) {
            atn::Task* effect = fn_80084320(0x3D0, 0xC, lbl_807523B0, lbl_807523B0, 0);
            if (effect != 0) {
                effect = fn_80096E94(effect, 8, 0x20);
            }
            mEffect = effect;
            fn_8008AD4C(mEffect, fn_8005B9CC(&csv), 0);
            fn_803EC7A0(this, mEffect, &csv);
        } else if (strcmp(token, lbl_807523B0 + 7) == 0) {
            for (i = 0; i < 2; i++) {
                if (strlen(fn_8005B9CC(&csv)) != 0) {
                    fn_80237654(&mContainer.mItems[i].mPartA, csv.mBuffer1);
                }
            }
        } else if (strcmp(token, lbl_807523B0 + 0xB) == 0) {
            for (i = 0; i < 2; i++) {
                if (strlen(fn_8005B9CC(&csv)) != 0) {
                    fn_8023780C(&mContainer.mItems[i].mPartB, csv.mBuffer1);
                }
            }
        } else if (strcmp(token, lbl_807523B0 + 0xF) == 0) {
            for (int j = 0; j < 2; j++) {
                char* name = fn_8005B9CC(&csv);
                char* dest = mContainer.mItems[j].mName;
                if (name != dest) {
                    memcpy(dest, name, strlen(name) + 1);
                }
            }
        } else if (strcmp(token, lbl_807523B0 + 0x12) == 0) {
            token = fn_8005B9CC(&csv);
            while (token[0] != 0) {
                if (strcmp(token, lbl_807523B0 + 0x17) == 0) {
                    mSub.mField04 |= 1;
                }
                token = fn_8005B9CC(&csv);
            }
        } else if (strcmp(token, lbl_807523B0 + 0x23) == 0) {
            mField170 = (strcmp(fn_8005B9CC(&csv), lbl_807523B0 + 0x28) == 0) ? 3 : 1;
        }
    } while (fn_8005BBF8(&csv));
}

void PlayEffect::Slot8() {
    GimmickParam16 param;

    Slot9();
    param.mField00 = 0;
    param.mField04 = 0;
    param.mField08 = 0;
    param.mField0C = 0;
    param.mField10 = 0;
    param.mFloat14 = lbl_80886010;
    param.mFloat18 = lbl_80886010;
    param.mFloat1C = lbl_80886010;
    param.mField00 = (mField58 == 0) ? mField170 : 3;
    Slot14(&param.mField00);
}

int PlayEffect::Slot14(int* arg) {
    if (arg == 0) {
        return 0;
    }
    int value = *arg;
    mState = value;
    return value;
}

void PlayEffect::UpdateEffect(int mode) {
    BeginPlayEffect(gPlayEffectGlobal, this, 0, 1);
    mSub.Reset(10, 0);
    PlayEffectElem* elem = &mContainer.mItems[mode];
    if (mode == 0) {
        gPlayEffectGlobal->mFieldB8 = 1;
    }
    fn_80232B7C(this, 0);
    if (elem->mPartA.mField00 != 0) {
        if (mEffect != 0) {
            fn_8023A680(gPlayEffectGlobal, elem, -1, 4, mEffect, 0, 0, 0, 0, -1, 1, lbl_80886014);
        } else {
            fn_8023A680(gPlayEffectGlobal, elem, -1, 0, 0, &mPoseObj.mVec0C.xy.x,
                        &mPoseObj.mFloats18[0], 0, 0, -1, 1, lbl_80886014);
        }
    }
    atn::Task* effect = mEffect;
    if (effect != 0) {
        float v3[4];
        float v2[3];
        float v1[3];
        v2[0] = lbl_80886010;
        v2[1] = lbl_80886010;
        v2[2] = lbl_80886010;
        v1[0] = lbl_80886010;
        v1[1] = lbl_80886010;
        v1[2] = lbl_80886010;
        v3[0] = lbl_80886014;
        v3[1] = lbl_80886014;
        v3[2] = lbl_80886014;
        v3[3] = lbl_80886014;
        fn_8023A8B4(gPlayEffectGlobal, &elem->mPartB, effect, 0, v1, v2, v3, -1, -1, 1, lbl_80886014);
    } else {
        float v3[4];
        v3[0] = lbl_80886014;
        v3[1] = lbl_80886014;
        v3[2] = lbl_80886014;
        v3[3] = lbl_80886014;
        fn_8023A8B4(gPlayEffectGlobal, &elem->mPartB, 0, 0, &mPoseObj.mVec0C.xy.x,
                    &mPoseObj.mFloats18[0], v3, -1, -1, 1, lbl_80886014);
    }
    if ((mSub.mField04 & 1) == 1) {
        fn_8023A02C(gPlayEffectGlobal, this, 0, 8);
    }
    if (mode == 0) {
        gPlayEffectGlobal->mFieldB8 = 0;
    }
    PlayEffectSub local;
    fn_800C344C(&local, elem->mName, lbl_80886014, &mPoseObj.mVec0C.xy.x, 0, -1);
    if (mode == 0) {
        fn_800CB440(&mSub, &local);
    }
    mFieldF4 = (mode == 0);
    DestroyPlayEffectSub(&local, -1);
}

void PlayEffect::Slot26(int arg) {
    GimmickParam16 param;

    param.mField00 = arg;
    param.mField04 = 0;
    param.mField08 = 0;
    param.mField0C = 0;
    param.mField10 = 0;
    param.mFloat14 = lbl_80886010;
    param.mFloat18 = lbl_80886010;
    param.mFloat1C = lbl_80886010;
    Slot14(&param.mField00);
}

} // namespace gmk
