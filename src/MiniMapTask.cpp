#include "MiniMapTask.h"

struct MiniMapTaskFlags {
    unsigned int mUnk00;
    unsigned int mFlags;  // +0x04
};

extern "C" void fn_804AA490(MiniMapTask*);

extern "C" void fn_804A893C(MiniMapTaskFlags* flags, unsigned int value) {
    flags->mFlags |= value;
}

MiniMapTask::~MiniMapTask() {}

bool MiniMapTask::Query() {
    bool loading = false;
    if (mUnk50.IsLoading() || mUnk58.IsLoading() || mUnk88.IsLoading() || mUnkB8.IsLoading() || mUnkE8.IsLoading() ||
        mUnk118.IsLoading() || mUnk148.IsLoading() || mUnk178.IsLoading() || mUnk1A8.IsLoading() || mUnk1D8.IsLoading() ||
        !IsChildTaskAllQueried() || mModel.IsLoading()) {
        loading = true;
    }
    if (!loading) {
        mLayout->SetTaskPause(0);
        mLayout->SetLoop(1);
        mLayout->FreezeTask();
        fn_804AA490(this);
        return true;
    }
    return false;
}
