#include "atn/TaskBase.h"

extern "C" {
struct TaskBaseClock {
    unsigned int mPad[2];
    unsigned long long mTime;
};

extern TaskBaseClock lbl_807C75D8;
extern unsigned int lbl_807C75D0[2];
extern char lbl_807796F0[];
}

namespace atn {

TaskBase::TaskBase() {
    ((char**)this)[0] = lbl_807796F0;
    unsigned long long time = lbl_807C75D8.mTime + 1;
    lbl_807C75D8.mTime = time;
    unsigned int key0 = lbl_807C75D0[0];
    unsigned int key1 = lbl_807C75D0[1];
    mBaseUnk10 = static_cast<unsigned int>(time >> 32);
    mBaseUnk14 = static_cast<unsigned int>(time);
    mBaseUnk0C = key1;
    mBaseUnk08 = key0;
}

TaskBase::~TaskBase() {
    mBaseUnk14 = 0;
    mBaseUnk10 = 0;
    mBaseUnk0C = 0;
    mBaseUnk08 = 0;
}

}  // namespace atn
