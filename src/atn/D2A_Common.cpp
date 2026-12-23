#include "atn/D2A_Common.h"
#include "atn/ParseFormula.h"

extern "C" void fn_801FE91C(atn::D2ADataList* list, atn::D2APartNode* part);
extern "C" void fn_801FEA1C(atn::D2ADataList* list, atn::D2APartNode* part);
extern "C" void fn_801FE89C(atn::D2ADataList* list, atn::D2APartNode* part);
extern "C" void fn_801FEB1C(atn::D2ADataList* list, atn::D2APartNode* part);

namespace atn {

D2A_Common::~D2A_Common() {
    if (mData != 0) {
        fn_801FE91C(&mData->mList10, &mPart1C);
        fn_801FEA1C(&mData->mList10, &mPart5C);
        fn_801FE89C(&mData->mList10, &mPart90);
        fn_801FEB1C(&mData->mList10, &mPartA0);
        fn_801FEA1C(&mData->mList10, &mPartB8);
        fn_801FE89C(&mData->mList10, &mPartEC);
    }
}

void D2A_Common::SetParent(D2A_Common* parent) {
    mParent = parent;
    if (mParent != 0) {
        mField0C = mParent->mField0A;
    }
}

int D2A_Common::CheckRange() const {
    if (mData != 0) {
        float value = mData->mField5C;
        if (mField14 <= value && value <= mField18) {
            return 1;
        }
    }
    return 0;
}

void D2A_Common::Noop() {
}

extern "C" void PSMTXRotRad(float* mtx, int axis, float rad);
extern "C" void PSMTXMultVec(float* mtx, float* src, float* dst);

void D2A_Common::fn_801ED928(D2ARect* rect, Color* color, D2AParam* param, D2AOutTransform* outTransform) {
    D2ARect parentRect;
    Color parentColor;
    D2AParam parentParam;
    D2AOutTransform parentTransform;

    rect->mField00 = mRect48.mField00;
    rect->mField04 = mRect48.mField04;
    rect->mField08 = mRect48.mField08;
    rect->mField0C = mRect48.mField0C;
    rect->mField10 = mRect48.mField10;

    color->a = mColor80.mAlpha;
    color->r = mColor80.mRed;
    color->g = mColor80.mGreen;
    color->b = mColor80.mBlue;

    param->mField00 = mField9C;
    param->mField04 = mFieldAC;

    outTransform->mField14 = mFieldDC;
    outTransform->mField08 = mFieldE0;
    outTransform->mField0C = mFieldE4;
    outTransform->mField10 = mFieldE8;
    outTransform->mField00 = mFieldF8;
    outTransform->mField04 = mFieldF8;

    if (mParent != 0) {
        mParent->fn_801ED928(&parentRect, &parentColor, &parentParam, &parentTransform);

        rect->mField00 = rect->mField00 * parentRect.mField08;
        rect->mField04 = rect->mField04 * parentRect.mField0C;
        rect->mField08 = rect->mField08 * parentRect.mField08;
        rect->mField0C = rect->mField0C * parentRect.mField0C;
        color->a = color->a * parentColor.a;

        float angle = 0.01745329238474369f * parentParam.mField00;
        float mtx[3][4];
        float vec[3];
        vec[0] = rect->mField00;
        vec[1] = rect->mField04;
        vec[2] = 0.0f;
        PSMTXRotRad(mtx[0], 0x7A, angle);
        PSMTXMultVec(mtx[0], vec, vec);
        rect->mField00 = vec[0];
        rect->mField04 = vec[1];
        rect->mField00 = rect->mField00 + parentRect.mField00;
        rect->mField04 = rect->mField04 + parentRect.mField04;
    }

    if (mFormulas[0] != 0) rect->mField00 = ParseFormula::Calculate(mFormulas[0], rect->mField00);
    if (mFormulas[1] != 0) rect->mField04 = ParseFormula::Calculate(mFormulas[1], rect->mField04);
    if (mFormulas[2] != 0) rect->mField08 = ParseFormula::Calculate(mFormulas[2], rect->mField08);
    if (mFormulas[3] != 0) rect->mField0C = ParseFormula::Calculate(mFormulas[3], rect->mField0C);
    if (mFormulas[4] != 0) rect->mField10 = ParseFormula::Calculate(mFormulas[4], rect->mField10);
    if (mFormulas[5] != 0) {
        color->a = ParseFormula::Calculate(mFormulas[5], color->a) / 255.0f;
    } else {
        color->a = color->a / 255.0f;
    }
    if (mFormulas[6] != 0) {
        color->r = ParseFormula::Calculate(mFormulas[6], color->r) / 255.0f;
    } else {
        color->r = color->r / 255.0f;
    }
    if (mFormulas[7] != 0) {
        color->g = ParseFormula::Calculate(mFormulas[7], color->g) / 255.0f;
    } else {
        color->g = color->g / 255.0f;
    }
    if (mFormulas[8] != 0) {
        color->b = ParseFormula::Calculate(mFormulas[8], color->b) / 255.0f;
    } else {
        color->b = color->b / 255.0f;
    }
    if (mFormulas[9] != 0) param->mField00 = ParseFormula::Calculate(mFormulas[9], param->mField00);
    if (mParent != 0) rect->mField10 = rect->mField10 + parentRect.mField10;
}

void D2A_Common::Slot1() {
}

void D2A_Common::Slot2() {
}

void D2A_Common::Slot3() {
}

void D2A_Common::Draw() {
}

int D2A_Common::Slot5() {
    return 0;
}

void D2A_Common::Slot6() {
}

} // namespace atn
