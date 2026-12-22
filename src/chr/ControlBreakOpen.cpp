#include "chr/ControlBreakOpen.h"

#include "GimmickCommon.h"
#include "chr/ControlExtern.h"

namespace chr {

int ControlBreakOpen::VFunc01() {
    atn::Model& model = mOwner->mModel;
    switch (mUnk08) {
    case 0:
        if (model.GetMotionFrame(0) >= fn_80097D7C(&model, 0)) {
            fn_80097C08(&model, 0, 0x238, 0.0f, 1, 0, 0.1f, 1);
            GimmickParam16 param;
            param.mField04 = 0;
            param.mField08 = 0;
            param.mField0C = 0;
            param.mField10 = 0;
            param.mFloat14 = 0.0f;
            param.mFloat18 = 0.0f;
            param.mFloat1C = 0.0f;
            param.mField00 = 2;
            mGimmick->Slot14(&param.mField00);
            mUnk08 = 1;
        }
        break;
    case 1:
        lbl_8087F490->mUnk0738 = 1;
        if (fn_801231D0(gPlayEffectDrawGlobal__3gmk->mUnk48C, 0) != 0) {
            mUnk10--;
            if (mUnk10 <= 0) {
                fn_80097C08(&model, 0, 0x239, 0.0f, 0, 0, 0.1f, 1);
                GimmickParam16 param;
                param.mField04 = 0;
                param.mField08 = 0;
                param.mField0C = 0;
                param.mField10 = 0;
                param.mFloat14 = 0.0f;
                param.mFloat18 = 0.0f;
                param.mFloat1C = 0.0f;
                param.mField00 = 3;
                mGimmick->Slot14(&param.mField00);
                mUnk08 = 2;
            }
        }
        break;
    case 2:
        if (model.GetMotionFrame(0) >= fn_80097D7C(&model, 0)) {
            return 1;
        }
        break;
    }
    return 0;
}

void ControlBreakOpen::VFunc05() {
    if (mUnk08 < 2) {
        GimmickParam16 param;
        param.mField04 = 0;
        param.mField08 = 0;
        param.mField0C = 0;
        param.mField10 = 0;
        param.mFloat14 = 0.0f;
        param.mFloat18 = 0.0f;
        param.mFloat1C = 0.0f;
        param.mField00 = 1;
        mGimmick->Slot14(&param.mField00);
    }
}

}  // namespace chr
