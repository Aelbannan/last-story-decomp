#pragma once
#ifndef ATN_SOUNDCORE_H
#define ATN_SOUNDCORE_H

#include "atn/Vector3.h"

#include <nw4r/snd/snd_SoundHandle.h>

namespace atn {

// Volume and filter that several sounds share (0x800CA514, 0x800CA5E8); result of SoundManager::fn_800CFDA0. The class
// name is descriptive.
class SoundCategory {
public:
    unsigned char mUnk00[0xC];  // +0x00: unknown
    float mVolume;              // +0x0C
    float mLpf;                 // +0x10
};

// One playing sound. The class name and the names of the methods without fn_ are in LastWorld_tools.rso.
// Only the members used so far are listed.
class SoundCore {
public:
    virtual ~SoundCore();  // 0x800C81CC

    void PrepareSound(const char* name);             // 0x800C93D4
    void fn_800C97F8(const char* name, int arg1);    // 0x800C97F8
    int fn_800CA028();                               // 0x800CA028: 1 while the sound is being prepared
    void fn_800CA098();                              // 0x800CA098: starts the prepared sound
    void SetVolume(float volume, int frame);         // 0x800CA0AC
    void fn_800CA1D4(int pause, unsigned int arg1, int arg2);  // 0x800CA1D4
    void SetFxSend(float arg0, float arg1, float arg2);        // 0x800CA2FC
    void fn_800CA42C(float pitch, int frame);        // 0x800CA42C
    void fn_800CA5E8(float value, int frame);        // 0x800CA5E8
    void fn_800CA798(float distance, int arg1);      // 0x800CA798
    void SetStartOffset(int offset);                 // 0x800CA7D4, in ms
    void fn_800CA7E8(const Vector3& position);       // 0x800CA7E8
    int GetPlayBufferEndPositionMsec() const;        // 0x800CA910
    int GetPlayBufferPositionMsec() const;           // 0x800CAA88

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
    SoundCategory* mUnkA8;           // +0xA8
    SoundCategory* mUnkAC;           // +0xAC
    SoundCategory* mUnkB0;           // +0xB0
};

}  // namespace atn

#endif  // ATN_SOUNDCORE_H
