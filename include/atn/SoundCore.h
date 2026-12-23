#pragma once
#ifndef ATN_SOUNDCORE_H
#define ATN_SOUNDCORE_H

#include "atn/Vector3.h"

#include <nw4r/math.h>
#include <nw4r/snd/snd_SoundHandle.h>
#include <nw4r/snd/snd_SoundStartable.h>

namespace nw4r {
namespace snd {

class Sound3DManager;
class SoundArchivePlayer;

// Sound actor of the library version in the game, sizeof 0x80; the header of the library (snd_Sound3DActor.h) describes
// an older one. Only the members used so far are listed.
class Sound3DActor : public SoundStartable {
public:
    Sound3DActor(SoundArchivePlayer& player, Sound3DManager& manager);  // 0x80714930
    virtual ~Sound3DActor();                                            // 0x807149C0

    virtual StartResult detail_SetupSound(SoundHandle* handle, u32 id, bool hold, const StartInfo* info);
    virtual u32 detail_ConvertLabelStringToSoundId(const char* label);

    void SetUserParam(u32 param) { mUserParam = param; }

    const math::VEC3& GetPosition() const { return mPosition; }
    void SetPosition(const math::VEC3& position);  // 0x80714C50

private:
    unsigned char mUnk04[0x5C];  // +0x04: unknown
    u32 mUserParam;              // +0x60
    math::VEC3 mPosition;        // +0x64
    unsigned char mUnk70[0x10];  // +0x70: unknown
};

}  // namespace snd
}  // namespace nw4r

namespace atn {

class Task;

// Settings that several sounds share. SoundManager has them for each player, category and scope and shows them in the
// debug menu (0x800D1430), which has the names of the members. The class name is descriptive. sizeof 0x18.
class SoundParam {
public:
    SoundParam() : mId(-1), mMute(0), mVolume(1.0f), mPitch(1.0f), mLpf(0.0f), mFxSend(1.0f) {}
    explicit SoundParam(int id) : mId(id), mMute(0), mVolume(1.0f), mPitch(1.0f), mLpf(0.0f), mFxSend(1.0f) {}

    // Inlined in 0x800CA144; the name is descriptive.
    float GetVolume() const { return mMute == 0 ? mVolume : 0.0f; }

    int mId;        // +0x00
    int mMute;      // +0x04
    float mVolume;  // +0x08
    float mPitch;   // +0x0C
    float mLpf;     // +0x10
    float mFxSend;  // +0x14: "FxSendA"
};

// Source of a 3D sound, sizeof 0x88. The names of the methods are descriptive: they are inlined in SoundCore.
class Sound3dActor {
public:
    Sound3dActor();
    virtual ~Sound3dActor();  // 0x800C801C

    nw4r::snd::SoundStartable::StartResult StartSound(nw4r::snd::SoundHandle* handle, unsigned int sound);
    nw4r::snd::SoundStartable::StartResult PrepareSound(nw4r::snd::SoundHandle* handle, unsigned int sound);

    const Vector3& GetPosition() const { return (const Vector3&)mActor.GetPosition(); }

    nw4r::snd::Sound3DActor mActor;  // +0x04
    int mStartOffset;                // +0x84: in ms
};

// Position and range of a sound for Sound3dEngine, which gets it as the user parameter of the actor. The name is
// descriptive. sizeof 0x14.
struct Sound3dParam {
    Sound3dParam() : mIs3d(0), mPosition(0.0f, 0.0f, 0.0f), mDistance(0.0f) {}

    int mIs3d;          // +0x00
    Vector3 mPosition;  // +0x04
    float mDistance;    // +0x10
};

// Value that moves to another one within some frames, sizeof 0x20. The names are descriptive.
class SoundFader {
public:
    explicit SoundFader(const float& value)
        : mTime(0.0f), mDuration(0.0f), mSpeed(1.0f), mIsActive(false), mStart(value), mEnd(value), mValue(value),
          mDelta(mEnd - mStart) {}

    void Start(float end, float duration) {
        mTime = 0.0f;
        mDuration = duration;
        mSpeed = 1.0f;
        mIsActive = true;
        mStart = mValue;
        mEnd = end;
        mDelta = mValue - mStart;
        if (mDuration <= 0.0f) {
            Finish();
        }
    }

    // A negative speed goes back to the start.
    void Finish() {
        if (mSpeed >= 0.0f) {
            mValue = mEnd;
            mTime = mDuration;
        } else {
            mValue = mStart;
            mTime = 0.0f;
        }
        mIsActive = false;
    }

    void Update() {
        if (!mIsActive) {
            return;
        }
        mTime += mSpeed;
        if (mSpeed >= 0.0f) {
            if (mTime < 0.0f) {
                mValue = mStart;
                mTime = 0.0f;
            } else if (mTime < mDuration) {
                Interpolate();
            } else {
                Finish();
            }
        } else {
            if (mTime < 0.0f) {
                Finish();
            } else if (mTime < mDuration) {
                Interpolate();
            } else {
                mValue = mEnd;
                mTime = mDuration;
            }
        }
    }

    float GetValue() const { return mValue; }

private:
    void Interpolate() {
        float offset = mTime / mDuration * (mEnd - mStart);
        float value = mStart + offset;
        mDelta = value - mValue;
        mValue = value;
    }

    float mTime;      // +0x00
    float mDuration;  // +0x04
    float mSpeed;     // +0x08: frames per update
    bool mIsActive;   // +0x0C
    float mStart;     // +0x10
    float mEnd;       // +0x14
    float mValue;     // +0x18
    float mDelta;     // +0x1C: change of the last update
};

// One playing sound. The class name and the names of the methods without fn_ are in LastWorld_tools.rso.
// sizeof 0x14C.
class SoundCore {
public:
    SoundCore();           // 0x800C8078
    virtual ~SoundCore();  // 0x800C81CC

    bool fn_800C8278() const;                        // 0x800C8278: is it free
    void fn_800C82A0(bool release);                  // 0x800C82A0
    void fn_800C82FC();                              // 0x800C82FC: each frame
    void fn_800C8780(const char* name);              // 0x800C8780: starts the sound with this name
    void fn_800C8BA4(const char* name, const Vector3& position);  // 0x800C8BA4: starts it as a 3D sound
    void fn_800C9010(unsigned int sound);            // 0x800C9010: starts the sound with this number
    void PrepareSound(const char* name);             // 0x800C93D4
    void fn_800C97F8(const char* name, const Vector3& position);  // 0x800C97F8: prepares it as a 3D sound
    void fn_800C9C64(unsigned int sound);            // 0x800C9C64: prepares the sound with this number
    int fn_800CA028();                               // 0x800CA028: 1 while the sound is being prepared
    void fn_800CA098();                              // 0x800CA098: starts the prepared sound
    void SetVolume(float volume, int frame);         // 0x800CA0AC
    void fn_800CA144(int frame);                     // 0x800CA144: applies the volume again
    void fn_800CA1D4(int pause, unsigned int arg1, int arg2);  // 0x800CA1D4
    void SetFxSend(float arg0, float arg1, float arg2);        // 0x800CA2FC
    void fn_800CA3D4();                              // 0x800CA3D4: applies the FX send again
    void fn_800CA42C(float pitch, int frame);        // 0x800CA42C
    void fn_800CA514(int frame);                     // 0x800CA514: applies the pitch again
    void fn_800CA5E8(float value, int frame);        // 0x800CA5E8
    void fn_800CA6C4(int frame);                     // 0x800CA6C4: applies the LPF again
    void fn_800CA798(float distance, int arg1);      // 0x800CA798
    void SetStartOffset(int offset);                 // 0x800CA7D4, in ms
    void fn_800CA7E8(const Vector3& position);       // 0x800CA7E8
    const char* fn_800CA834() const;                 // 0x800CA834: name
    float fn_800CA844() const;                       // 0x800CA844: volume
    float fn_800CA8B0() const;                       // 0x800CA8B0: pan
    float fn_800CA8E0() const;                       // 0x800CA8E0: surround pan
    int GetPlayBufferEndPositionMsec() const;        // 0x800CA910
    int GetPlayBufferPositionMsec() const;           // 0x800CAA88

    void fn_800CAC48(int track, float volume, int frame);  // 0x800CAC48: volume of a track of a stream
    float fn_800CACEC() const;                       // 0x800CACEC: fill level of the play buffer, 0 to 1

    // Inlined in SoundManager (0x800CB718, 0x800CB788, 0x800CFD18); the name is descriptive.
    void Stop(int fadeFrames) {
        mHandle.Stop(fadeFrames);
        fn_800C82A0(fadeFrames <= 0);
    }

    // Inlined in 0x800CA844, 0x800CA8B0 and 0x800CA8E0; the name is descriptive. Set by Sound3dEngine.
    const nw4r::snd::SoundParam* GetAmbientParam() const {
        return mHandle.IsAttachedSound() ? &mHandle.detail_GetAttachedSound()->GetAmbientParam() : 0;
    }

    // Inlined where a sound starts (0x800C9010); the name is descriptive.
    void SetBiquadFilter(int type, float value, int frame) {
        mFilterType = type;
        mFilterValue = value;
        mFilterFader.Start(value, frame);
    }

    mutable nw4r::snd::SoundHandle mHandle;  // +0x04: mutable for the handles that const functions attach to the sound
    Sound3dActor mActor;             // +0x08
    int mUnk90;                      // +0x90: StartResult of the library, 0 if the sound has been started or prepared
    int mUnk94;                      // +0x94: unknown
    unsigned int mSoundId;           // +0x98
    unsigned int mFlags;             // +0x9C: bit 2 is returned by 0x800CB4A4
    int mUnkA0;                      // +0xA0
    int mRefCount;                   // +0xA4: number of handles
    const SoundParam* mUnkA8;        // +0xA8: of the player
    const SoundParam* mUnkAC;        // +0xAC: of the category
    const SoundParam* mUnkB0;        // +0xB0: of the scope
    const void* mUnkB4;              // +0xB4: owner that stops all its sounds with SoundManager::fn_800CFD18
    float mVolume;                   // +0xB8
    float mPitch;                    // +0xBC
    float mLpf;                      // +0xC0: not above 0
    float mFxSend;                   // +0xC4
    int mFilterType;                 // +0xC8
    float mFilterValue;              // +0xCC
    int mStartOffset;                // +0xD0: in ms
    Sound3dParam m3dParam;           // +0xD4
    int mUnkE8;                      // +0xE8: set if the sound may start without being heard (0x800D0AB0)
    SoundFader mPitchFader;          // +0xEC
    SoundFader mLpfFader;            // +0x10C
    SoundFader mFilterFader;         // +0x12C
};

}  // namespace atn

#endif  // ATN_SOUNDCORE_H
