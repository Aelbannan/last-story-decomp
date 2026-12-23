#pragma once
#ifndef ATN_SOUNDMANAGER_H
#define ATN_SOUNDMANAGER_H

#include <stdlib.h>

namespace atn {

class SoundCore;
class SoundCategory;
class Task;

// Allocated size 0x46E8. Only the members used so far are listed.
class SoundManager {
public:
    // Inlined in 0x80184548; the name is descriptive.
    float GetRandomPitch() const { return 1.0f + (mUnk34CC * ((rand() % 1001) / 1000.0f) - 0.5f * mUnk34CC); }

    SoundCategory* fn_800CFDA0(int index);              // 0x800CFDA0: stored in +0xA8 of a SoundCore
    SoundCore* fn_800D0AB0(unsigned int sound);        // 0x800D0AB0: new core for a sound of AudioDevice::fn_80049B74
    void fn_800D19FC(SoundCore* core, float volume);   // 0x800D19FC

    int fn_800D089C(int category, int arg2);           // 0x800D089C: number of its sounds

    static SoundManager* GetInstance() { return instance_; }  // weak at 0x80116E64

    static SoundManager* instance_;  // 0x8087EFE8

    // Object whose method 0x800C7F08 gets a position and a rotation. The size is not known, the name is descriptive.
    struct Listener {
        unsigned char mUnk00[0x8C];  // +0x00: unknown
    };

    unsigned char mUnk0000[0x2984];  // +0x0000: unknown
    Listener mListener;              // +0x2984
    unsigned int mUnk2A10;           // +0x2A10: value of 0x800499D0, set by BootTask
    unsigned char mUnk2A14[0xA8C];   // +0x2A14: unknown
    int mUnk34A0;                    // +0x34A0: selects 0x800C97F8 in 0x8004AFAC
    unsigned char mUnk34A4[0x10];     // +0x34A4: unknown
    int mUnk34B4;                     // +0x34B4: 1 while the field menu is open (0x8036E494)
    unsigned char mUnk34B8[0x10];     // +0x34B8: unknown
    int mUnk34C8;                    // +0x34C8
    float mUnk34CC;                  // +0x34CC: width of the random spread applied to effect sounds (0x80184548)
    int mUnk34D0;                    // +0x34D0: category of the next sound
    int mUnk34D4;                    // +0x34D4: saved and set to 1 while GameBgm loads music (0x8037D274)
    const Task* mUnk34D8;            // +0x34D8: owner of the next sound (0x803A47A4)
};

}  // namespace atn

#endif  // ATN_SOUNDMANAGER_H
