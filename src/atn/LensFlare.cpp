#include "atn/LensFlare.h"
#include "atn/Task.h"
#include "atn/EffectManager.h"

namespace gmk {
extern atn::Task* gShakeCameraScriptObject;
}

extern "C" int DeleteParam__Q23atn7MindowsFPQ23atn13MindowsCommon(atn::Task*, int);
#define ATN_JOIN(a, b) a##b
extern "C" void ATN_JOIN(__dt, __Q23atn17FadeCaptureMemberFv)(atn::FadeCaptureMember*, int);
extern "C" void __destroy_arr(atn::FadeCaptureMember*, void (*)(atn::FadeCaptureMember*, int), int, int);
extern "C" int fn_800D59B8(atn::PostFxChild*);
extern "C" void fn_800BDB58(atn::EffectManagerDebugGlobal*, atn::LensFlare*, float, int);
extern "C" atn::EffectManagerDebugGlobal* lbl_8087EFB4;
extern "C" float lbl_80880AD0;

namespace atn {

LensFlare* LensFlare::Destroy(int flag) {
    if (this != 0) {
        if (&mField140 != 0) {
            int mode = mField140;
            if (mode != 0) {
                if (gmk::gShakeCameraScriptObject != 0) {
                    DeleteParam__Q23atn7MindowsFPQ23atn13MindowsCommon(gmk::gShakeCameraScriptObject, mode);
                }
            }
        }
        __destroy_arr(&mChild20[0], ATN_JOIN(__dt, __Q23atn17FadeCaptureMemberFv), 0x30, 6);
        if (&mOwner18 != 0) {
            Event::PoseExtraBase* extra = mOwner18.mExtra;
            if (extra != 0) {
                if (extra != 0) {
                    static_cast<Event::PoseExtraOwner&>(*extra).ReleaseExtra();
                }
            }
            mOwner18.mExtra = 0;
            mOwner18.mField0 = 0;
        }
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

int LensFlare::CheckChildren() {
    int result = 0;
    for (int i = 0; i < 6; i++) {
        result |= fn_800D59B8(&mChild20[i]);
    }
    return result;
}

void LensFlare::DebugDraw() {
    fn_800BDB58(lbl_8087EFB4, this, lbl_80880AD0, 12);
}

int LensFlare::GetTreeType() {
    return 1;
}

void LensFlare::Update() {}

}  // namespace atn
