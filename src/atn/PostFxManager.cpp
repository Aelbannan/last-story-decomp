#include "atn/PostFxManager.h"

extern "C" void fn_800AEF68(atn::PostFxGodRay* godRay);
extern "C" void fn_800AA8DC(atn::PostFxManagerGroup* group);
extern "C" void fn_800AD340(atn::PostFxGamma* gamma);
extern "C" void fn_800B1598(atn::PostFxRain* rain);
extern "C" void fn_800A9558(atn::PostFxManager* manager);

namespace atn {

bool PostFxManager::Query() {
    return IsChildTaskAllQueried();
}

void PostFxManager::LoopExecute() {}

void PostFxManager::Draw() {
    fn_800AEF68(&mGodRay);
    fn_800AA8DC(&mGroup1C8);
    fn_800AD340(&mGamma);
    fn_800B1598(&mRain);
    fn_800A9558(this);
}

}  // namespace atn
