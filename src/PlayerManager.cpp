#include "PlayerManager.h"

#include "GameScene.h"
#include "GameTask.h"
#include "MP/Manager2.h"
#include "MemoryTag.h"
#include "TeamAIManager.h"
#include "db/CharaParam.h"

PlayerManager* PlayerManager::instance_;

PlayerManager* PlayerManager::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_3, "", "", 0) PlayerManager(parent);
    }
    return instance_;
}

PlayerManager::PlayerManager(atn::Task* parent)
    : CharaManager<PlayerTask>(parent), mUnk54(0), mFolder(), mUnk5C(0) {
    mUnk5C = mFolder.CreateFolder("PlayerManager");
}

PlayerManager::~PlayerManager() {
    instance_ = 0;
}

bool PlayerManager::Query() {
    return IsChildTaskAllQueried() != 0;
}

void PlayerManager::fn_80549F18(int mapType) {
    if (mapType == 3 || mapType == 4) {
        int charaId = 700000;
        MP::PlayerInfo* info = lbl_8087F610->GetMyPlayerInfo();
        if (info != 0) {
            charaId += info->mSetting.mChara;
        }
        PlayerTask* player = PlayerTask::SetTask(this, 0, charaId);
        player->SetTaskPause(1);
        player->mScriptID = -1;
        while (player != mHead) {
            PlayerTask* head = mHead;
            RemoveChara(head);
            head->SetNext(0);
            AddChara(head);
        }
    } else {
        PlayerTask* player = PlayerTask::SetTask(this, 0, 1);
        player->SetTaskPause(1);
        player->mScriptID = -1;
    }
    mUnk54 = mHead;
}

void PlayerManager::StartAll() {
    GameTask::instance_->GetCurrentMap();
    PlayerTask* player = mHead;
    while (player != 0) {
        if (mHead == player) {
            player->SetType(0);
        } else {
            player->SetType(3);
        }
        player->fn_8016EB48(0, 0, 0);
        player->SetTaskPause(0);
        player->Activate();
        player = player->GetNext();
    }
}

void PlayerManager::SetLeader(PlayerTask* player, int swapScriptId) {
    if (mHead == player) {
        return;
    }
    mHead->SetType(3);
    player->SetType(0);
    if (player->IsFreezeTask()) {
        player->Activate();
    }
    if (GameTask::instance_ != 0) {
        GameTask::instance_->SetGamePausePlayer(player);
    }
    if (swapScriptId != 0) {
        int temp = mHead->GetScriptID();
        mHead->fn_8000DCFC(player->GetScriptID());
        player->fn_8000DCFC(temp);

        GameScene* scene = GameTask::instance_->GetScene();
        for (unsigned int i = 0; i < scene->mUnk148.size(); i++) {
            if (scene->mUnk148[i].mLeader == mHead) {
                scene->mUnk148[i].mLeader = player;
            } else if (scene->mUnk148[i].mLeader == player) {
                scene->mUnk148[i].mLeader = mHead;
            }
            for (int j = 0; j < 32; j++) {
                if (scene->mUnk148[i].mMembers[j] == mHead) {
                    scene->mUnk148[i].mMembers[j] = player;
                } else if (scene->mUnk148[i].mMembers[j] == player) {
                    scene->mUnk148[i].mMembers[j] = mHead;
                }
            }
        }

        int i;
        TeamAIManager* teamManager = TeamAIManager::instance_;
        for (i = 0; i < (int)teamManager->GetTeamNum(); i++) {
            teamManager->GetTeam(i).FindMembers();
        }
    }
    if (mHead->mCharaId == 1) {
        mHead->ResetStrategyAi(0, atn::constant::VEC3_ZERO, 0.0f);
        if (swapScriptId == 0) {
            mHead->Deactivate();
        }
    }
    if (player->mCharaId == 1) {
        player->mScriptID = -1;
        if (swapScriptId == 0) {
            player->Activate();
        }
    }
    RemoveChara(player);
    player->SetNext(mHead);
    mHead = player;
    mCount++;
}

PlayerTask* PlayerManager::GetPlayerByType(int no) {
    int charaId = db::GetCharaIdFromPlayerType(no);
    PlayerTask* task = mHead;
    while (task != 0) {
        if (charaId == task->mCharaId) {
            return task;
        }
        task = task->GetNext();
    }
    return 0;
}

void PlayerManager::fn_8054A39C() {
    PlayerTask* task = mHead->GetNext();
    while (task != 0) {
        task->DeleteTask();
        task = task->GetNext();
    }
}
