#pragma once
#ifndef ATN_SE_H
#define ATN_SE_H

#include "atn/SoundHandle.h"
#include "atn/Vector3.h"

namespace atn {
namespace SE {

// Sound effects by name. The names are in LastWorld_tools.rso. The last two arguments are unknown; most
// callers pass 0 and -1.
SoundHandle Play(const char* name, float volume, int arg2, int arg3);                           // 0x800C31F4
SoundHandle Play(unsigned int number, float volume, int arg2, int arg3);                        // 0x800C32E0
SoundHandle Play(const char* name, const Vector3& position, float volume, int arg3, int arg4);  // 0x800C344C

}  // namespace SE
}  // namespace atn

// Plays a menu sound by its number (name table at 0x807368F8). The original name is unknown.
extern "C" atn::SoundHandle fn_80117228(int sound);

#endif  // ATN_SE_H
