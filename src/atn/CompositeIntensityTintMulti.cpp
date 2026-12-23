#include "atn/CompositeIntensityTintMulti.h"

extern "C" {
void fn_800D8458(atn::CompositeIntensityTintMulti::Result* result);
}

namespace atn {

CompositeIntensityTintMulti::~CompositeIntensityTintMulti() {
    if (mResult != 0) {
        fn_800D8458(mResult);
        mResult = 0;
    }
}

int CompositeIntensityTintMulti::IsLoading() {
    if (mComposited == 0) {
        int loading = mTexture.IsLoading();
        for (int i = 0; i < mMaskNum; i++) {
            loading |= mMasks[i].IsLoading();
        }
        return loading;
    }
    return 0;
}

Color* CompositeIntensityTintMulti::GetColor(int index) {
    return &mColors[index];
}

}  // namespace atn
