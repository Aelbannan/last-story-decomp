#include "GameSoundControl.h"

#include "BattleTask.h"
#include "Config.h"
#include "EnvSeManager.h"
#include "Event/Manager.h"
#include "GameBgm.h"
#include "GameTask.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "atn/AudioDevice.h"
#include "atn/FadeCapture.h"
#include "atn/FadeColor.h"
#include "atn/SoundManager.h"

GameSoundControl* GameSoundControl::instance_;

GameSoundControl* GameSoundControl::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_10, "", "", 0) GameSoundControl(parent);
    }
    return instance_;
}

GameSoundControl::~GameSoundControl() {
    instance_ = 0;
}

void GameSoundControl::fn_803CDAE4() {
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_803761FC() && GameBgm::instance_ != 0) {
        int bgmNo = GameBgm::instance_->GetNumber();
        if (bgmNo <= 0 || bgmNo == 103) {
            GameBgm::instance_->ChangeBgm(101, 1.0f, 0, 1, 0);
        }
    }
}

void GameSoundControl::fn_803CDB64() {}

void GameSoundControl::fn_803CDB68() {
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_803761FC() && GameBgm::instance_ != 0) {
        BattleTask::BattlePower& power = BattleTask::instance_->mBattlePower;
        if (!power.mUnk10) {
            if (power.mEnemyNum >= 3) {
                if (power.mPlayerHp * 2 <= power.mEnemyHp) {
                    GameBgm::instance_->ChangeBgm(107, 1.0f, 0, 1, 0);
                } else {
                    GameBgm::instance_->ChangeBgm(102, 1.0f, 0, 1, 0);
                }
            } else {
                GameBgm::instance_->ChangeBgm(101, 1.0f, 0, 1, 0);
            }
        } else {
            GameBgm::instance_->ChangeBgm(201, 1.0f, 0, 1, 0);
        }
    }
}

void GameSoundControl::fn_803CDC48() {
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_803761FC() && GameBgm::instance_ != 0) {
        GameBgm::instance_->ChangeBgm(103, 1.0f, 0, 1, 0);
    }
}

void GameSoundControl::LoopExecute() {
    fn_803CDF84();

    int isSpecialMap = 0;
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        MapTask* map = GameTask::instance_->GetCurrentMap();
        if (map->GetMapType() == 2 && map->GetMapId() == 54 && map->GetMapSubId() == 1) {
            isSpecialMap = 1;
        }
    }

    int mute = 0;
    GameTask* game = GameTask::instance_;
    if (game != 0) {
        if (game->mUnk54E4 == 8 && Event::Manager::s_Instance != 0 &&
            Event::Manager::s_Instance->mSequence != 0 && Event::Manager::s_Instance->mSequence->GetState() != 10) {
            atn::FadeColor* fadeColor = game->mFadeColor;
            if (fadeColor->mActive != 0) {
                unsigned int endAlpha = fadeColor->mColorEnd >> 24;
                unsigned int startAlpha = fadeColor->mColorStart >> 24;
                if ((startAlpha > endAlpha && fadeColor->mTime - fadeColor->mStart <= 0) ||
                    (startAlpha <= endAlpha && fadeColor->mTime - fadeColor->mDuration - fadeColor->mStart >= 0)) {
                    mute = 1;
                }
            }
            atn::FadeCapture* fadeCapture = game->mFadeCapture;
            if (fadeCapture->mActive != 0) {
                unsigned int endAlpha = fadeCapture->mColorEnd >> 24;
                unsigned int startAlpha = fadeCapture->mColorStart >> 24;
                if ((startAlpha > endAlpha && fadeCapture->mTime - fadeCapture->mStart <= 0) ||
                    (startAlpha <= endAlpha &&
                     fadeCapture->mTime - fadeCapture->mDuration - fadeCapture->mStart >= 0)) {
                    mute = 1;
                }
            }
        }
        if (!game->IsQueriedTask() || game->mNextSceneInfo.mUnk2C != 0) {
            mute = 1;
        }
        if (Config::instance_->mUnk48C.fn_80124B60() != 0) {
            atn::FadeColor* fadeColor = GameTask::instance_->mFadeColor;
            if (fadeColor->mActive != 0 && (fadeColor->mDepth < -1.0f || isSpecialMap != 0)) {
                unsigned int endAlpha = fadeColor->mColorEnd >> 24;
                unsigned int startAlpha = fadeColor->mColorStart >> 24;
                if ((startAlpha > endAlpha && fadeColor->mTime - fadeColor->mStart <= 0) ||
                    (startAlpha <= endAlpha && fadeColor->mTime - fadeColor->mDuration - fadeColor->mStart >= 0)) {
                    mute = 1;
                }
            }
        }
    }

    if (atn::SoundManager::instance_ != 0) {
        if (mute != 0) {
            for (int i = 0; i < 9; i++) {
                switch (i) {
                case 1:
                case 2:
                case 4:
                case 5:
                case 7:
                    continue;
                }
                atn::SoundManager::instance_->fn_800D03AC(i, 0.0f, 5);
            }
        } else {
            for (int i = 0; i < 9; i++) {
                switch (i) {
                case 1:
                case 2:
                case 4:
                case 5:
                case 7:
                    continue;
                }
                atn::SoundManager::instance_->fn_800D03AC(i, 1.0f, 5);
            }
        }
    }
}

void GameSoundControl::fn_803CDF84() {
    if (atn::AudioDevice::instance_ == 0 || atn::SoundManager::instance_ == 0) {
        return;
    }
    if (GameTask::instance_ == 0 || GameBgm::instance_ == 0 || EnvSeManager::instance_ == 0) {
        return;
    }
    if (GameTask::instance_->fn_80375184() && GameTask::instance_->fn_803761FC() && BattleTask::instance_ != 0) {
        BattleTask::SITUATION_TYPE situation = BattleTask::instance_->mSituation;
        BattleTask::SITUATION_TYPE prevSituation = BattleTask::instance_->mPrevSituation;
        if (situation != prevSituation) {
            switch (situation) {
            case BattleTask::SITUATION_ADVANTAGE:
                GameBgm::instance_->ChangeBgm(108, 1.0f, 0, 1, 0);
                break;
            case BattleTask::SITUATION_DISADVANTAGE:
                GameBgm::instance_->ChangeBgm(107, 1.0f, 0, 1, 0);
                break;
            }
        }
    }
}

void GameSoundControl::fn_803CE070() {}

int GameSoundControl::fn_803CE074(unsigned int sound) const {
    for (const BgmPosition* it = mUnk64.begin(); it != mUnk64.end(); ++it) {
        if (it->mSoundId == sound) {
            return it->mPosition;
        }
    }
    return -1;
}

int GameSoundControl::fn_803CE0B4(unsigned int sound, int position) {
    if (mUnk64.full()) {
        return 0;
    }
    if (position >= 0) {
        for (BgmPosition* it = mUnk64.begin(); it != mUnk64.end(); ++it) {
            if (it->mSoundId == sound) {
                it->mPosition = position;
                return 1;
            }
        }
        BgmPosition entry;
        entry.mSoundId = sound;
        entry.mPosition = position;
        mUnk64.push_back(entry);
        return 1;
    }
    return 0;
}

unsigned int fn_803CE148() {
    return 0x2D5000;
}

unsigned int fn_803CE154() {
    return 0x2D5000;
}

int fn_803CE160(int mapType, int mapId, int mapSubId) {
    int result = 0;
    if (mapType <= 0 || mapId <= 0) {
        if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
            mapType = GameTask::instance_->GetCurrentMap()->GetMapType();
            mapId = GameTask::instance_->GetCurrentMap()->GetMapId();
            mapSubId = GameTask::instance_->GetCurrentMap()->GetMapSubId();
        } else if (Event::Manager::s_Instance != 0) {
            Event::Sequence* seq = Event::Manager::s_Instance->mSequence;
            if (seq != 0) {
                mapType = seq->GetMapNo().mType;
                mapId = seq->GetMapNo().mId;
                mapSubId = seq->GetMapNo().mSub;
            } else {
                return 0;
            }
        }
    }
    if (mapType == 1) {
        result = 1;
    }
    if (mapType == 2) {
        if (mapId == 16) {
            result = 1;
        } else if (mapId == 68 && mapSubId == 1) {
            result = 1;
        }
    }
    return result;
}

int fn_803CE278(int mapType, int mapId, int mapSubId) {
    int result = 1;
    if (mapType <= 0 || mapId <= 0) {
        if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
            mapType = GameTask::instance_->GetCurrentMap()->GetMapType();
            mapId = GameTask::instance_->GetCurrentMap()->GetMapId();
            mapSubId = GameTask::instance_->GetCurrentMap()->GetMapSubId();
        } else if (Event::Manager::s_Instance != 0) {
            Event::Sequence* seq = Event::Manager::s_Instance->mSequence;
            if (seq != 0) {
                mapType = seq->GetMapNo().mType;
                mapId = seq->GetMapNo().mId;
                mapSubId = seq->GetMapNo().mSub;
            } else {
                return 1;
            }
        }
    }
    if (mapType == 1) {
        result = 0;
    }
    if (mapType == 2) {
        switch (mapId) {
        case 5:
        case 6:
        case 7:
        case 13:
        case 24:
        case 35:
            break;
        case 40:
            if (mapSubId < 9 || mapSubId > 12) {
                result = 0;
            }
            break;
        case 14:
        case 29:
        case 30:
        case 31:
        case 33:
        case 34:
        case 51:
        case 60:
        case 61:
        case 66:
            if (mapSubId != 9) {
                result = 0;
            }
            break;
        default:
            result = 0;
            break;
        }
    }
    return result;
}
