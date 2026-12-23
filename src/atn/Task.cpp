#include "atn/Task.h"

namespace atn {

// 0x8087EFF0, set by DeleteTask() so that fn_800D2D7C() searches the tree for tasks to delete.
static int sDeleteRequested;

// The result is not used in this build; probably what is left of an assertion.
static inline Task* CheckTask(Task* task) {
    if (task != 0) {
        TaskBase::fn_800D56C4(task);
    }
    return task;
}

static inline Task* GetNext(Task* task) {
    if (task != 0) {
        task = task->GetNextSibling();
    }
    return task;
}

Task::Task(Task* parent) : TaskBase(0) {
    fn_800D1D94(parent);
}

void Task::fn_800D1D94(Task* parent) {
    mFirstChild = 0;
    mNextSibling = 0;
    mFlags = 0;
    if (parent != 0) {
        CheckTask(parent)->AddChild(this);
        mRoot = parent->mRoot;
        if (mRoot != parent) {
            parent->mChildCount++;
        }
    } else {
        mRoot = this;
        mParent = 0;
        mFlags |= 0x52;
    }
    mChildCount = 0;
    mDeleteCallBackTask = 0;
    mDeleteCallBackId = 0;
    mUnk40 = 0;
    mRoot->mChildCount++;
    gTaskInfo.mCount++;
    mUnk44 = 0;
}

Task::~Task() {
    fn_800D37B8();
    if (mParent != 0) {
        mParent->RemoveChild(this);
    }
    gTaskInfo.mCount--;
    mRoot->mChildCount--;
    if (mParent != 0 && mRoot != mParent) {
        mRoot->mChildCount--;
    }
    mFlags = 0;
}

void Task::DeleteTask() {
    CheckTask(this);
    if (!IsDeleteRequestedTask()) {
        mUnk40 = 1;
        sDeleteRequested = 1;
        mFlags |= 0xDEAD0000;
    }
}

void Task::fn_800D2398() {
    mFlags |= 0x40;
    if (mDeleteCallBackTask != 0 && fn_800D56C4(mDeleteCallBackTask) && mDeleteCallBackId == mDeleteCallBackTask->mId) {
        mDeleteCallBackTask->DeleteCallBack(this);
        mDeleteCallBackTask = 0;
        mDeleteCallBackId = 0;
    }
    if (mUnk44 == 0) {
        delete this;
    } else {
        mUnk44(this);
    }
}

void Task::SetTaskPause(int pause) {
    if (pause != 0) {
        mFlags |= 1;
    } else {
        mFlags &= ~1u;
    }
}

void Task::fn_800D2494() {
    CheckTask(this);
    if (mParent != 0 && (mFlags & 0x10) == 0) {
        return;
    }
    if (IsDeleteRequestedTask()) {
        return;
    }
    if (!IsDeletedTask()) {
        fn_800D2868();
    } else {
        fn_800D26A4();
    }
}

void Task::fn_800D26A4() {
    Task* task = GetFirstChild();
    if (task != 0) {
        do {
            unsigned int flags = task->GetFlags();
            if ((flags & 0xDEAD0000) == 0xDEAD0000 || (flags & 4)) {
                continue;
            }
            if (!(flags & 2)) {
                if (task->Query()) {
                    task->mFlags |= 2;
                }
                flags = task->GetFlags();
            }
            if (!(flags & 0xDEAD0004)) {
                task->fn_800D26A4();
            }
        } while ((task = GetNext(task)) != 0);
    }
}

bool Task::Query() {
    return true;
}

void Task::fn_800D2868() {
    Task* task = GetFirstChild();
    if (task != 0) {
        do {
            unsigned int flags = task->GetFlags();
            if ((flags & 0xDEAD0000) == 0xDEAD0000 || (flags & 4)) {
                continue;
            }
            if (!(flags & 2)) {
                if (task->Query()) {
                    task->mFlags |= 2;
                }
                flags = task->GetFlags();
            }
            if ((flags & 0xDEAD0007) == 2) {
                task->LoopExecute();
                task->mFlags |= 0x20;
            }
            if (!(task->mFlags & 0xDEAD0004)) {
                if (!task->IsDeletedTask()) {
                    task->fn_800D2868();
                } else {
                    task->fn_800D26A4();
                }
            }
        } while ((task = GetNext(task)) != 0);
    }
}

void Task::fn_800D2AD8() {
    CheckTask(this);
    if (mParent != 0 && (mFlags & 0x10) == 0) {
        return;
    }
    if (IsDeleteRequestedTask() || IsFreezeTask()) {
        return;
    }
    fn_800D2C50();
}

void Task::fn_800D2C50() {
    Task* task = GetFirstChild();
    if (task != 0) {
        do {
            if (!(task->mFlags & 0xDEAD0004)) {
                if ((task->mFlags & 0x22) == 0x22) {
                    task->Draw();
                }
                if (!(task->mFlags & 0xDEAD0004)) {
                    task->fn_800D2C50();
                }
            }
            task = task->GetNextSibling();
        } while (task != 0);
    }
}

void Task::fn_800D2D7C() {
    CheckTask(this);
    if (mParent != 0 && (mFlags & 0x10) == 0) {
        return;
    }
    if (sDeleteRequested != 0) {
        fn_800D32B8();
    }
    sDeleteRequested = 0;
}

void Task::fn_800D32B8() {
    Task* task = GetFirstChild();
    if (task != 0) {
        do {
            if (task->IsDeleteRequestedTask()) {
                task->mUnk40--;
                if (task->mUnk40 <= 0) {
                    task->fn_800D37B8();
                    Task* next = task->GetNextSibling();
                    task->fn_800D2398();
                    task = next;
                }
            } else if (task != 0) {
                task->fn_800D32B8();
                task = task->GetNextSibling();
            }
        } while (task != 0);
    }
}

void Task::fn_800D37B8() {
    if (mFirstChild != 0) {
        mFirstChild->fn_800D3B74();
    }
}

void Task::fn_800D3B74() {
    CheckTask(this);
    Task* next = GetNextSibling();
    if (next != 0) {
        next->fn_800D3B74();
    }
    Task* child = GetFirstChild();
    if (child != 0) {
        child->fn_800D3B74();
    }
    fn_800D2398();
}

void Task::fn_800D3F28(Task* task) {
    if (task != 0) {
        CheckTask(task);
        task->mDeleteCallBackTask = this;
        task->mDeleteCallBackId = mId;
    } else if (mDeleteCallBackTask != 0) {
        mDeleteCallBackTask = 0;
        mDeleteCallBackId = 0;
    }
}

bool Task::IsChildTaskAllQueried() {
    Task* child = mFirstChild;
    if (child != 0) {
        return child->fn_800D4280();
    }
    return true;
}

bool Task::fn_800D4280() {
    bool queried = true;
    if (!IsQueriedTask()) {
        return false;
    }
    if (mFirstChild != 0) {
        queried = CheckTask(mFirstChild)->fn_800D4280();
    }
    if (queried && mNextSibling != 0) {
        queried = CheckTask(mNextSibling)->fn_800D4280();
    }
    return queried;
}

void Task::fn_800D4558() {
    if (mFirstChild != 0) {
        mFirstChild->fn_800D498C();
    }
}

void Task::fn_800D498C() {
    if (mFirstChild != 0) {
        CheckTask(mFirstChild)->fn_800D498C();
    }
    if (mNextSibling != 0) {
        CheckTask(mNextSibling)->fn_800D498C();
    }
    FreezeTask();
}

void Task::fn_800D4DB8() {
    if (mFirstChild != 0) {
        mFirstChild->fn_800D51EC();
    }
}

void Task::fn_800D51EC() {
    if (mFirstChild != 0) {
        CheckTask(mFirstChild)->fn_800D51EC();
    }
    if (mNextSibling != 0) {
        CheckTask(mNextSibling)->fn_800D51EC();
    }
    MeltTask();
}

}  // namespace atn
