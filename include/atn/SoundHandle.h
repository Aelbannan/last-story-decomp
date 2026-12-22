#pragma once
#ifndef ATN_SOUNDHANDLE_H
#define ATN_SOUNDHANDLE_H

namespace atn {

class SoundCore;

// Counted reference to a playing sound, sizeof 0x04. The class name, the constructor and the destructor
// are in LastWorld_tools.rso.
class SoundHandle {
public:
    SoundHandle();                                     // 0x800CB360
    SoundHandle(const SoundHandle& other);             // 0x800CB36C
    ~SoundHandle();                                    // 0x800CB3A0, decrements the count at +0xA4 of the core
    SoundHandle& operator=(const SoundHandle& other);  // 0x800CB440

    void Stop(int fadeFrames, int arg1);  // 0x800CB5C8

    // Inlined where a handle is tested; the name is descriptive.
    SoundCore* GetCore() const { return mCore; }

private:
    SoundCore* mCore;  // +0x00
};

}  // namespace atn

#endif  // ATN_SOUNDHANDLE_H
