#include "atn/SE.h"

#include "atn/AudioDevice.h"
#include "atn/SoundCore.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"

namespace atn {
namespace SE {

int LoadBank(const char* name) {
    if (AudioDevice::instance_->HasGroup(name) && SoundManager::instance_ != 0 &&
        SoundManager::instance_->mUnk34B8 != 0) {
        return AudioDevice::instance_->LoadBank(name);
    }
    return 0;
}

int IsLoadingBank(const char* name) {
    return AudioDevice::instance_->IsLoadingBank(name);
}

int fn_800C3118(const char* name) {
    return AudioDevice::instance_->IsLoadedBank(name);
}

void ReleaseBank(const char* name) {
    if (AudioDevice::instance_->HasGroup(name)) {
        AudioDevice::instance_->ReleaseBank(name);
    }
}

void fn_800C317C() {
    AudioDevice::instance_->ReleaseBankAll();
}

int fn_800C3184(const char* name) {
    if (AudioDevice::instance_->HasGroup(name)) {
        return AudioDevice::instance_->fn_800496C0(name);
    }
    return 0;
}

int fn_800C31E4() {
    return AudioDevice::instance_->fn_800498A4();
}

void fn_800C31EC() {
    AudioDevice::instance_->ReleaseOneFile();
}

SoundHandle Play(const char* name, float volume, int startOffset, int player) {
    SoundHandle handle;
    if (!AudioDevice::instance_->IsOpen() || SoundManager::instance_ == 0 || !IsNotEmpty(name)) {
        return handle;
    }
    return Play(AudioDevice::instance_->GetSoundId(name), volume, startOffset, -1);
}

SoundHandle Play(unsigned int sound, float volume, int startOffset, int player) {
    SoundHandle handle;
    if (AudioDevice::instance_->IsOpen() && SoundManager::instance_ != 0) {
        if (sound == 0) {
            return handle;
        }
        SoundCore* core = SoundManager::instance_->GetEmptySoundBuffer(sound);
        if (core == 0) {
            return handle;
        }
        core->mUnkA8 = SoundManager::instance_->GetPlayerParam(player >= 0 ? player : 1);
        core->SetStartOffset(startOffset);
        core->fn_800C9010(sound);
        core->SetVolume(volume, 0);
        if (SoundManager::instance_->mSoundFx2DEnabled != 0) {
            core->SetFxSend(1.0f, 1.0f, 1.0f);
        } else {
            core->SetFxSend(0.0f, 0.0f, 0.0f);
        }
        float level = AudioDevice::instance_->fn_80049E44(core);
        if (SoundManager::instance_->fn_800D0C1C(core, level) == 0) {
            core->mHandle.Stop(0);
            return handle;
        }
        SoundManager::instance_->fn_800D19FC(core, level);
        handle.Set(core);
    }
    return handle;
}

SoundHandle Play(const char* name, const Vector3& position, float volume, int startOffset, int player) {
    SoundHandle handle;
    if (AudioDevice::instance_->IsOpen() && SoundManager::instance_ != 0) {
        if (!IsNotEmpty(name)) {
            return handle;
        }
        SoundCore* core = SoundManager::instance_->GetEmptySoundBuffer(AudioDevice::instance_->GetSoundId(name));
        if (core == 0) {
            return handle;
        }
        core->mUnkA8 = SoundManager::instance_->GetPlayerParam(player >= 0 ? player : 1);
        core->SetStartOffset(startOffset);
        if (SoundManager::instance_->m3DSoundEnabled != 0) {
            core->fn_800C8BA4(name, position);
        } else {
            core->fn_800C8780(name);
        }
        core->SetVolume(volume, 0);
        core->SetFxSend(1.0f, 1.0f, 1.0f);
        if (AudioDevice::instance_->fn_80049C3C(name) != 0) {
            core->SetFxSend(0.0f, 0.0f, 0.0f);
        }
        float level = AudioDevice::instance_->fn_80049E44(core);
        if (SoundManager::instance_->fn_800D0C1C(core, level) == 0) {
            core->mHandle.Stop(0);
            return handle;
        }
        SoundManager::instance_->fn_800D19FC(core, level);
        handle.Set(core);
    }
    return handle;
}

}  // namespace SE
}  // namespace atn
