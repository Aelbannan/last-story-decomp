#include "atn/D2A_Common.h"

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

extern "C" float lbl_80882BE0;
extern "C" float lbl_80882BF8;
extern "C" float lbl_80882BF0;
extern "C" float fn_800A6BD4(atn::D2ACurve* curve, float value);
extern "C" void PSMTXRotRad(float* mtx, int axis, float rad);
extern "C" void PSMTXMultVec(float* mtx, float* src, float* dst);

extern "C" void fn_801ED928(atn::D2A_Common* common, atn::D2ARect* rect, atn::D2AColor* color,
                            atn::D2AParam* param, atn::D2AOutTransform* outTransform) {
    D2ARect parentRect;
    D2AColor parentColor;
    D2AParam parentParam;
    D2AOutTransform parentTransform;

    parentRect.mField00 = lbl_80882BE0;
    parentRect.mField04 = lbl_80882BE0;
    parentRect.mField08 = lbl_80882BE0;
    parentRect.mField0C = lbl_80882BE0;
    parentRect.mField10 = lbl_80882BE0;
    parentParam.mField00 = lbl_80882BE0;
    parentParam.mField04 = 0;

    rect->mField00 = common->mRect48.mField00;
    rect->mField04 = common->mRect48.mField04;
    rect->mField08 = common->mRect48.mField08;
    rect->mField0C = common->mRect48.mField0C;
    rect->mField10 = common->mRect48.mField10;

    color->mField0C = common->mColor80.mField00;
    color->mField00 = common->mColor80.mField04;
    color->mField04 = common->mColor80.mField08;
    color->mField08 = common->mColor80.mField0C;

    param->mField00 = common->mField9C;
    param->mField04 = common->mFieldAC;

    outTransform->mField14 = common->mFieldDC;
    outTransform->mField08 = common->mFieldE0;
    outTransform->mField0C = common->mFieldE4;
    outTransform->mField10 = common->mFieldE8;
    outTransform->mField00 = common->mFieldF8;
    outTransform->mField04 = common->mFieldF8;

    if (common->mParent != 0) {
        fn_801ED928(common->mParent, &parentRect, &parentColor, &parentParam, &parentTransform);

        rect->mField00 = rect->mField00 * parentRect.mField08;
        rect->mField04 = rect->mField04 * parentRect.mField0C;
        rect->mField08 = rect->mField08 * parentRect.mField08;
        rect->mField0C = rect->mField0C * parentRect.mField0C;
        color->mField0C = color->mField0C * parentColor.mField0C;

        float angle = lbl_80882BF8 * parentParam.mField00;
        float mtx[3][4];
        float vec[3];
        vec[0] = rect->mField00;
        vec[1] = rect->mField04;
        vec[2] = lbl_80882BE0;
        PSMTXRotRad(mtx[0], 0x7A, angle);
        PSMTXMultVec(mtx[0], vec, vec);
        rect->mField00 = vec[0];
        rect->mField04 = vec[1];
        rect->mField00 = rect->mField00 + parentRect.mField00;
        rect->mField04 = rect->mField04 + parentRect.mField04;
    }

    if (common->mCurves[0] != 0) rect->mField00 = fn_800A6BD4(common->mCurves[0], rect->mField00);
    if (common->mCurves[1] != 0) rect->mField04 = fn_800A6BD4(common->mCurves[1], rect->mField04);
    if (common->mCurves[2] != 0) rect->mField08 = fn_800A6BD4(common->mCurves[2], rect->mField08);
    if (common->mCurves[3] != 0) rect->mField0C = fn_800A6BD4(common->mCurves[3], rect->mField0C);
    if (common->mCurves[4] != 0) rect->mField10 = fn_800A6BD4(common->mCurves[4], rect->mField10);
    if (common->mCurves[5] != 0) {
        color->mField0C = fn_800A6BD4(common->mCurves[5], color->mField0C) / lbl_80882BF0;
    } else {
        color->mField0C = color->mField0C / lbl_80882BF0;
    }
    if (common->mCurves[6] != 0) {
        color->mField00 = fn_800A6BD4(common->mCurves[6], color->mField00) / lbl_80882BF0;
    } else {
        color->mField00 = color->mField00 / lbl_80882BF0;
    }
    if (common->mCurves[7] != 0) {
        color->mField04 = fn_800A6BD4(common->mCurves[7], color->mField04) / lbl_80882BF0;
    } else {
        color->mField04 = color->mField04 / lbl_80882BF0;
    }
    if (common->mCurves[8] != 0) {
        color->mField08 = fn_800A6BD4(common->mCurves[8], color->mField08) / lbl_80882BF0;
    } else {
        color->mField08 = color->mField08 / lbl_80882BF0;
    }
    if (common->mCurves[9] != 0) param->mField00 = fn_800A6BD4(common->mCurves[9], param->mField00);
    if (common->mParent != 0) rect->mField10 = rect->mField10 + parentRect.mField10;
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
