#include "atn/SoundHandle.h"

#include "atn/SoundCore.h"
#include "atn/MathConstant.h"

namespace atn {

SoundHandle::SoundHandle() : mCore(0) {}

SoundHandle::SoundHandle(const SoundHandle& other) : mCore(0) {
    *this = other;
}

SoundHandle::~SoundHandle() {
    Release();
}

void SoundHandle::Set(SoundCore* core) {
    Release();
    mCore = core;
    if (mCore != 0) {
        mCore->mRefCount++;
    }
}

void SoundHandle::Set(const SoundHandle& other) {
    Release();
    mCore = other.mCore;
    if (mCore != 0) {
        mCore->mRefCount++;
    }
}

void SoundHandle::Release() {
    if (mCore != 0) {
        mCore->mRefCount--;
        mCore = 0;
    }
}

int SoundHandle::IsStreamSound() const {
    return mCore != 0 ? (mCore->mFlags >> 3) & 1 : 0;
}

bool SoundHandle::IsPaused() const {
    return mCore != 0 ? mCore->mPaused != 0 : false;
}

int SoundHandle::IsLoading() {
    return mCore != 0 ? mCore->fn_800CA028() : 0;
}

void SoundHandle::StartPrepared() {
    if (mCore != 0) {
        mCore->fn_800CA098();
    }
}

void SoundHandle::FadeIn(int frame) {
    if (mCore != 0) {
        mCore->mHandle.FadeIn(frame);
    }
}

bool SoundHandle::fn_800CB538() const {
    return mCore != 0 ? mCore->mHandle.GetRemainingFadeFrames() > 0 : false;
}

bool SoundHandle::IsAttachedSound() const {
    return mCore != 0 ? mCore->mHandle.IsAttachedSound() : false;
}

void SoundHandle::SetVolume(float volume, int frame) {
    if (mCore != 0) {
        mCore->SetVolume(volume, frame);
    }
}

void SoundHandle::Stop(int fadeFrames, int keep) {
    if (mCore != 0) {
        mCore->mHandle.Stop(fadeFrames);
    }
    if (keep == 0) {
        Release();
    }
}

void SoundHandle::SetPause(int pause, unsigned int arg1, int arg2) {
    if (mCore != 0) {
        mCore->fn_800CA1D4(pause, arg1, arg2);
    }
}

void SoundHandle::SetFxSend(float arg0, float arg1, float arg2) {
    if (mCore != 0) {
        mCore->SetFxSend(arg0, arg1, arg2);
    }
}

void SoundHandle::SetOutputLine(int line) {
    if (mCore != 0) {
        mCore->mHandle.SetOutputLine(line);
    }
}

void SoundHandle::SetPitch(float pitch, int frame) {
    if (mCore != 0) {
        mCore->fn_800CA42C(pitch, frame);
    }
}

void SoundHandle::SetLpf(float value, int frame) {
    if (mCore != 0) {
        mCore->fn_800CA5E8(value, frame);
    }
}

void SoundHandle::fn_800CB6B0(float distance, int arg1) {
    if (mCore != 0) {
        mCore->fn_800CA798(distance, arg1);
    }
}

const Vector3& SoundHandle::fn_800CB6C4() const {
    return mCore != 0 ? mCore->mActor.GetPosition() : constant::VEC3_ZERO;
}

void SoundHandle::SetPosition(const Vector3& position) {
    if (mCore != 0) {
        mCore->fn_800CA7E8(position);
    }
}

unsigned int SoundHandle::GetSoundId() const {
    return mCore != 0 ? mCore->mSoundId : 0;
}

}  // namespace atn
