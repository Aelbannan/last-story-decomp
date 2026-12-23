#include "atn/D2A_Texture.h"
#include "atn/ParseFormula.h"

extern "C" void fn_801FE99C(atn::D2ADataList* list, atn::D2ATexturePart* part);

namespace atn {

D2A_Texture::~D2A_Texture() {
    mMaterial194.fn_800D58A4();
    mMaterial1C4.fn_800D58A4();
    if (mData != 0) {
        fn_801FE99C(&mData->mList10, &mPart12C);
        fn_801FE99C(&mData->mList10, &mPart160);
    }
}

void D2A_Texture::Slot1() {
    fn_801EC784();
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

void D2A_Texture::GetRect(D2ARect* rect, Vector4* uv) {
    rect->mField00 = mPart12C.mField24;
    rect->mField04 = mPart12C.mField28;
    rect->mField08 = mPart12C.mField2C;
    rect->mField0C = mPart12C.mField30;
    uv->x = mPart160.mField24;
    uv->y = mPart160.mField28;
    uv->z = mPart160.mField2C;
    uv->w = mPart160.mField30;
    if (mFormulas[0] != 0) rect->mField00 = ParseFormula::Calculate(mFormulas[0], rect->mField00);
    if (mFormulas[1] != 0) rect->mField04 = ParseFormula::Calculate(mFormulas[1], rect->mField04);
    if (mFormulas[2] != 0) rect->mField08 = ParseFormula::Calculate(mFormulas[2], rect->mField08);
    if (mFormulas[3] != 0) rect->mField0C = ParseFormula::Calculate(mFormulas[3], rect->mField0C);
    if (mFormulas[4] != 0) uv->x = ParseFormula::Calculate(mFormulas[4], uv->x);
    if (mFormulas[5] != 0) uv->y = ParseFormula::Calculate(mFormulas[5], uv->y);
    if (mFormulas[6] != 0) uv->z = ParseFormula::Calculate(mFormulas[6], uv->z);
    if (mFormulas[7] != 0) uv->w = ParseFormula::Calculate(mFormulas[7], uv->w);
}

int D2A_Texture::Slot5() {
    if (mMaterial194.IsLoading() != 0) {
        return 1;
    }
    if ((mField10 & 8) == 8) {
        if (mMaterial1C4.IsLoading() != 0) {
            return 1;
        }
    }
    return 0;
}

void D2A_Texture::Slot6() {
    Noop();
}

} // namespace atn
