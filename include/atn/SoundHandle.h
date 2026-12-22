#pragma once
#ifndef ATN_SOUNDHANDLE_H
#define ATN_SOUNDHANDLE_H

namespace atn {

class SoundCore;

// Counted reference to a playing sound, sizeof 0x04. All method names are in LastWorld_tools.rso.
class SoundHandle {
public:
    SoundHandle();                                     // 0x800CB360
    SoundHandle(const SoundHandle& other);             // 0x800CB36C
    ~SoundHandle();                                    // 0x800CB3A0, decrements the count at +0xA4 of the core
    SoundHandle& operator=(const SoundHandle& other);  // 0x800CB440

    void Set(SoundCore* core);                // 0x800CB404
    void FadeIn(int frame);                   // 0x800CB518
    void SetVolume(float volume, int frame);  // 0x800CB5B4
    void Stop(int fadeFrames, int arg1);      // 0x800CB5C8
    void SetOutputLine(int line);             // 0x800CB668
    void SetPitch(float pitch, int frame);    // 0x800CB688

    // Inlined where a handle is tested; the name is descriptive.
    SoundCore* GetCore() const { return mCore; }

private:
    SoundCore* mCore;  // +0x00
};

}  // namespace atn

#endif  // ATN_SOUNDHANDLE_H
