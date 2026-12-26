#include "atn/LH_MotionSet.h"

#include "atn/LoadMotionSet.h"
#include "atn/Loader.h"
#include "atn/Model.h"

extern "C" void fn_80476ED4(atn::LoadMotionSet* core);

namespace atn {

LoadMotionSet::~LoadMotionSet() {}

void LoadMotionSet::VFunc01() {
    if (mState == 2) {
        if (mFlag68 != 0) {
            if (mRefCount == 0) {
                SetState(5);
            } else {
                bool ok = true;
                for (unsigned int i = 0; i < mEntries.size(); i++) {
                    if (mEntries[i].mMotion.IsLoading() != 0) {
                        ok = false;
                    }
                }
                if (ok) {
                    fn_80470528(&mRefHolder);
                    SetState(3);
                }
            }
        } else {
            fn_80476ED4(this);
            mFlag68 = 1;
        }
    }
}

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
            model.CopyMotion(core->mEntries[i].mMotionNo, core->mEntries[i].mMotion);
        }
    }
}

} // namespace atn
