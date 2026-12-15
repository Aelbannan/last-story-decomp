#include "MiniMapTask.h"

extern "C" atn::PostFxChild* fn_800D5808(atn::PostFxChild*, int);
extern "C" int fn_800897D8(atn::Task*, int);
extern "C" void fn_8004B338(MiniMapTaskField640*, int);
extern "C" void fn_800971D4(MiniMapTaskEffect208*, int);
extern "C" void fn_80473E8C(MiniMapTaskField50*, int);
extern "C" int fn_80473F50(MiniMapTaskField50*);
extern "C" int fn_800D59B8(atn::PostFxChild*);
extern "C" int CheckCommonTask__13GimmickCommonFv(MiniMapTask*);
extern "C" int CheckEffectActive__3gmkFPQ23atn4Task(MiniMapTaskEffect208*);
extern "C" void SetTaskPause__Q23atn4TaskFi(MiniMapTaskTarget*, int);
extern "C" void fn_804AA490(MiniMapTask*, MiniMapTaskTarget*);

namespace gmk {
extern atn::Task* gShakeCameraScriptObject;
}

MiniMapTask* MiniMapTask::Destroy(int flag) {
    if (this != 0) {
        fn_800D5808(&mChild15C4, -1);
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
        fn_800D5808(&mChild58[8], -1);
        fn_800D5808(&mChild58[7], -1);
        fn_800D5808(&mChild58[6], -1);
        fn_800D5808(&mChild58[5], -1);
        fn_800D5808(&mChild58[4], -1);
        fn_800D5808(&mChild58[3], -1);
        fn_800D5808(&mChild58[2], -1);
        fn_800D5808(&mChild58[1], -1);
        fn_800D5808(&mChild58[0], -1);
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
        mTask5D8->mFlags38 |= 4;
        fn_804AA490(this, mTask5D8);
        return 1;
    }
    return 0;
}
