#include "atn/D2A_Common.h"
#include "atn/D2A_Data.h"
#include "atn/MatrixUtil.h"
#include "atn/ParseFormula.h"

namespace atn {

D2A_Common::~D2A_Common() {
    if (mData != 0) {
        mData->mVars.fn_801FE91C(&mPos);
        mData->mVars.fn_801FEA1C(&mColor);
        mData->mVars.fn_801FE89C(&mRotate);
        mData->mVars.fn_801FEB1C(&mBlend);
        mData->mVars.fn_801FEA1C(&mShadowColor);
        mData->mVars.fn_801FE89C(&mShadowLength);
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
        float value = mData->mFrame;
        if (mField14 <= value && value <= mField18) {
            return 1;
        }
    }
    return 0;
}

void D2A_Common::Noop() {
}

void D2A_Common::fn_801ED928(D2ARect* rect, Color* color, D2AParam* param, D2AOutTransform* outTransform) {
    D2ARect parentRect;
    Color parentColor;
    D2AParam parentParam;
    D2AOutTransform parentTransform;

    rect->mField00 = mPos.mValues[0];
    rect->mField04 = mPos.mValues[1];
    rect->mField08 = mPos.mValues[2];
    rect->mField0C = mPos.mValues[3];
    rect->mField10 = mPos.mValues[4];

    color->a = mColor.mValues[0];
    color->r = mColor.mValues[1];
    color->g = mColor.mValues[2];
    color->b = mColor.mValues[3];

    param->mField00 = mRotate.mValues[0];
    param->mField04 = mBlend.mValues[0];

    outTransform->mColor.a = mShadowColor.mValues[0];
    outTransform->mColor.r = mShadowColor.mValues[1];
    outTransform->mColor.g = mShadowColor.mValues[2];
    outTransform->mColor.b = mShadowColor.mValues[3];
    outTransform->mField00 = mShadowLength.mValues[0];
    outTransform->mField04 = mShadowLength.mValues[0];

    if (mParent != 0) {
        mParent->fn_801ED928(&parentRect, &parentColor, &parentParam, &parentTransform);

        rect->mField00 = rect->mField00 * parentRect.mField08;
        rect->mField04 = rect->mField04 * parentRect.mField0C;
        rect->mField08 = rect->mField08 * parentRect.mField08;
        rect->mField0C = rect->mField0C * parentRect.mField0C;
        color->a = color->a * parentColor.a;

        Vector3 pos(rect->mField00, rect->mField04, 0.0f);
        Matrix3x4 matrix;
        PSMTXRotRad(matrix.m, 'z', 0.01745329238474369f * parentParam.mField00);
        PSMTXMultVec(matrix.m, (const Vec*)&pos, (Vec*)&pos);
        rect->mField00 = pos.x;
        rect->mField04 = pos.y;
        rect->mField00 = rect->mField00 + parentRect.mField00;
        rect->mField04 = rect->mField04 + parentRect.mField04;
    }

    if (mPosFormulas[0].mCode != 0) rect->mField00 = ParseFormula::Calculate(mPosFormulas[0].mCode, rect->mField00);
    if (mPosFormulas[1].mCode != 0) rect->mField04 = ParseFormula::Calculate(mPosFormulas[1].mCode, rect->mField04);
    if (mPosFormulas[2].mCode != 0) rect->mField08 = ParseFormula::Calculate(mPosFormulas[2].mCode, rect->mField08);
    if (mPosFormulas[3].mCode != 0) rect->mField0C = ParseFormula::Calculate(mPosFormulas[3].mCode, rect->mField0C);
    if (mPosFormulas[4].mCode != 0) rect->mField10 = ParseFormula::Calculate(mPosFormulas[4].mCode, rect->mField10);
    if (mColorFormulas[0].mCode != 0) {
        color->a = ParseFormula::Calculate(mColorFormulas[0].mCode, color->a) / 255.0f;
    } else {
        color->a = color->a / 255.0f;
    }
    if (mColorFormulas[1].mCode != 0) {
        color->r = ParseFormula::Calculate(mColorFormulas[1].mCode, color->r) / 255.0f;
    } else {
        color->r = color->r / 255.0f;
    }
    if (mColorFormulas[2].mCode != 0) {
        color->g = ParseFormula::Calculate(mColorFormulas[2].mCode, color->g) / 255.0f;
    } else {
        color->g = color->g / 255.0f;
    }
    if (mColorFormulas[3].mCode != 0) {
        color->b = ParseFormula::Calculate(mColorFormulas[3].mCode, color->b) / 255.0f;
    } else {
        color->b = color->b / 255.0f;
    }
    if (mRotateFormula.mCode != 0) param->mField00 = ParseFormula::Calculate(mRotateFormula.mCode, param->mField00);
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
