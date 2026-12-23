#include "GameSaveData.h"

#include <revolution/mtx/mtx.h>
#include <stdlib.h>
#include <string.h>

#include "ChaseManager.h"
#include "Config.h"
#include "EnemyManager.h"
#include "EnvSeManager.h"
#include "GameBgm.h"
#include "GameEventScript.h"
#include "GameSaveLoadCommon.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameTextMessageWindow.h"
#include "GameTimer.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "MP/Manager2.h"
#include "MapPartsLocatorSet.h"
#include "MapTask.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "TeamAIManager.h"
#include "atn/Matrix3x4.h"
#include "db/CharaParam.h"
#include "db/EquipParam.h"
#include "db/Item.h"

// Functions whose class has no declaration for them yet.
extern "C" {
unsigned int fn_800DC500(const unsigned char* data, unsigned int size);  // checksum
void fn_803608A4(EnvSeManager* manager);                        // empty
void fn_803608A8(EnvSeManager* manager);                        // saves the music in the global flags
}

// Instances of other classes. The original names are unknown.
extern int lbl_8087DD64;  // version of the save data that is loaded

// Global flags that a new game takes over from the finished one. The name is descriptive.
static int sNewGameFlags[] = {
    30, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161,
    162, 163, 164, 165, 166, 167, 168, 169, 171, 173, 174, 175, 176, 177, 178, 179, 180, 181, 182, 183, 184, 185, 186,
    187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228,
    229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 245, 246, 247, 248, 249, 250, 251,
    252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274,
    275, 276, 277, 278, 279, 280, 300, 301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312, 313, 314, 315, 316,
    317, 318, 319, 320, 321, 322, 323, 324, 325, 326, 327, 328, 329, 330, 331, 332, 333, 334, 335, 336, 337, 338, 339,
    340, 341, 342, 343, 344, 345, 346, 347, 348, 349, 350, 351, 352, 353, 354, 355, 356, 357, 358, 359, 360, 361, 362,
    363, 364, 365, 366, 367, 368, 369, 370, 371, 372, 373, 374, 375, 376, 377, 378, 379, 380, 400, 401, 402, 403, 404,
    405, 406, 407, 408, 409, 410, 411, 412, 413, 414, 415, 416, 417, 418, 419, 430, 431, 432, 433, 434, 435, 436, 437,
    438, 439, 440, 441, 442, 443, 444, 445, 446, 447, 448, 449, 470, 471, 472, 473, 474, 475, 476, 477, 478, 479, 480,
    481, 482, 483, 484, 485, 486, 487, 488, 489, 490, 491, 492, 493, 494, 495, 496, 497, 498, 499, 500,
};

// Is the flag in that list. The name is descriptive.
static inline bool IsNewGameFlag(int no) {
    for (int i = 0; i < ARRAY_SIZE(sNewGameFlags); i++) {
        if (no == sNewGameFlags[i]) {
            return true;
        }
    }
    return false;
}

// 0x803B9804
void GameSaveData::MapInfo::fn_803B9804() {
    GameTask* task = GameTask::instance_;
    mSceneNo = task->mSceneNo;
    for (int i = 0; i < GLOBAL_FLAG_NUM; i++) {
        mGlobalFlag[i] = task->GetGlobalFlag(i);
    }
    for (int i = 0; i < LOCAL_FLAG_NUM; i++) {
        mLocalFlag[i] = task->GetLocalFlag(i);
    }

    MapTask* map = task->GetCurrentMap();
    mMapNo.mType = map->mType;
    mMapNo.mId = map->mId;
    mMapNo.mSubId = map->mSubId;

    GameScene* scene = task->mUnk10D8;
    GameEventScript* script = scene->mEventScript;
    int eventNum = 0;
    for (std::map<int, bool>::const_iterator it = script->mUnk138.begin(); it != script->mUnk138.end(); ++it) {
        if (!script->fn_803ACD50(it->first)) {
            mEvents[eventNum] = it->first;
            eventNum++;
        }
    }
    mEventNum = eventNum;

    // The flag that is set when the message is closed
    if (GameUI::instance_ != 0) {
        GameTextMessageWindow* window = GameUI::instance_->mUnk2640;
        if (window != 0 && window->mUnk71) {
            if (window->mUnk74 == 1) {
                mGlobalFlag[window->mUnk78] = 1;
            } else if (window->mUnk74 == 0) {
                mLocalFlag[window->mUnk78] = 1;
            }
        }
    }

    // Orders of the teams that set a flag and are not done yet
    TeamAIManager* teamManager = TeamAIManager::instance_;
    if (teamManager != 0) {
        for (unsigned int i = 0; i < teamManager->GetTeamNum(); i++) {
            const TeamAI::RingBuffer<TeamAI::Command, 32>& orders = teamManager->GetTeam(i).mCommands;
            for (const TeamAI::Command* order = orders.GetLast(); order != 0; order = orders.GetPrev(order)) {
                if (order->mType == TeamAI::COMMAND_FLAG) {
                    int value = order->mData.mFlag.mValue;
                    if (order->mData.mFlag.mValueType == TeamAI::FlagCommand::VALUE_GLOBAL) {
                        value = mGlobalFlag[value];
                    } else if (order->mData.mFlag.mValueType == TeamAI::FlagCommand::VALUE_LOCAL) {
                        value = mLocalFlag[value];
                    } else if (order->mData.mFlag.mValueType == TeamAI::FlagCommand::VALUE_RANDOM) {
                        value = rand() % order->mData.mFlag.mValue + 1;
                    }
                    if (order->mData.mFlag.mFlagType == TeamAI::FlagCommand::FLAG_GLOBAL) {
                        mGlobalFlag[order->mData.mFlag.mIndex] = value;
                    } else if (order->mData.mFlag.mFlagType == TeamAI::FlagCommand::FLAG_LOCAL) {
                        mLocalFlag[order->mData.mFlag.mIndex] = value;
                    }
                }
            }
        }
    }

    if (ChaseManager::GetInstance() != 0) {
        mGlobalFlag[919] = ChaseManager::GetInstance()->GetTargetPointId();
        mGlobalFlag[920] = ChaseManager::GetInstance()->GetDirectionDraw();
    }

    int num = 0;
    for (unsigned int i = 0; i < scene->mUnk80.size(); i++) {
        if (num >= CHARA_MAX) {
            break;
        }
        NpcTask* npc = NpcManager::instance_->FindByField58(scene->mUnk80[i].mId);
        if (npc != 0) {
            mCharas[num].mId = scene->mUnk80[i].mId;
            mCharas[num].mType = 1;
            mCharas[num].mIsAlive = npc->mUnk12A9_10;
            num++;
        }
    }
    for (unsigned int i = 0; i < scene->mUnk88.size(); i++) {
        if (num >= CHARA_MAX) {
            break;
        }
        EnemyTask* enemy = EnemyManager::instance_->FindByField58(scene->mUnk88[i].mId);
        if (enemy != 0) {
            mCharas[num].mId = scene->mUnk88[i].mId;
            mCharas[num].mType = 2;
            mCharas[num].mIsAlive = enemy->mUnk12A9_10;
            num++;
        }
    }
    for (unsigned int i = 0; i < scene->mUnk90.size(); i++) {
        if (num >= CHARA_MAX) {
            break;
        }
        PlayerTask* player = PlayerManager::instance_->FindByField58(scene->mUnk90[i].mId);
        if (player != 0) {
            mCharas[num].mId = scene->mUnk90[i].mId;
            mCharas[num].mType = 3;
            mCharas[num].mIsAlive = player->mUnk12A9_10;
            num++;
        }
    }
    mCharaNum = num;

    mPlayerId = PlayerManager::instance_->GetHead()->mUnk58;
    memcpy(mMapParts, script->mUnk154, sizeof(mMapParts));
}

// 0x803B9C98
void GameSaveData::MapInfo::fn_803B9C98() {
    GameTask* task = GameTask::instance_;
    if (task != 0) {
        task->fn_80370094(mSceneNo);
        task->SetGlobalFlag(283, 0, 1);
        for (int i = 0; i < GLOBAL_FLAG_NUM; i++) {
            if (i == 30) {
                task->SetGlobalFlag(i, 1, 1);
            } else {
                task->SetGlobalFlag(i, mGlobalFlag[i], 1);
            }
        }
        if (mGlobalFlag[283] > 0) {
            Config::instance_->mCurrentLevel = 3;
        } else {
            Config::instance_->mCurrentLevel = 1;
        }
    }
}

// 0x803B9D78
void GameSaveData::MapInfo::fn_803B9D78() {
    GameTask* task = GameTask::instance_;
    for (int i = 0; i < LOCAL_FLAG_NUM; i++) {
        task->SetLocalFlag(i, mLocalFlag[i]);
    }

    GameScene* scene = task->mUnk10D8;
    GameEventScript* script = scene->mEventScript;
    std::map<int, bool>& pages = script->mUnk138;
    pages.clear();
    if (mEventNum > 0) {
        for (int i = 0; i < mEventNum; i++) {
            pages[mEvents[i]] = true;
        }
    }

    if (mPlayerId != -1 && PlayerManager::instance_->FindByField58(mPlayerId) != 0) {
        PlayerManager* players = PlayerManager::instance_;
        players->SetLeader(players->FindByField58(mPlayerId), 0);
    }

    if (ChaseManager::GetInstance() != 0) {
        ChaseManager::GetInstance()->SetTarget(task->GetGlobalFlag(919));
        ChaseManager::GetInstance()->SetDirectionDraw(task->GetGlobalFlag(920));
    }

    memcpy(script->mUnk154, mMapParts, sizeof(mMapParts));
    for (int i = 0; i < PARTS_NUM; i++) {
        if (mMapParts[i].mName == 0) {
            break;
        }
        if ((mMapParts[i].mFlags & GameEventScript::MapPartsState::FLAG_SET0) ==
            GameEventScript::MapPartsState::FLAG_SET0) {
            scene->mMap->fn_804A0E90(mMapParts[i].mName,
                                     mMapParts[i].mFlags & GameEventScript::MapPartsState::FLAG_VALUE0);
        }
        if ((mMapParts[i].mFlags & GameEventScript::MapPartsState::FLAG_SET1) ==
            GameEventScript::MapPartsState::FLAG_SET1) {
            MapPartsLocatorSet* parts =
                static_cast<MapPartsLocatorSet*>(scene->mMap->fn_804A0BCC(4, mMapParts[i].mName));
            if (parts != 0) {
                int flags = parts->GetModelFlags();
                if ((mMapParts[i].mFlags & GameEventScript::MapPartsState::FLAG_VALUE1) ==
                    GameEventScript::MapPartsState::FLAG_VALUE1) {
                    flags |= 0x400;
                } else {
                    flags &= ~0x400;
                }
                parts->SetModelFlags(flags);
            }
        }
    }
}

// 0x803BA0CC
const GameSaveData::CharaLoadInfo* GameSaveData::MapInfo::fn_803BA0CC(int type, int id) const {
    for (unsigned int i = 0; i < mCharaNum; i++) {
        if (type == mCharas[i].mType && id == mCharas[i].mId) {
            return &mCharas[i];
        }
    }
    return 0;
}

// 0x803BA120
void GameSaveData::MapInfo::fn_803BA120(int type) {
    if (type == 2) {
        int count = mGlobalFlag[283];
        mSceneNo = 101000;
        for (int i = 0; i < GLOBAL_FLAG_NUM; i++) {
            if (!IsNewGameFlag(i)) {
                mGlobalFlag[i] = 0;
            }
        }
        mGlobalFlag[283] = count + 1 > 1 ? 1 : count + 1;
        mGlobalFlag[903] = 0;
        mGlobalFlag[904] = 0;
        mGlobalFlag[907] = 1;
        mGlobalFlag[901] = 0;
        mGlobalFlag[902] = 0;
        mGlobalFlag[911] = 0;
        mGlobalFlag[912] = 100;
        mGlobalFlag[919] = 0;
        mGlobalFlag[920] = 0;
        mGlobalFlag[0] = 1;
        mGlobalFlag[30] = 1;
        mGlobalFlag[44] = 1;
        memset(mLocalFlag, 0, sizeof(mLocalFlag));
        memset(mEvents, 0, sizeof(mEvents));
        mEventNum = 0;
        mMapNo.mType = 2;
        mMapNo.mId = 4;
        mMapNo.mSubId = 1;
        for (int i = 0; i < CHARA_MAX; i++) {
            mCharas[i].mId = 0;
        }
        mCharaNum = 0;
        mPlayerId = -1;
        for (int i = 0; i < PARTS_NUM; i++) {
            mMapParts[i].mName = 0;
        }
    }
}

// 0x803BA408
void GameSaveData::Unk4F5C::fn_803BA408() {
    Clear();
    int i = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        mPlayers[i].mFlags |= FLAG_VALID;
        if (player->mStatus.fn_8013A16C(0x20)) {
            mPlayers[i].mFlags |= FLAG_DEAD;
        }
        if (player->mUnk12A4_80) {
            mPlayers[i].mFlags |= FLAG_HIDE;
        }
        if ((player->mUnk54C & 0x2000) == 0x2000) {
            mPlayers[i].mFlags |= FLAG_UNK8;
        }
        mPlayers[i].mId = player->mUnk58;
        mPlayers[i].mPosition = player->mPosition;
        mPlayers[i].mRotation = player->mRotation;
        mPlayers[i].mUnk02 = player->mAIData.mUnkC0;
        mPlayers[i].mUnk20 = player->mAIData.mUnkB4;
        mPlayers[i].mArms = player->mUnk674;
        if (player->mCtrlMode == 7 || (player->mCtrlMode == 6 && player->mPrevCtrlMode == 7)) {
            mPlayers[i].mFlags |= FLAG_POINT_MOVE;
            GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->mUnk10D8 : 0;
            if (scene != 0) {
                mPlayers[i].mMoveType = player->mPointMove.mUnk44;
                mPlayers[i].mMoveFlags = player->mPointMove.mUnk48;
                switch (player->mPointMove.mUnk44) {
                case 0:
                    mPlayers[i].mMoveId = scene->mUnk98[player->mPointMove.mUnk08 - 1].mId;
                    break;
                case 1:
                    mPlayers[i].mMoveId = scene->mUnkAC[player->mPointMove.mUnk0C - 1].mId;
                    break;
                case 3:
                    mPlayers[i].mMoveId = player->mPointMove.mUnk20;
                    break;
                case 6: {
                    CharaTask* target = player->mPointMove.mTarget;
                    if (target != 0 && (target->mType == 0 || player->mType == 3)) {
                        mPlayers[i].mMoveId = target->mUnk58;
                        mPlayers[i].mMoveDistance = player->mPointMove.mUnk28;
                    }
                    break;
                }
                }
            }
        }
        i++;
    }
}

// 0x803BA620
void GameSaveData::Unk4F5C::fn_803BA620() {
    if (PlayerManager::instance_ == 0) {
        return;
    }
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        int index = -1;
        for (int i = 0; i < PLAYER_MAX; i++) {
            if (mPlayers[i].IsValid() && mPlayers[i].IsChara(player)) {
                index = i;
                break;
            }
        }
        if (index < 0) {
            for (int i = 0; i < PLAYER_MAX; i++) {
                if (mPlayers[i].IsValid() && mPlayers[i].mId == 0 && player->mUnk58 == -1) {
                    index = i;
                    break;
                }
            }
        }
        if (index < 0) {
            continue;
        }

        Player& data = mPlayers[index];
        player->mPosition = data.mPosition;
        player->mRotation = data.mRotation;
        player->mAIData.mUnkC0 = data.mUnk02;
        player->mAIData.mUnkB4 = data.mUnk20;
        player->mActionMode = 0;
        if ((data.mFlags & FLAG_DEAD) == FLAG_DEAD) {
            player->SetDead();
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            atn::Matrix3x4 matrix;
            PSMTXRotRad(matrix.m, 'y', player->mRotation.y);
            PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
            player->fn_8015E7A0(-direction, -1, 0);
        }
        if (data.mArms >= 0) {
            player->ChangeArms(player->mCharaId == 1 ? 0 : data.mArms, 0, 0);
        } else {
            player->fn_8014EEC4(0);
        }
        if ((data.mFlags & FLAG_HIDE) == FLAG_HIDE) {
            player->Update();
            GameScene::HideWall wall;
            if (GameTask::instance_->fn_8036DAF4(&wall, player, 1, 0)) {
                player->fn_80153698(wall, 0);
            }
        }
        if ((data.mFlags & FLAG_UNK8) == FLAG_UNK8) {
            player->mUnk54C |= 0x2000;
        }
        if ((data.mFlags & FLAG_POINT_MOVE) == FLAG_POINT_MOVE) {
            switch (data.mMoveType) {
            case 0:
                player->fn_8016F824(data.mMoveId, data.mMoveFlags);
                break;
            case 1:
                player->fn_8016FDCC(data.mMoveId, data.mMoveFlags);
                break;
            case 3:
                player->fn_8017039C(data.mMoveId, data.mMoveFlags);
                break;
            case 6:
                player->fn_80171420(PlayerManager::instance_->FindByField58(data.mMoveId), data.mMoveFlags,
                                    data.mMoveDistance);
                break;
            }
        }
    }
}

GameSaveData::Unk539C::Unk539C() : mUnkFC0(0) {}

// 0x803BAAE0
void GameSaveData::Unk539C::fn_803BAAE0() {
    for (unsigned int i = 0; i < Inventory::PARTY_MAX; i++) {
        PlayerTask* player = PlayerManager::instance_->fn_8054A340(i);
        if (player != 0) {
            mStatus[i] = player->mStatus;
            mUnkFC0 |= 1 << i;
        } else {
            mStatus[i] = Inventory::instance_->GetStatus(i);
            mUnkFC0 |= 1 << i;
        }
    }
}

// Number of the member; three other characters stand for the second one. The name is descriptive.
static inline int GetMemberNo(int charaId) {
    int no = db::GetPlayerTypeFromCharaId(charaId);
    if (no == 9 || no == 10 || no == 12) {
        no = 1;
    }
    return no;
}

// 0x803BAD6C
void GameSaveData::Unk539C::fn_803BAD6C() {
    if (PlayerManager::instance_ == 0) {
        return;
    }
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        int no = GetMemberNo(player->mCharaId);
        if (0 <= no && no < Inventory::PARTY_MAX && (mUnkFC0 & (1 << no)) == 1 << no) {
            player->mStatus.fn_8052C668(mStatus[no]);
            player->mStatus.SetOwner(player);
            player->mStatus.fn_80133B30(0);
            player->mStatus.CalcNakedParam();
            player->mStatus.CalcBaseParam();
            player->mStatus.ResetHpMp();
            player->mStatus.mUnk224 = player->mStatus.mUnkE8.mUnk98;
        }
    }
}

// 0x803BAE54
bool GameSaveData::Unk539C::fn_803BAE54(MP::EquipData& data, int charaId, int slot) const {
    if (data.mBase.mUnk04_8000) {
        int no = db::GetPlayerTypeFromCharaId(charaId);
        if (0 <= no && no < Inventory::PARTY_MAX) {
            data.mBase.mUnk04_4000 = (mStatus[no].mUnk230 & (1 << slot)) == 1 << slot;
            data.mBase.mUnk04_3FC0 = mStatus[no].mUnk231;
            return true;
        }
    }
    return false;
}

// 0x803BAEF8
void GameSaveData::Unk6360::fn_803BAEF8() {
    Clear();
    Enemy* data = mEnemies;
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        data->mFlags |= FLAG_VALID;
        if (enemy->mStatus.fn_8013A16C(0x20)) {
            data->mFlags |= FLAG_DEAD;
        }
        if (enemy->mUnk12A4_80) {
            data->mFlags |= FLAG_HIDE;
        }
        if ((enemy->mUnk54C & 0x2000) == 0x2000) {
            data->mFlags |= FLAG_UNK8;
        }
        if ((enemy->mUnk137C & 0x80) == 0x80 && (enemy->mUnk12A9_10 || enemy->mModel.mMaterialSet.fn_80089B5C())) {
            data->mFlags |= FLAG_UNK10;
        }
        if ((enemy->mUnk137C & 0x80) != 0x80 && (enemy->mUnk12A9_40 || !enemy->mModel.mMaterialSet.fn_80089B5C())) {
            data->mFlags |= FLAG_UNK20;
        }
        if (enemy->mUnk12A6_80) {
            data->mFlags |= FLAG_UNK40;
        }
        data->mId = enemy->mUnk58;
        data->mUnk02 = enemy->mAIData.mUnkC0;
        data->mUnk08 = enemy->mAIData.mUnkB4;
        data->mArms = enemy->mUnk674;
        data++;
    }
}

// 0x803BB0E0
void GameSaveData::Unk6360::fn_803BB0E0() {
    Enemy* data = mEnemies;
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if ((data->mFlags & FLAG_VALID) == FLAG_VALID) {
            enemy->mAIData.mUnkC0 = data->mUnk02;
            enemy->mAIData.mUnkB4 = data->mUnk08;
            if ((data->mFlags & FLAG_DEAD) == FLAG_DEAD) {
                enemy->mStatus.fn_8012DD70();
                enemy->fn_801765D8();
            }
            enemy->ChangeArms(data->mArms, 0, 0);
            if ((data->mFlags & FLAG_HIDE) == FLAG_HIDE) {
                enemy->Update();
                GameScene::HideWall wall;
                if (GameTask::instance_->fn_8036DAF4(&wall, enemy, 1, 0)) {
                    enemy->fn_80153698(wall, 0);
                }
            }
            if ((data->mFlags & FLAG_UNK8) == FLAG_UNK8) {
                enemy->mUnk54C |= 0x2000;
            }
            if ((data->mFlags & FLAG_UNK10) == FLAG_UNK10) {
                enemy->mUnk12A9_10 = 1;
                enemy->mModel.fn_8008B978(0);
            }
            if ((data->mFlags & FLAG_UNK20) == FLAG_UNK20) {
                enemy->mUnk12A9_40 = 1;
                enemy->mUnk12A9_10 = 0;
            }
            if ((data->mFlags & FLAG_UNK40) == FLAG_UNK40) {
                enemy->mUnk12A6_80 = 1;
            }
            data++;
        }
    }
}

// 0x803BB248
void GameSaveData::Unk6E60::fn_803BB248() {
    Clear();
    int num = 0;
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0 && num < GIMMICK_MAX;
         gimmick = gimmick->GetNext()) {
        switch (gimmick->mKind) {
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
        case 8:
        case 17:
        case 21:
        case 22:
        case 24:
        case 28:
        case 34:
        case 36:
        case 38:
        case 43:
        case 45:
        case 46:
        case 51:
            mGimmicks[num].mFlags |= FLAG_VALID;
            mGimmicks[num].mState = gimmick->mState;
            mGimmicks[num].mId = gimmick->mId;
            mGimmicks[num].mNo = gimmick->mNo;
            num++;
            break;
        case 7:
            if (gimmick->mId % 1000 == 1) {
                mGimmicks[num].mFlags |= FLAG_VALID;
                mGimmicks[num].mState = gimmick->mState;
                mGimmicks[num].mId = gimmick->mId;
                mGimmicks[num].mNo = gimmick->mNo;
                num++;
            }
            break;
        }
    }
}

CostumeEditParamSet::CostumeEditParamSet() : mUnk000(-1), mUnk004(-1), mUnk008(-1) {}

// 0x803BB584
void GameSaveData::Unk9E60::fn_803BB584() {
    Inventory* inventory = Inventory::instance_;
    mMoney = inventory->mMoney;
    for (int i = 0; i < ITEM_MAX; i++) {
        const Inventory::ItemStruct* item = inventory->GetItemStructForIndex(i);
        if (item != 0) {
            mItems[i].mId = item->mId;
            mItems[i].mNum = item->mNum;
            mItems[i].mOrder = item->mOrder;
            mItems[i].mFlags = item->mFlags;
        }
    }
    for (int i = 0; i < 16; i++) {
        mUnk0004[i] = inventory->GetUnkD540(i);
    }
    for (int i = 0; i < Inventory::PARTY_MAX; i++) {
        mUnk1004[i] = inventory->mUnkD380[i];
    }
    for (int i = 0; i < 28; i++) {
        mUnk11C4[i] = inventory->GetUnk8450(i);
    }
    for (int i = 0; i < Inventory::PARTY_MAX; i++) {
        mEquipment[i] = inventory->GetEquipment(i);
    }
    for (int i = 0; i < 0x100; i++) {
        mUnk92B4[i] = inventory->fn_8044D530(i) - 100000;
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 6; j++) {
            mUnk94B4[i * 6 + j] = inventory->mUnk64A0[i * 6 + j];
        }
    }
    mUnk94C6 = inventory->mUnk64A0[18];
    if (GameTask::instance_ != 0) {
        mUnk94C8 = GameTask::instance_->mUnk5744;
    }
}

// 0x803BC2D4
void GameSaveData::Unk9E60::fn_803BC2D4() {
    Inventory* inventory = Inventory::instance_;
    if (inventory == 0) {
        return;
    }
    inventory->fn_8044D6E0(mMoney);

    // Removes the upgraded items
    fn_80212790();
    for (int i = 0; i < ITEM_MAX; i++) {
        Inventory::ItemStruct* item = Inventory::instance_->GetItemStructForIndex(i);
        if (item != 0 && item->mId >= UNIT) {
            item->mId = -1;
            item->mNum = 0;
            item->mOrder = 0;
        }
    }

    if (lbl_8087DD64 < 10) {
        for (int i = 0; i < OLD_ITEM_MAX + OLD_ITEM2_MAX; i++) {
            if (i < OLD_ITEM_MAX) {
                const OldItem& data = mOldItems[i];
                Inventory::ItemStruct* item = inventory->fn_80444744(data.mId);
                if (item != 0) {
                    item->mNum = data.mNum;
                    item->mOrder = data.mOrder;
                    item->mFlags = data.mFlags;
                }
            } else {
                const OldItem& data = mOldItems2[i - OLD_ITEM_MAX];
                Inventory::ItemStruct* item = inventory->fn_80444744(data.mId);
                if (item != 0) {
                    item->mNum = data.mNum;
                    item->mOrder = data.mOrder;
                    item->mFlags = data.mFlags;
                }
            }
        }
    } else {
        for (int i = 0; i < ITEM_MAX; i++) {
            Inventory::ItemStruct* item = inventory->fn_80444744(mItems[i].mId);
            if (item != 0) {
                item->mNum = mItems[i].mNum;
                item->mOrder = mItems[i].mOrder;
                item->mFlags = mItems[i].mFlags;
            } else if (mItems[i].mId >= UNIT) {
                const db::Item* base = db::GetItem(mItems[i].mId % UNIT);
                int id = fn_80211940(base, mItems[i].mId / UNIT);
                if (id > 0) {
                    item = inventory->GetItemStructForIndex(fn_8021150C(id));
                    if (item != 0) {
                        item->mId = mItems[i].mId;
                        item->mNum = mItems[i].mNum;
                        item->mOrder = mItems[i].mOrder;
                        item->mFlags = mItems[i].mFlags;
                    }
                }
            }
        }
    }

    if (lbl_8087DD64 >= 3) {
        for (int i = 0; i < 16; i++) {
            inventory->GetUnkD540(i) = mUnk0004[i];
        }
        for (int i = 0; i < Inventory::PARTY_MAX; i++) {
            inventory->mUnkD380[i] = mUnk1004[i];
        }
        for (int i = 0; i < 28; i++) {
            inventory->GetUnk8450(i) = mUnk11C4[i];
        }
        for (int i = 0; i < 28; i++) {
            inventory->GetUnk8450(i) = mUnk11C4[i];
        }
    }

    for (int i = 0; i < Inventory::PARTY_MAX; i++) {
        for (int j = 0; j < 4; j++) {
            mEquipment[i].mArmor[j].mUnk04 = i * 4 + j;
        }
        inventory->GetEquipment(i) = mEquipment[i];
        for (int j = 0; j < 4; j++) {
            // Upgraded weapons and armor need their record
            if (mEquipment[i].mArmor[j].mNumber >= 1000 &&
                db::GetEquipParam(j, mEquipment[i].mArmor[j].mNumber) == 0) {
                const EquipParam* armor = db::GetEquipParam(j, mEquipment[i].mArmor[j].mNumber % 1000);
                const db::Item* item = db::GetItem(db::GetItemIdByArmor(armor));
                fn_80211940(item, mEquipment[i].mArmor[j].mNumber / 1000);
            }
            if (mEquipment[i].mWeapon[j].mNumber >= 1000 && fn_80206B14(0, mEquipment[i].mWeapon[j].mNumber) == 0) {
                const ArmsParam* weapon = fn_80206B14(0, mEquipment[i].mWeapon[j].mNumber % 1000);
                const db::Item* item = db::GetItem(fn_80206BE4(weapon));
                fn_80211940(item, mEquipment[i].mWeapon[j].mNumber / 1000);
            }
        }
    }

    inventory->fn_8044D4F0();
    for (int i = 0; i < 0x100; i++) {
        inventory->fn_8044D404(mUnk92B4[i] + 100000);
    }
    for (int i = 0; i < 3; i++) {
        const signed char* data = &mUnk94B4[i * 6];
        for (int j = 0; j < 6; j++) {
            inventory->mUnk64A0[i * 6 + j] = data[j];
        }
    }
    inventory->mUnk64A0[18] = mUnk94C6;
    if (GameTask::instance_ != 0) {
        GameTask::instance_->mUnk5744 = mUnk94C8;
    }
}

// 0x803BD0FC
bool GameSaveData::Unk9E60::fn_803BD0FC(MP::EquipData& data, int charaId, int slot) const {
    int no = db::GetPlayerTypeFromCharaId(charaId);
    if (0 <= no && no < Inventory::PARTY_MAX) {
        const Inventory::Equipment& equipment = mEquipment[no];
        data.mSlot = slot;
        data.mBase.mNumber = equipment.mArmor[slot].mNumber;
        data.mBase.mUnk04_8000 = 0;
        if (equipment.mArmor[slot].mUnk04 >= 0) {
            data.mBase.mUnk04_8000 = 1;
            data.mBase.mOptions = mUnk11C4[equipment.mArmor[slot].mUnk04].mParam.mOptions;
            data.mBase.mUnk0C = mUnk1004[no];
        }
        return true;
    }
    return false;
}

// 0x803BD22C
bool GameSaveData::Unk9E60::fn_803BD22C(MP::WeaponData& data, int charaId, int slot) const {
    int no = db::GetPlayerTypeFromCharaId(charaId);
    if (0 <= no && no < Inventory::PARTY_MAX) {
        data.mSlot = slot;
        data.mWeapon = mEquipment[no].mWeapon[slot].mNumber;
        return true;
    }
    return false;
}

// 0x803BD2B0
int GameSaveData::Unk9E60::fn_803BD2B0(int itemId, int num) {
    int index = fn_8021150C(itemId);
    if (index < 0) {
        return 0;
    }
    if (db::IsWeaponItemId(itemId) || db::IsArmorItemId(itemId)) {
        int count = fn_803BD49C(itemId);
        if (count + num >= 10) {
            num = 10 - count;
        }
    }
    if (num <= 0) {
        return 0;
    }
    // The limit is that of the data before version 10
    if (index < OLD_ITEM_MAX + OLD_ITEM2_MAX) {
        mItems[index].mNum = MIN(mItems[index].mNum + num, 99);
        for (int i = 0; i < ITEM_MAX; i++) {
            mItems[i].mOrder++;
        }
        mItems[index].mOrder = 0;
    } else {
        OldItem& item = mOldItems2[index - (OLD_ITEM_MAX + OLD_ITEM2_MAX)];
        item.mNum = MIN(num + item.mNum, 99);
    }
    return 1;
}

// 0x803BD49C
int GameSaveData::Unk9E60::fn_803BD49C(int itemId) const {
    int num = 0;
    for (int i = 0; i < ITEM_MAX; i++) {
        if (itemId == mItems[i].mId % UNIT) {
            num += mItems[i].mNum;
        }
    }
    if (db::IsWeaponItemId(itemId)) {
        for (int i = 0; i < Inventory::PARTY_MAX; i++) {
            const Inventory::Equipment& equipment = mEquipment[i];
            for (int j = 0; j < 2; j++) {
                const ArmsParam* weapon = fn_80206B14(0, equipment.mWeapon[j].mNumber);
                if (i == 0 && j == 1) {
                    weapon = fn_80206B14(1, equipment.mWeapon[j].mNumber);
                }
                if (weapon != 0 && itemId == fn_80206BE4(weapon) % UNIT) {
                    num++;
                }
            }
        }
    }
    if (db::IsArmorItemId(itemId)) {
        for (int i = 0; i < Inventory::PARTY_MAX; i++) {
            const Inventory::Equipment& equipment = mEquipment[i];
            for (int j = 0; j < 2; j++) {
                const EquipParam* armor = db::GetEquipParam(j, equipment.mArmor[j].mNumber);
                if (armor != 0 && itemId == db::GetItemIdByArmor(armor)) {
                    num++;
                }
            }
        }
    }
    return num;
}

// 0x803BD6C0
void GameSaveData::Unk9E60::fn_803BD6C0(int type) {
    if (type == 2) {
        for (int i = 0; i < 4; i++) {
            mEquipment[2].mArmor[i].mNumber = 29;
        }
        mEquipment[2].mWeapon[0].mNumber = 504;
        for (int i = 0; i < ITEM_MAX; i++) {
            const db::Item* item = db::GetItemByIndex(i);
            if (item != 0 && item->mUnkBC == 0 && item->mId != 450 && item->mId != 451 && item->mId != 330 &&
                item->mId != 413) {
                if (i < OLD_ITEM_MAX + OLD_ITEM2_MAX) {
                    mItems[i].mNum = 0;
                } else {
                    mOldItems2[i - (OLD_ITEM_MAX + OLD_ITEM2_MAX)].mNum = 0;
                }
            }
        }
    }
}

// 0x803BD79C
void GameSaveData::Unk133A8::fn_803BD79C() {
    if (lbl_8087DD64 >= 7) {
        Config::PlayerConfig player = Config::instance_->mPlayer;
        player.mAlwaysBirdview = mFlags & FLAG_ALWAYS_BIRDVIEW;
        Config::instance_->mPlayer = player;
        SetConfig::instance_->mUnk24 = mUnk08;
        SetConfig::instance_->mUnk40 = mUnk24;
        SetConfig::instance_->mUnk58 = mUnk3C;
        SetConfig::instance_->mUnk78 = mUnk5C;
        SetConfig::instance_->SetSound(mSound);
        SetConfig::instance_->SetBrightness(mBrightness);
    }
    // Settings of the camera that the old versions did not have
    if (lbl_8087DD64 < 8) {
        SetConfig::Unk40& camera = SetConfig::instance_->mUnk40;
        camera.mUnk00 = 1.0f;
        camera.mUnk04 = 1.0f;
        camera.mUnk08 = 0.8f;
        camera.mUnk0C = 1.0f;
        camera.mUnk14 = 31.0f;
        camera.mUnk10 = SetConfig::FLAG_10;
    }
    if (lbl_8087DD64 < 14) {
        SetConfig::instance_->mUnk40.mUnk04 = 1.0f;
        SetConfig::instance_->mUnk40.mUnk14 = 1.0f;
    }
    if (lbl_8087DD64 < 15) {
        SetConfig::instance_->mUnk40.mUnk00 = 1.0f;
    }
}

GameSaveData::GameSaveData() : mUnk0000(0) {}

// Inlined in the next function, the name is descriptive.
inline void GameSaveData::Unk133A8::Save() {
    mMagic = MAGIC;
    mFlags = 0;
    mFlags |= Config::instance_->mPlayer.mAlwaysBirdview != 0;
    mUnk08 = SetConfig::instance_->mUnk24;
    mUnk24 = SetConfig::instance_->mUnk40;
    mUnk3C = SetConfig::instance_->mUnk58;
    mUnk5C = SetConfig::instance_->mUnk78;
    mSound = SetConfig::instance_->mSound;
    mBrightness = SetConfig::instance_->mBrightness;
}

inline unsigned int GameSaveData::CalcCrc() const {
    return fn_800DC500((const unsigned char*)this, (const unsigned char*)&mCrc - (const unsigned char*)this);
}

// 0x803BDEE4
void GameSaveData::fn_803BDEE4() {
    mUnk0000 = 1;
    if (GameTimer::instance_ != 0) {
        GameTimer::instance_->fn_803CE7E0();
    }
    if (GameBgm::instance_ != 0) {
        GameBgm::instance_->fn_8037D808();
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        GameTask::instance_->GetCurrentMap()->fn_804A1D2C();
    }
    if (EnvSeManager::instance_ != 0) {
        fn_803608A8(EnvSeManager::instance_);
    }
    mMap.fn_803B9804();
    mUnk4F5C.fn_803BA408();
    mUnk539C.fn_803BAAE0();
    mUnk6360.fn_803BAEF8();
    mUnk6E60.fn_803BB248();
    mUnk9E60.fn_803BB584();
    mUnk133A8.Save();

    int type = mMap.mGlobalFlag[913];
    mMap.fn_803BA120(type);
    mUnk4F5C.InitNewGame(type);
    mUnk539C.InitNewGame(type);
    mUnk6360.InitNewGame(type);
    mUnk6E60.InitNewGame(type);
    mUnk9E60.fn_803BD6C0(type);
    mUnk133A8.InitNewGame(type);
    mCrc = CalcCrc();
}

// 0x803BE550
void GameSaveData::fn_803BE550() {
    mCrc = CalcCrc();
}

// 0x803BE590
void GameSaveData::fn_803BE590() {
    mUnk9E60.fn_803BC2D4();
    if (Inventory::instance_ != 0) {
        for (unsigned int i = 0; i < Inventory::PARTY_MAX; i++) {
            if ((mUnk539C.mUnkFC0 & (1 << i)) == 1 << i) {
                Inventory::instance_->GetStatus(i).fn_8052C668(mUnk539C.mStatus[i]);
                Inventory::instance_->GetStatus(i).SetOwner(0);
                Inventory::instance_->GetStatus(i).ClearUnk380();
            }
        }
    }
    mMap.fn_803B9C98();
    mUnk133A8.fn_803BD79C();
    if (GameTimer::instance_ != 0) {
        GameTimer::instance_->fn_803CE768();
    }
    if (EnvSeManager::instance_ != 0) {
        fn_803608A4(EnvSeManager::instance_);
    }
}

// 0x803BE670
void GameSaveData::fn_803BE670() {
    mMap.fn_803B9D78();
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        GameTask::instance_->GetCurrentMap()->fn_804A1C4C();
    }
}

// Inlined in the next function, the name is descriptive.
inline void GameSaveData::Unk6E60::Load() {
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->GetNext()) {
        int i;
        for (i = 0; i < GIMMICK_MAX; i++) {
            if ((mGimmicks[i].mFlags & FLAG_VALID) != FLAG_VALID) {
                break;
            }
            if (mGimmicks[i].mId == gimmick->GetId() && mGimmicks[i].mNo == gimmick->GetNo()) {
                break;
            }
        }
        if (i != GIMMICK_MAX && (mGimmicks[i].mFlags & FLAG_VALID) == FLAG_VALID) {
            gimmick->Slot26(mGimmicks[i].mState);
        }
    }
}

// 0x803BE6B8
void GameSaveData::fn_803BE6B8() {
    mUnk4F5C.fn_803BA620();
    mUnk539C.fn_803BAD6C();
    mUnk6360.fn_803BB0E0();
    mUnk6E60.Load();
    if (GameBgm::instance_ != 0) {
        GameBgm::instance_->fn_8037D758();
    }
}

// 0x803BE850
void GameSaveData::fn_803BE850() {}

// 0x803BE854
int GameSaveData::fn_803BE854() const {
    if (lbl_8087DD64 >= 12 && mCrc != CalcCrc()) {
        return 1;
    }
    return 0;
}

GameSaveDataHeader::GameSaveDataHeader() : mIsValid(0) {}

// 0x803BE8C0
void GameSaveDataHeader::Create(const GameSaveData& data, const OSCalendarTime& time) {
    mIsValid = 1;
    mVersion = VERSION;
    mTime = time;
    mMapNo = data.mMap.mMapNo;
    mUnk70 = data.mUnk9E60.mUnk94C8;
    mSceneNo = data.mMap.mSceneNo;
    mUnk78 = data.mMap.mGlobalFlag[283];
    mUnk7C = data.mMap.mGlobalFlag[285];
    mUnk80 = Config::instance_->mUnk194 != 0;
    int num = 0;
    mMembers.Clear();
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        mMembers.mMembers[num].mCharaId = player->mCharaId;
        mMembers.mMembers[num].mLevel = player->mStatus.mUnkE8.mUnk78;
        num++;
        if (num >= MEMBER_MAX) {
            break;
        }
    }
    fn_803BEA7C();
}

// 0x803BEA08
void GameSaveDataHeader::SetMembers(GameSaveDataHeader& other) {
    for (int i = 0; i < MEMBER_MAX; i++) {
        mMembers.mMembers[i].mCharaId = other.mMembers.mMembers[i].mCharaId;
        mMembers.mMembers[i].mLevel = other.mMembers.mMembers[i].mLevel;
    }
}

// 0x803BEA7C
void GameSaveDataHeader::fn_803BEA7C() {
    mCrc = fn_800DC500((const unsigned char*)this, (const unsigned char*)&mCrc - (const unsigned char*)this);
}

// 0x803BEAB4
int GameSaveDataHeader::IsEnable() const {
    if (Config::instance_->mUnk194 != 0) {
        return mIsValid != 0 && mVersion >= 9 && mUnk80 != 0;
    }
    if (mVersion >= 9) {
        return mIsValid != 0 && mVersion >= 6 && mUnk80 == 0;
    }
    return mIsValid != 0 && mVersion >= 6;
}

// 0x803BEB54
int GameSaveDataHeader::fn_803BEB54() const {
    if (mVersion >= 13 && mCrc != fn_800DC500((const unsigned char*)this, (const unsigned char*)&mCrc - (const unsigned char*)this)) {
        return 1;
    }
    return 0;
}
