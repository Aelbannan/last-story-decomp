#include "PickTask.h"

#include "BattleCharaTask.h"
#include "BattleTask.h"
#include "ChaseManager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"
#include "atn/ColliBox.h"
#include "atn/ColliUtil.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"

#include <string.h>

PickTask* PickTask::instance_ = 0;

// 0x8075E438, name descriptive: sounds of the changes
static const char* const sPickSe[4] = {
    "SE_UI001_019",
    "SE_UI001_020",
    "SE_UI001_021",
    "SE_UI001_022",
};

inline PickTask::PickTask(atn::Task* parent) : atn::Task(parent) {
    memset(mFlags, 0, sizeof(mFlags));
}

PickTask* PickTask::SetTask(atn::Task* parent) {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_3, "", "", 0) PickTask(parent);
    }
    return instance_;
}

PickTask::~PickTask() {
    instance_ = 0;
}

bool PickTask::Query() {
    return IsChildTaskAllQueried() != 0;
}

void PickTask::LoopExecute() {
    if (GameTask::instance_ != 0 && GameTask::instance_->mState != GameTask::STATE_PLAY) {
        return;
    }
    if (ChaseManager::sInstance->GetState() != ChaseManager::STATE_STOPPED) {
        return;
    }
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
    if (player == 0) {
        return;
    }
    int playerIndex = BattleTask::instance_->GetCharaIndex(player);
    if (playerIndex < 0) {
        return;
    }

    bool playerFlag = player->GetHide() == 1;
    memset(mFlags, 0, sizeof(mFlags));

    int charaNum = MIN(BattleTask::instance_->GetCharaNum(), CHARA_MAX);

    int activeCount = 0;
    for (int i = 0; i < charaNum; i++) {
        BattleCharaTask* chara = BattleTask::instance_->GetHate()[i].mChara;
        if (chara != 0 && chara->mType == CharaTask::TYPE_ENEMY && chara->IsActiveChara() && !chara->IsUntargetable() &&
            chara->mAIData.mBattleMode > 0 &&
            chara->mAIData.mPick.HasState()) {
            float warnRadius = chara->mAIData.mPick.mWarnRadius;
            float sightRadius = chara->mAIData.mPick.mSightRadius;

            for (int j = 0; j < charaNum; j++) {
                if (i == j) {
                    continue;
                }
                BattleCharaTask* other = BattleTask::instance_->GetHate()[j].mChara;
                if (other != 0 && (other->mType == CharaTask::TYPE_ENEMY || other->mType == CharaTask::TYPE_PLAYER) &&
                    other->IsActiveChara() && !other->IsUntargetable() &&
                    other->mAIData.mBattleMode > 0 &&
                    (other->mAIData.mPick.HasState() || other->mType == CharaTask::TYPE_PLAYER)) {
                    atn::Vector3 diff = other->mPosition - chara->mPosition;
                    float distSq = diff.GetSquareLength();
                    if (distSq > 0.0f) {
                        diff.Normalize();
                    }

                    if (distSq < sightRadius * sightRadius) {
                        if (diff.Dot(chara->GetFront()) >= 0.5f &&
                            (!other->mHide || diff.Dot(other->GetFront()) > 0.0f)) {
                            if (gColliList->FindSegmentHitPosition(0, chara->mColliCapsule.mShape.mEnd,
                                                                     other->mColliCapsule.mShape.mEnd, 0x80000000, 0, 0) == 0) {
                                mFlags[i][j] |= 1;
                            }
                        }
                    }

                    if (distSq < warnRadius * warnRadius) {
                        mFlags[i][j] |= 2;
                    }
                }
            }
            activeCount++;
        }
    }

    for (int i = 0; i < charaNum; i++) {
        BattleCharaTask* chara = BattleTask::instance_->GetHate()[i].mChara;
        PickData& pick = chara->mAIData.mPick;
        if (!chara->IsLiving() || chara->mType != CharaTask::TYPE_ENEMY || chara->mAIData.mBattleMode <= 0) {
            pick.mFirstState = 0;
            continue;
        }
        if (chara->mStatus.CheckCondition(CharaStatus::COND_SLEEP) ||
            chara->mStatus.CheckCondition(CharaStatus::COND_STONE)) {
            pick.mFirstState = 0;
            continue;
        }
        if (pick.mState == 0) {
            continue;
        }

        int prevFirstState = pick.mFirstState;
        int safe = 0;
        int prevBit1 = pick.IsSafe();
        pick.mFirstState = pick.mState;

        if (pick.mSightRadius > 0.0f) {
            safe = 1;
            for (int j = 0; j < charaNum; j++) {
                if (GetFlags(j, i) != 0) {
                    safe = 0;
                    break;
                }
            }
        }

        if (pick.mSafeAreaId > 0 || pick.mUnsafeAreaId > 0) {
            GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
            if (scene != 0) {
                int inSafe = 0;
                int inUnsafe = 0;
                for (unsigned int j = 0; j < scene->mAiAreaList.size(); j++) {
                    const gs::AiArea& area = scene->mAiAreaList[j];
                    if (area.mAreaID == pick.mSafeAreaId || area.mAreaID == pick.mUnsafeAreaId) {
                        const atn::Sphere& sphere = chara->mColliSphere;
                        atn::Box box;
                        box.mMatrix.SetIdentity();
                        box.mMatrix.RotateY(area.mRotationY);
                        box.mMatrix.SetTranslation(area.mPosition + atn::Vector3(0.0f, area.mSize.y, 0.0f));
                        box.mHalfSize = area.mSize;
                        box.mHalfSize.y += 10.0f;
                        if (atn::IsOverlap(sphere, box)) {
                            if (area.mAreaID == pick.mSafeAreaId) {
                                inSafe = 1;
                                break;
                            }
                            inUnsafe = 1;
                        }
                    }
                }
                if (inSafe != 0) {
                    safe = 1;
                } else if (inUnsafe != 0) {
                    safe = 0;
                }
            }
        }

        if (safe == 0 && GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0xD8) == 1 && activeCount == 1) {
            if ((player->mPosition - chara->mPosition).GetSquareLength() < 4900.0f) {
                safe = 1;
            }
        }

        if (safe != 0) {
            pick.mFlags |= 2;
        } else {
            pick.mFlags &= ~2;
        }

        if (prevFirstState != pick.mFirstState) {
            switch (pick.mFirstState) {
                case 3:
                case 4:
                case 5:
                case 6:
                    if (prevFirstState < 3 || prevFirstState > 6) {
                        atn::SE::Play(sPickSe[0], 1.0f, 0, -1);
                    }
                    break;
                case 1:
                    if ((pick.mFlags & 4) != 4) {
                        atn::SE::Play(sPickSe[1], 1.0f, 0, -1);
                    }
                    break;
            }
        }

        if (pick.mFirstState != 1 && pick.mFirstState != 2 && prevBit1 == 0 && pick.IsSafe()) {
            atn::SE::Play(sPickSe[2], 1.0f, 0, -1);
        }

        atn::Vector3 toPlayer = player->mPosition - chara->mPosition;
        float playerDistSq = toPlayer.GetSquareLength();
        if (playerDistSq > 0.0f) {
            toPlayer.Normalize();
        }

        float nearRadius = 5.0f + (chara->GetCollisionRadius() + player->GetCollisionRadius());
        bool isInactive = pick.fn_8011D21C() == 1;
        bool isAlertState = 4 <= pick.mState && pick.mState <= 6;
        bool isState4Or5 = 4 <= pick.mState && pick.mState <= 5;
        bool inNear = playerDistSq < nearRadius * nearRadius;
        bool inDetect = playerDistSq < pick.mDetectRadius * pick.mDetectRadius;
        int seesPlayer = GetFlags(i, playerIndex) & 1;
        int spottedByAlly = 0;
        int spottedPlayer = 0;

        if (player->GetCtrlMode() == CharaTask::CONTROL_MODE_PROGRAM &&
            (player->GetCtrlModeSub() == CharaTask::CTRL_SUB_DASH_ATTACK ||
             player->GetCtrlModeSub() == CharaTask::CTRL_SUB_JUMP_ATTACK)) {
            playerFlag = true;
            seesPlayer = 0;
            inNear = false;
            inDetect = false;
        }

        if (!isInactive) {
            chara->mShowHateLine = 0;
            if (player->mAttractHate && seesPlayer != 0) {
                spottedPlayer = 1;
            } else if (!isState4Or5) {
                for (int j = 0; j < charaNum; j++) {
                    BattleCharaTask* ally = BattleTask::instance_->GetHate()[j].mChara;
                    int allyState = ally->mAIData.mPick.mState;
                    if (chara == ally || !ally->IsLiving() || ally->IsUntargetable() || !ally->IsSameSide(chara, 1) ||
                        ally->mAIData.mBattleMode <= 0) {
                        continue;
                    }
                    if (pick.mSightRadius > 0.0f) {
                        if (!ally->mAIData.mPick.HasState()) {
                            continue;
                        }
                        if (allyState == 2 || allyState == 3) {
                            continue;
                        }
                        if (allyState == 1 && GetFlags(i, j) != 0) {
                            spottedByAlly = 1;
                            break;
                        }
                        if (!isAlertState && 4 <= allyState && allyState <= 5 && (GetFlags(i, j) & 1) == 1) {
                            spottedByAlly = 1;
                            break;
                        }
                    } else {
                        if (ally->mAIData.mPick.HasState() && allyState == 1 && !isAlertState &&
                            (GetFlags(i, j) & 2) == 2) {
                            spottedByAlly = 1;
                            break;
                        }
                    }
                }
            }
        }

        if ((inDetect && !playerFlag) || inNear) {
            spottedPlayer = 1;
        }

        switch (pick.mState) {
            case 2:
                if (seesPlayer != 0 || spottedByAlly != 0) {
                    pick.SetState(chara, 3);
                }
                break;
            case 3:
                if (spottedByAlly != 0) {
                    pick.SetState(chara, 4);
                } else if (seesPlayer == 0) {
                    pick.SetState(chara, 2);
                } else if (seesPlayer != 0) {
                    // Inferred: this test is always true here and leaves no instructions. But the compiler then joins the
                    // two tests and does not optimise the loop around them, as in the game.
                    pick.mSightFrame++;
                    if (pick.mSightFrame > 150) {
                        spottedPlayer = 1;
                    }
                }
                break;
            case 4:
                if (seesPlayer != 0) {
                    spottedPlayer = 1;
                } else if (chara->mPointMove.mIsStopped != 0) {
                    pick.SetState(chara, 5);
                } else {
                    if (seesPlayer != 0) {
                        pick.mSightFrame++;
                    } else if (pick.mSightFrame > 0) {
                        int val = pick.mSightFrame - 3;
                        pick.mSightFrame = val > 0 ? val : 0;
                    }
                    if (pick.mSightFrame > 150) {
                        spottedPlayer = 1;
                    }
                }
                break;
            case 5:
                if (seesPlayer != 0) {
                    spottedPlayer = 1;
                } else if (chara->mCtrlMode != CharaTask::CONTROL_MODE_PROGRAM) {
                    pick.SetState(chara, 6);
                }
                break;
            case 6:
                if (spottedByAlly != 0) {
                    pick.SetState(chara, 4);
                } else if (seesPlayer != 0) {
                    spottedPlayer = 1;
                } else if (chara->mPointMove.mIsStopped != 0) {
                    pick.SetState(chara, 2);
                }
                break;
            case 1:
                pick.mFoundFrame++;
                break;
        }

        if (pick.mState != 1 && spottedPlayer != 0) {
            pick.CountUp(chara, inNear);
        }
    }
}
