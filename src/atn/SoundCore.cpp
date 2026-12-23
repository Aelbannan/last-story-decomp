#include "atn/SoundCore.h"

#include "atn/AudioDevice.h"
#include "atn/ErrorMessage.h"
#include "atn/MatrixUtil.h"
#include "atn/Sound3dListener.h"

#include <nw4r/snd/snd_StrmSound.h>
#include <nw4r/snd/snd_WaveSound.h>
#include <stdio.h>

// Functions of the library that its headers do not declare or have as private.
extern "C" {
int detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
    nw4r::snd::SoundStartable* startable, nw4r::snd::SoundHandle* handle, u32 id,
    const nw4r::snd::SoundStartable::StartInfo* info);
bool ReadStrmDataInfo__Q44nw4r3snd6detail10StrmPlayerCFPQ34nw4r3snd12StrmDataInfo(
    const nw4r::snd::detail::StrmPlayer* player, nw4r::snd::StrmDataInfo* info);
u32 GetPlaySamplePosition__Q44nw4r3snd6detail10StrmPlayerCFv(const nw4r::snd::detail::StrmPlayer* player);
// Declared only for its own file (NW4R_SND_BASIC_SOUND_CPP).
void SetBiquadFilter__Q44nw4r3snd6detail10BasicSoundFif(nw4r::snd::detail::BasicSound* sound, int type, float value);
// Fill level of the buffer in percent.
float fn_8071A800(const nw4r::snd::detail::StrmPlayer* player);
// Volume of the tracks in the mask.
void fn_8071CD20(nw4r::snd::detail::StrmSound* sound, u32 trackMask, float volume, int frame);
}

namespace nw4r {
namespace snd {

// Same layout as StrmDataInfo. The name is descriptive.
struct WaveDataInfo {
    bool loopFlag;   // +0x00
    int sampleRate;  // +0x04
    u32 loopStart;   // +0x08
    u32 loopEnd;     // +0x0C
};

}  // namespace snd
}  // namespace nw4r

extern "C" {
bool fn_80722440(const nw4r::snd::detail::WsdPlayer* player, nw4r::snd::WaveDataInfo* info);
// Position in samples.
u32 fn_80722500(const nw4r::snd::detail::WsdPlayer* player);
}

namespace nw4r {
namespace snd {

// The handles of streams and waves of the library version in the game; the headers of the library
// (snd_StrmSoundHandle.h, snd_WaveSoundHandle.h) describe older ones. The names of the methods are descriptive.
class StrmSoundHandle : private ut::NonCopyable {
public:
    explicit StrmSoundHandle(SoundHandle* handle);  // 0x8071D0E0
    ~StrmSoundHandle() { DetachSound(); }

    void DetachSound();  // 0x8071D1E0

    bool IsAttachedSound() const { return mSound != NULL; }

    void SetTrackVolume(u32 trackMask, float volume, int frame) {
        if (IsAttachedSound()) {
            fn_8071CD20(mSound, trackMask, volume, frame);
        }
    }

    bool ReadStrmDataInfo(StrmDataInfo* info) const {
        return !IsAttachedSound() ? false : ReadStrmDataInfo__Q44nw4r3snd6detail10StrmPlayerCFPQ34nw4r3snd12StrmDataInfo(&mSound->mStrmPlayer, info);
    }

    u32 GetPlaySamplePosition() const {
        return !IsAttachedSound() ? -1 : GetPlaySamplePosition__Q44nw4r3snd6detail10StrmPlayerCFv(&mSound->mStrmPlayer);
    }

    float GetFilledBufferPercentage() const {
        return !IsAttachedSound() ? 0.0f : fn_8071A800(&mSound->mStrmPlayer);
    }

private:
    detail::StrmSound* mSound;  // +0x00
};

class WaveSoundHandle : private ut::NonCopyable {
public:
    explicit WaveSoundHandle(SoundHandle* handle);  // 0x80721890
    ~WaveSoundHandle() { DetachSound(); }

    void DetachSound();  // 0x80721990

    bool IsAttachedSound() const { return mSound != NULL; }

    bool ReadWaveDataInfo(WaveDataInfo* info) const {
        return !IsAttachedSound() ? false : fn_80722440(&mSound->mWsdPlayer, info);
    }

    u32 GetPlaySamplePosition() const {
        return !IsAttachedSound() ? -1 : fn_80722500(&mSound->mWsdPlayer);
    }

private:
    detail::WaveSound* mSound;  // +0x00
};

}  // namespace snd
}  // namespace nw4r

namespace atn {

namespace {

// Names of nw4r::snd::SoundStartable::StartResult.
const char* const sResultNames[] = {
    "success",
    "low priority",
    "invalid label",
    "invalid id",
    "not loaded",
    "not enough heap",
    "cannot open file",
    "not available",
    "cannot allocate track",
    "not enough instance",
    "invalid parameter",
    "invalid seq start label",
};
const char* const sUnknownResult = "";

// Strings of the check in SetBiquadFilter. Those of the library are in .data, not with the constants of the file.
char sTypeError[] = "type is out of bounds(%d); %d <= type <= %d not satisfied.";  // 0x80779570
char sSoundHandleFile[] = "SoundHandle.h";                                         // 0x807795AC

inline const char* GetResultName(int result) {
    if (nw4r::snd::SoundStartable::START_SUCCESS <= result &&
        result <= nw4r::snd::SoundStartable::START_ERR_INVALID_SEQ_START_LOCATION_LABEL) {
        return sResultNames[result];
    }
    return sUnknownResult;
}

inline void AddSoundError(int result, const char* name) {
    if (ErrorMessage::instance_ != 0) {
        char text[0x100];
        sprintf(text, "SoundError: %s [%s]", GetResultName(result), name);
        ErrorMessage::instance_->AddError(text);
    }
}

// SoundHandle::IsPrepared and SoundHandle::IsPause of the library version in the game.
inline bool IsPrepared(nw4r::snd::SoundHandle& handle) {
    return handle.IsAttachedSound() && handle.detail_GetAttachedSound()->IsPrepared();
}

inline bool IsPause(nw4r::snd::SoundHandle& handle) {
    return handle.IsAttachedSound() && handle.detail_GetAttachedSound()->IsPause();
}

// SoundHandle::SetLpfFreq of the library version in the game.
inline void SetLpfFreq(nw4r::snd::SoundHandle& handle, float freq) {
    if (handle.IsAttachedSound()) {
        handle.detail_GetAttachedSound()->SetLpfFreq(freq);
    }
}

// SoundHandle::SetBiquadFilter of the library version in the game; its header checks the type.
inline void SetBiquadFilter(nw4r::snd::SoundHandle& handle, int type, float value) {
    bool isValid = type >= 0 && type <= 127;
    if (!isValid) {
        nw4r::db::Panic(sSoundHandleFile, 128, sTypeError, type, 0, 127);
    }
    if (handle.IsAttachedSound()) {
        SetBiquadFilter__Q44nw4r3snd6detail10BasicSoundFif(handle.detail_GetAttachedSound(), type, value);
    }
}

inline Matrix3x4 LookAtMatrix(const Vector3& position, const Vector3& target, const Vector3& up) {
    Matrix3x4 result;
    C_MTXLookAt(result.m, (const Vec*)&position, (const Vec*)&up, (const Vec*)&target);
    return result;
}

}  // namespace

Sound3dListener::Sound3dListener() : mPosition(0.0f, 0.0f, 0.0f), mRotation(0.0f, 0.0f, 0.0f) {
    AudioDevice::GetInstance()->m3dManager.AddListener(&mListener);
}

Sound3dListener::~Sound3dListener() {
    AudioDevice::GetInstance()->m3dManager.RemoveListener(&mListener);
}

void Sound3dListener::fn_800C7F08(const Vector3& position, const Vector3& rotation) {
    mPosition = position;
    mRotation = rotation;
    Vector3 forward(0.0f, 0.0f, 1.0f);
    forward.fn_80011410(RotMatrixY(mRotation.y));
    Matrix3x4 matrix;
    matrix = LookAtMatrix(mPosition, mPosition + forward, Vector3(0.0f, 1.0f, 0.0f));
    mListener.SetMatrix((const nw4r::math::MTX34&)matrix);
}

inline Sound3dActor::Sound3dActor() : mActor(AudioDevice::GetInstance()->mPlayer, AudioDevice::GetInstance()->m3dManager) {}

Sound3dActor::~Sound3dActor() {}

inline nw4r::snd::SoundStartable::StartResult Sound3dActor::StartSound(nw4r::snd::SoundHandle* handle,
                                                                       unsigned int sound) {
    AudioDevice::GetInstance()->fn_80049E3C(sound);
    nw4r::snd::SoundStartable::StartInfo info;
    info.enableFlag = 0;
    info.seqSoundInfo.seqDataAddress = 0;
    info.seqSoundInfo.startLocationLabel = 0;
    info.startOffset = mStartOffset;
    info.enableFlag |= nw4r::snd::SoundStartable::StartInfo::ENABLE_START_OFFSET;
    info.startOffsetType = nw4r::snd::SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC;
    return mActor.detail_StartSound(handle, sound - 1, &info);
}

inline nw4r::snd::SoundStartable::StartResult Sound3dActor::PrepareSound(nw4r::snd::SoundHandle* handle,
                                                                         unsigned int sound) {
    AudioDevice::GetInstance()->fn_80049E3C(sound);
    nw4r::snd::SoundStartable::StartInfo info;
    info.enableFlag = 0;
    info.seqSoundInfo.seqDataAddress = 0;
    info.seqSoundInfo.startLocationLabel = 0;
    info.startOffset = mStartOffset;
    info.enableFlag |= nw4r::snd::SoundStartable::StartInfo::ENABLE_START_OFFSET;
    info.startOffsetType = nw4r::snd::SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC;
    return (nw4r::snd::SoundStartable::StartResult)
        detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
            &mActor, handle, sound - 1, &info);
}

SoundCore::SoundCore()
    : mUnk90(-1), mSoundId(0), mFlags(0), mUnkA0(0), mRefCount(0), mUnkA8(0), mUnkAC(0), mUnkB0(0), mUnkB4(0),
      mVolume(1.0f), mPitch(1.0f), mLpf(0.0f), mFilterType(0), mFilterValue(0.0f), mUnkE8(0), mPitchFader(1.0f),
      mLpfFader(0.0f), mFilterFader(0.0f) {}

SoundCore::~SoundCore() {
    fn_800C82A0(true);
}

bool SoundCore::fn_800C8278() const {
    return mRefCount <= 0 && !mHandle.IsAttachedSound();
}

void SoundCore::fn_800C82A0(bool release) {
    if (release) {
        mHandle.Stop(0);
    }
    mHandle.DetachSound();
    mFlags = 0;
    mUnkA0 = 0;
    mRefCount = 0;
}

void SoundCore::fn_800C82FC() {
    mPitchFader.Update();
    mLpfFader.Update();
    mFilterFader.Update();
    mHandle.SetPitch(mPitchFader.GetValue());
    SetLpfFreq(mHandle, mLpfFader.GetValue());
    atn::SetBiquadFilter(mHandle, mFilterType, mFilterFader.GetValue());
    if (m3dParam.mIs3d) {
        m3dParam.mPosition = mActor.GetPosition();
    }
}

void SoundCore::fn_800C8780(const char* name) {
    unsigned int sound = AudioDevice::GetInstance()->fn_80049B74(name);
    if (sound != 0) {
        nw4r::snd::SoundStartable::StartInfo info;
        info.enableFlag = 0;
        info.seqSoundInfo.seqDataAddress = 0;
        info.seqSoundInfo.startLocationLabel = 0;
        info.startOffset = mStartOffset;
        info.enableFlag |= nw4r::snd::SoundStartable::StartInfo::ENABLE_START_OFFSET;
        info.startOffsetType = nw4r::snd::SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC;
        AudioDevice::GetInstance()->fn_80049E3C(sound);
        mUnk90 = AudioDevice::GetInstance()->fn_80049AE4(&mHandle, sound, &info);
        if (mUnk90 != nw4r::snd::SoundStartable::START_SUCCESS) {
            AddSoundError(mUnk90, AudioDevice::GetInstance()->fn_80049CDC(sound));
        }
        mFlags = 0;
        SetFxSend(0.0f, 0.0f, 0.0f);
        fn_800CA42C(1.0f, 0);
        fn_800CA5E8(0.0f, 0);
        SetBiquadFilter(0, 0.0f, 0);
        if (mHandle.IsAttachedSound()) {
            mHandle.detail_GetAttachedSound()->GetOutputLine();
        }
        fn_800CA798(0.0f, 0);
        SetStartOffset(0);
        mSoundId = sound;
        if (AudioDevice::GetInstance()->fn_80049B2C(sound)) {
            mFlags |= 8;
        }
    } else {
        AddSoundError(nw4r::snd::SoundStartable::START_ERR_INVALID_LABEL_STRING, name);
    }
}

void SoundCore::fn_800C8BA4(const char* name, const Vector3& position) {
    unsigned int sound = AudioDevice::GetInstance()->fn_80049B74(name);
    if (sound != 0) {
        fn_800CA7E8(position);
        mActor.mStartOffset = mStartOffset;
        mUnk90 = mActor.StartSound(&mHandle, sound);
        if (mUnk90 != nw4r::snd::SoundStartable::START_SUCCESS) {
            AddSoundError(mUnk90, AudioDevice::GetInstance()->fn_80049CDC(sound));
        }
        mFlags = 0;
        SetFxSend(0.0f, 0.0f, 0.0f);
        fn_800CA42C(1.0f, 0);
        fn_800CA5E8(0.0f, 0);
        SetBiquadFilter(0, 0.0f, 0);
        if (mHandle.IsAttachedSound()) {
            mHandle.detail_GetAttachedSound()->GetOutputLine();
        }
        fn_800CA798(0.0f, 0);
        SetStartOffset(0);
        mSoundId = sound;
        mFlags |= 2;
        if (AudioDevice::GetInstance()->fn_80049B2C(sound)) {
            mFlags |= 8;
        }
    } else {
        AddSoundError(nw4r::snd::SoundStartable::START_ERR_INVALID_LABEL_STRING, name);
    }
}

void SoundCore::fn_800C9010(unsigned int sound) {
    nw4r::snd::SoundStartable::StartInfo info;
    info.enableFlag = 0;
    info.seqSoundInfo.seqDataAddress = 0;
    info.seqSoundInfo.startLocationLabel = 0;
    info.startOffset = mStartOffset;
    info.enableFlag |= nw4r::snd::SoundStartable::StartInfo::ENABLE_START_OFFSET;
    info.startOffsetType = nw4r::snd::SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC;
    AudioDevice::GetInstance()->fn_80049E3C(sound);
    mUnk90 = AudioDevice::GetInstance()->fn_80049AE4(&mHandle, sound, &info);
    if (mUnk90 != nw4r::snd::SoundStartable::START_SUCCESS) {
        AddSoundError(mUnk90, AudioDevice::GetInstance()->fn_80049CDC(sound));
    }
    mFlags = 0;
    SetFxSend(0.0f, 0.0f, 0.0f);
    fn_800CA42C(1.0f, 0);
    fn_800CA5E8(0.0f, 0);
    SetBiquadFilter(0, 0.0f, 0);
    if (mHandle.IsAttachedSound()) {
        mHandle.detail_GetAttachedSound()->GetOutputLine();
    }
    fn_800CA798(0.0f, 0);
    SetStartOffset(0);
    mSoundId = sound;
    if (AudioDevice::GetInstance()->fn_80049B2C(sound)) {
        mFlags |= 8;
    }
}

void SoundCore::PrepareSound(const char* name) {
    unsigned int sound = AudioDevice::GetInstance()->fn_80049B74(name);
    if (sound != 0) {
        nw4r::snd::SoundStartable::StartInfo info;
        info.enableFlag = 0;
        info.seqSoundInfo.seqDataAddress = 0;
        info.seqSoundInfo.startLocationLabel = 0;
        info.startOffset = mStartOffset;
        info.enableFlag |= nw4r::snd::SoundStartable::StartInfo::ENABLE_START_OFFSET;
        info.startOffsetType = nw4r::snd::SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC;
        AudioDevice::GetInstance()->fn_80049E3C(sound);
        mUnk90 = AudioDevice::GetInstance()->fn_80049B08(&mHandle, sound, &info);
        if (mUnk90 != nw4r::snd::SoundStartable::START_SUCCESS) {
            AddSoundError(mUnk90, AudioDevice::GetInstance()->fn_80049CDC(sound));
        }
        mFlags = 0;
        SetFxSend(0.0f, 0.0f, 0.0f);
        fn_800CA42C(1.0f, 0);
        fn_800CA5E8(0.0f, 0);
        SetBiquadFilter(0, 0.0f, 0);
        if (mHandle.IsAttachedSound()) {
            mHandle.detail_GetAttachedSound()->GetOutputLine();
        }
        fn_800CA798(0.0f, 0);
        SetStartOffset(0);
        mSoundId = sound;
        if (AudioDevice::GetInstance()->fn_80049B2C(sound)) {
            mFlags |= 8;
        }
    } else {
        AddSoundError(nw4r::snd::SoundStartable::START_ERR_INVALID_LABEL_STRING, name);
    }
}

void SoundCore::fn_800C97F8(const char* name, const Vector3& position) {
    unsigned int sound = AudioDevice::GetInstance()->fn_80049B74(name);
    if (sound != 0) {
        fn_800CA7E8(position);
        mActor.mStartOffset = mStartOffset;
        mUnk90 = mActor.PrepareSound(&mHandle, sound);
        if (mUnk90 != nw4r::snd::SoundStartable::START_SUCCESS) {
            AddSoundError(mUnk90, AudioDevice::GetInstance()->fn_80049CDC(sound));
        }
        mFlags = 0;
        SetFxSend(0.0f, 0.0f, 0.0f);
        fn_800CA42C(1.0f, 0);
        fn_800CA5E8(0.0f, 0);
        SetBiquadFilter(0, 0.0f, 0);
        if (mHandle.IsAttachedSound()) {
            mHandle.detail_GetAttachedSound()->GetOutputLine();
        }
        fn_800CA798(0.0f, 0);
        SetStartOffset(0);
        mSoundId = sound;
        mFlags |= 2;
        if (AudioDevice::GetInstance()->fn_80049B2C(sound)) {
            mFlags |= 8;
        }
    } else {
        AddSoundError(nw4r::snd::SoundStartable::START_ERR_INVALID_LABEL_STRING, name);
    }
}

void SoundCore::fn_800C9C64(unsigned int sound) {
    nw4r::snd::SoundStartable::StartInfo info;
    info.enableFlag = 0;
    info.seqSoundInfo.seqDataAddress = 0;
    info.seqSoundInfo.startLocationLabel = 0;
    info.startOffset = mStartOffset;
    info.enableFlag |= nw4r::snd::SoundStartable::StartInfo::ENABLE_START_OFFSET;
    info.startOffsetType = nw4r::snd::SoundStartable::StartInfo::START_OFFSET_TYPE_MILLISEC;
    AudioDevice::GetInstance()->fn_80049E3C(sound);
    mUnk90 = AudioDevice::GetInstance()->fn_80049B08(&mHandle, sound, &info);
    if (mUnk90 != nw4r::snd::SoundStartable::START_SUCCESS) {
        AddSoundError(mUnk90, AudioDevice::GetInstance()->fn_80049CDC(sound));
    }
    mFlags = 0;
    SetFxSend(0.0f, 0.0f, 0.0f);
    fn_800CA42C(1.0f, 0);
    fn_800CA5E8(0.0f, 0);
    SetBiquadFilter(0, 0.0f, 0);
    if (mHandle.IsAttachedSound()) {
        mHandle.detail_GetAttachedSound()->GetOutputLine();
    }
    fn_800CA798(0.0f, 0);
    SetStartOffset(0);
    mSoundId = sound;
    if (AudioDevice::GetInstance()->fn_80049B2C(sound)) {
        mFlags |= 8;
    }
}

int SoundCore::fn_800CA028() {
    int result = 0;
    if (mHandle.IsAttachedSound() && !IsPrepared(mHandle)) {
        result = 1;
    }
    return result;
}

void SoundCore::fn_800CA098() {
    mHandle.StartPrepared();
}

void SoundCore::SetVolume(float volume, int frame) {
    mVolume = volume;
    fn_800CA144(frame);
}

void SoundCore::fn_800CA144(int frame) {
    float volume = mVolume;
    if (mUnkA8 != 0) {
        volume *= mUnkA8->GetVolume();
    }
    if (mUnkAC != 0) {
        volume *= mUnkAC->GetVolume();
    }
    if (mUnkB0 != 0) {
        volume *= mUnkB0->GetVolume();
    }
    mHandle.SetVolume(volume, frame);
}

void SoundCore::fn_800CA1D4(int pause, unsigned int arg1, int arg2) {
    if (pause) {
        mUnkA0 |= arg1;
    } else {
        mUnkA0 &= ~arg1;
    }
    if (pause && mUnkA0 != 0 && !IsPause(mHandle)) {
        mHandle.Pause(pause, arg2);
    } else if (!pause && mUnkA0 == 0 && IsPause(mHandle)) {
        mHandle.Pause(pause, arg2);
    }
}

// The library has the sends to the effects as SetRemoteOutVolume (0x8070AD90).
void SoundCore::SetFxSend(float arg0, float arg1, float arg2) {
    mFxSend = arg0;
    fn_800CA3D4();
    mHandle.SetRemoteOutVolume(1, arg1);
    mHandle.SetRemoteOutVolume(2, arg2);
}

void SoundCore::fn_800CA3D4() {
    float send = mFxSend;
    if (mUnkA8 != 0) {
        send *= mUnkA8->mFxSend;
    }
    if (mUnkAC != 0) {
        send *= mUnkAC->mFxSend;
    }
    if (mUnkB0 != 0) {
        send *= mUnkB0->mFxSend;
    }
    mHandle.SetRemoteOutVolume(0, send);
}

void SoundCore::fn_800CA42C(float pitch, int frame) {
    if (pitch < 0.01f) {
        pitch = 0.01f;
    }
    mPitch = pitch;
    fn_800CA514(frame);
}

void SoundCore::fn_800CA514(int frame) {
    float pitch = mPitch;
    if (mUnkA8 != 0) {
        pitch *= mUnkA8->mPitch;
    }
    if (mUnkAC != 0) {
        pitch *= mUnkAC->mPitch;
    }
    if (mUnkB0 != 0) {
        pitch *= mUnkB0->mPitch;
    }
    mPitchFader.Start(pitch, frame);
}

void SoundCore::fn_800CA5E8(float value, int frame) {
    mLpf = -value;
    fn_800CA6C4(frame);
}

void SoundCore::fn_800CA6C4(int frame) {
    float lpf = mLpf;
    if (mUnkA8 != 0) {
        lpf -= mUnkA8->mLpf;
    }
    if (mUnkAC != 0) {
        lpf -= mUnkAC->mLpf;
    }
    if (mUnkB0 != 0) {
        lpf -= mUnkB0->mLpf;
    }
    mLpfFader.Start(lpf, frame);
}

void SoundCore::fn_800CA798(float distance, int arg1) {
    m3dParam.mIs3d = arg1;
    m3dParam.mPosition = mActor.GetPosition();
    m3dParam.mDistance = distance;
    if (arg1) {
        mActor.mActor.SetUserParam((u32)&m3dParam);
    } else {
        mActor.mActor.SetUserParam(0);
    }
}

void SoundCore::SetStartOffset(int offset) {
    if (offset < 0) {
        offset = 0;
    }
    mStartOffset = offset;
}

void SoundCore::fn_800CA7E8(const Vector3& position) {
    mActor.mActor.SetPosition((const nw4r::math::VEC3&)position);
    if (m3dParam.mIs3d) {
        m3dParam.mPosition = mActor.GetPosition();
    }
}

const char* SoundCore::fn_800CA834() const {
    return AudioDevice::GetInstance()->fn_80049CDC(mSoundId);
}

float SoundCore::fn_800CA844() const {
    float volume = mVolume;
    if (mUnkA8 != 0) {
        volume *= mUnkA8->mVolume;
    }
    if (mUnkAC != 0) {
        volume *= mUnkAC->mVolume;
    }
    if (mUnkB0 != 0) {
        volume *= mUnkB0->mVolume;
    }
    const nw4r::snd::SoundParam* param = GetAmbientParam();
    if (param != 0) {
        volume *= param->volume;
    }
    return volume;
}

float SoundCore::fn_800CA8B0() const {
    const nw4r::snd::SoundParam* param = GetAmbientParam();
    return param != 0 ? param->pan : 0.0f;
}

float SoundCore::fn_800CA8E0() const {
    const nw4r::snd::SoundParam* param = GetAmbientParam();
    return param != 0 ? param->surroundPan : 1.0f;
}

int SoundCore::GetPlayBufferEndPositionMsec() const {
    nw4r::snd::StrmSoundHandle strm(&mHandle);
    nw4r::snd::StrmDataInfo strmInfo;
    if (strm.ReadStrmDataInfo(&strmInfo)) {
        float sampleRate = strmInfo.sampleRate;
        return 1000.0f * ((float)strmInfo.loopEnd / sampleRate);
    }
    nw4r::snd::WaveSoundHandle wave(&mHandle);
    nw4r::snd::WaveDataInfo waveInfo;
    if (wave.ReadWaveDataInfo(&waveInfo)) {
        float sampleRate = waveInfo.sampleRate;
        return 1000.0f * ((float)waveInfo.loopEnd / sampleRate);
    }
    return -1;
}

int SoundCore::GetPlayBufferPositionMsec() const {
    nw4r::snd::StrmSoundHandle strm(&mHandle);
    nw4r::snd::StrmDataInfo strmInfo;
    if (strm.ReadStrmDataInfo(&strmInfo)) {
        float sampleRate = strmInfo.sampleRate;
        return 1000.0f * ((float)strm.GetPlaySamplePosition() / sampleRate);
    }
    nw4r::snd::WaveSoundHandle wave(&mHandle);
    nw4r::snd::WaveDataInfo waveInfo;
    if (wave.ReadWaveDataInfo(&waveInfo)) {
        float sampleRate = waveInfo.sampleRate;
        return 1000.0f * ((float)wave.GetPlaySamplePosition() / sampleRate);
    }
    return -1;
}

void SoundCore::fn_800CAC48(int track, float volume, int frame) {
    nw4r::snd::StrmSoundHandle strm(&mHandle);
    nw4r::snd::StrmDataInfo info;
    if (strm.ReadStrmDataInfo(&info)) {
        u32 trackMask = 1 << track;
        strm.SetTrackVolume(trackMask, volume, frame);
    }
}

float SoundCore::fn_800CACEC() const {
    if (fn_800C8278() || (mFlags & 8) != 8) {
        return 0.0f;
    }
    nw4r::snd::StrmSoundHandle strm(&mHandle);
    return strm.GetFilledBufferPercentage() / 100.0f;
}

}  // namespace atn
