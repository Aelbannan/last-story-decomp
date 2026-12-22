#pragma once
#ifndef ATN_SOUNDMANAGER_H
#define ATN_SOUNDMANAGER_H

#include <stdlib.h>

namespace atn {

// Allocated size 0x46E8. Only the members used so far are listed.
class SoundManager {
public:
    // Inlined in 0x80184548; the name is descriptive.
    float GetRandomPitch() const { return 1.0f + (mUnk34CC * ((rand() % 1001) / 1000.0f) - 0.5f * mUnk34CC); }

    static SoundManager* instance_;  // 0x8087EFE8

    unsigned char mUnk0000[0x2A10];  // +0x0000: unknown
    unsigned int mUnk2A10;           // +0x2A10: value of 0x800499D0, set by BootTask
    unsigned char mUnk2A14[0xAB4];   // +0x2A14: unknown
    int mUnk34C8;                    // +0x34C8
    float mUnk34CC;                  // +0x34CC: width of the random spread applied to effect sounds (0x80184548)
    int mUnk34D0;                    // +0x34D0: category of the next sound
};

}  // namespace atn

#endif  // ATN_SOUNDMANAGER_H
