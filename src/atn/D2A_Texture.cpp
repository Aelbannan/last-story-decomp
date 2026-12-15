#include "atn/D2A_Texture.h"

extern unsigned char lbl_8087DB04;
extern unsigned char lbl_8087DB00;

extern "C" void fn_800D58A4(atn::D2ATextureMaterial* material);
extern "C" int fn_800D59B8(atn::D2ATextureMaterial* material);
extern "C" void fn_801FE99C(atn::D2ADataList* list, atn::D2ATexturePart* part);
extern "C" float fn_800A6BD4(atn::D2ACurve* curve, float value);

extern "C" void fn_801EC784(atn::D2A_Common* common);
extern "C" atn::D2APartNode** fn_800846FC(unsigned int size, int zero1, unsigned char* file1,
                                         unsigned char* file2, int zero2);

namespace atn {

D2A_Texture::~D2A_Texture() {
    fn_800D58A4(&mMaterial194);
    fn_800D58A4(&mMaterial1C4);
    if (mData != 0) {
        fn_801FE99C(&mData->mList10, &mPart12C);
        fn_801FE99C(&mData->mList10, &mPart160);
    }
}

void D2A_Texture::Slot1() {
    fn_801EC784(this);
    D2ACommonData* data = mData;
    if (data == 0) {
        return;
    }
    if (data->mVec28.mPtr == 0 || data->mVec28.mCapacity == 0) {
        if (data->mVec28.mCapacity <= 8) {
            D2APartNode** newPtr = fn_800846FC(0x20, 0, &lbl_8087DB04, &lbl_8087DB00, 0);
            if (data->mVec28.mPtr != 0) {
                unsigned int copyCount = data->mVec28.mCount < 8 ? data->mVec28.mCount : 8;
                for (unsigned int i = 0; i < copyCount; ++i) {
                    newPtr[i] = data->mVec28.mPtr[i];
                }
                ((Event::PoseExtraOwner*)data->mVec28.mPtr)->ReleaseExtra();
            }
            data->mVec28.mPtr = newPtr;
            data->mVec28.mCapacity = 8;
        }
    } else {
        if (data->mVec28.mCount >= data->mVec28.mCapacity) {
            if (data->mVec28.mCapacity <= data->mVec28.mCount * 2) {
                unsigned int newCapacity = data->mVec28.mCount * 2;
                D2APartNode** newPtr =
                    fn_800846FC(newCapacity * 4, 0, &lbl_8087DB04, &lbl_8087DB00, 0);
                if (data->mVec28.mPtr != 0) {
                    unsigned int copyCount =
                        newCapacity > data->mVec28.mCount ? data->mVec28.mCount : newCapacity;
                    for (unsigned int i = 0; i < copyCount; ++i) {
                        newPtr[i] = data->mVec28.mPtr[i];
                    }
                    ((Event::PoseExtraOwner*)data->mVec28.mPtr)->ReleaseExtra();
                }
                data->mVec28.mPtr = newPtr;
                data->mVec28.mCapacity = newCapacity;
            }
        }
    }
    data->mVec28.mPtr[data->mVec28.mCount] = &mPart12C;
    data->mVec28.mCount++;

    D2ACommonData* data2 = mData;
    if (data2->mVec28.mPtr == 0 || data2->mVec28.mCapacity == 0) {
        if (data2->mVec28.mCapacity <= 8) {
            D2APartNode** newPtr = fn_800846FC(0x20, 0, &lbl_8087DB04, &lbl_8087DB00, 0);
            if (data2->mVec28.mPtr != 0) {
                unsigned int copyCount = data2->mVec28.mCount < 8 ? data2->mVec28.mCount : 8;
                for (unsigned int i = 0; i < copyCount; ++i) {
                    newPtr[i] = data2->mVec28.mPtr[i];
                }
                ((Event::PoseExtraOwner*)data2->mVec28.mPtr)->ReleaseExtra();
            }
            data2->mVec28.mPtr = newPtr;
            data2->mVec28.mCapacity = 8;
        }
    } else {
        if (data2->mVec28.mCount >= data2->mVec28.mCapacity) {
            if (data2->mVec28.mCapacity <= data2->mVec28.mCount * 2) {
                unsigned int newCapacity = data2->mVec28.mCount * 2;
                D2APartNode** newPtr =
                    fn_800846FC(newCapacity * 4, 0, &lbl_8087DB04, &lbl_8087DB00, 0);
                if (data2->mVec28.mPtr != 0) {
                    unsigned int copyCount =
                        newCapacity > data2->mVec28.mCount ? data2->mVec28.mCount : newCapacity;
                    for (unsigned int i = 0; i < copyCount; ++i) {
                        newPtr[i] = data2->mVec28.mPtr[i];
                    }
                    ((Event::PoseExtraOwner*)data2->mVec28.mPtr)->ReleaseExtra();
                }
                data2->mVec28.mPtr = newPtr;
                data2->mVec28.mCapacity = newCapacity;
            }
        }
    }
    data2->mVec28.mPtr[data2->mVec28.mCount] = &mPart160;
    data2->mVec28.mCount++;
}

void D2A_Texture::Slot2() {
}

void D2A_Texture::Slot3() {
}

void D2A_Texture::Draw() {
}

void D2A_Texture::GetRect(D2ARect* rect, D2AColor* color) {
    rect->mField00 = mPart12C.mField24;
    rect->mField04 = mPart12C.mField28;
    rect->mField08 = mPart12C.mField2C;
    rect->mField0C = mPart12C.mField30;
    color->mField00 = mPart160.mField24;
    color->mField04 = mPart160.mField28;
    color->mField08 = mPart160.mField2C;
    color->mField0C = mPart160.mField30;
    if (mCurves[0] != 0) rect->mField00 = fn_800A6BD4(mCurves[0], rect->mField00);
    if (mCurves[1] != 0) rect->mField04 = fn_800A6BD4(mCurves[1], rect->mField04);
    if (mCurves[2] != 0) rect->mField08 = fn_800A6BD4(mCurves[2], rect->mField08);
    if (mCurves[3] != 0) rect->mField0C = fn_800A6BD4(mCurves[3], rect->mField0C);
    if (mCurves[4] != 0) color->mField00 = fn_800A6BD4(mCurves[4], color->mField00);
    if (mCurves[5] != 0) color->mField04 = fn_800A6BD4(mCurves[5], color->mField04);
    if (mCurves[6] != 0) color->mField08 = fn_800A6BD4(mCurves[6], color->mField08);
    if (mCurves[7] != 0) color->mField0C = fn_800A6BD4(mCurves[7], color->mField0C);
}

int D2A_Texture::Slot5() {
    if (fn_800D59B8(&mMaterial194) != 0) {
        return 1;
    }
    if ((mField10 & 8) == 8) {
        if (fn_800D59B8(&mMaterial1C4) != 0) {
            return 1;
        }
    }
    return 0;
}

void D2A_Texture::Slot6() {
    Noop();
}

} // namespace atn
