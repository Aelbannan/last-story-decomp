#include "MiniMapTask.h"

using atn::FadeCaptureMember;

extern "C" float lbl_80887274;
extern "C" int fn_800897D8(atn::Task*, int);
extern "C" void fn_80473E8C(MiniMapTaskField50*, int);
extern "C" void fn_8004B338(MiniMapTaskField640*, int);
extern "C" void fn_800971D4(MiniMapTaskEffect208*, int);
extern "C" int fn_80473F50(MiniMapTaskField50*);
extern "C" int fn_800D59B8(atn::PostFxChild*);
extern "C" int CheckCommonTask__13GimmickCommonFv(MiniMapTask*);
extern "C" int CheckEffectActive__3gmkFPQ23atn4Task(MiniMapTaskEffect208*);
extern "C" void SetTaskPause__Q23atn4TaskFi(MiniMapTaskTarget*, int);
extern "C" void fn_804AA490(MiniMapTask*, MiniMapTaskTarget*);

namespace gmk {
extern atn::Task* gShakeCameraScriptObject;
}

extern "C" void fn_804A893C(MiniMapTaskFlags* flags, unsigned int value) {
    flags->mFlags04 |= value;
}

MiniMapTask* MiniMapTask::Destroy(int flag) {
    if (this != 0) {
        mChild15C4.~FadeCaptureMember();
        if (&mField15BC != 0) {
            int mode = mField15BC;
            if (mode != 0) {
                if (gmk::gShakeCameraScriptObject != 0) {
                    fn_800897D8(gmk::gShakeCameraScriptObject, mode);
                }
            }
        }
        fn_8004B338(&mField640, -1);
        fn_800971D4(&mField208, -1);
        mChild58[8].~FadeCaptureMember();
        mChild58[7].~FadeCaptureMember();
        mChild58[6].~FadeCaptureMember();
        mChild58[5].~FadeCaptureMember();
        mChild58[4].~FadeCaptureMember();
        mChild58[3].~FadeCaptureMember();
        mChild58[2].~FadeCaptureMember();
        mChild58[1].~FadeCaptureMember();
        mChild58[0].~FadeCaptureMember();
        if (&mField50 != 0) {
            fn_80473E8C(&mField50, 0);
        }
        atn::Task::~Task();
        if (flag > 0) {
            ::operator delete(this);
        }
    }
    return this;
}

bool MiniMapTask::Query() {
    int result = 0;
    if (fn_80473F50(&mField50) == 0 && fn_800D59B8(&mChild58[0]) == 0 && fn_800D59B8(&mChild58[1]) == 0 && fn_800D59B8(&mChild58[2]) == 0 && fn_800D59B8(&mChild58[3]) == 0 && fn_800D59B8(&mChild58[4]) == 0 && fn_800D59B8(&mChild58[5]) == 0 && fn_800D59B8(&mChild58[6]) == 0 && fn_800D59B8(&mChild58[7]) == 0 && fn_800D59B8(&mChild58[8]) == 0 && CheckCommonTask__13GimmickCommonFv(this) != 0 && CheckEffectActive__3gmkFPQ23atn4Task(&mField208) == 0) {
    } else {
        result = 1;
    }
    if (result == 0) {
        SetTaskPause__Q23atn4TaskFi(mTask5D8, 0);
        mTask5D8->mFieldFC |= 0x10000000;
        MiniMapTaskTarget* target = mTask5D8;
        target->mFlags38 |= 4;
        fn_804AA490(this, target);
        return 1;
    }
    return 0;
}
