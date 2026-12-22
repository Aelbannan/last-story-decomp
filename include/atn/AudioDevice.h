#ifndef ATN_AUDIODEVICE_H
#define ATN_AUDIODEVICE_H

namespace atn {

// SetSoundHeap__Q23atn11AudioDeviceFUi and instance___Q23atn11AudioDevice are listed in
// LastWorld_tools.rso. 0x80047B54 frees and recreates the nw4r::snd::SoundHeap at +0x300
// with the requested size.
class AudioDevice {
public:
    void SetSoundHeap(unsigned int size);  // 0x80047B54

    static AudioDevice* GetInstance() { return instance_; }

private:
    static AudioDevice* instance_;  // 0x8087EE90
};

} // namespace atn

#endif // ATN_AUDIODEVICE_H
