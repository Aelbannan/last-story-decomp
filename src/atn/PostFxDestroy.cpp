#include "atn/PostFxBloom.h"
#include "atn/PostFxColorMatrix.h"
#include "atn/PostFxDamage.h"
#include "atn/PostFxDof.h"
#include "atn/PostFxGamma.h"
#include "atn/PostFxGodRay.h"
#include "atn/PostFxMotionBlur.h"
#include "atn/PostFxRain.h"

#define ATN_JOIN(a, b) a##b
extern "C" void ATN_JOIN(__dt, __Q23atn17FadeCaptureMemberFv)(atn::FadeCaptureMember*, int);
extern "C" void __destroy_arr(atn::FadeCaptureMember*, void (*)(atn::FadeCaptureMember*, int), int, int);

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
        mChild38.~FadeCaptureMember();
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
        mChildB8.~FadeCaptureMember();
        mChild88.~FadeCaptureMember();
        if (&mOwner80 != 0) {
            Event::PoseExtraBase* extra = mOwner80.mExtra;
            if (extra != 0) {
                if (extra != 0) {
                    static_cast<Event::PoseExtraOwner&>(*extra).ReleaseExtra();
                }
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
        mChild320.~FadeCaptureMember();
        mChild2F0.~FadeCaptureMember();
        __destroy_arr(&mChild170[0], ATN_JOIN(__dt, __Q23atn17FadeCaptureMemberFv), 0x30, 8);
        mChild138.~FadeCaptureMember();
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

}  // namespace atn
