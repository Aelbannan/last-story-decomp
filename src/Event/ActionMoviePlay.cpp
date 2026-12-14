#include "Event/ActionMoviePlay.h"

extern "C" Event::MoviePlayRoot* fn_805381CC(Event::MoviePlayParam* param);
extern "C" void fn_8048E9E0(Event::MoviePlayGlobal540* global);
extern Event::MoviePlayGlobal540* lbl_8087F540;
extern float lbl_80887EB8;

namespace Event {
static MoviePlayEntry* GetEntry(MoviePlayParam* param, int index) {
    return param->mCount > index ? &param->mEntries[index] : 0;
}

int ActionMoviePlay::vfunc0(MoviePlayParam* param, int mode) {
    (void)mode;
    MoviePlayRoot* root = fn_805381CC(param);
    int entry0 = GetEntry(param, 0)->mValue;
    MoviePlayItem* found;
    for (int i = 0; i < root->mItemCount; i++) {
        found = &root->mItems[i];
        if (found->mId == entry0) {
            break;
        }
        found = 0;
    }
    MoviePlayGlobal540* global = lbl_8087F540;
    if ((global->mByte2404 & 0x80) == 0) {
        bool less = global->mFloatValue < lbl_80887EB8;
        if (less) {
            return 3;
        }
        fn_8048E9E0(global);
        return 0;
    }
    if (found != 0) {
        MoviePlayObject* object = found->mSub->mObject;
        if (object != 0 && object->mState == 2) {
            vfunc1(param, 3);
        }
    }
    return 0;
}

int ActionMoviePlay::vfunc1(MoviePlayParam* param, int mode) {
    (void)param;
    (void)mode;
    return 0;
}
}  // namespace Event
