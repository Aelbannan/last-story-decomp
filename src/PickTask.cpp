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

static const char* const sUnk8075E438[4] = {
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
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 != 0) {
        return;
    }
    if (ChaseManager::sInstance->GetState() != ChaseManager::STATE_0) {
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

    bool playerFlag = player->GetUnk12A4_80() == 1;
    memset(mFlags, 0, sizeof(mFlags));

    int charaNum = MIN(BattleTask::instance_->GetCharaNum(), CHARA_MAX);

    int activeCount = 0;
    for (int i = 0; i < charaNum; i++) {
        BattleCharaTask* chara = BattleTask::instance_->GetHate()[i].mChara;
        if (chara != 0 && chara->mType == 2 && chara->IsActiveChara() && !chara->IsUnkJ() && chara->mAIData.mUnkC0 > 0 &&
            chara->mAIData.mPick.fn_8011D1FC()) {
            float warnRadius = chara->mAIData.mPick.mWarnRadius;
            float sightRadius = chara->mAIData.mPick.mSightRadius;

            for (int j = 0; j < charaNum; j++) {
                if (i == j) {
                    continue;
                }
                BattleCharaTask* other = BattleTask::instance_->GetHate()[j].mChara;
                if (other != 0 && (other->mType == 2 || other->mType == 0) && other->IsActiveChara() && !other->IsUnkJ() &&
                    other->mAIData.mUnkC0 > 0 && (other->mAIData.mPick.fn_8011D1FC() || other->mType == 0)) {
                    atn::Vector3 diff = other->mPosition - chara->mPosition;
                    float distSq = diff.GetSquareLength();
                    if (distSq > 0.0f) {
                        diff.fn_800F7FF0();
                    }

                    if (distSq < sightRadius * sightRadius) {
                        if (diff.fn_801A03E8(chara->fn_8014052C()) >= 0.5f &&
                            (!other->mUnk12A4_80 || diff.fn_801A03E8(other->fn_8014052C()) > 0.0f)) {
                            if (lbl_8087EE98->fn_8004ECC0(0, chara->mColliCapsule.mShape.mEnd,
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
        CharaPickData& pick = chara->mAIData.mPick;
        if (!chara->IsUnkD() || chara->mType != 2 || chara->mAIData.mUnkC0 <= 0) {
            pick.mFirstState = 0;
            continue;
        }
        if (chara->mStatus.fn_8013A16C(0x10) || chara->mStatus.fn_8013A16C(0x40)) {
            pick.mFirstState = 0;
            continue;
        }
        if (pick.mState == 0) {
            continue;
        }

        int prevFirstState = pick.mFirstState;
        int safe = 0;
        int prevBit1 = pick.IsUnkFlag2();
        pick.mFirstState = pick.mState;

        if (pick.mSightRadius > 0.0f) {
            safe = 1;
            for (int j = 0; j < charaNum; j++) {
                if (mFlags[j][i] != 0) {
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
                for (unsigned int j = 0; j < scene->mUnkF4.size(); j++) {
                    const gs::AiArea& area = scene->mUnkF4[j];
                    if (area.mUnk24 == pick.mSafeAreaId || area.mUnk24 == pick.mUnsafeAreaId) {
                        const atn::Sphere& sphere = chara->mUnk614;
                        atn::ColliBoxBound box;
                        box.mMatrix.SetIdentity();
                        box.mMatrix.fn_80149624(area.mRotationY);
                        box.mMatrix.SetTranslation(area.mPosition + atn::Vector3(0.0f, area.mSize.y, 0.0f));
                        box.mHalfSize = area.mSize;
                        box.mHalfSize.y += 10.0f;
                        if (atn::fn_80051CD8(sphere, box)) {
                            if (area.mUnk24 == pick.mSafeAreaId) {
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
                        atn::SE::Play(sUnk8075E438[0], 1.0f, 0, -1);
                    }
                    break;
                case 1:
                    if ((pick.mFlags & 4) != 4) {
                        atn::SE::Play(sUnk8075E438[1], 1.0f, 0, -1);
                    }
                    break;
            }
        }

        if (pick.mFirstState != 1 && pick.mFirstState != 2 && prevBit1 == 0 && pick.IsUnkFlag2()) {
            atn::SE::Play(sUnk8075E438[2], 1.0f, 0, -1);
        }

        atn::Vector3 toPlayer = player->mPosition - chara->mPosition;
        float playerDistSq = toPlayer.GetSquareLength();
        if (playerDistSq > 0.0f) {
            toPlayer.fn_800F7FF0();
        }

        float nearRadius = 5.0f + (chara->GetUnk5B0() + player->GetUnk5B0());
        int isInactive = pick.fn_8011D21C() == 1;
        bool isAlertState = 4 <= pick.mState && pick.mState <= 6;
        bool isState4Or5 = 4 <= pick.mState && pick.mState <= 5;
        bool inNear = playerDistSq < nearRadius * nearRadius;
        bool inDetect = playerDistSq < pick.mDetectRadius * pick.mDetectRadius;
        int seesPlayer = mFlags[i][playerIndex] & 1;
        int spottedByAlly = 0;
        int spottedPlayer = 0;

        if (player->mCtrlMode == 6 && (player->GetUnk560() == 6 || player->GetUnk560() == 7)) {
            playerFlag = true;
            seesPlayer = 0;
            inNear = false;
            inDetect = false;
        }

        if (isInactive == 0) {
            chara->mUnk14A8_04 = 0;
            if (player->mUnk12A4_10 && seesPlayer != 0) {
                spottedPlayer = 1;
            } else if (!isState4Or5) {
                for (int j = 0; j < charaNum; j++) {
                    BattleCharaTask* ally = BattleTask::instance_->GetHate()[j].mChara;
                    int allyState = ally->mAIData.mPick.mState;
                    if (chara == ally || !ally->IsUnkD() || ally->IsUnkJ() || !ally->fn_8016F3D0(chara, 1) ||
                        ally->mAIData.mUnkC0 <= 0) {
                        continue;
                    }
                    if (pick.mSightRadius > 0.0f) {
                        if (!ally->mAIData.mPick.fn_8011D1FC()) {
                            continue;
                        }
                        if (allyState == 2 || allyState == 3) {
                            continue;
                        }
                        if (allyState == 1 && mFlags[i][j] != 0) {
                            spottedByAlly = 1;
                            break;
                        }
                        if (!isAlertState && 4 <= allyState && allyState <= 5 && (mFlags[i][j] & 1) == 1) {
                            spottedByAlly = 1;
                            break;
                        }
                    } else {
                        if (ally->mAIData.mPick.fn_8011D1FC() && allyState == 1 && !isAlertState &&
                            (mFlags[i][j] & 2) == 2) {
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
                    pick.fn_8011CD84(chara, 3);
                }
                break;
            case 3:
                if (spottedByAlly != 0) {
                    pick.fn_8011CD84(chara, 4);
                } else if (seesPlayer == 0) {
                    pick.fn_8011CD84(chara, 2);
                } else {
                    pick.mUnk02++;
                    if (pick.mUnk02 > 150) {
                        spottedPlayer = 1;
                    }
                }
                break;
            case 4:
                if (seesPlayer != 0) {
                    spottedPlayer = 1;
                } else if (chara->mPointMove.mUnk2C != 0) {
                    pick.fn_8011CD84(chara, 5);
                } else {
                    if (seesPlayer != 0) {
                        pick.mUnk02++;
                    } else if (pick.mUnk02 > 0) {
                        int val = pick.mUnk02 - 3;
                        pick.mUnk02 = val > 0 ? val : 0;
                    }
                    if (pick.mUnk02 > 150) {
                        spottedPlayer = 1;
                    }
                }
                break;
            case 5:
                if (seesPlayer != 0) {
                    spottedPlayer = 1;
                } else if (chara->mCtrlMode != 6) {
                    pick.fn_8011CD84(chara, 6);
                }
                break;
            case 6:
                if (spottedByAlly != 0) {
                    pick.fn_8011CD84(chara, 4);
                } else if (seesPlayer != 0) {
                    spottedPlayer = 1;
                } else if (chara->mPointMove.mUnk2C != 0) {
                    pick.fn_8011CD84(chara, 2);
                }
                break;
            case 1:
                pick.mUnk04++;
                break;
        }

        if (pick.mState != 1 && spottedPlayer != 0) {
            pick.mUnk04++;
            if (pick.mUnk04 >= 45 || inNear) {
                pick.fn_8011CD84(chara, 1);
            }
        }
    }
}
