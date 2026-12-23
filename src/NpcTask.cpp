#include "NpcTask.h"

#include "NpcManager.h"

NpcTask::~NpcTask() {
    if (NpcManager::instance_ != 0) {
        NpcManager::instance_->RemoveChara(this);
    }
}

void NpcTask::LinkTail(NpcTask* task) {
    NpcTask* last = this;
    while (last->mNext != 0) {
        last = last->mNext;
    }
    last->mNext = task;
}

void NpcTask::Unlink(NpcTask* task) {
    NpcTask* prev = 0;
    NpcTask* current = this;
    while (current != task) {
        prev = current;
        current = current->mNext;
    }
    if (current == task && prev != 0) {
        prev->mNext = current->mNext;
    }
}

NpcTask* NpcTask::GetPrev() {
    if (NpcManager::instance_ != 0) {
        NpcTask* task = NpcManager::instance_->GetHead();
        if (task != 0) {
            if (this == task) {
                while (task->mNext != 0) {
                    task = task->mNext;
                }
            } else {
                while (task->mNext != this) {
                    task = task->mNext;
                }
            }
            return task;
        }
    }
    return 0;
}
