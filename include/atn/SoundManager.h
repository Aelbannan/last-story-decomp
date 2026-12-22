#pragma once
#ifndef ATN_SOUNDMANAGER_H
#define ATN_SOUNDMANAGER_H

#include <stdlib.h>

namespace atn {

// Singleton at 0x8087EFE8. Only the member used so far is listed.
class SoundManager {
public:
    // Inlined in 0x80184548; the name is descriptive.
    float GetRandomPitch() const { return 1.0f + (mUnk34CC * ((rand() % 1001) / 1000.0f) - 0.5f * mUnk34CC); }

    unsigned char mUnk0000[0x34CC];  // +0x0000: unknown
    float mUnk34CC;                  // +0x34CC: width of the random spread applied to effect sounds (0x80184548)
};

}  // namespace atn

#endif  // ATN_SOUNDMANAGER_H
