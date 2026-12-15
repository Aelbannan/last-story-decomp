#include "atn/EffectManager.h"

extern "C" void fn_8023AE34(atn::EffectManager*, int, int, int);
extern "C" void fn_8023686C(atn::EffectManagerMember4C*, float);
extern "C" void fn_8022C3F0(atn::EffectManagerMember4C*);
extern "C" void fn_800BDB58(atn::EffectManagerDebugGlobal*, atn::EffectManagerField48*, float, int);
extern "C" atn::EffectManagerDebugGlobal* lbl_8087EFB4;
extern "C" float lbl_80883160;
extern "C" float lbl_80883164;
extern "C" float lbl_80883168;

namespace atn {

void EffectManager::LoopExecute() {
    fn_8023AE34(this, 0, 0, -1);
    fn_8023686C(&mField4C, lbl_80883164);
}

extern "C" void fn_80239C14(EffectManager* manager) {
    fn_8023686C(&manager->mField4C, lbl_80883164);
}

extern "C" void fn_80239C20(EffectManager* manager) {
    if (manager->mFieldC0 == 0) {
        manager->mFieldC0 = 1;
        fn_8022C3F0(&manager->mField4C);
        manager->mFieldC0 = 0;
    }
}

void EffectManager::Draw() {
    fn_8022C3F0(&mField4C);
    fn_800BDB58(lbl_8087EFB4, static_cast<EffectManagerField48*>(this), lbl_80883160, 11);
    if ((mFlagsB0 & 1) == 1) {
        fn_800BDB58(lbl_8087EFB4, static_cast<EffectManagerField48*>(this), lbl_80883160, 6);
    }
    if ((mFlagsB0 & 8) == 8) {
        fn_800BDB58(lbl_8087EFB4, static_cast<EffectManagerField48*>(this), lbl_80883168, 4);
    }
}

}  // namespace atn
