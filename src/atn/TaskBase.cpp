#include "atn/TaskBase.h"

namespace atn {

// 0x807C75D0, the mark of every living task
static unsigned long long sTaskTag = *(const unsigned long long*)"XTASKTAG";

TaskInfo gTaskInfo;

TaskBase::TaskBase(int a) {
    unsigned long long id = ++gTaskInfo.mLastId;
    mKey = sTaskTag;
    mId = id;
}

TaskBase::~TaskBase() {
    mId = 0;
    mKey = 0;
}

int TaskBase::fn_800D56C4(const TaskBase* task) {
    if (task != 0 && task->mKey == sTaskTag && task->mId != 0) {
        return 1;
    }
    return 0;
}

}  // namespace atn
