#include "atn/D2A_Common.h"
#include "atn/D2A_Data.h"
#include "atn/MatrixUtil.h"
#include "atn/ParseFormula.h"

#include <stdio.h>

namespace atn {

D2A_Common::D2A_Common(D2A_Data* data, int index)
    : mField04(0), mField0A(index), mField0C(0), mMode0E(0), mField10(0), mCenterX(0.0f), mCenterY(0.0f), mData(data),
      mParent(0) {
    char name[32];
    mField14 = 0.0f;
    mField18 = 60.0f;

    sprintf(name, "pos%04d\0", index);
    mPos.mCrc = crc32(name);
    mPos.mKeys[0].SetKeyValue(0, 10.0f, 1);
    mPos.mKeys[1].SetKeyValue(0, 10.0f, 1);
    mPos.mKeys[2].SetKeyValue(0, 30.0f, 1);
    mPos.mKeys[3].SetKeyValue(0, 30.0f, 1);
    mPos.mKeys[4].SetKeyValue(0, 0.0f, 1);
    mPos.Update(0);

    sprintf(name, "col%04d\0", index);
    mColor.mCrc = crc32(name);
    mColor.mKeys[0].SetKeyValue(0, 255.0f, 1);
    mColor.mKeys[1].SetKeyValue(0, 255.0f, 1);
    mColor.mKeys[2].SetKeyValue(0, 255.0f, 1);
    mColor.mKeys[3].SetKeyValue(0, 255.0f, 1);
    mColor.Update(0);

    sprintf(name, "rot%04d\0", index);
    mRotate.mCrc = crc32(name);
    mRotate.mKeys[0].SetKeyValue(0, 0.0f, 1);
    mRotate.Update(0);

    sprintf(name, "blend%04d\0", index);
    mBlend.mCrc = crc32(name);
    mBlend.mKeys[0].SetKeyValue(0, 0, 1);
    mBlend.Update(0);

    sprintf(name, "sdw_col%04d\0", index);
    mShadowColor.mCrc = crc32(name);
    mShadowColor.mKeys[0].SetKeyValue(0, 255.0f, 1);
    mShadowColor.mKeys[1].SetKeyValue(0, 255.0f, 1);
    mShadowColor.mKeys[2].SetKeyValue(0, 255.0f, 1);
    mShadowColor.mKeys[3].SetKeyValue(0, 255.0f, 1);
    mShadowColor.Update(0);

    sprintf(name, "sdw_ofs%04d\0", index);
    mShadowLength.mCrc = crc32(name);
    mShadowLength.mKeys[0].SetKeyValue(0, 1.0f, 1);
    mShadowLength.Update(0);
}

D2A_Common::~D2A_Common() {
    if (mData != 0) {
        mData->mVars.RemoveVariable(&mPos);
        mData->mVars.RemoveVariable(&mColor);
        mData->mVars.RemoveVariable(&mRotate);
        mData->mVars.RemoveVariable(&mBlend);
        mData->mVars.RemoveVariable(&mShadowColor);
        mData->mVars.RemoveVariable(&mShadowLength);
    }
}

void D2A_Common::AddCommonVariables() {
    if (mData == 0) {
        return;
    }
    mData->mVars.AddVariable(&mPos);
    mData->mVars.AddVariable(&mColor);
    mData->mVars.AddVariable(&mRotate);
    mData->mVars.AddVariable(&mBlend);
    mData->mVars.AddVariable(&mShadowColor);
    mData->mVars.AddVariable(&mShadowLength);
}

void D2A_Common::Slot3() {
}

void D2A_Common::SetParent(D2A_Common* parent) {
    mParent = parent;
    if (mParent != 0) {
        mField0C = mParent->mField0A;
    }
}

void D2A_Common::CalcPlacement(D2ARect* rect, Color* color, D2AParam* param, D2AOutTransform* outTransform) {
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
        mParent->CalcPlacement(&parentRect, &parentColor, &parentParam, &parentTransform);

        rect->mField00 = rect->mField00 * parentRect.mField08;
        rect->mField04 = rect->mField04 * parentRect.mField0C;
        rect->mField08 = rect->mField08 * parentRect.mField08;
        rect->mField0C = rect->mField0C * parentRect.mField0C;
        color->a = color->a * parentColor.a;

        Vector3 pos(rect->mField00, rect->mField04, 0.0f);
        Matrix3x4 matrix = RotMatrix('z', math::DegreeToRadian(parentParam.mField00));
        pos.Transform(matrix);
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

void D2A_Common::Draw() {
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

void D2A_Common::Slot6() {
}

int D2A_Common::IsLoading() {
    return 0;
}

void D2A_Common::Slot2() {
}

void D2A_Common::AddVariables() {
    AddCommonVariables();
}

} // namespace atn
