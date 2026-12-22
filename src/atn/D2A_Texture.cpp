#include "atn/D2A_Texture.h"

extern "C" void fn_800D58A4(atn::D2ATextureMaterial* material);
extern "C" int fn_800D59B8(atn::D2ATextureMaterial* material);
extern "C" void fn_801FE99C(atn::D2ADataList* list, atn::D2ATexturePart* part);
extern "C" float fn_800A6BD4(atn::D2ACurve* curve, float value);

extern "C" void fn_801EC784(atn::D2A_Common* common);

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
    if (mData == 0) {
        return;
    }
    mData->mVec28.push_back(&mPart12C);
    mData->mVec28.push_back(&mPart160);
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
