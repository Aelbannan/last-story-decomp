#include "atn/Rain.h"

extern "C" void fn_800B1C44(atn::Rain*, atn::RainRenderArg*);
extern "C" int fn_800502A8(atn::RainQueryArg*, atn::RainSlot3Member*);
extern "C" atn::RainQueryArg* lbl_8087EFB4;
extern "C" float lbl_80880ECC;
extern "C" void fn_800BDB58(atn::RainQueryArg*, atn::Rain*, float, int);

extern "C" void fn_800B23C4() {}

namespace atn {

Rain* Rain::Destroy(int flag) {
    if (this != 0) {
        if (&mOwner08 != 0) {
            Event::PoseExtraBase* extra = mOwner08.mExtra;
            if (extra != 0) {
                if (extra != 0) {
                    static_cast<Event::PoseExtraOwner&>(*extra).ReleaseExtra();
                }
            }
        }
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

void Rain::DebugDraw() {
    fn_800BDB58(lbl_8087EFB4, this, lbl_80880ECC, 8);
}

void Rain::Render(RainRenderArg* arg) {
    if (arg->mField2F8 != 8) {
        return;
    }
    fn_800B1C44(this, arg);
}

int Rain::GetTreeType(int, int, RainQueryArg* arg) {
    return fn_800502A8(arg, &mField30);
}

void Rain::Update() {}

}  // namespace atn
