#include "atn/PostFxBloom.h"
#include "atn/PostFxColorMatrix.h"
#include "atn/PostFxDamage.h"
#include "atn/PostFxDof.h"
#include "atn/PostFxGamma.h"
#include "atn/PostFxGodRay.h"
#include "atn/PostFxMotionBlur.h"
#include "atn/PostFxRain.h"

extern "C" atn::PostFxChild* fn_800D5808(atn::PostFxChild*, int);
extern "C" void __destroy_arr(atn::PostFxChild*, atn::PostFxChild* (*)(atn::PostFxChild*, int), int, int);

namespace atn {

PostFxBloom* PostFxBloom::Destroy(int flag) {
    if (this != 0) {
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

PostFxDof* PostFxDof::Destroy(int flag) {
    if (this != 0) {
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

PostFxMotionBlur* PostFxMotionBlur::Destroy(int flag) {
    if (this != 0) {
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

PostFxColorMatrix* PostFxColorMatrix::Destroy(int flag) {
    if (this != 0) {
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

PostFxGodRay* PostFxGodRay::Destroy(int flag) {
    if (this != 0) {
        fn_800D5808(&mChild38, -1);
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

PostFxDamage* PostFxDamage::Destroy(int flag) {
    if (this != 0) {
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

PostFxRain* PostFxRain::Destroy(int flag) {
    if (this != 0) {
        fn_800D5808(&mChildB8, -1);
        fn_800D5808(&mChild88, -1);
        if (&mOwner80 != 0) {
            Event::PoseExtraBase* extra = mOwner80.mExtra;
            if (extra != 0) {
                static_cast<Event::PoseExtraOwner*>(extra)->ReleaseExtra();
            }
            mOwner80.mExtra = 0;
            mOwner80.mField0 = 0;
        }
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

PostFxGamma* PostFxGamma::Destroy(int flag) {
    if (this != 0) {
        fn_800D5808(&mChild320, -1);
        fn_800D5808(&mChild2F0, -1);
        __destroy_arr(&mChild170[0], fn_800D5808, 0x30, 8);
        fn_800D5808(&mChild138, -1);
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

}  // namespace atn
