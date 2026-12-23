#pragma once
#ifndef ATN_SOUNDCORE_H
#define ATN_SOUNDCORE_H

#include "atn/Vector3.h"

#include <nw4r/snd/snd_SoundHandle.h>

namespace atn {

class Task;

// Settings that several sounds share. SoundManager has them for each player, category and scope and shows them in the
// debug menu (0x800D1430), which has the names of the members. The class name is descriptive. sizeof 0x18.
class SoundParam {
public:
    SoundParam() : mId(-1), mMute(0), mVolume(1.0f), mPitch(1.0f), mLpf(0.0f), mFxSend(1.0f) {}
    explicit SoundParam(int id) : mId(id), mMute(0), mVolume(1.0f), mPitch(1.0f), mLpf(0.0f), mFxSend(1.0f) {}

    int mId;        // +0x00
    int mMute;      // +0x04
    float mVolume;  // +0x08
    float mPitch;   // +0x0C
    float mLpf;     // +0x10
    float mFxSend;  // +0x14: "FxSendA"
};

// One playing sound. The class name and the names of the methods without fn_ are in LastWorld_tools.rso.
// sizeof 0x14C. Only the members used so far are listed.
class SoundCore {
public:
    SoundCore();           // 0x800C8078
    virtual ~SoundCore();  // 0x800C81CC

    bool fn_800C8278() const;                        // 0x800C8278: is it free
    void fn_800C82A0(bool release);                  // 0x800C82A0
    void fn_800C82FC();                              // 0x800C82FC: each frame
    void PrepareSound(const char* name);             // 0x800C93D4
    void fn_800C97F8(const char* name, const Vector3& position);  // 0x800C97F8
    void fn_800C9C64(unsigned int sound);            // 0x800C9C64: PrepareSound by the number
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

    float fn_800CACEC() const;                       // 0x800CACEC: fill level of the play buffer, 0 to 1

    // Inlined in SoundManager (0x800CB718, 0x800CB788, 0x800CFD18); the name is descriptive.
    void Stop(int fadeFrames) {
        mHandle.Stop(fadeFrames);
        fn_800C82A0(fadeFrames <= 0);
    }

    nw4r::snd::SoundHandle mHandle;  // +0x04
    unsigned char mUnk08[0x68];      // +0x08
    Vector3 mPosition;               // +0x70
    unsigned char mUnk7C[0x14];      // +0x7C
    int mUnk90;                      // +0x90: 0 while the sound has to be prepared (0x8004AE84)
    unsigned char mUnk94[4];         // +0x94
    unsigned int mSoundId;           // +0x98
    unsigned int mFlags;             // +0x9C: bit 2 is returned by 0x800CB4A4
    int mUnkA0;                      // +0xA0
    int mRefCount;                   // +0xA4: number of handles
    const SoundParam* mUnkA8;        // +0xA8: of the player
    const SoundParam* mUnkAC;        // +0xAC: of the category
    const SoundParam* mUnkB0;        // +0xB0: of the scope
    const Task* mUnkB4;              // +0xB4: owner that stops all its sounds with SoundManager::fn_800CFD18
    unsigned char mUnkB8[0x30];      // +0xB8: unknown
    int mUnkE8;                      // +0xE8: set if the sound may start without being heard (0x800D0AB0)
    unsigned char mUnkEC[0x60];      // +0xEC: unknown
};

}  // namespace atn

#endif  // ATN_SOUNDCORE_H
