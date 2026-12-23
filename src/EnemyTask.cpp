#include "EnemyTask.h"

#include "EnemyManager.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MemoryTag.h"
#include "SpecialEnemyBase.h"
#include "db/CharaParam.h"
#include "gs/NpcSetPoint.h"

EnemyTask* EnemyTask::SetTask(atn::Task* parent, const gs::NpcSetPoint* point, int a) {
    if (parent == 0) {
        return 0;
    }
    if (a == 0) {
        EnemyTask* task = SpecialEnemyBase::fn_805A5378(parent, point);
        if (task != 0) {
            return task;
        }
    }
    return new (MEMORY_TAG_3, "", "", 0) EnemyTask(parent, point->mCharaId);
}

EnemyTask::EnemyTask(atn::Task* parent, int charaId) : BattleCharaTask(parent, 2, charaId), mNext(0) {
    mUnk80 = EnemyManager::instance_->GetNewId();
    EnemyManager::instance_->AddChara(this);
    mUnk12A5_01 = 0;
    mUnkF18 = mUnkF14;
    mUnkF14 = 1;
    if (mParam->mUnkD0 > 0) {
        mUnk1438 = GimmickCommon::SetTask(GimmickManager::instance_, 0x4650, mUnk80);
        mUnk1438->Slot24(mParam->mUnkD0, 1);
        mUnk1438->SetTaskPause(1);
    }
}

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
