#include "EnemyTask.h"

#include <stdlib.h>

#include "ApplySkill.h"
#include "Config.h"
#include "EnemyManager.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MP/Manager2.h"
#include "MemoryTag.h"
#include "SpecialEnemyBase.h"
#include "chr/ControlDamage.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

EnemyTask* EnemyTask::SetTask(atn::Task* parent, const gs::NpcSetPoint* point, int isPlain) {
    if (parent == 0) {
        return 0;
    }
    if (isPlain == 0) {
        EnemyTask* task = SpecialEnemyBase::CreateEnemy(parent, point);
        if (task != 0) {
            return task;
        }
    }
    return new (MEMORY_TAG_3, "", "", 0) EnemyTask(parent, point->mCharaId);
}

EnemyTask::EnemyTask(atn::Task* parent, int charaId) : BattleCharaTask(parent, 2, charaId), mNext(0) {
    mUnique = EnemyManager::instance_->GetNewId();
    EnemyManager::instance_->AddChara(this);
    mUnk12A5_01 = 0;
    mPrevTeam = mTeam;
    mTeam = 1;
    if (mParam->mTreasureId > 0) {
        mGimmick = GimmickCommon::SetTask(GimmickManager::instance_, 0x4650, mUnique);
        mGimmick->Slot24(mParam->mTreasureId, 1);
        mGimmick->SetTaskPause(1);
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
        EnemyTask* task = EnemyManager::instance_->GetCharaTop();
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

int EnemyTask::GetAttackedSpecialType(CharaTask* attacker) {
    if (mUnk14A8_01 && gManager2 == 0) {
        bool enable = false;
        int count = 0;
        EnemyTask* last = 0;
        for (EnemyTask* task = EnemyManager::instance_->GetCharaTop(); task != 0; task = task->mNext) {
            if (task->IsUnkD() && task->mAIData.mBattleMode == 1) {
                last = task;
                count++;
            }
        }
        if (Config::instance_->mPlayer.mUnkEC && IsUnkD()) {
            count = 1;
            last = this;
        }
        if (count == 1 && last == this) {
            enable = true;
            if (mCtrlMode == 6) {
                switch (mCtrlModeSub) {
                case 0x17:
                case 0x1B:
                case 0x1C:
                case 0x23:
                case 0x24:
                case 0x3B:
                case 0x71:
                case 0x7B:
                case 0x7C:
                case 0x7D:
                case 0x7E:
                case 0x7F:
                case 0x8E:
                    enable = false;
                    break;
                }
            }
            if ((mActionMode < 0 || mActionMode > 1) && mActionMode != 5) {
                enable = false;
            }
            if ((mStatus.mCondition & 0x40) == 0x40 || (mStatus.mCondition & 0x80) == 0x80) {
                enable = false;
            }
            if (last->mStatus.mLife >= 1) {
                enable = false;
            }
        }
        if (enable) {
            int damage = CalcDamage(db::GetSkill(200), &attacker->mStatus, &mStatus, 0x80, &Battle::gNullFactor);
            if (mStatus.mHP - damage <= 0.0f || Config::instance_->mPlayer.mUnkEC) {
                return rand() % 3 + 9;
            }
        }
    }
    return 0;
}

void EnemyTask::StartAttackedSpecialType(int type, CharaTask* attacker) {
    atn::Vector3 direction = mPosition - attacker->mPosition;
    direction.y = 0.0f;
    direction.Normalize();
    switch (type) {
    case 9:
    case 10:
    case 11:
    case 12:
        SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlDamageLastOne(this, direction, type));
        break;
    }
}
