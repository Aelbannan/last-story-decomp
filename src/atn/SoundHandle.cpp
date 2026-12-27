#include "atn/SoundHandle.h"

#include "atn/SoundCore.h"

extern const atn::Vector3 lbl_807C7030;  // zero vector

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

void SoundHandle::operator=(const SoundHandle& other) {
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

int SoundHandle::fn_800CB4A4() const {
    return mCore != 0 ? (mCore->mFlags >> 3) & 1 : 0;
}

bool SoundHandle::fn_800CB4C4() const {
    return mCore != 0 ? mCore->mUnkA0 != 0 : false;
}

int SoundHandle::fn_800CB4EC() {
    return mCore != 0 ? mCore->fn_800CA028() : 0;
}

void SoundHandle::fn_800CB504() {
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

bool SoundHandle::fn_800CB58C() const {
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

void SoundHandle::fn_800CB69C(float value, int frame) {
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
    return mCore != 0 ? mCore->mActor.GetPosition() : lbl_807C7030;
}

void SoundHandle::SetPosition(const Vector3& position) {
    if (mCore != 0) {
        mCore->fn_800CA7E8(position);
    }
}

unsigned int SoundHandle::fn_800CB6F8() const {
    return mCore != 0 ? mCore->mSoundId : 0;
}

}  // namespace atn
