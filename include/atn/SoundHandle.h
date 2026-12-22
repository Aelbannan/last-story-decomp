#pragma once
#ifndef ATN_SOUNDHANDLE_H
#define ATN_SOUNDHANDLE_H

namespace atn {

class SoundCore;

// Counted reference to a playing sound, sizeof 0x04.
// Names from LastWorld_tools.rso: __ct__Q23atn11SoundHandleFv, __dt__Q23atn11SoundHandleFv.
class SoundHandle {
public:
    SoundHandle();   // 0x800CB360
    ~SoundHandle();  // 0x800CB3A0, decrements the count at +0xA4 of the core

private:
    SoundCore* mCore;  // +0x00
};

}  // namespace atn

#endif  // ATN_SOUNDHANDLE_H
