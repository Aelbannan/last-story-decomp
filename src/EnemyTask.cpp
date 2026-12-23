#include "EnemyTask.h"

#include "EnemyManager.h"

EnemyTask::~EnemyTask() {
    if (EnemyManager::instance_ != 0) {
        EnemyManager::instance_->RemoveChara(this);
    }
}

void EnemyTask::LinkTail(EnemyTask* task) {
    EnemyTask* last = this;
    while (last->mNext != 0) {
        last = last->mNext;
    }
    last->mNext = task;
}

void EnemyTask::Unlink(EnemyTask* task) {
    EnemyTask* prev = 0;
    EnemyTask* current = this;
    while (current != task) {
        prev = current;
        current = current->mNext;
    }
    if (current == task && prev != 0) {
        prev->mNext = current->mNext;
    }
}

EnemyTask* EnemyTask::GetPrev() {
    if (EnemyManager::instance_ != 0) {
        EnemyTask* task = EnemyManager::instance_->GetHead();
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
