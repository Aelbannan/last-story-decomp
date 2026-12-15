#include "atn/LensFlare.h"
#include "atn/Task.h"
#include "atn/EffectManager.h"

namespace gmk {
extern atn::Task* gShakeCameraScriptObject;
}

extern "C" atn::PostFxChild* fn_800D5808(atn::PostFxChild*, int);
extern "C" int fn_800897D8(atn::Task*, int);
extern "C" void __destroy_arr(atn::PostFxChild*, atn::PostFxChild* (*)(atn::PostFxChild*, int), int, int);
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
                    fn_800897D8(gmk::gShakeCameraScriptObject, mode);
                }
            }
        }
        __destroy_arr(&mChild20[0], fn_800D5808, 0x30, 6);
        if (&mOwner18 != 0) {
            Event::PoseExtraBase* extra = mOwner18.mExtra;
            if (extra != 0) {
                static_cast<Event::PoseExtraOwner*>(extra)->ReleaseExtra();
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
