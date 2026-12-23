#ifndef ATN_AUDIODEVICE_H
#define ATN_AUDIODEVICE_H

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

    // Inlined in 0x8004AE84; the name is descriptive.
    bool IsOpen() const { return mIsOpen != 0; }

    static AudioDevice* GetInstance() { return instance_; }

private:
    int mUnk00;      // +0x00
    int mIsOpen;     // +0x04: set once the sound archive is open (0x80049C08)
    unsigned char mUnk08[0x8B8];  // +0x08, unknown

public:
    int mUnk8C0;     // +0x8C0, given to 0x8004A1D4 when the field menu closes (0x8036E624)

private:

    static AudioDevice* instance_;  // 0x8087EE90
};

} // namespace atn

#endif // ATN_AUDIODEVICE_H
