#include "PlayerTask.h"

#include "PlayerManager.h"

PlayerTask::~PlayerTask() {
    if (PlayerManager::instance_ != 0) {
        PlayerManager::instance_->RemoveChara(this);
    }
}

void PlayerTask::LinkTail(PlayerTask* task) {
    PlayerTask* last = this;
    while (last->mNext != 0) {
        last = last->mNext;
    }
    last->mNext = task;
}

void PlayerTask::Unlink(PlayerTask* task) {
    PlayerTask* prev = 0;
    PlayerTask* current = this;
    while (current != task) {
        prev = current;
        current = current->mNext;
    }
    if (current == task && prev != 0) {
        prev->mNext = current->mNext;
    }
}

PlayerTask* PlayerTask::GetPrev() {
    if (PlayerManager::instance_ != 0) {
        PlayerTask* task = PlayerManager::instance_->GetHead();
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
