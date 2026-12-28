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

// Banks are groups of the sound archive (AudioDevice). LoadBank, IsLoadingBank and ReleaseBank are in
// LastWorld_tools.rso; the other names are unknown.
int LoadBank(const char* name);       // 0x800C3094: 0 if there is no such bank or the sounds are switched off
int IsLoadingBank(const char* name);  // 0x800C310C: any bank if the name is null
int fn_800C3118(const char* name);    // 0x800C3118: is the bank loaded
void ReleaseBank(const char* name);   // 0x800C3124
void fn_800C317C();                   // 0x800C317C: releases all banks

// The extra bank, used for the loading screen.
int fn_800C3184(const char* name);  // 0x800C3184: loads it
int fn_800C31E4();                  // 0x800C31E4: is it loading
void fn_800C31EC();                 // 0x800C31EC: releases it

}  // namespace SE
}  // namespace atn

// Plays a menu sound by its number (name table at 0x807368F8). The original name is unknown, this one is descriptive.
atn::SoundHandle PlaySystemSe(int sound);  // 0x80117228

#endif  // ATN_SE_H
