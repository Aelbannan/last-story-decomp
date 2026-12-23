#ifndef ATN_AUDIODEVICE_H
#define ATN_AUDIODEVICE_H

#include "atn/SimpleVector.h"

namespace atn {

// SetSoundHeap__Q23atn11AudioDeviceFUi and instance___Q23atn11AudioDevice are listed in
// LastWorld_tools.rso. 0x80047B54 frees and recreates the nw4r::snd::SoundHeap at +0x300
// with the requested size.
class AudioDevice {
public:
    void SetSoundHeap(unsigned int size);  // 0x80047B54

    // One more than the number of a sound, or 0 if there is none with this name. The name is unknown.
    unsigned int fn_80049B74(const char* name);

    // Inlined in 0x80488E00; the names are descriptive.
    int GetSoundId(const char* name) { return fn_80049B74(name) - 1; }
    bool HasSound(const char* name) { return GetSoundId(name) != -1; }
    int fn_80047C74();                      // 0x80047C74, called when SoundManager keeps its parameters
    int fn_80047D20();                      // 0x80047D20, the opposite
    int fn_800499D0();                      // 0x800499D0: output mode, 0 to 3
    void fn_800499F4(int mode);             // 0x800499F4
    float fn_80049A28();                    // 0x80049A28: master volume
    void fn_80049AAC(float volume);         // 0x80049AAC
    int fn_80049B2C(unsigned int sound);    // 0x80049B2C: is it a stream sound
    void fn_8004A388(int compressor);       // 0x8004A388
    void fn_8004A660();                     // 0x8004A660: draws debug information

    // Inlined in 0x8004AE84; the name is descriptive.
    bool IsOpen() const { return mIsOpen != 0; }

    static AudioDevice* GetInstance() { return instance_; }

    struct Unk394 {
        char mName[0x54];  // +0x00: text of the debug output 0x800CECF0
    };

    int mUnk00;      // +0x00
    int mIsOpen;     // +0x04: set once the sound archive is open (0x80049C08)
    unsigned char mUnk008[0x38C];  // +0x008: unknown
    SimpleVector<Unk394> mUnk394;  // +0x394
    unsigned char mUnk3A0[0x68];   // +0x3A0: unknown
    int mUnk408;                   // +0x408: set from SoundManager in 0x800CDF84
    unsigned char mUnk40C[0x4B0];  // +0x40C: unknown
    int mUnk8BC;                   // +0x8BC: the reverb that the debug output shows
    int mUnk8C0;                   // +0x8C0: the one before it, given to 0x8004A1D4 when the field menu closes (0x8036E624)

    static AudioDevice* instance_;  // 0x8087EE90
};

} // namespace atn

#endif // ATN_AUDIODEVICE_H
