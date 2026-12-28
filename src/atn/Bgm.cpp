#include "atn/Bgm.h"

#include "atn/AudioDevice.h"
#include "atn/SoundCore.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"

namespace atn {

Bgm::Bgm() : mUnk04(0), mUnk0C(0), mUnk10(0) {}

Bgm::~Bgm() {
    Stop(0);
    mUnk08.Release();
}

bool Bgm::Load(const char* name, int startTime) {
    mUnk08.Release();
    if (!AudioDevice::GetInstance()->IsOpen() || SoundManager::instance_ == 0 || !IsNotEmpty(name)) {
        return false;
    }
    SoundCore* core = SoundManager::instance_->GetEmptySoundBuffer(AudioDevice::GetInstance()->fn_80049B74(name));
    if (core == 0) {
        return false;
    }
    core->mUnkA8 = SoundManager::instance_->GetPlayerParam(mUnk0C);
    core->SetStartOffset(startTime);
    core->PrepareSound(name);
    mUnk04 = 0;
    if (core->mUnk90 == 0) {
        mUnk04 = 1;
    }
    mUnk08.Set(core);
    return mUnk04 == 1;
}

bool Bgm::fn_8004AFAC(const char* name, const Vector3& position, int startTime) {
    mUnk08.Release();
    if (!AudioDevice::GetInstance()->IsOpen() || SoundManager::instance_ == 0 || !IsNotEmpty(name)) {
        return false;
    }
    SoundCore* core = SoundManager::instance_->GetEmptySoundBuffer(AudioDevice::GetInstance()->fn_80049B74(name));
    if (core == 0) {
        return false;
    }
    core->mUnkA8 = SoundManager::instance_->GetPlayerParam(mUnk0C);
    core->SetStartOffset(startTime);
    if (SoundManager::instance_->mUnk34A0 != 0) {
        core->fn_800C97F8(name, position);
    } else {
        core->PrepareSound(name);
    }
    mUnk04 = 0;
    if (core->mUnk90 == 0) {
        mUnk04 = 1;
    }
    mUnk08.Set(core);
    return mUnk04 == 1;
}

bool Bgm::fn_8004B0E4() {
    if (mUnk08.GetCore() == 0) {
        return false;
    }
    if (mUnk04 == 1) {
        if (mUnk08.IsLoading() != 0) {
            return true;
        }
        mUnk04 = 2;
        return false;
    }
    return false;
}

bool Bgm::Start(float volume, int frame) {
    mUnk08.StartPrepared();
    mUnk08.SetVolume(volume, 0);
    mUnk08.SetFxSend(0.0f, 0.0f, 0.0f);
    mUnk08.FadeIn(frame);
    SoundManager::instance_->fn_800D19FC(mUnk08.GetCore(), 1.0f);
    return true;
}

void Bgm::Stop(int frame) {
    if (mUnk08.GetCore() != 0) {
        mUnk08.GetCore()->mHandle.Stop(frame);
    }
}

}  // namespace atn
