#include "atn/LH_MotionSet.h"
#include "atn/LoadMotionSet.h"
#include "atn/Loader.h"
#include "atn/Model.h"

namespace atn {

void LH_MotionSet::VFunc01(const char* name) {
    LoadMotionSet* core;
    Release();
    core = Loader::sInstance->Request<LoadMotionSet>(name, 1);
    mCore = core;
    core->mLoadParam = mLoadParam;
}

void LH_MotionSet::fn_80477694(const char* name) {
    Release();
    LoadMotionSet* core = Loader::sInstance->Request<LoadMotionSet>(name, 0);
    mCore = core;
    core->mLoadParam = mLoadParam;
    ((LoadMotionSet*)mCore)->mUnk70 = 1;
}

void LH_MotionSet::LoadMotion(Model& model) {
    LoadMotionSet* core = (LoadMotionSet*)mCore;
    if (core != 0) {
        for (unsigned int i = 0; i < core->mEntries.size(); i++) {
            model.fn_80097A9C(core->mEntries[i].mMotionNo, core->mEntries[i].mMotion);
        }
    }
}

} // namespace atn
