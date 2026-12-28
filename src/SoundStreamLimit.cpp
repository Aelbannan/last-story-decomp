// The name of the file is descriptive.
#include "Event/Manager.h"
#include "GameSoundControl.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "SoundStreamLimit.h"
#include "atn/AudioDevice.h"
#include "atn/SoundManager.h"

int CanPlaySound(const char* name, int category, int active) {
    if (name == 0) {
        return 1;
    }
    if (atn::AudioDevice::instance_ == 0 || atn::SoundManager::instance_ == 0) {
        return 1;
    }
    if ((GameTask::instance_ == 0 || GameTask::instance_->GetCurrentMap() == 0) &&
        (Event::Manager::s_Instance == 0 || Event::Manager::s_Instance->GetCurrentSequence() == 0)) {
        return 1;
    }
    unsigned int sound = atn::AudioDevice::instance_->GetSoundId(name);
    if (sound == 0 || !atn::AudioDevice::instance_->IsStreamSound(sound)) {
        return 1;
    }

    int num[9];
    for (int i = 0; i < 9; i++) {
        if (i == 1) {
            num[i] = atn::SoundManager::instance_->GetStreamSoundNum(i, 1);
        } else {
            num[i] = atn::SoundManager::instance_->GetStreamSoundNum(i, 0);
        }
    }

    if (IsTownLikeMap(0, 0, 0) == 0) {
        switch (category) {
            case 1:
                if (num[1] > 1) {
                    return 0;
                }
                if (num[1] == 1) {
                    if (active != 1) {
                        return 0;
                    }
                    if (num[2] + num[7] + num[3] > 1) {
                        return 0;
                    }
                }
                break;
            case 2:
                if (num[2] > 1) {
                    return 0;
                }
                if (num[2] == 1) {
                    if (active != 1) {
                        return 0;
                    }
                    if (num[1] + num[7] + num[3] > 1) {
                        return 0;
                    }
                }
                break;
            case 3:
                if (num[3] + num[4] + num[7] > 1) {
                    return 0;
                }
                break;
            case 4:
            case 7:
                if (num[3] + num[4] + num[7] > 0) {
                    if (category == 4) {
                        atn::SoundManager::instance_->StopSoundStream(3, 0);
                        atn::SoundManager::instance_->StopSoundStream(4, 0);
                        atn::SoundManager::instance_->StopSoundStream(7, 0);
                    } else {
                        return 0;
                    }
                }
                break;
            case 8:
                if (num[8] >= GameVoice::GetMax()) {
                    return 0;
                }
                break;
        }
    } else {
        switch (category) {
            case 1:
                if (num[1] > 0) {
                    return 0;
                }
                if (num[2] > 1) {
                    return 0;
                }
                break;
            case 2:
                if (num[2] + num[1] > 1) {
                    return 0;
                }
                if (num[2] == 1 && active != 1) {
                    return 0;
                }
                break;
            case 8:
                if (num[8] > GameVoice::GetMax()) {
                    return 0;
                }
                break;
        }
    }
    return 1;
}
