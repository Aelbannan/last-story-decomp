#include "atn/TaskBase.h"

extern "C" {
struct TaskBaseClock {
    unsigned int mPad[2];
    unsigned long long mTime;
};

extern TaskBaseClock lbl_807C75D8;
extern unsigned long long lbl_807C75D0;
}

namespace atn {

TaskBase::TaskBase() {
    unsigned long long id = ++lbl_807C75D8.mTime;
    mKey = lbl_807C75D0;
    mId = id;
}

TaskBase::~TaskBase() {
    mId = 0;
    mKey = 0;
}

}  // namespace atn
