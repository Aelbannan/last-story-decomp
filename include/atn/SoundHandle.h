#pragma once
#ifndef ATN_SOUNDHANDLE_H
#define ATN_SOUNDHANDLE_H

namespace atn {

class SoundCore;
class Vector3;

// Counted reference to a playing sound, sizeof 0x04. All method names are in LastWorld_tools.rso.
class SoundHandle {
public:
    SoundHandle();                                     // 0x800CB360
    SoundHandle(const SoundHandle& other);             // 0x800CB36C
    ~SoundHandle();                                    // 0x800CB3A0, decrements the count at +0xA4 of the core
    SoundHandle& operator=(const SoundHandle& other) {  // weak at 0x803FAE08
        Set(other);
        return *this;
    }

    void Set(SoundCore* core);                // 0x800CB404
    void Set(const SoundHandle& other);       // 0x800CB440, name descriptive (Copy in the RSO takes no const)
    void Release();                           // 0x800CB480, name descriptive: drops the core
    bool fn_800CB4C4() const;                 // 0x800CB4C4: is the word at +0xA0 of the core set
    int fn_800CB4EC();                        // 0x800CB4EC
    void fn_800CB504();                       // 0x800CB504: starts the prepared sound
    void FadeIn(int frame);                   // 0x800CB518
    bool fn_800CB538() const;                 // 0x800CB538: is the sound fading
    bool fn_800CB58C() const;                 // 0x800CB58C: has the core a sound
    void SetVolume(float volume, int frame);  // 0x800CB5B4
    void Stop(int fadeFrames, int keep);      // 0x800CB5C8, drops the core unless keep is set
    void SetPause(int pause, unsigned int arg1, int arg2);  // 0x800CB640
    void SetFxSend(float arg0, float arg1, float arg2);     // 0x800CB654
    void SetOutputLine(int line);             // 0x800CB668
    void SetPitch(float pitch, int frame);    // 0x800CB688
    void fn_800CB69C(float value, int frame);     // 0x800CB69C: SetLpf in the RSO has these parameters too
    void fn_800CB6B0(float distance, int arg1);   // 0x800CB6B0: makes it a 3D sound (0x802B9234)
    const Vector3& fn_800CB6C4() const;           // 0x800CB6C4: position, the zero vector without a core
    void SetPosition(const Vector3& position);    // 0x800CB6E4
    unsigned int fn_800CB6F8() const;             // 0x800CB6F8: number of the sound (word +0x98 of the core)

    int fn_800CB4A4() const;                      // 0x800CB4A4: a flag of the core, 0 without one

    // Inlined where a handle is tested; the name is descriptive.
    SoundCore* GetCore() const { return mCore; }
    bool fn_803FADF4() const { return mCore != 0; }  // weak at 0x803FADF4, name unknown

private:
    SoundCore* mCore;  // +0x00
};

}  // namespace atn

#endif  // ATN_SOUNDHANDLE_H
