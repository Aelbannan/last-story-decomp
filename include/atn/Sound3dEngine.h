#pragma once
#ifndef ATN_SOUND3DENGINE_H
#define ATN_SOUND3DENGINE_H

#include <nw4r/snd/snd_Sound3DEngine.h>

namespace atn {

struct Sound3dEngineParam;
class AudioDevice;
class SoundCore;

class Sound3dEngine : public nw4r::snd::Sound3DEngine {
public:
    Sound3dEngine();  // 0x800CAD9C
    virtual ~Sound3dEngine();

    float fn_800CB1F4(AudioDevice* device, SoundCore* core);  // 0x800CB1F4: volume by the distance

    Sound3dEngineParam* mField14;  // +0x14
    Sound3dEngineParam* mField18;  // +0x18
};

}  // namespace atn

#endif  // ATN_SOUND3DENGINE_H
