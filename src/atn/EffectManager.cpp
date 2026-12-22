#include "atn/EffectManager.h"

#include "atn/IRender.h"
#include "atn/RenderManager.h"

extern "C" void fn_8023AE34(atn::EffectManager*, int, int, int);
extern "C" void fn_8023686C(atn::EffectManagerMember4C*, float);
extern "C" void fn_8022C3F0(atn::EffectManagerMember4C*);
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
    atn::RenderManager::instance_->AddRender(this, 11, lbl_80883160);
    if ((mFlagsB0 & 1) == 1) {
        atn::RenderManager::instance_->AddRender(this, 6, lbl_80883160);
    }
    if ((mFlagsB0 & 8) == 8) {
        atn::RenderManager::instance_->AddRender(this, 4, lbl_80883168);
    }
}

}  // namespace atn
