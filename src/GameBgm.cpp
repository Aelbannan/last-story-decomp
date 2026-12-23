#include "GameBgm.h"

#include "Config.h"
#include "EnvSeManager.h"
#include "GameTask.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "MP/Manager2.h"
#include "atn/AudioDevice.h"
#include "atn/MemoryManager.h"
#include "atn/SoundCore.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "db/BgmIdTable.h"

// Saves the position of up to four pieces of music. The class name is unknown.
class Singleton8087F480 {
public:
    int fn_803CE074(unsigned int sound) const;            // the saved position in ms, or -1
    int fn_803CE0B4(unsigned int sound, int position);
};

extern "C" {
extern Singleton8087F480* lbl_8087F480;

int fn_803CE160(int, int, int);
int fn_803CE278(int, int, int);
int fn_805A38F4(const char* name, int, int);
}

// Numbers of the music for the numbers 1 to 6 of ChangeBgm (0x8074DFD0). The name is descriptive.
static const int sBgmNumbers[7] = {0, 101, 201, 3, 4, 301, 6};

// 0x8037C71C: name of the music. Some numbers are replaced while Config +0x15C is set and in the later chapters.
static const char* fn_8037C71C(int number) {
    const char* name = fn_80207EE8(number);
    if (Config::instance_->mUnk15C) {
        switch (number) {
        case 101:
        case 102:
        case 105:
        case 108:
        case 109:
        case 401:
            name = fn_80207EE8(9991);
            break;
        case 104:
        case 106:
        case 107:
        case 201:
            name = fn_80207EE8(9994);
            break;
        }
    }
    if (GameTask::instance_) {
        int scene = GameTask::instance_->mSceneNo;
        if (0 <= scene && scene < 400000) {
            if (number == 401) {
                name = fn_80207EE8(402);
            }
        }
        if (400000 <= scene && scene < 600000) {
            if (number == 401) {
                name = fn_80207EE8(403);
            }
        }
        if (scene >= 600000) {
            if (GameTask::instance_->GetCurrentMap() && GameTask::instance_->GetCurrentMap()->mType == 1) {
                if (number == 401 || number == 501) {
                    name = fn_80207EE8(404);
                }
            } else if (number == 401 || number == 501) {
                name = fn_80207EE8(1262);
            }
        }
    }
    return name;
}

GameBgm* GameBgm::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_10, "", "", 0) GameBgm(parent);
    }
    return instance_;
}

GameBgm::GameBgm(atn::Task* parent) : atn::Task(parent), mState(0), mUnk7C(1), mUnk80(0), mUnk84(0), mUnk88(0), mUnkE0(0.0f) {
    mUnk74[1] = &mPlayers[0];
    mUnk74[0] = &mPlayers[1];
}

GameBgm::~GameBgm() {
    for (int i = 0; i < 2; i++) {
        mPlayers[i].Stop(0);
        mPlayers[i].mUnk08.Release();
    }
    instance_ = 0;
}

bool GameBgm::Query() {
    if (IsChildTaskAllQueried()) {
        mState = 7;
        return true;
    }
    return false;
}

inline void GameBgm::StopPlayer(atn::Bgm* player, int frame) {
    if (player == 0) {
        return;
    }
    if (lbl_8087F480 != 0 && player->mUnk08.GetCore() != 0 && player->HasFlag(1)) {
        int position = player->mUnk08.GetCore()->GetPlayBufferPositionMsec() + frame * 1000 / 30;
        if (position > player->mUnk08.GetCore()->GetPlayBufferEndPositionMsec()) {
            position -= player->mUnk08.GetCore()->GetPlayBufferEndPositionMsec();
        }
        Singleton8087F480* positions = lbl_8087F480;
        positions->fn_803CE0B4(player->mUnk08.fn_800CB6F8(), position);
    }
    player->Stop(frame);
}

void GameBgm::LoopExecute() {
    if (mUnk84 != 0 && (mState == 6 || mState == 7)) {
        mUnk84 = 0;
        mUnk88 = 1;
        mState = 1;
    }
    if (mState == 1) {
        if (mUnk88 != 0) {
            mUnk88 = 0;
            mUnk74[1] = &mPlayers[mUnk7C];
            mUnk7C = (mUnk7C + 1) % 2;
            mUnk74[0] = &mPlayers[mUnk7C];
            mPrevious = mCurrent;
            mCurrent = mNext;
        }
        if (mCurrent.mCrossFade != 0) {
            if (fn_805A38F4(mCurrent.mName, 1, 1) != 0) {
                mUnk74[0]->mUnk10 |= mCurrent.mUnk18 != 0;
                fn_8037D274(mUnk74[0], mCurrent.mName);
                mState = 2;
            }
        } else {
            if (mCurrent.mNumber <= 0 && EnvSeManager::instance_ != 0 && mUnk80 != 0) {
                EnvSeManager::instance_->fn_80360848(1, 2, mCurrent.mFrame);
            }
            EnvSeManager* envSe = EnvSeManager::instance_;
            bool changing = false;
            if (envSe != 0 && envSe->mAreaId > 0 && envSe->IsMusicChanging()) {
                changing = true;
            }
            if (changing) {
                return;
            }
            StopPlayer(mUnk74[1], mCurrent.mFrame);
            if (mUnk74[1]->HasFlag(1)) {
                mUnk74[1]->ClearFlag(1);
            }
            mState = 3;
            if (mCurrent.mNumber <= 0 && fn_803CE160(0, 0, 0) == 0 &&
                (fn_803CE278(0, 0, 0) != 0 || mPrevious.mNumber == 103) && lbl_8087F610 == 0 &&
                EnvSeManager::instance_ != 0) {
                EnvSeManager::instance_->RestoreVolume(mCurrent.mFrame);
            }
        }
    } else if (mState == 2) {
        if (mUnk74[0]->fn_8004B0E4() == 0 && mUnk80 != 0) {
            mUnk74[0]->Start(mCurrent.mVolume, mCurrent.mFrame);
            if (mCurrent.mCrossFade != 0) {
                int frame = 15;
                if (mCurrent.mFrame > 15) {
                    frame = mCurrent.mFrame;
                }
                StopPlayer(mUnk74[1], frame);
                if (mUnk74[1]->HasFlag(1)) {
                    mUnk74[1]->ClearFlag(1);
                }
                mState = 5;
            } else {
                mState = 4;
            }
            if (EnvSeManager::instance_ != 0 && mCurrent.mNumber > 0) {
                if (fn_803CE160(0, 0, 0) != 0 || (fn_803CE278(0, 0, 0) == 0 && mCurrent.mNumber != 103) ||
                    lbl_8087F610 != 0) {
                    EnvSeManager::instance_->fn_80360848(0, 2, mCurrent.mFrame);
                } else {
                    EnvSeManager::instance_->fn_80360848(1, 2, mCurrent.mFrame);
                    EnvSeManager::instance_->ReduceVolume(mCurrent.mFrame);
                }
            }
        }
    } else if (mState == 3) {
        if (mUnk74[1]->mUnk08.fn_800CB538() == 0) {
            mUnk74[1]->mUnk08.Release();
            if (mCurrent.mNumber > 0) {
                const char* name = mCurrent.mName;
                if (fn_805A38F4(name, 1, 1) != 0) {
                    mUnk74[0]->mUnk10 |= mCurrent.mUnk18 != 0;
                    fn_8037D274(mUnk74[0], name);
                    mState = 2;
                }
            } else {
                mState = 7;
            }
        }
    } else if (mState == 4) {
        if (mUnk74[0]->mUnk08.fn_800CB538() == 0) {
            mState = 6;
        }
    } else if (mState == 5) {
        if (mUnk74[0]->mUnk08.fn_800CB538() == 0 && mUnk74[1]->mUnk08.fn_800CB538() == 0) {
            mUnk74[1]->mUnk08.Release();
            mState = 6;
        }
    } else if (mState == 6) {
        if (mUnk74[0]->mUnk08.fn_800CB58C() == 0) {
            ChangeBgm(0, 1.0f, 0, 0, 0);
            mUnk80 = 0;
        }
        if (EnvSeManager::instance_ != 0) {
            if (fn_803CE160(0, 0, 0) != 0 || (fn_803CE278(0, 0, 0) == 0 && mCurrent.mNumber != 103) ||
                lbl_8087F610 != 0) {
                if (EnvSeManager::instance_->mUnk080 == 0) {
                    EnvSeManager::instance_->fn_80360848(0, 2, mCurrent.mFrame);
                }
            } else if (EnvSeManager::instance_->mUnk080 != 0) {
                EnvSeManager::instance_->fn_80360848(1, 2, mCurrent.mFrame);
                EnvSeManager::instance_->ReduceVolume(mCurrent.mFrame);
            }
        }
    }
}

void GameBgm::fn_8037D274(atn::Bgm* player, const char* name) {
    if (player != 0) {
        int startTime = 0;
        if (mCurrent.mStartTime > 0) {
            startTime = mCurrent.mStartTime;
        }
        unsigned int sound = atn::AudioDevice::GetInstance()->fn_80049B74(name);
        if (lbl_8087F480 != 0 && player->HasFlag(1)) {
            startTime = lbl_8087F480->fn_803CE074(sound);
            if (startTime < 0) {
                startTime = 0;
            }
        }
        int previous = atn::SoundManager::instance_->mUnk34D4;
        atn::SoundManager::instance_->mUnk34D0 = 1;
        atn::SoundManager::instance_->mUnk34D4 = 1;
        atn::SoundManager::instance_->mUnk34C8 = 0;
        player->Load(name, startTime);
        atn::SoundManager::instance_->mUnk34D0 = 0;
        atn::SoundManager::instance_->mUnk34D4 = previous;
        atn::SoundManager::instance_->mUnk34C8 = 1;
    }
}

bool GameBgm::fn_8037D34C() {
    if (mUnk74[0] != 0 && mUnk74[0]->mUnk08.fn_800CB58C() != 0 && mUnk74[0]->mUnk08.fn_800CB4C4() != 0) {
        return true;
    }
    if (mUnk74[1] != 0 && mUnk74[1]->mUnk08.fn_800CB58C() != 0 && mUnk74[1]->mUnk08.fn_800CB4C4() != 0) {
        return true;
    }
    return false;
}

void GameBgm::fn_8037D3E8(int pause, unsigned int arg1, int arg2) {
    if (mUnk74[0] != 0 && mUnk74[0]->mUnk08.fn_800CB58C() != 0) {
        mUnk74[0]->mUnk08.SetPause(pause, arg1, arg2);
    }
    if (mUnk74[1] != 0 && mUnk74[1]->mUnk08.fn_800CB58C() != 0) {
        mUnk74[1]->mUnk08.SetPause(pause, arg1, arg2);
    }
}

void GameBgm::fn_8037D49C(float volume, int frame) {
    mUnkE0 = mCurrent.mVolume;
    mCurrent.mVolume = volume;
    if (mUnk74[0] != 0) {
        mUnk74[0]->mUnk08.SetVolume(volume, frame);
    }
}

int GameBgm::ChangeBgm(int number, float volume, int frame, int crossFade, int startTime) {
    if (0 < number && number <= 6) {
        number = sBgmNumbers[number];
    }
    unsigned int current = 0;
    unsigned int next = 0;
    if (atn::AudioDevice::GetInstance() != 0 && atn::SoundManager::instance_ != 0) {
        if (atn::IsNotEmpty(mCurrent.mName)) {
            current = atn::AudioDevice::GetInstance()->fn_80049B74(mCurrent.mName);
        }
        if (atn::IsNotEmpty(fn_8037C71C(number))) {
            next = atn::AudioDevice::GetInstance()->fn_80049B74(fn_8037C71C(number));
        }
    }
    if (current != next) {
        mNext.mNumber = number;
        mNext.mName = fn_8037C71C(number);
        mNext.mVolume = volume;
        mNext.mFrame = frame;
        mNext.mStartTime = startTime;
        mNext.mCrossFade = crossFade;
        if (number <= 0 || fn_803CE160(0, 0, 0) != 0) {
            mNext.mCrossFade = 0;
        }
        mNext.mUnk18 = fn_80207F34(number);
        mUnk80 = 1;
        mUnk84 = 1;
        return 1;
    }
    mCurrent.mNumber = number;
    mCurrent.mVolume = volume;
    mCurrent.mFrame = frame;
    fn_8037D49C(volume, frame);
    mUnk84 = 0;
    return 0;
}

void GameBgm::fn_8037D684(int mapType, int mapId, int mapSubId) {
    if (GameTask::instance_ == 0 || GameTask::instance_->GetCurrentMap() == 0) {
        return;
    }
    if (mUnk84 == 0 && mCurrent.mNumber > 0) {
        MapTask* map = GameTask::instance_->GetCurrentMap();
        if (mapType == map->mType && mapId == map->mId) {
            return;
        }
        if (mUnk84 == 0 && (mCurrent.mNumber == 401 || mCurrent.mNumber == 501)) {
            ChangeBgm(0, 1.0f, 45, 1, 0);
        }
    }
}

void GameBgm::fn_8037D758() {
    if (GameTask::instance_ == 0 || GameTask::instance_->mUnk10D8 == 0) {
        return;
    }
    int number = GameTask::instance_->GetGlobalFlag(911);
    float volume = GameTask::instance_->GetGlobalFlag(912) / 100.0f;
    if (number > 0) {
        ChangeBgm(number, volume, 60, 1, 0);
    }
}

void GameBgm::fn_8037D808() {
    if (GameTask::instance_ == 0 || GameTask::instance_->mUnk10D8 == 0) {
        return;
    }
    int number = 0;
    float volume = 1.0f;
    if (GameTask::instance_->mUnk10D8->mUnk140 == 0) {
        if (mUnk84 != 0) {
            number = mNext.mNumber;
            volume = mNext.mVolume;
        } else {
            number = mCurrent.mNumber;
            volume = mCurrent.mVolume;
        }
    }
    GameTask::instance_->SetGlobalFlag(911, number, 0);
    GameTask::instance_->SetGlobalFlag(912, 100.0f * volume, 0);
}
