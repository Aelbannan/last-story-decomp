#include "chr/ControlShoot.h"

#include "chr/ControlExtern.h"

namespace chr {

int ControlShoot::VFunc01() {
    atn::Model& model = mOwner->mModel;
    int motionNo = model.mMotionSets[0].mMotionNo;
    if (motionNo == 0x17D || motionNo == 0x17E) {
        mOwner->ControlActionSub(0.0f, mOwner->mRotation, 1.0f, 0);
    }
    int finished = model.GetMotionFrame(0) >= fn_80097D7C(&model, 0);
    if (mOwner->mCharaId == 700022 && mOwner->mUnk12A7_40 != 0) {
        finished = model.GetMotionFrame(0) >= 60.0f;
    }
    if (finished) {
        fn_80097C08(&model, 0, mUnk24, 0.0f, 0, 0, 0.1f, 1);
        if (mOwner->mUnk12A7_40 != 0) {
            switch (mOwner->mCharaId) {
            case 700022:
                model.SetMotionFrame(0, 50.0f);
                model.SetMotionSpeed(0, 0.0f);
                break;
            case 700023:
                model.SetMotionFrame(0, 34.0f);
                model.SetMotionSpeed(0, 0.0f);
                break;
            }
        }
        return 1;
    }
    return 0;
}

}  // namespace chr
